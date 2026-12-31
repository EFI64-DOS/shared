// SPDX-License-Identifier: MIT
#pragma once
#include <stdint.h>

enum { INIT_HISTORY=10, INIT_SERVICES=80, INIT_TTYS=12 };
typedef struct {
    uint64_t ms;
    char text[96];
} InitEvent;
typedef struct {
    uint64_t since;
    char description[192], docs[256], sub[24], fileState[12], status[64], failure[24];
    int helper, lastPid, signalExit, exitStatus;
    uint32_t fromTemplate; // Uses the former alignment padding before events.
    InitEvent events[INIT_HISTORY];
} InitDetails;
// SYS_INIT commands after runit's 0..4. PID 1 is the only server.
enum { INIT_SEND=5, INIT_RECEIVE, INIT_REPLY, INIT_RESULT };
typedef struct {
    int action, index, pid, result;
    char name[64], state[24];
    InitDetails details; // Optional reply extension after the original control prefix.
    uint64_t jobStart, jobDeadline;
    char slice[64],trigger[64];
} InitMessage;
enum { UNIT_LIST, UNIT_STATUS, UNIT_START, UNIT_STOP, UNIT_RESTART,
       UNIT_RELOAD_CONFIG, UNIT_ENABLE, UNIT_DISABLE, UNIT_ENABLED, UNIT_RESET,
       UNIT_FAILED, UNIT_ACTIVE, UNIT_STATUS_TEXT };
enum { INIT_REGISTER=9, INIT_BOOTED, INIT_NOTIFY, INIT_READ_NOTIFY, INIT_GETTY };
typedef struct {
    int pid;
    char text[512];
} InitNotification;

// Native control channels. Only a root child of PID 1 may claim a service.
// Each channel carries one authenticated transaction at a time.
enum { INIT_VISIBLE=15, INIT_BIND, INIT_CALL, INIT_TAKE, INIT_RESPOND, INIT_COLLECT, INIT_FALLBACK };
enum { INIT_NETWORK, INIT_TIME, INIT_CHANNELS };
enum { LINK_UP, LINK_DOWN, LINK_RENEW, TIME_ZONE_SET, TIME_NTP_SET, TIME_CLOCK_SET, TIME_SYNC };
typedef struct {
    int operation, value, result;
    int64_t seconds;
    char host[256];
} InitCall;
