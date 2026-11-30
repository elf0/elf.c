#ifndef TIME_H
#define TIME_H

//License: Public Domain
//Author: elf0
//EMail: elf000@zoho.com

#if defined(__linux__) && defined(__x86_64__)

typedef struct {
  U32 low;
  U32 high;
  U32 aux;
} Ticks;

static inline U64 Ticks_Value(const Ticks ticks) {
  return ((U64)ticks.high << 32) | (U64)ticks.low;
}

static inline Ticks Time_Tick() {
  Ticks ticks;
  asm volatile(
      "rdtscp\n\t"
      "lfence\n\t"
      : "=a"(ticks.low), "=d"(ticks.high), "=c"(ticks.aux)
      :
      : "memory");
  return ticks;
}

static inline Ticks Time_TickM() {
  Ticks ticks;
  asm volatile(
      "mfence\n\t"
      "rdtscp\n\t"
      "lfence\n\t"
      : "=a"(ticks.low), "=d"(ticks.high), "=c"(ticks.aux)
      :
      : "memory");
  return ticks;
}

#include <time.h>

#define MILLISECONDS_PER_SECOND 1000
#define MICROSECONDS_PER_SECOND 1000000
#define NANOSECONDS_PER_SECOND 1000000000

#define NANOSECONDS_PER_MILLISECOND 1000000
#define NANOSECONDS_PER_MICROSECOND 1000

typedef struct timespec Time;

static inline E8 Time_Real(Time *pTime) {
  return clock_gettime(CLOCK_REALTIME, pTime) != 0;
}

static inline E8 Time_Boot(Time *pTime) {
  return clock_gettime(CLOCK_BOOTTIME, pTime) != 0;
}

static inline E8 Time_Process(Time *pTime) {
  return clock_gettime(CLOCK_PROCESS_CPUTIME_ID, pTime) != 0;
}

static inline E8 Time_Thread(Time *pTime) {
  return clock_gettime(CLOCK_THREAD_CPUTIME_ID, pTime) != 0;
}

static inline E8 Time_Raw(Time *pTime) {
  return clock_gettime(CLOCK_MONOTONIC_RAW, pTime) != 0;
}

static inline E8 Time_Coarse(Time *pTime) {
  return clock_gettime(CLOCK_MONOTONIC_COARSE, pTime) != 0;
}


static inline U64 Time_Seconds(const Time *pTime) {
  return pTime->tv_sec;
}

static inline U64 Time_Milliseconds(const Time *pTime) {
  return pTime->tv_sec * MILLISECONDS_PER_SECOND + pTime->tv_nsec / NANOSECONDS_PER_MILLISECOND;
}

static inline U64 Time_Microseconds(const Time *pTime) {
  return pTime->tv_sec * MICROSECONDS_PER_SECOND + pTime->tv_nsec / NANOSECONDS_PER_MICROSECOND;
}

static inline U64 Time_Nanoseconds(const Time *pTime) {
  return pTime->tv_sec * NANOSECONDS_PER_SECOND + pTime->tv_nsec;
}

static inline U64 Time_ElapsedNanoseconds(const Time *ptBegin, const Time *ptEnd) {
  U64 uS = ptEnd->tv_sec - ptBegin->tv_sec;
  I64 iNS = ptEnd->tv_nsec - ptBegin->tv_nsec;
  if (iNS < 0) {
      iNS += NANOSECONDS_PER_SECOND;
      --uS;
    }
  return uS * NANOSECONDS_PER_SECOND + (U64)iNS;
}

static inline U64 Time_ElapsedMicroseconds(
    const Time *ptBegin, const Time *ptEnd) {
  return Time_ElapsedNanoseconds(ptBegin, ptEnd) / 1000;
}

static inline U64 Time_ElapsedMilliseconds(
    const Time *ptBegin, const Time *ptEnd) {
  return Time_ElapsedNanoseconds(ptBegin, ptEnd) / 1000000;
}

static inline U64 Time_ElapsedSeconds(
    const Time *ptBegin, const Time *ptEnd) {
  return Time_ElapsedNanoseconds(ptBegin, ptEnd) / 1000000000;
}

#else
#endif

#endif //TIME_H
