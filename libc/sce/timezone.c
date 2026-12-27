/* Copyright (C) 2026 John Törnblom

This program is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License as published by the
Free Software Foundation; either version 3, or (at your option) any
later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; see the file COPYING. If not, see
<http://www.gnu.org/licenses/>.  */

#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


#define DAY  86400
#define YEAR (366 * DAY)

// How many years to look at for the rule of a change.
#define NB_YEARS 8


int sceKernelConvertUtcToLocaltime(time_t utc, time_t *local, void *timesec,
                                   uint64_t *dstsec);


static char tz[128];
static pthread_once_t once = PTHREAD_ONCE_INIT;


static int
utc_offset(time_t t, long *offset) {
  uint64_t timesec[4] = {0};
  uint64_t dstsec[2] = {0};
  time_t local = t;

  if(sceKernelConvertUtcToLocaltime(t, &local, timesec, dstsec)) {
    return -1;
  }
  *offset = local - t;

  // nothing is further away from UTC than this
  return *offset < -DAY || *offset > DAY ? -1 : 0;
}


// Find the first change of the offset after *t, and move *t to it.
static int
next_change(time_t *t, long *before, long *after) {
  time_t lo = *t, hi, mid;
  long offset;

  if(utc_offset(lo, before)) {
    return -1;
  }
  for(hi=lo+DAY; hi<=*t+YEAR; hi+=DAY) {
    if(utc_offset(hi, after)) {
      return -1;
    }
    if(*after == *before) {
      lo = hi;
      continue;
    }
    while(hi - lo > 1) {
      mid = lo + (hi - lo) / 2;
      if(utc_offset(mid, &offset)) {
        return -1;
      }
      if(offset == *before) {
        lo = mid;
      } else {
        hi = mid;
      }
    }
    *t = hi;
    return 0;
  }

  return -1;
}


// Write an offset in the format of $TZ, which counts to the west.
static void
add_offset(char *buf, size_t size, long offset) {
  char sign = offset < 0 ? '-' : '+';
  long abs = labs(offset);
  char name[16];

  snprintf(name, sizeof(name), abs % 3600 ? "%c%02ld%02ld" : "%c%02ld", sign,
           abs / 3600, abs % 3600 / 60);
  snprintf(buf + strlen(buf), size - strlen(buf), "<%s>%c%ld:%02ld", name,
           offset < 0 ? '+' : '-', abs / 3600, abs % 3600 / 60);
}


struct change {
  struct tm tm;
  int week;
};


// Write when the offset changes, e.g., on the last sunday in march.
static void
add_rule(char *buf, size_t size, const struct change *changes, size_t n) {
  static const char days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  const struct tm *tm = &changes[0].tm;
  int week = changes[0].week;
  int same_week = 1;
  int all_last = 1;

  for(size_t i=0; i<n; i++) {
    same_week &= changes[i].week == week;
    all_last &= changes[i].tm.tm_mday + 7 > days[changes[i].tm.tm_mon];
  }
  if(all_last || (!same_week && week == 4)) {
    week = 5;
  }
  snprintf(buf + strlen(buf), size - strlen(buf), ",M%d.%d.%d/%d:%02d",
           tm->tm_mon + 1, week, tm->tm_wday, tm->tm_hour, tm->tm_min);
}


static void
init_tz(void) {
  struct change to_dst[NB_YEARS], to_std[NB_YEARS];
  size_t nb_dst = 0, nb_std = 0;
  long std = 0, dst = 0, before, after;
  char buf[sizeof(tz)] = "";
  struct change *change;
  time_t now, t, local;

  if((now=time(0)) < 0 || utc_offset(now, &std)) {
    strcpy(tz, "UTC0");
    return;
  }

  for(t=now; nb_dst<NB_YEARS && nb_std<NB_YEARS;) {
    if(next_change(&t, &before, &after)) {
      break;
    }
    if(!nb_dst && !nb_std) {
      std = before < after ? before : after;
      dst = before < after ? after : before;
    } else if(before + after != std + dst || (before != std && before != dst)) {
      break;
    }
    if(nb_dst + nb_std < 2 && t > now + YEAR + 7 * DAY) {
      // a change was left out, so a rule would be wrong for the current time
      nb_dst = 0;
      break;
    }
    change = after > before ? &to_dst[nb_dst++] : &to_std[nb_std++];
    // the time at which it happens is that of the old offset
    local = t + before;
    gmtime_r(&local, &change->tm);
    change->week = (change->tm.tm_mday - 1) / 7 + 1;
  }

  if(!nb_dst || !nb_std) {
    // no change, or not a regular one
    utc_offset(now, &std);
    add_offset(buf, sizeof(buf), std);
  } else {
    add_offset(buf, sizeof(buf), std);
    add_offset(buf, sizeof(buf), dst);
    add_rule(buf, sizeof(buf), to_dst, nb_dst);
    add_rule(buf, sizeof(buf), to_std, nb_std);
  }
  strcpy(tz, buf);
}


// localtime.c calls this instead of getenv("TZ"), so that the time zone in the
// settings of the console is used without $TZ. As $TZ, it follows the current
// rules only, so changes of summer time in the past can be off by some days.
char*
__sce_tz_getenv(const char *name) {
  char *val = getenv(name);

  if(val) {
    return val;
  }
  pthread_once(&once, init_tz);

  return tz;
}
