// SPDX-License-Identifier: MIT
// JOURNAL_CALL is the native four-argument syscall entry for this init.
#pragma once
#define LOGDIR "/var/log/journal/"
static int journal_open(const char *name,int sync) {
    // Native O_WRONLY | O_CREAT | O_APPEND | O_NOFOLLOW, plus O_SYNC for inherited service descriptors.
    int fd=JOURNAL_CALL(SYS_OPEN,name,0x100209 | (sync ? 0x2000 : 0),0600);
    // Rotate on open so a running service keeps its live descriptor.
    if (fd>=0 && (intptr_t)JOURNAL_CALL(SYS_SEEK,fd,0,2)>=1024*1024) {
        char prev[164];
        unsigned n=0;
        while (name[n] && n<sizeof prev-3) { prev[n]=name[n]; n++; }
        if (name[n]) return fd;
        memcpy(prev+n,".1",3);
        JOURNAL_CALL(SYS_CLOSE,fd,0,0);
        JOURNAL_CALL(SYS_RENAME,name,prev,0);
        fd=JOURNAL_CALL(SYS_OPEN,name,0x100209 | (sync ? 0x2000 : 0),0600);
    }
    return fd;
}
static void journal_start(void) {
    JOURNAL_CALL(SYS_MKDIR,"/var",0755,0);
    JOURNAL_CALL(SYS_MKDIR,"/var/log",0755,0);
    JOURNAL_CALL(SYS_MKDIR,"/var/log/journal",0700,0);
}
static void journal_close(int fd) {
    JOURNAL_CALL(SYS_SYNC,fd,0,0);
    JOURNAL_CALL(SYS_CLOSE,fd,0,0);
}
static void journal_line(const char *file,const char *a,const char *b,const char *c) {
    char line[768];
    const char *parts[]={a,b,c};
    unsigned n=0;
    for (int j=0;j<3;j++)
        for (const char *p=parts[j];*p && n<sizeof(line)-1;p++) line[n++]=*p;
    line[n++]='\n';
    int fd=journal_open(file,0);
    if (fd<0) return;
    JOURNAL_CALL(SYS_WRITE,fd,line,n);
    journal_close(fd);
}
static void journal_kernel(void) {
    static uint64_t cursor;
    static char data[8192];
    // Leave the reader cursor unchanged on a failed disk write.
    for (int i=0;i<8;i++) {
        uint64_t next=cursor;
        int n=JOURNAL_CALL(SYS_KLOG_SINCE,&next,data,sizeof data);
        if (n<=0) break;
        int fd=journal_open(LOGDIR "kernel.log",0);
        if (fd<0) break;
        int written=JOURNAL_CALL(SYS_WRITE,fd,data,n);
        journal_close(fd);
        if (written<=0) break;
        cursor=next-n+written;
        if (written<n || n<sizeof data) break;
    }
}
static void journal_service(const char *name) {
    char path[160]=LOGDIR;
    unsigned n=sizeof(LOGDIR)-1;
    for (;*name;name++) {
        if (*name=='/' || *name=='\\' || *name==':' || n>=sizeof path-5) return;
        path[n++]=*name;
    }
    memcpy(path+n,".log",5);
    int fd=journal_open(path,1);
    if (fd<0) return;
    JOURNAL_CALL(SYS_DUP2,fd,1,0);
    JOURNAL_CALL(SYS_DUP2,fd,2,0);
    if (fd>2) JOURNAL_CALL(SYS_CLOSE,fd,0,0);
}
