// SPDX-License-Identifier: MIT
#pragma once
#include <stddef.h>
#include <stdint.h>

#define DRM_IOCTL_VERSION 0xc0406400u
#define DRM_IOCTL_GET_CAP 0xc010640cu
#define DRM_CAP_DUMB_BUFFER 1

typedef struct drm_version {
    int version_major, version_minor, version_patchlevel;
    size_t name_len;
    char *name;
    size_t date_len;
    char *date;
    size_t desc_len;
    char *desc;
} drm_version_t;
struct drm_get_cap { uint64_t capability, value; };
