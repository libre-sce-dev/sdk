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

// Included before res_init.c, see the makefile. Makes it ask
// sce/config/nameservers.c for the servers, as there is no /etc/resolv.conf.

#define NO_RESOLV_CONF
#define get_nameservers __sce_get_nameservers

struct __res_state;
int __sce_get_nameservers(struct __res_state*);
