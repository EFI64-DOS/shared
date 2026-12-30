// SPDX-License-Identifier: MIT
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <sys/types.h>

#define EDOS_DRIVER_ABI 1
#define EDOS_DRIVER_LOAD 1
#define EDOS_DRIVER_UNLOAD 2

// The SDK uses 64-bit off_t. Kernel Newlib uses a narrower file offset.
#ifdef EDOS_KERNEL_DRIVER_HOST
typedef int64_t edos_driver_offset_t;
#else
typedef off_t edos_driver_offset_t;
#endif

typedef struct edos_dev_ops {
    int     (*open)(void *priv, int flags);
    int     (*close)(void *priv);
    ssize_t (*read)(void *priv, void *buf, size_t len, edos_driver_offset_t offset);
    ssize_t (*write)(void *priv, const void *buf, size_t len, edos_driver_offset_t offset);
    long    (*ioctl)(void *priv, unsigned long req, void *arg);
    int     (*poll)(void *priv, int events);
    void   *(*mmap)(void *priv, size_t len, int prot, edos_driver_offset_t offset);
} edos_dev_ops_t;

// All integer callbacks return a result or negative errno. Callbacks run
// synchronously in kernel context and must not block or retain I/O buffers.
typedef struct edos_driver_api {
    uint32_t abi;
    void *owner;
    int (*register_device)(void *owner,const char *name,const edos_dev_ops_t *ops,void *priv);
    int (*unregister_device)(void *owner,const char *name);
    // Zeroed, page-aligned storage for mmap. Released automatically at unload.
    void *(*alloc_pages)(void *owner,size_t bytes);
} edos_driver_api_t;

#ifdef __cplusplus
extern "C"
#endif
int edos_driver(const edos_driver_api_t *api,int action);
