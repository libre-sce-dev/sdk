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

STOOL_JSON := orbis455.json
STOOL_URL  := https://raw.githubusercontent.com/OpenOrbis/stool/master/jsons/$(STOOL_JSON)

.PHONY: all clean install

# Do not keep half a file when a download fails
.DELETE_ON_ERROR:

all: $(STOOL_JSON)

$(STOOL_JSON):
	curl -fL -o $@ $(STOOL_URL)

clean:

install: $(STOOL_JSON)
	install -d $(DESTDIR)/orbis/include
	install -d $(DESTDIR)/prospero/include

	cp -a freebsd-11.4/. $(DESTDIR)/orbis/include/
	cp -a freebsd-11.4/. $(DESTDIR)/prospero/include/

	install -m 644 freebsd-13.1/sched.h $(DESTDIR)/orbis/include/
	install -m 644 freebsd-13.1/sched.h $(DESTDIR)/prospero/include/

	install -d $(DESTDIR)/orbis/include/sce
	$(PYTHON) genheader.py $(STOOL_JSON) $(DESTDIR)/orbis/include/sce
