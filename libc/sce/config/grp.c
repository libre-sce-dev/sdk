/* Copyright (C) 2024 John Törnblom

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

#include <grp.h>

#include <sys/types.h>


// The consoles do not have a group database, so no group is found.
struct group*
getgrnam(const char *name) {
  return 0;
}


struct group*
getgrgid(gid_t gid) {
  return 0;
}


int
getgrnam_r(const char *name, struct group *grp, char* buf, size_t buflen,
           struct group **result) {
  *result = 0;
  return 0;
}


int
getgrgid_r(gid_t gid, struct group *grp, char *buf, size_t buflen,
           struct group **result) {
  *result = 0;
  return 0;
}


int
getgrouplist(const char *name, gid_t basegid, gid_t *groups, int *ngroups) {
  if(*ngroups < 1) {
    *ngroups = 1;
    return -1;
  }
  groups[0] = basegid;
  *ngroups = 1;
  return 0;
}


struct group*
getgrent(void) {
  return 0;
}


int
getgrent_r(struct group *grp, char *buf, size_t buflen,
           struct group **result) {
  *result = 0;
  return 0;
}


int
setgroupent(int stayopen) {
  return 1;
}


int
setgrent(void) {
  return 1;
}


void
endgrent(void) {
}
