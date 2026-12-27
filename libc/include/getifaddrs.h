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

// Included before getifaddrs.c, see the makefile. The kernels do not have
// NET_RT_IFLISTL, and give the table of routes instead. Use the older
// NET_RT_IFLIST, whose messages do not tell where their parts are.

#include "namespace.h"

#include <sys/param.h>
#include <sys/socket.h>
#include <sys/sysctl.h>

#include <net/if.h>
#include <net/route.h>

#undef  NET_RT_IFLISTL
#define NET_RT_IFLISTL NET_RT_IFLIST

#define if_msghdrl  if_msghdr
#define ifa_msghdrl ifa_msghdr

#undef  IF_MSGHDRL_IFM_DATA
#undef  IF_MSGHDRL_RTA
#undef  IFA_MSGHDRL_IFAM_DATA
#undef  IFA_MSGHDRL_RTA

#define IF_MSGHDRL_IFM_DATA(msg)   __sce_if_data(&(msg)->ifm_data)
#define IF_MSGHDRL_RTA(msg)        ((void*)((char*)&(msg)->ifm_data + \
                                            __sce_if_data_size(&(msg)->ifm_data)))
#define IFA_MSGHDRL_IFAM_DATA(msg) __sce_if_data(0)
#define IFA_MSGHDRL_RTA(msg)       ((void*)((msg) + 1))

size_t __sce_if_data_size(const void *data);
struct if_data *__sce_if_data(const void *data);
