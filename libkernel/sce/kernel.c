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

#include <stddef.h>
#include <stdint.h>
#include <time.h>

#define ERROR_ENOSYS 0x8002004e
#define MDBG_KLOG    7


int __sys_mdbg_service(int, const void *, void *);


// Write to /dev/klog.
int
sceKernelDebugOutText(int channel, const char *text) {
  return __sys_mdbg_service(MDBG_KLOG, text, 0);
}


// The rest of Sony's functions that libc uses, which are not supported here.
// libc then uses mmap() for memory, and UTC for the time.

int
sceKernelAvailableFlexibleMemorySize(size_t *size) {
  return ERROR_ENOSYS;
}


int64_t
sceKernelGetDirectMemorySize(void) {
  return 0;
}


int
sceKernelAllocateDirectMemory(int64_t start, int64_t end, size_t size,
                              size_t alignment, int type, int64_t *offset) {
  return ERROR_ENOSYS;
}


int
sceKernelMapDirectMemory(void **addr, size_t size, int prot, int flags,
                         int64_t offset, size_t alignment) {
  return ERROR_ENOSYS;
}


int
sceKernelReleaseDirectMemory(int64_t offset, size_t size) {
  return ERROR_ENOSYS;
}


int
sceKernelConvertUtcToLocaltime(time_t utc, time_t *local, void *timesec,
                               void *dstsec) {
  return ERROR_ENOSYS;
}


const char*
sceKernelGetFsSandboxRandomWord(void) {
  return 0;
}


int
sceKernelLoadStartModule(const char *path, size_t argc, const void *argv,
                         uint32_t flags, void *opt, int *res) {
  return ERROR_ENOSYS;
}


int
sceKernelStopUnloadModule(int handle, size_t argc, const void *argv,
                          uint32_t flags, void *opt, int *res) {
  return ERROR_ENOSYS;
}
