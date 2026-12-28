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

// Of libthr, to make a system call a cancellation point. Most functions of
// libkernel that wait are cancellation points themselves, but not fcntl(), kevent(),
// recv() and sigwait(). Weak, as static programs have libthr.
void __attribute__((weak))
_pthread_cancel_enter(int maycancel) {
}


void __attribute__((weak))
_pthread_cancel_leave(int maycancel) {
}
