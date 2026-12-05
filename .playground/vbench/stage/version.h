/* vbench 桩:hurd 构建期生成件(configure 从 version) */
#define HURD_VERSION "0.9"
#define STANDARD_HURD_VERSION(s) \
  #s " (GNU Hurd) " HURD_VERSION
#define STANDARD_HURD_VERSION_EXTRA(s, extra) \
  #s " (GNU Hurd; " extra ") " HURD_VERSION
