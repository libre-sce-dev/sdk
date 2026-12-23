# Copyright (C) 2026 John Törnblom
#
# This file is free software; you can redistribute it and/or modify it
# under the terms of the GNU General Public License as published by
# the Free Software Foundation; either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful, but
# WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
# General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program; see the file COPYING. If not see
# <http://www.gnu.org/licenses/>.

include ../Makefile.inc

.PHONY: all clean install

all:

clean:

install:
	install -d $(DESTDIR)/orbis/include
	install -d $(DESTDIR)/prospero/include

	rsync -a freebsd-9.3/ $(DESTDIR)/orbis/include/
	rsync -a freebsd-11.4/ $(DESTDIR)/prospero/include/

	install -m 644 freebsd-11.4/execinfo.h $(DESTDIR)/orbis/include/
	install -m 644 freebsd-11.4/threads.h $(DESTDIR)/orbis/include/
	install -m 644 freebsd-13.1/sched.h $(DESTDIR)/orbis/include/
	install -m 644 freebsd-13.1/sched.h $(DESTDIR)/prospero/include/
