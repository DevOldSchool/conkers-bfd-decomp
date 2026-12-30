#ifndef CONKER_LIBULTRA_OS_H
#define CONKER_LIBULTRA_OS_H

#include "types.h"
#include "PR/os_message.h"

/* Message-queue entry points in the main executable. */
s32 osRecvMesg(OSMesgQueue *, OSMesg *, s32);
s32 osSendMesg(OSMesgQueue *, OSMesg, s32);
void osCreateMesgQueue(OSMesgQueue *, OSMesg *, s32);
void osSetEventMesg(OSEvent, OSMesgQueue *, OSMesg);

#endif
