/*
 * Rump block driver support
 *
 * Copyright (C) 2019, 2026 Free Software Foundation
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2, or (at your option)
 * any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, 675 Mass Ave, Cambridge, MA 02139, USA.
 */

/*
 * Modified in 2026 by Fengling Domain contributors (thy):
 * added VBD instrumentation probes (OPEN/READ/GS/SSZ-MEDIASIZE arms,
 * compile-gated via VB_PROBE_* macros).  See git log for details.
 */

#include <ctype.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>

#if __has_include(<stdcountof.h>)
#include <stdcountof.h>
#endif

#include <mach.h>
#include <mach/gnumach.h>
#include <mach/port.h>
#include <hurd.h>
#include <hurd/ports.h>
#include <device/device.h>

#define MACH_INCLUDE
#define _STANDALONE

#include "libmachdev/machdev.h"
#include <rump/rump.h>
#include <rump/rump_syscalls.h>
#include <rump/rumperrno2host.h>

#include "ioccom-rump.h"
#define DIOCGMEDIASIZE  _IOR('d', 132, off_t)
#define DIOCGSECTORSIZE _IOR('d', 133, unsigned int)

#define BLKRRPART  0x125F     /* re-read partition table */

#define DISK_NAME_LEN 32

#if !__has_include(<stdcountof.h>)
#define countof(arr) (sizeof (arr) / sizeof ((arr)[0]))
#endif

#ifdef _RUMP_SATA
#define RUMP_TYPE_STRING "rump SATA/IDE/NVMe"
#else
#define RUMP_TYPE_STRING "rump USB"
#endif

#ifndef DIOCCACHESYNC
  #ifdef _IOW
    #define DIOCCACHESYNC _IOW('d', 118, int)
  #else
    /* Fallback if _IOW macro isn't visible, though ioccom-rump.h should have it */
    #define DIOCCACHESYNC (0x80000000 | (sizeof(int) << 16) | ('d' << 8) | 118)
  #endif
#endif

static bool disabled;

static mach_port_t master_host;

/* rwlock to protect concurrent close while reading/writing */
pthread_rwlock_t rumpdisk_rwlock = PTHREAD_RWLOCK_INITIALIZER;

/* One of these is associated with each open instance of a device.  */
struct block_data
{
  struct port_info port;	/* device port */
  struct machdev_emul_device device;	/* generic device structure */
  dev_mode_t mode;		/* r/w etc */
  int rump_fd;			/* block device fd handle */
  char name[DISK_NAME_LEN];	/* eg /dev/wd0 */
  off_t media_size;		/* total block device size */
  uint32_t block_size;		/* size in bytes of 1 sector */
  int taken;			/* refcount */
  struct block_data *next;
};

/* Return a send right associated with network device ND.  */
static mach_port_t
rumpdisk_dev_to_port (void *nd)
{
  return (nd ? ports_get_send_right (nd) : MACH_PORT_NULL);
}

static struct block_data *block_head;
static struct machdev_device_emulation_ops rump_block_emulation_ops;

static struct block_data *
search_bd (const char *name)
{
  struct block_data *bd = block_head;

  while (bd)
    {
      /* Check name and refcount > 0 */
      if (!strcmp (bd->name, name) && bd->taken)
	return bd;
      bd = bd->next;
    }
  return NULL;
}

/* BSD name of whole disk device is /dev/rwdXd
 * but we will receive wdX as the name */
static void
translate_name (char *output, int len, const char *name)
{
  snprintf (output, len - 1, "/dev/r%sd", name);
}

static boolean_t
is_disk_device (const char *name)
{
  const char *dev;
  const char *allowed_devs[] = {
#ifdef _RUMP_SATA
    "wd",
    "ld",
#else
    "sd",
#endif
    "cd"
  };
  uint8_t i;

  for (i = 0; i < countof(allowed_devs); i++)
    {
      dev = allowed_devs[i];
      /* /dev/XXN but we only care about /dev/XX prefix */
      if (! strncmp (dev, name, strlen(dev)))
        return TRUE;
    }
  return FALSE;
}

static int
dev_mode_to_rump_mode (const dev_mode_t mode)
{
  int ret = 0;
  if (mode & D_READ)
    {
      if (mode & D_WRITE)
	ret = RUMP_O_RDWR;
      else
	ret = RUMP_O_RDONLY;
    }
  else
    {
      if (mode & D_WRITE)
	ret = RUMP_O_WRONLY;
    }
  return ret;
}

static void
rumpdisk_device_init (void)
{
  mach_port_t device_master;

  if (! get_privileged_ports (&master_host, &device_master))
    {
      device_t device;

#ifdef _RUMP_SATA
      if (! device_open (device_master, D_READ, "ld0", &device)
       || ! device_open (device_master, D_READ, "ld1", &device)
       || ! device_open (device_master, D_READ, "ld3", &device)
       || ! device_open (device_master, D_READ, "ld2", &device))
    {
      device_close (device);
      mach_port_deallocate (mach_task_self (), device);
      fprintf(stderr, "Kernel is already driving a Logic Disk device, skipping probing disks\n");
      fflush(stderr);
      disabled = 1;
      return;
    }
#if 0
      if (! device_open (device_master, D_READ, "hd0", &device)
       || ! device_open (device_master, D_READ, "hd1", &device)
       || ! device_open (device_master, D_READ, "hd3", &device)
       || ! device_open (device_master, D_READ, "hd2", &device))
	{
	  device_close (device);
	  mach_port_deallocate (mach_task_self (), device);
	  fprintf(stderr, "Kernel is already driving an IDE device, skipping probing " RUMP_TYPE_STRING " disks\n");
	  fflush(stderr);
	  disabled = 1;
	  return;
	}
#endif

      if (! device_open (device_master, D_READ, "sd0", &device)
       || ! device_open (device_master, D_READ, "sd1", &device)
       || ! device_open (device_master, D_READ, "sd2", &device)
       || ! device_open (device_master, D_READ, "sd3", &device))
	{
	  device_close (device);
	  mach_port_deallocate (mach_task_self (), device);
	  mach_port_deallocate (mach_task_self (), device_master);
	  fprintf(stderr, "Kernel is already driving a SATA device, skipping probing " RUMP_TYPE_STRING " disks\n");
	  fflush(stderr);
	  disabled = 1;
	  return;
	}
#else

      if (! device_open (device_master, D_READ, "ud0", &device)
       || ! device_open (device_master, D_READ, "ud1", &device)
       || ! device_open (device_master, D_READ, "ud2", &device)
       || ! device_open (device_master, D_READ, "ud3", &device))
	{
	  device_close (device);
	  mach_port_deallocate (mach_task_self (), device);
	  mach_port_deallocate (mach_task_self (), device_master);
	  fprintf(stderr, "Kernel is already driving a USB device, skipping probing " RUMP_TYPE_STRING " disks\n");
	  fflush(stderr);
	  disabled = 1;
	  return;
	}
#endif

      mach_port_deallocate (mach_task_self (), device_master);
    }

  rump_init ();
}

static io_return_t
rumpdisk_device_close (void *d)
{
  struct block_data *bd = d;
  io_return_t err;

  pthread_rwlock_wrlock (&rumpdisk_rwlock);

  bd->taken--;
  if (bd->taken)
    {
      pthread_rwlock_unlock (&rumpdisk_rwlock);
      return D_SUCCESS;
    }

  err = rump_errno2host (rump_sys_close (bd->rump_fd));
  if (err != D_SUCCESS)
    {
      pthread_rwlock_unlock (&rumpdisk_rwlock);
      return err;
    }

  ports_port_deref (bd);
  ports_destroy_right (bd);

  pthread_rwlock_unlock (&rumpdisk_rwlock);
  return D_SUCCESS;
}

static void
rumpdisk_device_dealloc (void *d)
{
  rump_sys_reboot (0, NULL);
}

static void
rumpdisk_device_sync (void)
{
  if (disabled)
    return;

  rump_sys_sync ();
}

static io_return_t
rumpdisk_device_open (mach_port_t reply_port, mach_msg_type_name_t reply_port_type,
		      dev_mode_t mode, const char *name, device_t * devp,
		      mach_msg_type_name_t * devicePoly)
{
  io_return_t err;
  int ret, fd;
  struct block_data *bd;
  char dev_name[DISK_NAME_LEN];
  off_t media_size;
  uint32_t block_size;

  if (disabled)
    {
      mach_print ("VBD-OPEN disabled\n");
      return D_NO_SUCH_DEVICE;
    }

#ifdef VB_PROBE_OPEN
  {
    /* vbench 印(楔点 8):device_open 全请求面+裁决面——ext2fs/
     * part store 链哪个名字被拒一目了然(楔点9 起缺省闭:
     * open 期高频段,复活 -DVB_PROBE_OPEN) */
    char vbbuf[64];
    snprintf (vbbuf, sizeof vbbuf, "VBD-OPEN name=%s\n", name);
    mach_print (vbbuf);
  }
#endif
  if (! is_disk_device (name))
    {
      mach_print ("VBD-OPEN name-reject\n");
      return D_NO_SUCH_DEVICE;
    }

  /* Protect against concurrent open/close */
  pthread_rwlock_wrlock (&rumpdisk_rwlock);

  /* Find previous device or open if new */
  bd = search_bd (name);
  if (bd)
    {
      bd->taken++;
      *devp = ports_get_right (bd);
      *devicePoly = MACH_MSG_TYPE_MAKE_SEND;

      pthread_rwlock_unlock (&rumpdisk_rwlock);
      return D_SUCCESS;
    }

  translate_name (dev_name, DISK_NAME_LEN, name);

  fd = rump_sys_open (dev_name, dev_mode_to_rump_mode (mode));
  if (fd < 0)
    {
      char vbbuf[64];
      snprintf (vbbuf, sizeof vbbuf, "VBD-OPEN fd-fail errno=%d\n", errno);
      mach_print (vbbuf);
      pthread_rwlock_unlock (&rumpdisk_rwlock);
      return rump_errno2host (errno);
    }
  {
    char vbbuf[96];
    snprintf (vbbuf, sizeof vbbuf, "VBOPEN: name=%s fd=%d\n", dev_name, fd);
    mach_print (vbbuf);
  }
  {
    /* vbench 印(楔点 7):sysent slot 解剖——open(5)/ioctl(54)/fstat(43)
     * 三槽 sy_call vs sys_nosys:槽 = nosys 臂 → dispatch ENOSYS 签名;
     * 布局 = systm.h:126 vintage(2+2+4+4+4+4=20B/槽,i386) */
    extern int rumpns_sys_nosys (void);
    extern struct { short n; short sz; int f; void *call;
		    unsigned e; unsigned r; } rumpns_sysent[];
    char vbbuf4[112];
    snprintf (vbbuf4, sizeof vbbuf4,
	      "VBN-SLOT open5=%p ioctl54=%p fstat43=%p nosys=%p\n",
	      rumpns_sysent[5].call, rumpns_sysent[54].call,
	      rumpns_sysent[43].call, (void *) rumpns_sys_nosys);
    mach_print (vbbuf4);
  }
  {
    /* vbench 印(楔点 7):节点 rdev = cdevsw 行号指纹 */
    struct stat st;
    if (rump_sys_fstat (fd, &st) == 0)
      {
	char vbbuf3[72];
	snprintf (vbbuf3, sizeof vbbuf3,
		  "VBN-FSTAT rdev=0x%x maj=%u min=%u mode=0%o\n",
		  (unsigned) st.st_rdev, (unsigned) major (st.st_rdev),
		  (unsigned) minor (st.st_rdev), (unsigned) st.st_mode);
	mach_print (vbbuf3);
      }
    else
      mach_print ("VBN-FSTAT fails\n");
  }

  ret = rump_sys_ioctl (fd, DIOCGSECTORSIZE, &block_size);
  if (ret < 0)
    {
      char vbbuf2[64];
      /* vbench 印(2026-12-06,楔点 7):errno 读进局部再打印(mach_print
       * RPC 可能打翻 errno);控制组三连 = ioctl 支持面全谱——
       * MEDIASIZE(同族未知否)/JUNKCMD(未知 cmd 该返 ENOTTY;若同返
       * ENOSYS=ioctl syscall 槽本身 sys_nosys 面)/SSZ-RETRY(稳定性) */
      int e_ssz = errno;
      unsigned int bs2 = 0;
      off_t msz = 0;
      int junk = 0, r2, r3, r4, e2, e3, e4;
      int junkcmd = (int) _IOR ('d', 250, int);
      snprintf (vbbuf2, sizeof vbbuf2, "VBIOCTL: errno=%d cmd=0x%x\n",
		e_ssz, (unsigned) DIOCGSECTORSIZE);
      mach_print ("DIOCGSECTORSIZE ioctl fails\n");
      mach_print (vbbuf2);
      errno = 0;
      r2 = rump_sys_ioctl (fd, DIOCGMEDIASIZE, &msz);
      e2 = errno;
      snprintf (vbbuf2, sizeof vbbuf2, "VBN-CTL MEDIASIZE r=%d errno=%d\n",
		r2, e2);
      mach_print (vbbuf2);
      errno = 0;
      r3 = rump_sys_ioctl (fd, junkcmd, &junk);
      e3 = errno;
      snprintf (vbbuf2, sizeof vbbuf2, "VBN-CTL JUNKCMD r=%d errno=%d\n",
		r3, e3);
      mach_print (vbbuf2);
      errno = 0;
      r4 = rump_sys_ioctl (fd, DIOCGSECTORSIZE, &bs2);
      e4 = errno;
      snprintf (vbbuf2, sizeof vbbuf2, "VBN-CTL SSZ-RETRY r=%d errno=%d bs=%u\n",
		r4, e4, bs2);
      mach_print (vbbuf2);
      /* vbench 印(楔点 7):LD0 阳性对照——/dev/rld0d(自家 POSTINIT 建
       * 的节点)同 cmd:活 = wd 行特异面;同拒 = 全局 ioctl 面 */
      {
	int fd2 = rump_sys_open ("/dev/rld0d", RUMP_O_RDONLY);
	if (fd2 >= 0)
	  {
	    unsigned int bs3 = 0;
	    struct stat st2;
	    int r5, e5;
	    char vbbuf3[72];
	    if (rump_sys_fstat (fd2, &st2) == 0)
	      {
		snprintf (vbbuf3, sizeof vbbuf3,
			  "VBN-CTL LD0-FSTAT maj=%u min=%u\n",
			  (unsigned) major (st2.st_rdev),
			  (unsigned) minor (st2.st_rdev));
		mach_print (vbbuf3);
	      }
	    errno = 0;
	    r5 = rump_sys_ioctl (fd2, DIOCGSECTORSIZE, &bs3);
	    e5 = errno;
	    snprintf (vbbuf3, sizeof vbbuf3,
		      "VBN-CTL LD0-SSZ r=%d errno=%d bs=%u\n", r5, e5, bs3);
	    mach_print (vbbuf3);
	    rump_sys_close (fd2);
	  }
	else
	  mach_print ("VBN-CTL LD0-OPEN fails\n");
      }
      pthread_rwlock_unlock (&rumpdisk_rwlock);
      return rump_errno2host (e_ssz);
    }

  if (block_size == 0) {
    mach_print ("Unable to get block size\n");
    rump_sys_close (fd);
    pthread_rwlock_unlock (&rumpdisk_rwlock);
    return D_IO_ERROR;
  }

  {
    /* vbench 印(楔点 8):SSZ 真答值在册 */
    char vbbuf[48];
    snprintf (vbbuf, sizeof vbbuf, "VBD-SSZ bs=%u\n", block_size);
    mach_print (vbbuf);
  }
  ret = rump_sys_ioctl (fd, DIOCGMEDIASIZE, &media_size);
  if (ret < 0)
    {
      /* vbench 印(楔点 8):MEDIASIZE errno/cmd 补印——ENOTTY(25)=
       * 处理者缺席面,EINVAL(22)=处理者拒面 */
      char vbbuf[96];
      snprintf (vbbuf, sizeof vbbuf,
		"DIOCGMEDIASIZE ioctl fails errno=%d cmd=0x%x ret=%d\n",
		errno, (unsigned) DIOCGMEDIASIZE, ret);
      mach_print (vbbuf);
      pthread_rwlock_unlock (&rumpdisk_rwlock);
      return rump_errno2host (errno);
    }

  {
    /* vbench 印(楔点 8):MEDIASIZE 成功路径 cmd 对账——LFS 下应为
     * 0x40086484(len=8,内核 off_t 宽度;律 6 扩条三验收数) */
    char vbbuf[72];
    snprintf (vbbuf, sizeof vbbuf, "VBD-MSZ ok msz=%lld cmd=0x%x\n",
	      (long long) media_size, (unsigned) DIOCGMEDIASIZE);
    mach_print (vbbuf);
  }

  err = machdev_create_device_port (sizeof (*bd), &bd);
  if (err != 0)
    {
      rump_sys_close (fd);
      pthread_rwlock_unlock (&rumpdisk_rwlock);
      return err;
    }

#ifdef HAVE_MACH_PORT_SET_KTYPE
  /* Configure the receive port as a USER_DEVICE so that IPC messages
     destined for rumpdisk will use page lists rather than page map
     entries. This strategy prevents pages that are referenced in the
     message body from being swapped out until the message has been
     processed.
  */
  err = mach_port_set_ktype (master_host,
			     mach_task_self (),
			     bd->port.port_right,
			     MACH_PORT_RIGHT_RECEIVE,
			     MACH_PORT_KTYPE_USER_DEVICE);
  if (err != 0)
    {
      fprintf (stderr,
	       "Warning: mach_port_set_ktype failed, swapping will be unreliable: %s\n",
	       strerror (err));
      fflush (stderr);
    }
#endif

  bd->taken = 1;
  snprintf (bd->name, DISK_NAME_LEN, "%s", name);
  bd->rump_fd = fd;
  bd->mode = mode;
  bd->device.emul_data = bd;
  bd->device.emul_ops = &rump_block_emulation_ops;
  bd->media_size = media_size;
  bd->block_size = block_size;

  bd->next = block_head;
  block_head = bd;

  *devp = ports_get_right (bd);
  *devicePoly = MACH_MSG_TYPE_MAKE_SEND;

  pthread_rwlock_unlock (&rumpdisk_rwlock);
  {
    char vbbuf[64];
    snprintf (vbbuf, sizeof vbbuf,
	      "VBD-OPEN ok bs=%u msz=%lld\n",
	      bd->block_size, (long long) bd->media_size);
    mach_print (vbbuf);
  }
  return D_SUCCESS;
}

static io_return_t
rumpdisk_device_write (void *d, mach_port_t reply_port,
		       mach_msg_type_name_t reply_port_type, dev_mode_t mode,
		       recnum_t bn, io_buf_ptr_t data, unsigned int count,
		       int *bytes_written)
{
  struct block_data *bd = d;
  ssize_t written;
  int pagesize = sysconf (_SC_PAGE_SIZE);

  if ((bd->mode & D_WRITE) == 0)
    return D_INVALID_OPERATION;

  pthread_rwlock_rdlock (&rumpdisk_rwlock);
  /* Ensure device is still open */
  if (! bd->taken)
    {
      pthread_rwlock_unlock (&rumpdisk_rwlock);
      return D_INVALID_OPERATION;
    }

  if ((vm_offset_t) data % pagesize)
    {
      /* Not aligned, have to copy to aligned buffer.  */
      vm_address_t buf;
      rpc_phys_addr_t pap;
      kern_return_t ret;
      int err;

      /* While at it, make it contiguous */
      ret = vm_allocate_contiguous (master_host, mach_task_self (), &buf, &pap, count, 0, 0x100000000ULL, 0);
      if (ret != KERN_SUCCESS)
	{
	  pthread_rwlock_unlock (&rumpdisk_rwlock);
	  return ENOMEM;
	}

      memcpy ((void*) buf, data, count);

      written = rump_sys_pwrite (bd->rump_fd, (const void *)buf, (size_t)count, (off_t)bn * bd->block_size);
      err = errno;

      vm_deallocate (mach_task_self (), (vm_address_t) buf, count);

      if (written < 0)
	{
	  vm_deallocate (mach_task_self (), (vm_address_t) data, count);
	  pthread_rwlock_unlock (&rumpdisk_rwlock);
	  return rump_errno2host (err);
	}
    }
  else
    {
      volatile uint8_t dummy_read __attribute__ ((unused));
      int npages = (count + pagesize - 1) / pagesize;
      int i;

      /* Fault-in the memory pages by reading a single byte of each */
      for (i = 0; i < npages; i++)
	dummy_read = ((volatile uint8_t *)data)[i * pagesize];

      /* XXX: _bus_dmamap_load_buffer seems not to call rumpcomp_pci_virt_to_mach
       * for each page, so separate out pages ourselves :/ */
      written = 0;
      while (written < count)
	{
	  size_t todo = count - written;
	  ssize_t done;

	  if (todo > pagesize)
	    todo = pagesize;

	  done = rump_sys_pwrite (bd->rump_fd, (const void *)data + written, todo, (off_t)bn * bd->block_size + written);

	  if (done < 0)
	    {
	      vm_deallocate (mach_task_self (), (vm_address_t) data, count);
	      pthread_rwlock_unlock (&rumpdisk_rwlock);
	      return rump_errno2host (errno);
	    }

	  written += done;
	}
    }

  vm_deallocate (mach_task_self (), (vm_address_t) data, count);

  *bytes_written = (int)written;
  pthread_rwlock_unlock (&rumpdisk_rwlock);
  return D_SUCCESS;
}

static io_return_t
rumpdisk_device_read (void *d, mach_port_t reply_port,
		      mach_msg_type_name_t reply_port_type, dev_mode_t mode,
		      recnum_t bn, int count, io_buf_ptr_t * data,
		      unsigned *bytes_read)
{
  struct block_data *bd = d;
  vm_address_t buf;
  int pagesize = sysconf (_SC_PAGE_SIZE);
  int npages = (count + pagesize - 1) / pagesize;
  int i;
  ssize_t done, err;
  kern_return_t ret;

  if ((bd->mode & D_READ) == 0)
    {
      mach_print ("VBD-READ mode-reject\n");
      return D_INVALID_OPERATION;
    }

  if (count == 0)
    return D_SUCCESS;

#ifdef VB_PROBE_READ
  {
    /* 逐读印(楔点 8 形):只在 -DVB_PROBE_READ 显式复活时用——
     * 高 I/O 密集路径上禁用(观测反噬,见尾段限频印注) */
    char vbbuf[72];
    snprintf (vbbuf, sizeof vbbuf, "VBD-READ bn=%llu count=%d\n",
	      (unsigned long long) bn, count);
    mach_print (vbbuf);
  }
#endif
  pthread_rwlock_rdlock (&rumpdisk_rwlock);
  /* Ensure device is still open */
  if (! bd->taken)
    {
      mach_print ("VBD-READ not-taken\n");
      pthread_rwlock_unlock (&rumpdisk_rwlock);
      return D_INVALID_OPERATION;
    }

  /* TODO: directly write at *data when it is aligned */
  *data = 0;
  ret = vm_allocate (mach_task_self (), &buf, npages * pagesize, TRUE);
  if (ret != KERN_SUCCESS)
    {
      pthread_rwlock_unlock (&rumpdisk_rwlock);
      return ENOMEM;
    }

  /* Ensure physical allocation by writing a single byte of each */
  for (i = 0; i < npages; i++)
    ((uint8_t *)buf)[i * pagesize] = 0;

  /* XXX: _bus_dmamap_load_buffer seems not to call rumpcomp_pci_virt_to_mach
   * for each page, so separate out pages ourselves :/ */
  done = 0;
  while (done < count)
    {
      size_t todo = count - done;

      if (todo > pagesize)
	todo = pagesize;

      err = rump_sys_pread (bd->rump_fd, (void *)buf + done, todo, (off_t)bn * bd->block_size + done);
      if (err < 0)
	{
	  char vbbuf[64];
	  int e_r = errno;
	  snprintf (vbbuf, sizeof vbbuf, "VBD-READ fail errno=%d\n", e_r);
	  mach_print (vbbuf);
	  err = e_r;
	  vm_deallocate (mach_task_self (), buf, npages * pagesize);
	  pthread_rwlock_unlock (&rumpdisk_rwlock);
	  return rump_errno2host (err);
	}

      done += err;
    }

  *bytes_read = done;
  *data = (void*) buf;
  pthread_rwlock_unlock (&rumpdisk_rwlock);
  {
    /* 活仪器通道限频印(楔点9 反噬判词,用户四钉 2026-12-06):
     * 高 I/O 密集路径(fsck/dd 全盘扫)上探针 IPC 开销可能碾压
     * 被测路径本身——每读 2 行×console IPC = fsck 全扫 15s→
     * 小时级(50× 自拖)。正形 = 正常路径静态计数器限频(单指令
     * 递增+位掩码判,无锁无原子,rumpdisk 读路径单线程够用)
     * 每 1024 读一行摘要;错误印(VBD-READ fail/not-taken)不
     * 门控恒印 = 异常可观测性保留。逐读印 = VB_PROBE_READ
     * 显式复活专用。 */
    static unsigned long vb_rd_n;
    if ((++vb_rd_n & 1023) == 0)
      {
	char vbbuf[64];
	snprintf (vbbuf, sizeof vbbuf, "VBD-READ n=%lu\n", vb_rd_n);
	mach_print (vbbuf);
      }
  }
  return D_SUCCESS;
}

static io_return_t
rumpdisk_device_set_status (void *d, dev_flavor_t flavor, dev_status_t status,
			    mach_msg_type_number_t status_count)
{
  struct block_data *bd = d;
  int ret;
  int force = 1;
  switch (flavor)
    {
    case BLKRRPART:
      /* Partitions are not implemented here, but in the parted-based
       * translators.  */
      return D_SUCCESS;
#ifdef DEV_FLUSH_CACHE
    case DEV_FLUSH_CACHE:
      /* * Rump/NetBSD expects an integer argument for DIOCCACHESYNC.
       * 1 = Force flush
       */
      ret = rump_sys_ioctl (bd->rump_fd, DIOCCACHESYNC, &force);

      if (ret < 0)
      {
	/* rump_errno2host handles the translation */
	return rump_errno2host (errno);
      }
      return D_SUCCESS;
#endif
    default:
      return D_INVALID_OPERATION;
    }
}

static io_return_t
rumpdisk_device_get_status (void *d, dev_flavor_t flavor, dev_status_t status,
			    mach_msg_type_number_t * count)
{
  struct block_data *bd = d;

  switch (flavor)
    {
    case DEV_GET_SIZE:
      status[DEV_GET_SIZE_RECORD_SIZE] = bd->block_size;
      status[DEV_GET_SIZE_DEVICE_SIZE] = bd->media_size;
      *count = 2;
      break;
    case DEV_GET_RECORDS:
      status[DEV_GET_RECORDS_RECORD_SIZE] = bd->block_size;
      if (bd->block_size == 0)
	status[DEV_GET_RECORDS_DEVICE_RECORDS] = 0;
      else {
	status[DEV_GET_RECORDS_DEVICE_RECORDS] =
	  bd->media_size / (unsigned long long) bd->block_size;
      }
      *count = 2;
      break;
    default:
      {
	/* vbench 印(楔点 8):未应答 flavor 面 */
	char vbbuf[64];
	snprintf (vbbuf, sizeof vbbuf, "VBD-GS flavor=%d invalid\n",
		  (int) flavor);
	mach_print (vbbuf);
      }
      return D_INVALID_OPERATION;
    }
  {
    char vbbuf[64];
    snprintf (vbbuf, sizeof vbbuf, "VBD-GS flavor=%d ok\n", (int) flavor);
    mach_print (vbbuf);
  }
  return D_SUCCESS;
}

/* FIXME:
 * Long term strategy:
 *
 * Call rump_sys_aio_read/write and return MIG_NO_REPLY from
 * device_read/write, and send the mig reply once the aio request has
 * completed. That way, only the aio request will be kept in rumpdisk
 * memory instead of a whole thread structure.
 */
static struct machdev_device_emulation_ops rump_block_emulation_ops = {
  rumpdisk_device_init,
  NULL,
  rumpdisk_device_dealloc,
  rumpdisk_dev_to_port,
  rumpdisk_device_open,
  rumpdisk_device_close,
  rumpdisk_device_write,
  NULL,
  rumpdisk_device_read,
  NULL,
  rumpdisk_device_set_status,
  rumpdisk_device_get_status,
  NULL,
  NULL,
  NULL,
  NULL,
  NULL,
  rumpdisk_device_sync
};

void
rump_register_block (void)
{
  machdev_register (&rump_block_emulation_ops);
}
