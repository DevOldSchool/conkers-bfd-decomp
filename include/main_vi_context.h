#ifndef CONKER_MAIN_VI_CONTEXT_H
#define CONKER_MAIN_VI_CONTEXT_H

/*
 * The SDK's __osViCurr. It has a header of its own, which globals.h does not include, because the SDK header with
 * its type brings macros that the other units must not see.
 */
#include <PRinternal/viint.h>

extern __OSViContext *__osViCurr;

#endif
