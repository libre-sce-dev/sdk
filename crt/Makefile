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

EMPTY := $(addprefix $(O)/,crti.o crtn.o crtbegin.o crtend.o crtendS.o)

CFLAGS := -target $(TARGET) -O1
CFLAGS += -ffreestanding -fno-builtin -nostdlib -fPIC
CFLAGS += -Wall -Werror

ifeq ($(PLATFORM),$(CONSOLE)-homebrew)
OBJS := $(O)/crt1.o $(O)/crtbeginS.o

CFLAGS += -std=c11
CFLAGS += -fno-visibility-from-dllstorageclass
ifeq ($(PLATFORM),ps5-homebrew)
CFLAGS += -fvisibility=default
endif
else
# Payloads are started by an ELF loader, and have to link themselves
SRCS := $(wildcard $(PLATFORM)/*.[cS])
PARTS := $(addprefix $(O)/,$(addsuffix .o,$(basename $(notdir $(SRCS)))))
OBJS := $(O)/crt1.o

CFLAGS += -fno-plt -fno-stack-protector
CFLAGS += -fvisibility-nodllstorageclass=default
CFLAGS += -fms-extensions -Wno-microsoft-anon-tag
endif

.PHONY: all clean install

all: $(OBJS) $(EMPTY)

ifeq ($(PLATFORM),$(CONSOLE)-homebrew)
$(O)/crt1.o: $(PLATFORM)/crt1.c
	@mkdir -p $(@D)
	$(CC) -c $(CFLAGS) -MMD -MP -o $@ $<

$(O)/crtbeginS.o: $(PLATFORM)/crtS.c
	@mkdir -p $(@D)
	$(CC) -c $(CFLAGS) -MMD -MP -o $@ $<
else
$(O)/crt1.o: $(PARTS)
	$(LD) -m elf_x86_64 -r -o $@ $^

$(O)/%.o: $(PLATFORM)/%.c
	@mkdir -p $(@D)
	$(CC) -c $(CFLAGS) -MMD -MP -o $@ $<

$(O)/%.o: $(PLATFORM)/%.S
	@mkdir -p $(@D)
	$(CC) -c $(CFLAGS) -masm=intel -MMD -MP -o $@ $<
endif

$(EMPTY):
	@mkdir -p $(@D)
	$(AR) -rsc $@

ifeq ($(PLATFORM),$(CONSOLE)-homebrew)
$(OBJS): Makefile ../Makefile.inc
else
$(PARTS): Makefile ../Makefile.inc
endif

-include $(OBJS:.o=.d) $(PARTS:.o=.d)

clean:
	rm -rf $(O)

install: $(OBJS) $(EMPTY)
	install -d $(DESTDIR)/target/lib
	install $(OBJS) $(EMPTY) $(DESTDIR)/target/lib
