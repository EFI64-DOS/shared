// SPDX-License-Identifier: MIT
#pragma once
#include <stdint.h>
#define PREF_PATH "/etc/preferences.conf"
#define PREF_LIMIT 256

// Bounded line parser shared with the freestanding real-mode loader.
static inline const char *prefValue(const char *s,unsigned size,const char *key) {
    for (unsigned i=0;i<size;) {
        unsigned k=0;
        while (i+k<size && key[k] && key[k]==s[i+k]) k++;
        if (!key[k] && i+k<size && s[i+k]=='=') return s+i+k+1;
        while (i<size && s[i++]!='\n') {}
    }
    return 0;
}
static inline uint32_t prefResolution(const char *s,unsigned size) {
    const char *p=prefValue(s,size,"resolution"), *end=s+size;
    if (!p) return 0;
    unsigned w=0,h=0;
    while (p<end && *p>='0' && *p<='9' && w<1000) w=w*10+*p++-'0';
    if (p==end || *p++!='x') return 0;
    while (p<end && *p>='0' && *p<='9' && h<1000) h=h*10+*p++-'0';
    if (p<end && *p!='\n' && *p!='\r') return 0;
    if (w<800 || w>1920 || h<600 || h>1200) return 0;
    return w|(h<<16);
}
static inline int64_t prefNumber(const char *s,unsigned size,const char *key) {
    const char *p=prefValue(s,size,key), *end=s+size;
    if (!p || p==end) return 0;
    int neg=*p=='-';
    p+=neg;
    int64_t n=0;
    while (p<end && *p>='0' && *p<='9') {
        n=n*10+*p++-'0';
        if (n>4102444800LL) return 0;
    }
    if (p<end && *p!='\n' && *p!='\r') return 0;
    return neg ? -n : n;
}

#define PREF_NTP_DEFAULT "pool.ntp.org"
#define PREF_HOST_SIZE 128
#define PREF_ZONE_MIN (-720)
#define PREF_ZONE_MAX 840

static inline int prefZone(const char *text,unsigned size) {
    int64_t z=prefNumber(text,size,"timezone_minutes");
    return z>=PREF_ZONE_MIN && z<=PREF_ZONE_MAX ? (int)z : 0;
}

static inline int prefValidHost(const char *s) {
    unsigned label=0;
    for (unsigned i=0;i<PREF_HOST_SIZE;i++) {
        char c=s[i];
        if (!c || c=='.') {
            if (!label || s[i-1]=='-') return 0;
            if (!c) return 1;
            label=0;
        } else {
            if (!(c>='a' && c<='z') && !(c>='A' && c<='Z') &&
                !(c>='0' && c<='9') && !(c=='-' && label)) return 0;
            if (++label>63) return 0;
        }
    }
    return 0;
}

static inline void prefServer(char *host,const char *text,unsigned size) {
    const char *p=prefValue(text,size,"ntp_server");
    unsigned n=0;
    if (p) {
        while (p<text+size && *p!='\r' && *p!='\n' && n<PREF_HOST_SIZE)
            host[n++]=*p++;
        if (n<PREF_HOST_SIZE) {
            host[n]=0;
            if (prefValidHost(host)) return;
        }
    }
    for (unsigned i=0;i<sizeof PREF_NTP_DEFAULT;i++) host[i]=PREF_NTP_DEFAULT[i];
}
