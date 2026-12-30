#   Copyright (C) 2026 John Törnblom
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

# Relative to freebsd-11.4/. Left out is what libkernel or sce/ provides, and
# what the consoles have no use for (NIS, RPC, nsswitch, iconv, ...).

# amd64
FREEBSD_SOURCES += lib/libc/amd64/gen/_setjmp.S
FREEBSD_SOURCES += lib/libc/amd64/gen/fabs.S
FREEBSD_SOURCES += lib/libc/amd64/gen/flt_rounds.c
FREEBSD_SOURCES += lib/libc/amd64/gen/fpgetmask.c
FREEBSD_SOURCES += lib/libc/amd64/gen/fpgetprec.c
FREEBSD_SOURCES += lib/libc/amd64/gen/fpgetround.c
FREEBSD_SOURCES += lib/libc/amd64/gen/fpgetsticky.c
FREEBSD_SOURCES += lib/libc/amd64/gen/fpsetmask.c
FREEBSD_SOURCES += lib/libc/amd64/gen/fpsetprec.c
FREEBSD_SOURCES += lib/libc/amd64/gen/fpsetround.c
FREEBSD_SOURCES += lib/libc/amd64/gen/infinity.c
FREEBSD_SOURCES += lib/libc/amd64/gen/makecontext.c
FREEBSD_SOURCES += lib/libc/amd64/gen/setjmp.S
FREEBSD_SOURCES += lib/libc/amd64/gen/sigsetjmp.S
FREEBSD_SOURCES += lib/libc/amd64/stdlib/div.S
FREEBSD_SOURCES += lib/libc/amd64/stdlib/ldiv.S
FREEBSD_SOURCES += lib/libc/amd64/stdlib/lldiv.S
FREEBSD_SOURCES += lib/libc/amd64/string/bcmp.S
FREEBSD_SOURCES += lib/libc/amd64/string/bcopy.S
FREEBSD_SOURCES += lib/libc/amd64/string/bzero.S
FREEBSD_SOURCES += lib/libc/amd64/string/memcmp.S
FREEBSD_SOURCES += lib/libc/amd64/string/memcpy.S
FREEBSD_SOURCES += lib/libc/amd64/string/memmove.S
FREEBSD_SOURCES += lib/libc/amd64/string/memset.S
FREEBSD_SOURCES += lib/libc/amd64/string/stpcpy.S
FREEBSD_SOURCES += lib/libc/amd64/string/strcat.S
FREEBSD_SOURCES += lib/libc/amd64/string/strcmp.S

# builtins
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/absvdi2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/absvsi2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/absvti2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/addvdi3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/addvsi3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/addvti3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/ashlti3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/ashrti3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/atomic.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/clzti2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/cmpti2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/ctzti2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/divdc3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/divsc3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/divti3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/divxc3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/ffsti2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/fixdfti.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/fixsfti.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/fixunsdfti.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/fixunssfti.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/fixunsxfti.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/fixxfti.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/floattidf.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/floattisf.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/floattixf.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/floatuntidf.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/floatuntisf.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/floatuntixf.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/int_util.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/lshrti3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/modti3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/muldc3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/mulodi4.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/mulosi4.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/muloti4.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/mulsc3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/multi3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/mulvdi3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/mulvsi3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/mulvti3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/mulxc3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/negti2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/negvdi2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/negvsi2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/negvti2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/paritydi2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/paritysi2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/parityti2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/popcountdi2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/popcountsi2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/popcountti2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/powidf2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/powisf2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/powixf2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/subvdi3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/subvsi3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/subvti3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/ucmpti2.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/udivmodti4.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/udivti3.c
FREEBSD_SOURCES += contrib/llvm-project/compiler-rt/lib/builtins/umodti3.c

# compat-43
FREEBSD_SOURCES += lib/libc/compat-43/getwd.c
FREEBSD_SOURCES += lib/libc/compat-43/killpg.c
FREEBSD_SOURCES += lib/libc/compat-43/setpgrp.c
FREEBSD_SOURCES += lib/libc/compat-43/setrgid.c
FREEBSD_SOURCES += lib/libc/compat-43/setruid.c
FREEBSD_SOURCES += lib/libc/compat-43/sigcompat.c

# db/btree
FREEBSD_SOURCES += lib/libc/db/btree/bt_close.c
FREEBSD_SOURCES += lib/libc/db/btree/bt_conv.c
FREEBSD_SOURCES += lib/libc/db/btree/bt_debug.c
FREEBSD_SOURCES += lib/libc/db/btree/bt_delete.c
FREEBSD_SOURCES += lib/libc/db/btree/bt_get.c
FREEBSD_SOURCES += lib/libc/db/btree/bt_open.c
FREEBSD_SOURCES += lib/libc/db/btree/bt_overflow.c
FREEBSD_SOURCES += lib/libc/db/btree/bt_page.c
FREEBSD_SOURCES += lib/libc/db/btree/bt_put.c
FREEBSD_SOURCES += lib/libc/db/btree/bt_search.c
FREEBSD_SOURCES += lib/libc/db/btree/bt_seq.c
FREEBSD_SOURCES += lib/libc/db/btree/bt_split.c
FREEBSD_SOURCES += lib/libc/db/btree/bt_utils.c

# db/db
FREEBSD_SOURCES += lib/libc/db/db/db.c

# db/hash
FREEBSD_SOURCES += lib/libc/db/hash/hash.c
FREEBSD_SOURCES += lib/libc/db/hash/hash_bigkey.c
FREEBSD_SOURCES += lib/libc/db/hash/hash_buf.c
FREEBSD_SOURCES += lib/libc/db/hash/hash_func.c
FREEBSD_SOURCES += lib/libc/db/hash/hash_log2.c
FREEBSD_SOURCES += lib/libc/db/hash/hash_page.c
FREEBSD_SOURCES += lib/libc/db/hash/ndbm.c

# db/mpool
FREEBSD_SOURCES += lib/libc/db/mpool/mpool.c

# db/recno
FREEBSD_SOURCES += lib/libc/db/recno/rec_close.c
FREEBSD_SOURCES += lib/libc/db/recno/rec_delete.c
FREEBSD_SOURCES += lib/libc/db/recno/rec_get.c
FREEBSD_SOURCES += lib/libc/db/recno/rec_open.c
FREEBSD_SOURCES += lib/libc/db/recno/rec_put.c
FREEBSD_SOURCES += lib/libc/db/recno/rec_search.c
FREEBSD_SOURCES += lib/libc/db/recno/rec_seq.c
FREEBSD_SOURCES += lib/libc/db/recno/rec_utils.c

# gdtoa
FREEBSD_SOURCES += contrib/gdtoa/dmisc.c
FREEBSD_SOURCES += contrib/gdtoa/dtoa.c
FREEBSD_SOURCES += contrib/gdtoa/gdtoa.c
FREEBSD_SOURCES += contrib/gdtoa/gethex.c
FREEBSD_SOURCES += contrib/gdtoa/gmisc.c
FREEBSD_SOURCES += contrib/gdtoa/hd_init.c
FREEBSD_SOURCES += contrib/gdtoa/hexnan.c
FREEBSD_SOURCES += contrib/gdtoa/misc.c
FREEBSD_SOURCES += contrib/gdtoa/smisc.c
FREEBSD_SOURCES += contrib/gdtoa/strtod.c
FREEBSD_SOURCES += contrib/gdtoa/strtodg.c
FREEBSD_SOURCES += contrib/gdtoa/strtof.c
FREEBSD_SOURCES += contrib/gdtoa/strtord.c
FREEBSD_SOURCES += contrib/gdtoa/strtorx.c
FREEBSD_SOURCES += contrib/gdtoa/sum.c
FREEBSD_SOURCES += contrib/gdtoa/ulp.c
FREEBSD_SOURCES += lib/libc/gdtoa/_hdtoa.c
FREEBSD_SOURCES += lib/libc/gdtoa/_hldtoa.c
FREEBSD_SOURCES += lib/libc/gdtoa/_ldtoa.c
FREEBSD_SOURCES += lib/libc/gdtoa/glue.c
FREEBSD_SOURCES += lib/libc/gdtoa/machdep_ldisx.c

# gen
FREEBSD_SOURCES += lib/libc/gen/__xuname.c
FREEBSD_SOURCES += lib/libc/gen/_rand48.c
FREEBSD_SOURCES += lib/libc/gen/alarm.c
FREEBSD_SOURCES += lib/libc/gen/arc4random.c
FREEBSD_SOURCES += lib/libc/gen/assert.c
FREEBSD_SOURCES += lib/libc/gen/basename.c
FREEBSD_SOURCES += lib/libc/gen/check_utility_compat.c
FREEBSD_SOURCES += lib/libc/gen/clock.c
FREEBSD_SOURCES += lib/libc/gen/clock_getcpuclockid.c
FREEBSD_SOURCES += lib/libc/gen/closedir.c
FREEBSD_SOURCES += lib/libc/gen/confstr.c
FREEBSD_SOURCES += lib/libc/gen/ctermid.c
FREEBSD_SOURCES += lib/libc/gen/daemon.c
FREEBSD_SOURCES += lib/libc/gen/devname.c
FREEBSD_SOURCES += lib/libc/gen/dirfd.c
FREEBSD_SOURCES += lib/libc/gen/dirname.c
FREEBSD_SOURCES += lib/libc/gen/disklabel.c
FREEBSD_SOURCES += lib/libc/gen/drand48.c
FREEBSD_SOURCES += lib/libc/gen/dup3.c
FREEBSD_SOURCES += lib/libc/gen/erand48.c
FREEBSD_SOURCES += lib/libc/gen/err.c
FREEBSD_SOURCES += lib/libc/gen/errlst.c
FREEBSD_SOURCES += lib/libc/gen/exec.c
FREEBSD_SOURCES += lib/libc/gen/fdevname.c
FREEBSD_SOURCES += lib/libc/gen/feature_present.c
FREEBSD_SOURCES += lib/libc/gen/fmtcheck.c
FREEBSD_SOURCES += lib/libc/gen/fmtmsg.c
FREEBSD_SOURCES += lib/libc/gen/fnmatch.c
FREEBSD_SOURCES += lib/libc/gen/fpclassify.c
FREEBSD_SOURCES += lib/libc/gen/frexp.c
FREEBSD_SOURCES += lib/libc/gen/fstab.c
FREEBSD_SOURCES += lib/libc/gen/ftok.c
FREEBSD_SOURCES += lib/libc/gen/fts.c
FREEBSD_SOURCES += lib/libc/gen/ftw.c
FREEBSD_SOURCES += lib/libc/gen/getbootfile.c
FREEBSD_SOURCES += lib/libc/gen/getbsize.c
FREEBSD_SOURCES += lib/libc/gen/getcap.c
FREEBSD_SOURCES += lib/libc/gen/getcwd.c
FREEBSD_SOURCES += lib/libc/gen/getdomainname.c
FREEBSD_SOURCES += lib/libc/gen/gethostname.c
FREEBSD_SOURCES += lib/libc/gen/getloadavg.c
FREEBSD_SOURCES += lib/libc/gen/getmntinfo.c
FREEBSD_SOURCES += lib/libc/gen/getosreldate.c
FREEBSD_SOURCES += lib/libc/gen/getpeereid.c
FREEBSD_SOURCES += lib/libc/gen/getprogname.c
FREEBSD_SOURCES += lib/libc/gen/getttyent.c
FREEBSD_SOURCES += lib/libc/gen/getutxent.c
FREEBSD_SOURCES += lib/libc/gen/getvfsbyname.c
FREEBSD_SOURCES += lib/libc/gen/glob.c
FREEBSD_SOURCES += lib/libc/gen/initgroups.c
FREEBSD_SOURCES += lib/libc/gen/isatty.c
FREEBSD_SOURCES += lib/libc/gen/isinf.c
FREEBSD_SOURCES += lib/libc/gen/isnan.c
FREEBSD_SOURCES += lib/libc/gen/jrand48.c
FREEBSD_SOURCES += lib/libc/gen/lcong48.c
FREEBSD_SOURCES += lib/libc/gen/ldexp.c
FREEBSD_SOURCES += lib/libc/gen/lockf.c
FREEBSD_SOURCES += lib/libc/gen/lrand48.c
FREEBSD_SOURCES += lib/libc/gen/modf.c
FREEBSD_SOURCES += lib/libc/gen/mrand48.c
FREEBSD_SOURCES += lib/libc/gen/nftw.c
FREEBSD_SOURCES += lib/libc/gen/nice.c
FREEBSD_SOURCES += lib/libc/gen/nlist.c
FREEBSD_SOURCES += lib/libc/gen/nrand48.c
FREEBSD_SOURCES += lib/libc/gen/opendir.c
FREEBSD_SOURCES += lib/libc/gen/pmadvise.c
FREEBSD_SOURCES += lib/libc/gen/popen.c
FREEBSD_SOURCES += lib/libc/gen/posix_spawn.c
FREEBSD_SOURCES += lib/libc/gen/psignal.c
FREEBSD_SOURCES += lib/libc/gen/pututxline.c
FREEBSD_SOURCES += lib/libc/gen/raise.c
FREEBSD_SOURCES += lib/libc/gen/readdir.c
FREEBSD_SOURCES += lib/libc/gen/readpassphrase.c
FREEBSD_SOURCES += lib/libc/gen/recvmmsg.c
FREEBSD_SOURCES += lib/libc/gen/rewinddir.c
FREEBSD_SOURCES += lib/libc/gen/scandir.c
FREEBSD_SOURCES += lib/libc/gen/seed48.c
FREEBSD_SOURCES += lib/libc/gen/seekdir.c
FREEBSD_SOURCES += lib/libc/gen/semctl.c
FREEBSD_SOURCES += lib/libc/gen/sendmmsg.c
FREEBSD_SOURCES += lib/libc/gen/setdomainname.c
FREEBSD_SOURCES += lib/libc/gen/sethostname.c
FREEBSD_SOURCES += lib/libc/gen/setjmperr.c
FREEBSD_SOURCES += lib/libc/gen/setmode.c
FREEBSD_SOURCES += lib/libc/gen/setproctitle.c
FREEBSD_SOURCES += lib/libc/gen/setprogname.c
FREEBSD_SOURCES += lib/libc/gen/siginterrupt.c
FREEBSD_SOURCES += lib/libc/gen/siglist.c
FREEBSD_SOURCES += lib/libc/gen/signal.c
FREEBSD_SOURCES += lib/libc/gen/sigsetops.c
FREEBSD_SOURCES += lib/libc/gen/srand48.c
FREEBSD_SOURCES += lib/libc/gen/statvfs.c
FREEBSD_SOURCES += lib/libc/gen/stringlist.c
FREEBSD_SOURCES += lib/libc/gen/strtofflags.c
FREEBSD_SOURCES += lib/libc/gen/syslog.c
FREEBSD_SOURCES += lib/libc/gen/telldir.c
FREEBSD_SOURCES += lib/libc/gen/termios.c
FREEBSD_SOURCES += lib/libc/gen/time.c
FREEBSD_SOURCES += lib/libc/gen/times.c
FREEBSD_SOURCES += lib/libc/gen/timezone.c
FREEBSD_SOURCES += lib/libc/gen/ttyname.c
FREEBSD_SOURCES += lib/libc/gen/ualarm.c
FREEBSD_SOURCES += lib/libc/gen/ulimit.c
FREEBSD_SOURCES += lib/libc/gen/uname.c
FREEBSD_SOURCES += lib/libc/gen/utime.c
FREEBSD_SOURCES += lib/libc/gen/utxdb.c
FREEBSD_SOURCES += lib/libc/gen/valloc.c
FREEBSD_SOURCES += lib/libc/gen/wordexp.c

# inet
FREEBSD_SOURCES += lib/libc/inet/inet_addr.c
FREEBSD_SOURCES += lib/libc/inet/inet_cidr_ntop.c
FREEBSD_SOURCES += lib/libc/inet/inet_cidr_pton.c
FREEBSD_SOURCES += lib/libc/inet/inet_lnaof.c
FREEBSD_SOURCES += lib/libc/inet/inet_makeaddr.c
FREEBSD_SOURCES += lib/libc/inet/inet_net_ntop.c
FREEBSD_SOURCES += lib/libc/inet/inet_net_pton.c
FREEBSD_SOURCES += lib/libc/inet/inet_neta.c
FREEBSD_SOURCES += lib/libc/inet/inet_netof.c
FREEBSD_SOURCES += lib/libc/inet/inet_network.c
FREEBSD_SOURCES += lib/libc/inet/inet_ntoa.c
FREEBSD_SOURCES += lib/libc/inet/inet_ntop.c
FREEBSD_SOURCES += lib/libc/inet/inet_pton.c

# isc
FREEBSD_SOURCES += lib/libc/isc/ev_streams.c
FREEBSD_SOURCES += lib/libc/isc/ev_timers.c

# jemalloc
FREEBSD_SOURCES += contrib/jemalloc/src/arena.c
FREEBSD_SOURCES += contrib/jemalloc/src/atomic.c
FREEBSD_SOURCES += contrib/jemalloc/src/base.c
FREEBSD_SOURCES += contrib/jemalloc/src/bitmap.c
FREEBSD_SOURCES += contrib/jemalloc/src/chunk.c
FREEBSD_SOURCES += contrib/jemalloc/src/chunk_dss.c
FREEBSD_SOURCES += contrib/jemalloc/src/chunk_mmap.c
FREEBSD_SOURCES += contrib/jemalloc/src/ckh.c
FREEBSD_SOURCES += contrib/jemalloc/src/ctl.c
FREEBSD_SOURCES += contrib/jemalloc/src/extent.c
FREEBSD_SOURCES += contrib/jemalloc/src/hash.c
FREEBSD_SOURCES += contrib/jemalloc/src/huge.c
FREEBSD_SOURCES += contrib/jemalloc/src/jemalloc.c
FREEBSD_SOURCES += contrib/jemalloc/src/mb.c
FREEBSD_SOURCES += contrib/jemalloc/src/mutex.c
FREEBSD_SOURCES += contrib/jemalloc/src/nstime.c
FREEBSD_SOURCES += contrib/jemalloc/src/pages.c
FREEBSD_SOURCES += contrib/jemalloc/src/prng.c
FREEBSD_SOURCES += contrib/jemalloc/src/prof.c
FREEBSD_SOURCES += contrib/jemalloc/src/quarantine.c
FREEBSD_SOURCES += contrib/jemalloc/src/rtree.c
FREEBSD_SOURCES += contrib/jemalloc/src/stats.c
FREEBSD_SOURCES += contrib/jemalloc/src/tcache.c
FREEBSD_SOURCES += contrib/jemalloc/src/ticker.c
FREEBSD_SOURCES += contrib/jemalloc/src/tsd.c
FREEBSD_SOURCES += contrib/jemalloc/src/util.c
FREEBSD_SOURCES += contrib/jemalloc/src/witness.c

# libc-pwcache
FREEBSD_SOURCES += contrib/libc-pwcache/pwcache.c

# libc-vis
FREEBSD_SOURCES += contrib/libc-vis/unvis.c
FREEBSD_SOURCES += contrib/libc-vis/vis.c

# libmd
FREEBSD_SOURCES += lib/libmd/md5c.c

# libstdthreads
FREEBSD_SOURCES += lib/libstdthreads/call_once.c
FREEBSD_SOURCES += lib/libstdthreads/cnd.c
FREEBSD_SOURCES += lib/libstdthreads/mtx.c
FREEBSD_SOURCES += lib/libstdthreads/thrd.c
FREEBSD_SOURCES += lib/libstdthreads/tss.c

# libutil
FREEBSD_SOURCES += lib/libutil/login_tty.c
FREEBSD_SOURCES += lib/libutil/pty.c

# locale
FREEBSD_SOURCES += lib/libc/locale/ascii.c
FREEBSD_SOURCES += lib/libc/locale/big5.c
FREEBSD_SOURCES += lib/libc/locale/btowc.c
FREEBSD_SOURCES += lib/libc/locale/c16rtomb.c
FREEBSD_SOURCES += lib/libc/locale/c32rtomb.c
FREEBSD_SOURCES += lib/libc/locale/collate.c
FREEBSD_SOURCES += lib/libc/locale/collcmp.c
FREEBSD_SOURCES += lib/libc/locale/ctype.c
FREEBSD_SOURCES += lib/libc/locale/euc.c
FREEBSD_SOURCES += lib/libc/locale/fix_grouping.c
FREEBSD_SOURCES += lib/libc/locale/gb18030.c
FREEBSD_SOURCES += lib/libc/locale/gb2312.c
FREEBSD_SOURCES += lib/libc/locale/gbk.c
FREEBSD_SOURCES += lib/libc/locale/isctype.c
FREEBSD_SOURCES += lib/libc/locale/iswctype.c
FREEBSD_SOURCES += lib/libc/locale/ldpart.c
FREEBSD_SOURCES += lib/libc/locale/lmessages.c
FREEBSD_SOURCES += lib/libc/locale/lmonetary.c
FREEBSD_SOURCES += lib/libc/locale/lnumeric.c
FREEBSD_SOURCES += lib/libc/locale/localeconv.c
FREEBSD_SOURCES += lib/libc/locale/mblen.c
FREEBSD_SOURCES += lib/libc/locale/mbrlen.c
FREEBSD_SOURCES += lib/libc/locale/mbrtoc16.c
FREEBSD_SOURCES += lib/libc/locale/mbrtoc32.c
FREEBSD_SOURCES += lib/libc/locale/mbrtowc.c
FREEBSD_SOURCES += lib/libc/locale/mbsinit.c
FREEBSD_SOURCES += lib/libc/locale/mbsnrtowcs.c
FREEBSD_SOURCES += lib/libc/locale/mbsrtowcs.c
FREEBSD_SOURCES += lib/libc/locale/mbstowcs.c
FREEBSD_SOURCES += lib/libc/locale/mbtowc.c
FREEBSD_SOURCES += lib/libc/locale/mskanji.c
FREEBSD_SOURCES += lib/libc/locale/nextwctype.c
FREEBSD_SOURCES += lib/libc/locale/nl_langinfo.c
FREEBSD_SOURCES += lib/libc/locale/nomacros.c
FREEBSD_SOURCES += lib/libc/locale/none.c
FREEBSD_SOURCES += lib/libc/locale/rpmatch.c
FREEBSD_SOURCES += lib/libc/locale/rune.c
FREEBSD_SOURCES += lib/libc/locale/runetype.c
FREEBSD_SOURCES += lib/libc/locale/setlocale.c
FREEBSD_SOURCES += lib/libc/locale/setrunelocale.c
FREEBSD_SOURCES += lib/libc/locale/tolower.c
FREEBSD_SOURCES += lib/libc/locale/toupper.c
FREEBSD_SOURCES += lib/libc/locale/utf8.c
FREEBSD_SOURCES += lib/libc/locale/wcrtomb.c
FREEBSD_SOURCES += lib/libc/locale/wcsftime.c
FREEBSD_SOURCES += lib/libc/locale/wcsnrtombs.c
FREEBSD_SOURCES += lib/libc/locale/wcsrtombs.c
FREEBSD_SOURCES += lib/libc/locale/wcstod.c
FREEBSD_SOURCES += lib/libc/locale/wcstof.c
FREEBSD_SOURCES += lib/libc/locale/wcstoimax.c
FREEBSD_SOURCES += lib/libc/locale/wcstol.c
FREEBSD_SOURCES += lib/libc/locale/wcstold.c
FREEBSD_SOURCES += lib/libc/locale/wcstoll.c
FREEBSD_SOURCES += lib/libc/locale/wcstombs.c
FREEBSD_SOURCES += lib/libc/locale/wcstoul.c
FREEBSD_SOURCES += lib/libc/locale/wcstoull.c
FREEBSD_SOURCES += lib/libc/locale/wcstoumax.c
FREEBSD_SOURCES += lib/libc/locale/wctob.c
FREEBSD_SOURCES += lib/libc/locale/wctomb.c
FREEBSD_SOURCES += lib/libc/locale/wctrans.c
FREEBSD_SOURCES += lib/libc/locale/wctype.c
FREEBSD_SOURCES += lib/libc/locale/wcwidth.c
FREEBSD_SOURCES += lib/libc/locale/xlocale.c

# nameser
FREEBSD_SOURCES += lib/libc/nameser/ns_name.c
FREEBSD_SOURCES += lib/libc/nameser/ns_netint.c
FREEBSD_SOURCES += lib/libc/nameser/ns_parse.c
FREEBSD_SOURCES += lib/libc/nameser/ns_samedomain.c
FREEBSD_SOURCES += lib/libc/nameser/ns_ttl.c

# net
FREEBSD_SOURCES += lib/libc/net/base64.c
FREEBSD_SOURCES += lib/libc/net/ether_addr.c
FREEBSD_SOURCES += lib/libc/net/eui64.c
FREEBSD_SOURCES += lib/libc/net/gai_strerror.c
FREEBSD_SOURCES += lib/libc/net/getaddrinfo.c
FREEBSD_SOURCES += lib/libc/net/gethostbydns.c
FREEBSD_SOURCES += lib/libc/net/gethostbyht.c
FREEBSD_SOURCES += lib/libc/net/gethostnamadr.c
FREEBSD_SOURCES += lib/libc/net/getifaddrs.c
FREEBSD_SOURCES += lib/libc/net/getifmaddrs.c
FREEBSD_SOURCES += lib/libc/net/getnameinfo.c
FREEBSD_SOURCES += lib/libc/net/getproto.c
FREEBSD_SOURCES += lib/libc/net/getprotoent.c
FREEBSD_SOURCES += lib/libc/net/getprotoname.c
FREEBSD_SOURCES += lib/libc/net/getservent.c
FREEBSD_SOURCES += lib/libc/net/if_indextoname.c
FREEBSD_SOURCES += lib/libc/net/if_nameindex.c
FREEBSD_SOURCES += lib/libc/net/if_nametoindex.c
FREEBSD_SOURCES += lib/libc/net/ip6opt.c
FREEBSD_SOURCES += lib/libc/net/linkaddr.c
FREEBSD_SOURCES += lib/libc/net/map_v4v6.c
FREEBSD_SOURCES += lib/libc/net/name6.c
FREEBSD_SOURCES += lib/libc/net/recv.c
FREEBSD_SOURCES += lib/libc/net/rthdr.c
FREEBSD_SOURCES += lib/libc/net/sockatmark.c
FREEBSD_SOURCES += lib/libc/net/sourcefilter.c
FREEBSD_SOURCES += lib/libc/net/vars.c

# nls
FREEBSD_SOURCES += lib/libc/nls/msgcat.c

# regex
FREEBSD_SOURCES += lib/libc/regex/regcomp.c
FREEBSD_SOURCES += lib/libc/regex/regerror.c
FREEBSD_SOURCES += lib/libc/regex/regexec.c
FREEBSD_SOURCES += lib/libc/regex/regfree.c

# resolv
FREEBSD_SOURCES += lib/libc/resolv/h_errno.c
FREEBSD_SOURCES += lib/libc/resolv/herror.c
FREEBSD_SOURCES += lib/libc/resolv/res_comp.c
FREEBSD_SOURCES += lib/libc/resolv/res_data.c
FREEBSD_SOURCES += lib/libc/resolv/res_init.c
FREEBSD_SOURCES += lib/libc/resolv/res_mkquery.c
FREEBSD_SOURCES += lib/libc/resolv/res_query.c
FREEBSD_SOURCES += lib/libc/resolv/res_send.c
FREEBSD_SOURCES += lib/libc/resolv/res_state.c

# stdio
FREEBSD_SOURCES += lib/libc/stdio/_flock_stub.c
FREEBSD_SOURCES += lib/libc/stdio/asprintf.c
FREEBSD_SOURCES += lib/libc/stdio/clrerr.c
FREEBSD_SOURCES += lib/libc/stdio/dprintf.c
FREEBSD_SOURCES += lib/libc/stdio/fclose.c
FREEBSD_SOURCES += lib/libc/stdio/fcloseall.c
FREEBSD_SOURCES += lib/libc/stdio/fdopen.c
FREEBSD_SOURCES += lib/libc/stdio/feof.c
FREEBSD_SOURCES += lib/libc/stdio/ferror.c
FREEBSD_SOURCES += lib/libc/stdio/fflush.c
FREEBSD_SOURCES += lib/libc/stdio/fgetc.c
FREEBSD_SOURCES += lib/libc/stdio/fgetln.c
FREEBSD_SOURCES += lib/libc/stdio/fgetpos.c
FREEBSD_SOURCES += lib/libc/stdio/fgets.c
FREEBSD_SOURCES += lib/libc/stdio/fgetwc.c
FREEBSD_SOURCES += lib/libc/stdio/fgetwln.c
FREEBSD_SOURCES += lib/libc/stdio/fgetws.c
FREEBSD_SOURCES += lib/libc/stdio/fileno.c
FREEBSD_SOURCES += lib/libc/stdio/findfp.c
FREEBSD_SOURCES += lib/libc/stdio/flags.c
FREEBSD_SOURCES += lib/libc/stdio/fmemopen.c
FREEBSD_SOURCES += lib/libc/stdio/fopen.c
FREEBSD_SOURCES += lib/libc/stdio/fopencookie.c
FREEBSD_SOURCES += lib/libc/stdio/fprintf.c
FREEBSD_SOURCES += lib/libc/stdio/fpurge.c
FREEBSD_SOURCES += lib/libc/stdio/fputc.c
FREEBSD_SOURCES += lib/libc/stdio/fputs.c
FREEBSD_SOURCES += lib/libc/stdio/fputwc.c
FREEBSD_SOURCES += lib/libc/stdio/fputws.c
FREEBSD_SOURCES += lib/libc/stdio/fread.c
FREEBSD_SOURCES += lib/libc/stdio/freopen.c
FREEBSD_SOURCES += lib/libc/stdio/fscanf.c
FREEBSD_SOURCES += lib/libc/stdio/fseek.c
FREEBSD_SOURCES += lib/libc/stdio/fsetpos.c
FREEBSD_SOURCES += lib/libc/stdio/ftell.c
FREEBSD_SOURCES += lib/libc/stdio/funopen.c
FREEBSD_SOURCES += lib/libc/stdio/fvwrite.c
FREEBSD_SOURCES += lib/libc/stdio/fwalk.c
FREEBSD_SOURCES += lib/libc/stdio/fwide.c
FREEBSD_SOURCES += lib/libc/stdio/fwprintf.c
FREEBSD_SOURCES += lib/libc/stdio/fwrite.c
FREEBSD_SOURCES += lib/libc/stdio/fwscanf.c
FREEBSD_SOURCES += lib/libc/stdio/getc.c
FREEBSD_SOURCES += lib/libc/stdio/getchar.c
FREEBSD_SOURCES += lib/libc/stdio/getdelim.c
FREEBSD_SOURCES += lib/libc/stdio/getline.c
FREEBSD_SOURCES += lib/libc/stdio/gets.c
FREEBSD_SOURCES += lib/libc/stdio/gets_s.c
FREEBSD_SOURCES += lib/libc/stdio/getw.c
FREEBSD_SOURCES += lib/libc/stdio/getwc.c
FREEBSD_SOURCES += lib/libc/stdio/getwchar.c
FREEBSD_SOURCES += lib/libc/stdio/makebuf.c
FREEBSD_SOURCES += lib/libc/stdio/mktemp.c
FREEBSD_SOURCES += lib/libc/stdio/open_memstream.c
FREEBSD_SOURCES += lib/libc/stdio/open_wmemstream.c
FREEBSD_SOURCES += lib/libc/stdio/perror.c
FREEBSD_SOURCES += lib/libc/stdio/printf-pos.c
FREEBSD_SOURCES += lib/libc/stdio/printf.c
FREEBSD_SOURCES += lib/libc/stdio/putc.c
FREEBSD_SOURCES += lib/libc/stdio/putchar.c
FREEBSD_SOURCES += lib/libc/stdio/puts.c
FREEBSD_SOURCES += lib/libc/stdio/putw.c
FREEBSD_SOURCES += lib/libc/stdio/putwc.c
FREEBSD_SOURCES += lib/libc/stdio/putwchar.c
FREEBSD_SOURCES += lib/libc/stdio/refill.c
FREEBSD_SOURCES += lib/libc/stdio/remove.c
FREEBSD_SOURCES += lib/libc/stdio/rewind.c
FREEBSD_SOURCES += lib/libc/stdio/rget.c
FREEBSD_SOURCES += lib/libc/stdio/scanf.c
FREEBSD_SOURCES += lib/libc/stdio/setbuf.c
FREEBSD_SOURCES += lib/libc/stdio/setbuffer.c
FREEBSD_SOURCES += lib/libc/stdio/setvbuf.c
FREEBSD_SOURCES += lib/libc/stdio/snprintf.c
FREEBSD_SOURCES += lib/libc/stdio/sprintf.c
FREEBSD_SOURCES += lib/libc/stdio/sscanf.c
FREEBSD_SOURCES += lib/libc/stdio/stdio.c
FREEBSD_SOURCES += lib/libc/stdio/swprintf.c
FREEBSD_SOURCES += lib/libc/stdio/swscanf.c
FREEBSD_SOURCES += lib/libc/stdio/tempnam.c
FREEBSD_SOURCES += lib/libc/stdio/tmpfile.c
FREEBSD_SOURCES += lib/libc/stdio/tmpnam.c
FREEBSD_SOURCES += lib/libc/stdio/ungetc.c
FREEBSD_SOURCES += lib/libc/stdio/ungetwc.c
FREEBSD_SOURCES += lib/libc/stdio/vasprintf.c
FREEBSD_SOURCES += lib/libc/stdio/vdprintf.c
FREEBSD_SOURCES += lib/libc/stdio/vfprintf.c
FREEBSD_SOURCES += lib/libc/stdio/vfscanf.c
FREEBSD_SOURCES += lib/libc/stdio/vfwprintf.c
FREEBSD_SOURCES += lib/libc/stdio/vfwscanf.c
FREEBSD_SOURCES += lib/libc/stdio/vprintf.c
FREEBSD_SOURCES += lib/libc/stdio/vscanf.c
FREEBSD_SOURCES += lib/libc/stdio/vsnprintf.c
FREEBSD_SOURCES += lib/libc/stdio/vsprintf.c
FREEBSD_SOURCES += lib/libc/stdio/vsscanf.c
FREEBSD_SOURCES += lib/libc/stdio/vswprintf.c
FREEBSD_SOURCES += lib/libc/stdio/vswscanf.c
FREEBSD_SOURCES += lib/libc/stdio/vwprintf.c
FREEBSD_SOURCES += lib/libc/stdio/vwscanf.c
FREEBSD_SOURCES += lib/libc/stdio/wbuf.c
FREEBSD_SOURCES += lib/libc/stdio/wprintf.c
FREEBSD_SOURCES += lib/libc/stdio/wscanf.c
FREEBSD_SOURCES += lib/libc/stdio/wsetup.c
FREEBSD_SOURCES += lib/libc/stdio/xprintf.c
FREEBSD_SOURCES += lib/libc/stdio/xprintf_errno.c
FREEBSD_SOURCES += lib/libc/stdio/xprintf_float.c
FREEBSD_SOURCES += lib/libc/stdio/xprintf_hexdump.c
FREEBSD_SOURCES += lib/libc/stdio/xprintf_int.c
FREEBSD_SOURCES += lib/libc/stdio/xprintf_quote.c
FREEBSD_SOURCES += lib/libc/stdio/xprintf_str.c
FREEBSD_SOURCES += lib/libc/stdio/xprintf_time.c
FREEBSD_SOURCES += lib/libc/stdio/xprintf_vis.c

# stdlib
FREEBSD_SOURCES += lib/libc/stdlib/_Exit.c
FREEBSD_SOURCES += lib/libc/stdlib/a64l.c
FREEBSD_SOURCES += lib/libc/stdlib/abort.c
FREEBSD_SOURCES += lib/libc/stdlib/abs.c
FREEBSD_SOURCES += lib/libc/stdlib/atexit.c
FREEBSD_SOURCES += lib/libc/stdlib/atof.c
FREEBSD_SOURCES += lib/libc/stdlib/atoi.c
FREEBSD_SOURCES += lib/libc/stdlib/atol.c
FREEBSD_SOURCES += lib/libc/stdlib/atoll.c
FREEBSD_SOURCES += lib/libc/stdlib/bsearch.c
FREEBSD_SOURCES += lib/libc/stdlib/cxa_thread_atexit.c
FREEBSD_SOURCES += lib/libc/stdlib/cxa_thread_atexit_impl.c
FREEBSD_SOURCES += lib/libc/stdlib/exit.c
FREEBSD_SOURCES += lib/libc/stdlib/getenv.c
FREEBSD_SOURCES += lib/libc/stdlib/getopt.c
FREEBSD_SOURCES += lib/libc/stdlib/getopt_long.c
FREEBSD_SOURCES += lib/libc/stdlib/getsubopt.c
FREEBSD_SOURCES += lib/libc/stdlib/hcreate.c
FREEBSD_SOURCES += lib/libc/stdlib/hcreate_r.c
FREEBSD_SOURCES += lib/libc/stdlib/hdestroy_r.c
FREEBSD_SOURCES += lib/libc/stdlib/heapsort.c
FREEBSD_SOURCES += lib/libc/stdlib/heapsort_b.c
FREEBSD_SOURCES += lib/libc/stdlib/hsearch_r.c
FREEBSD_SOURCES += lib/libc/stdlib/imaxabs.c
FREEBSD_SOURCES += lib/libc/stdlib/imaxdiv.c
FREEBSD_SOURCES += lib/libc/stdlib/insque.c
FREEBSD_SOURCES += lib/libc/stdlib/l64a.c
FREEBSD_SOURCES += lib/libc/stdlib/labs.c
FREEBSD_SOURCES += lib/libc/stdlib/llabs.c
FREEBSD_SOURCES += lib/libc/stdlib/lsearch.c
FREEBSD_SOURCES += lib/libc/stdlib/merge.c
FREEBSD_SOURCES += lib/libc/stdlib/mergesort_b.c
FREEBSD_SOURCES += lib/libc/stdlib/ptsname.c
FREEBSD_SOURCES += lib/libc/stdlib/qsort.c
FREEBSD_SOURCES += lib/libc/stdlib/qsort_r.c
FREEBSD_SOURCES += lib/libc/stdlib/quick_exit.c
FREEBSD_SOURCES += lib/libc/stdlib/radixsort.c
FREEBSD_SOURCES += lib/libc/stdlib/rand.c
FREEBSD_SOURCES += lib/libc/stdlib/random.c
FREEBSD_SOURCES += lib/libc/stdlib/reallocarray.c
FREEBSD_SOURCES += lib/libc/stdlib/reallocf.c
FREEBSD_SOURCES += lib/libc/stdlib/realpath.c
FREEBSD_SOURCES += lib/libc/stdlib/remque.c
FREEBSD_SOURCES += lib/libc/stdlib/set_constraint_handler_s.c
FREEBSD_SOURCES += lib/libc/stdlib/strfmon.c
FREEBSD_SOURCES += lib/libc/stdlib/strtoimax.c
FREEBSD_SOURCES += lib/libc/stdlib/strtol.c
FREEBSD_SOURCES += lib/libc/stdlib/strtold.c
FREEBSD_SOURCES += lib/libc/stdlib/strtoll.c
FREEBSD_SOURCES += lib/libc/stdlib/strtonum.c
FREEBSD_SOURCES += lib/libc/stdlib/strtoq.c
FREEBSD_SOURCES += lib/libc/stdlib/strtoul.c
FREEBSD_SOURCES += lib/libc/stdlib/strtoull.c
FREEBSD_SOURCES += lib/libc/stdlib/strtoumax.c
FREEBSD_SOURCES += lib/libc/stdlib/strtouq.c
FREEBSD_SOURCES += lib/libc/stdlib/system.c
FREEBSD_SOURCES += lib/libc/stdlib/tdelete.c
FREEBSD_SOURCES += lib/libc/stdlib/tfind.c
FREEBSD_SOURCES += lib/libc/stdlib/tsearch.c
FREEBSD_SOURCES += lib/libc/stdlib/twalk.c

# stdtime
FREEBSD_SOURCES += contrib/tzcode/stdtime/asctime.c
FREEBSD_SOURCES += contrib/tzcode/stdtime/difftime.c
FREEBSD_SOURCES += contrib/tzcode/stdtime/localtime.c
FREEBSD_SOURCES += lib/libc/stdtime/strftime.c
FREEBSD_SOURCES += lib/libc/stdtime/strptime.c
FREEBSD_SOURCES += lib/libc/stdtime/timelocal.c

# string
FREEBSD_SOURCES += lib/libc/string/ffs.c
FREEBSD_SOURCES += lib/libc/string/ffsl.c
FREEBSD_SOURCES += lib/libc/string/ffsll.c
FREEBSD_SOURCES += lib/libc/string/fls.c
FREEBSD_SOURCES += lib/libc/string/flsl.c
FREEBSD_SOURCES += lib/libc/string/flsll.c
FREEBSD_SOURCES += lib/libc/string/memccpy.c
FREEBSD_SOURCES += lib/libc/string/memchr.c
FREEBSD_SOURCES += lib/libc/string/memmem.c
FREEBSD_SOURCES += lib/libc/string/memrchr.c
FREEBSD_SOURCES += lib/libc/string/memset_s.c
FREEBSD_SOURCES += lib/libc/string/stpncpy.c
FREEBSD_SOURCES += lib/libc/string/strcasecmp.c
FREEBSD_SOURCES += lib/libc/string/strcasestr.c
FREEBSD_SOURCES += lib/libc/string/strchr.c
FREEBSD_SOURCES += lib/libc/string/strchrnul.c
FREEBSD_SOURCES += lib/libc/string/strcoll.c
FREEBSD_SOURCES += lib/libc/string/strcpy.c
FREEBSD_SOURCES += lib/libc/string/strcspn.c
FREEBSD_SOURCES += lib/libc/string/strdup.c
FREEBSD_SOURCES += lib/libc/string/strerror.c
FREEBSD_SOURCES += lib/libc/string/strlcat.c
FREEBSD_SOURCES += lib/libc/string/strlcpy.c
FREEBSD_SOURCES += lib/libc/string/strlen.c
FREEBSD_SOURCES += lib/libc/string/strmode.c
FREEBSD_SOURCES += lib/libc/string/strncat.c
FREEBSD_SOURCES += lib/libc/string/strncmp.c
FREEBSD_SOURCES += lib/libc/string/strncpy.c
FREEBSD_SOURCES += lib/libc/string/strndup.c
FREEBSD_SOURCES += lib/libc/string/strnlen.c
FREEBSD_SOURCES += lib/libc/string/strnstr.c
FREEBSD_SOURCES += lib/libc/string/strpbrk.c
FREEBSD_SOURCES += lib/libc/string/strrchr.c
FREEBSD_SOURCES += lib/libc/string/strsep.c
FREEBSD_SOURCES += lib/libc/string/strsignal.c
FREEBSD_SOURCES += lib/libc/string/strspn.c
FREEBSD_SOURCES += lib/libc/string/strstr.c
FREEBSD_SOURCES += lib/libc/string/strtok.c
FREEBSD_SOURCES += lib/libc/string/strxfrm.c
FREEBSD_SOURCES += lib/libc/string/swab.c
FREEBSD_SOURCES += lib/libc/string/timingsafe_bcmp.c
FREEBSD_SOURCES += lib/libc/string/timingsafe_memcmp.c
FREEBSD_SOURCES += lib/libc/string/wcpcpy.c
FREEBSD_SOURCES += lib/libc/string/wcpncpy.c
FREEBSD_SOURCES += lib/libc/string/wcscasecmp.c
FREEBSD_SOURCES += lib/libc/string/wcscat.c
FREEBSD_SOURCES += lib/libc/string/wcschr.c
FREEBSD_SOURCES += lib/libc/string/wcscmp.c
FREEBSD_SOURCES += lib/libc/string/wcscoll.c
FREEBSD_SOURCES += lib/libc/string/wcscpy.c
FREEBSD_SOURCES += lib/libc/string/wcscspn.c
FREEBSD_SOURCES += lib/libc/string/wcsdup.c
FREEBSD_SOURCES += lib/libc/string/wcslcat.c
FREEBSD_SOURCES += lib/libc/string/wcslcpy.c
FREEBSD_SOURCES += lib/libc/string/wcslen.c
FREEBSD_SOURCES += lib/libc/string/wcsncasecmp.c
FREEBSD_SOURCES += lib/libc/string/wcsncat.c
FREEBSD_SOURCES += lib/libc/string/wcsncmp.c
FREEBSD_SOURCES += lib/libc/string/wcsncpy.c
FREEBSD_SOURCES += lib/libc/string/wcsnlen.c
FREEBSD_SOURCES += lib/libc/string/wcspbrk.c
FREEBSD_SOURCES += lib/libc/string/wcsrchr.c
FREEBSD_SOURCES += lib/libc/string/wcsspn.c
FREEBSD_SOURCES += lib/libc/string/wcsstr.c
FREEBSD_SOURCES += lib/libc/string/wcstok.c
FREEBSD_SOURCES += lib/libc/string/wcswidth.c
FREEBSD_SOURCES += lib/libc/string/wcsxfrm.c
FREEBSD_SOURCES += lib/libc/string/wmemchr.c
FREEBSD_SOURCES += lib/libc/string/wmemcmp.c
FREEBSD_SOURCES += lib/libc/string/wmemcpy.c
FREEBSD_SOURCES += lib/libc/string/wmemmove.c
FREEBSD_SOURCES += lib/libc/string/wmemset.c

# sys
FREEBSD_SOURCES += lib/libc/sys/futimens.c
FREEBSD_SOURCES += lib/libc/sys/utimensat.c
FREEBSD_SOURCES += sys/libkern/explicit_bzero.c

# uuid
FREEBSD_SOURCES += lib/libc/uuid/uuid_compare.c
FREEBSD_SOURCES += lib/libc/uuid/uuid_create.c
FREEBSD_SOURCES += lib/libc/uuid/uuid_create_nil.c
FREEBSD_SOURCES += lib/libc/uuid/uuid_equal.c
FREEBSD_SOURCES += lib/libc/uuid/uuid_from_string.c
FREEBSD_SOURCES += lib/libc/uuid/uuid_hash.c
FREEBSD_SOURCES += lib/libc/uuid/uuid_is_nil.c
FREEBSD_SOURCES += lib/libc/uuid/uuid_stream.c
FREEBSD_SOURCES += lib/libc/uuid/uuid_to_string.c

# librt
FREEBSD_SOURCES += lib/librt/sigev_thread.c
FREEBSD_SOURCES += lib/librt/timer.c

# From FreeBSD 13.1, on top of what the kernels have
SCE_SOURCES += freebsd-13.1/lib/libc/gen/getentropy.c
SCE_SOURCES += freebsd-13.1/lib/libc/gen/sched_getaffinity.c
SCE_SOURCES += freebsd-13.1/lib/libc/gen/sched_setaffinity.c
SCE_SOURCES += freebsd-13.1/lib/libc/gen/timespec_get.c

# settings and data that FreeBSD reads from files
SCE_SOURCES += sce/config/etc.c
SCE_SOURCES += sce/config/grp.c
SCE_SOURCES += sce/config/locale_name.c
SCE_SOURCES += sce/config/nameservers.c
SCE_SOURCES += sce/config/nsdispatch.c
SCE_SOURCES += sce/config/passwd.c
SCE_SOURCES += sce/config/shell_path.c
SCE_SOURCES += sce/config/timezone.c
SCE_SOURCES += sce/config/tmpdir.c
SCE_SOURCES += sce/config/unicode.c

# system calls that are missing, or work differently
SCE_SOURCES += sce/kernel/accept4.c
SCE_SOURCES += sce/kernel/clock_nanosleep.c
SCE_SOURCES += sce/kernel/dirblksiz.c
SCE_SOURCES += sce/kernel/faccessat.c
SCE_SOURCES += sce/kernel/fcntl.c
SCE_SOURCES += sce/kernel/getpagesizes.c
SCE_SOURCES += sce/kernel/getrandom.c
SCE_SOURCES += sce/kernel/if_data.c
SCE_SOURCES += sce/kernel/pipe2.c
SCE_SOURCES += sce/kernel/posix_fadvise.c
SCE_SOURCES += sce/kernel/ppoll.c
SCE_SOURCES += sce/kernel/readlinkat.c
SCE_SOURCES += sce/kernel/recvfrom.c
SCE_SOURCES += sce/kernel/socket.c
SCE_SOURCES += sce/kernel/socketpair.c
SCE_SOURCES += sce/kernel/syscall.c
SCE_SOURCES += sce/kernel/syscalls.c
SCE_SOURCES += sce/kernel/sysctl.c
SCE_SOURCES += sce/kernel/uname_sysctl.c

# hooks for jemalloc
SCE_SOURCES += sce/malloc/malloc.c
SCE_SOURCES += sce/malloc/malloc_conf.c
SCE_SOURCES += sce/malloc/malloc_pages.c

# start and exit of a program, threads, processes and loaded modules
SCE_SOURCES += sce/runtime/cxa_thread_atexit.c
SCE_SOURCES += sce/runtime/dlfcn.c
SCE_SOURCES += sce/runtime/fork.c
SCE_SOURCES += sce/runtime/init_env.c
SCE_SOURCES += sce/runtime/interposing.c
SCE_SOURCES += sce/runtime/pthread_cancel.c
SCE_SOURCES += sce/runtime/pthread_get_name_np.c
SCE_SOURCES += sce/runtime/spawn.c
SCE_SOURCES += sce/runtime/thread_init.c
SCE_SOURCES += sce/runtime/unloaded.c

ORBIS_SOURCES += orbis/kexec.c orbis/posix_openpt.c

PROSPERO_SOURCES +=
