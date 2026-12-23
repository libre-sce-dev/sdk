#!/usr/bin/env python3
# encoding: utf-8
# Copyright (C) 2026 John Törnblom
#
# This program is free software; you can redistribute it and/or modify it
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

'''
Generate the C code for a PS4 or PS5 sprx stub library, or its version script.
'''

import argparse
import logging
import os
import string
import struct

from elftools.common.utils import struct_parse
from elftools.elf.elffile import ELFFile

PT_SCE_DYNLIBDATA = 0x61000000

DT_STRTAB = 5
DT_STRSZ = 10
DT_SCE_MODULE_INFO_ORBIS = 0x6100000D
DT_SCE_MODULE_INFO_PROSPERO = 0x61000043
DT_SCE_EXPORT_LIB_ORBIS = 0x61000013
DT_SCE_EXPORT_LIB_PROSPERO = 0x61000047
DT_SCE_STRTAB = 0x61000035
DT_SCE_SYMTAB = 0x61000039
DT_SCE_SYMTABSZ = 0x6100003F


# The database of symbol names, with a NID and a name on each line
NID_DB = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'aerolib.csv')

ID_ALPHABET = 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+-'


tmpl_func = string.Template('''
asm(".global $name\\n"
    ".type $name @function\\n"
    "$name:\\n");''')


tmpl_obj = string.Template('''
asm(".global $name\\n"
    ".type   $name, @object\\n"
    "$name:\\n");''')


def read_nids():
    with open(NID_DB) as f:
        return dict(line.strip().split(' ', 1) for line in f)


def decode_id(text):
    '''
    A module or library id from a symbol name (NID#<library>#<module>) in
    base 64: B is 1, BA is 64.
    '''
    value = 0
    for c in text:
        value = value * 64 + ID_ALPHABET.index(c)

    return value


def cstr(data, offset):
    return data[offset:data.index(b'\0', offset)].decode('ascii')


def library_versions(tags, strings, module_tag, library_tag):
    '''
    The version "<module>/<library>" that each library id stands for.
    '''
    # Name offset in the low 32 bits, id in the high 16
    modules = [cstr(strings, val & 0xFFFFFFFF)
               for tag, val in tags if tag == module_tag]

    return {val >> 48: modules[0] + '/' + cstr(strings, val & 0xFFFFFFFF)
            for tag, val in tags if modules and tag == library_tag}


def orbis_symbols(elf, dynamic, tables):
    '''
    Yield the name and entry of each symbol, and the version that each library
    id stands for.
    '''
    tags = list(struct.iter_unpack('<QQ', dynamic.data()))
    first = dict(reversed(tags))
    data = tables.data()
    strings = data[first.get(DT_SCE_STRTAB, 0):]

    versions = library_versions(tags, strings, DT_SCE_MODULE_INFO_ORBIS,
                                DT_SCE_EXPORT_LIB_ORBIS)

    symbol = elf.structs.Elf_Sym
    start = tables['p_offset'] + first.get(DT_SCE_SYMTAB, 0)
    for offset in range(0, first.get(DT_SCE_SYMTABSZ, 0), symbol.sizeof()):
        entry = struct_parse(symbol, elf.stream, start + offset)
        yield cstr(strings, entry['st_name']), entry, versions


def prospero_symbols(elf, dynamic):
    '''
    Like orbis_symbols(), but the tables of the PS5 are in its loaded segments.
    '''
    tags = list(struct.iter_unpack('<QQ', dynamic.data()))
    first = dict(reversed(tags))
    elf.stream.seek(next(elf.address_offsets(first[DT_STRTAB])))
    strings = elf.stream.read(first[DT_STRSZ])
    versions = library_versions(tags, strings, DT_SCE_MODULE_INFO_PROSPERO,
                                DT_SCE_EXPORT_LIB_PROSPERO)

    for sym in dynamic.iter_symbols():
        yield sym.name, sym.entry, versions


def exports(filename):
    '''
    Map the type of symbols to (name, "<module>/<library>" or None)
    of those exported.
    '''
    nids = read_nids()
    found = {'STT_FUNC': [], 'STT_OBJECT': []}

    with open(filename, 'rb') as f:
        elf = ELFFile(f)
        segments = {s['p_type']: s for s in elf.iter_segments()}
        dynamic = segments['PT_DYNAMIC']
        if PT_SCE_DYNLIBDATA in segments:
            symbols = orbis_symbols(elf, dynamic, segments[PT_SCE_DYNLIBDATA])
        else:
            symbols = prospero_symbols(elf, dynamic)

        for symname, entry, versions in symbols:
            info = entry['st_info']
            if (entry['st_shndx'] == 'SHN_UNDEF' or
                info['bind'] == 'STB_LOCAL' or
                info['type'] not in found):
                continue
            if symname.count('#') != 2:
                continue

            nid, library, _ = symname.split('#')
            if nid not in nids:
                logging.warning('skipping unknown NID %s', nid)
                continue
            found[info['type']].append((nids[nid],
                                        versions.get(decode_id(library))))

    return found


def versioned(syms):
    '''
    Map each name to one version: preferably of the library named like the
    module, else the first one.
    '''
    candidates = {}
    for name, version in syms:
        candidates.setdefault(name, set()).add(version)

    result = {}
    for name, versions in candidates.items():
        versions = sorted(v for v in versions if v)
        preferred = [v for v in versions if v.split('/')[0] == v.split('/')[1]]
        result[name] = (preferred or versions or [None])[0]
    return result


def version_script(syms):
    '''
    A version script for ld.lld, as elf2self reads the module and library of
    symbols from their versions.
    '''
    nodes = {}
    for name, version in sorted(syms.items()):
        if version:
            nodes.setdefault(version, []).append(name)

    out = []
    for version in sorted(nodes):
        out.append(version + ' {')
        out.append('  global:')
        out.extend('    ' + name + ';' for name in nodes[version])
        out.append('};')
        out.append('')
    return '\n'.join(out)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--version-script', action='store_true',
                        help='print a version script for ld.lld, naming the '
                        'module and library of each symbol, instead of C')
    parser.add_argument('SPRX_FILE')
    args = parser.parse_args()

    found = exports(args.SPRX_FILE)
    funcs = versioned(found['STT_FUNC'])
    gvars = versioned(found['STT_OBJECT'])

    if args.version_script:
        print(version_script({**gvars, **funcs}), end='')
        return

    for name in sorted(funcs):
        print(tmpl_func.substitute(name=name))
    for name in sorted(gvars):
        print(tmpl_obj.substitute(name=name))


if __name__ == '__main__':
    main()
