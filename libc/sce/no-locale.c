/* Copyright (C) 2025 John Törnblom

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

#include <ctype.h>
#include <limits.h>
#include <locale.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <langinfo.h>
#include <nl_types.h>
#include <time.h>
#include <wchar.h>
#include <wctype.h>
#include <xlocale.h>


// There is only one locale, so these ignore theirs. See also unicode.c.
static int the_locale;


int
asprintf_l(char **strp, locale_t loc, const char *fmt, ...) {
  va_list args;
  int res;

  va_start(args, fmt);
  res = vasprintf(strp, fmt, args);
  va_end(args);

  return res;
}


size_t
mbsrtowcs_l(wchar_t *dest, const char **src, size_t n, mbstate_t *ps,
	    locale_t loc) {
  return mbsrtowcs(dest, src, n, ps);
}


int
snprintf_l(char *s, size_t n, locale_t loc, const char *format, ...) {
  va_list args;
  int res;

  va_start(args, format);
  res = vsnprintf(s, n, format, args);
  va_end(args);

  return res;
}


int
sscanf_l(const char *s, locale_t loc, const char *format, ...) {
  va_list args;
  int res;

  va_start(args, format);
  res = vsscanf(s, format, args);
  va_end(args);

  return res;
}


int
vasprintf_l(char **strp, locale_t loc, const char *format, va_list args) {
  return vasprintf(strp, format, args);
}


int
vfprintf_l(FILE *f, locale_t loc, const char *format, va_list args) {
  return vfprintf(f, format, args);
}


int
vsnprintf_l(char *s, size_t n, locale_t loc, const char *format, va_list args) {
  return vsnprintf(s, n, format, args);
}


int
vsscanf_l(const char *s, locale_t loc, const char *format, va_list args) {
  return vsscanf(s, format, args);
}


int
strcoll_l(const char *s1, const char *s2, locale_t loc) {
  return strcoll(s1, s2);
}


size_t
strftime_l(char *s, size_t maxsize, const char *format,
	   const struct tm *timeptr, locale_t loc) {
  return strftime(s, maxsize, format, timeptr);
}


double
strtod_l(const char *nptr, char **endptr, locale_t loc) {
  return strtod(nptr, endptr);
}


float
strtof_l(const char *nptr, char **endptr, locale_t loc) {
  return strtof(nptr, endptr);
}


long double
strtold_l(const char *nptr, char **endptr, locale_t loc) {
  return strtold(nptr, endptr);
}


long
strtol_l(const char *nptr, char **endptr, int base, locale_t loc) {
  return strtol(nptr, endptr, base);
}


long long
strtoll_l(const char *nptr, char **endptr, int base, locale_t loc) {
  return strtoll(nptr, endptr, base);
}


size_t
strxfrm_l(char *dest, const char *src, size_t n, locale_t loc) {
  return strxfrm(dest, src, n);
}


int
wcscoll_l(const wchar_t *ws1, const wchar_t *ws2, locale_t loc) {
  return wcscoll(ws1, ws2);
}


size_t
wcsxfrm_l(wchar_t *dest, const wchar_t *src, size_t n, locale_t loc) {
  return wcsxfrm(dest, src, n);
}


locale_t
newlocale(int mask, const char *locale, locale_t base) {
  return (locale_t)&the_locale;
}


locale_t
duplocale(locale_t loc) {
  return (locale_t)&the_locale;
}


locale_t
uselocale(locale_t loc) {
  static _Thread_local locale_t current = LC_GLOBAL_LOCALE;
  locale_t prev = current;

  if(loc) {
    current = loc;
  }

  return prev;
}


int
freelocale(locale_t loc) {
  return loc ? 0 : -1;
}


nl_catd
catopen(const char *name, int flag) {
  return (nl_catd)0x1;
}


int
catclose(nl_catd catalog) {
  return 0;
}


char*
catgets(nl_catd catalog, int set_no, int message_no, const char *message) {
  return (char*)message;
}


wint_t
btowc_l(int c, locale_t loc) {
  return btowc(c);
}


struct lconv*
localeconv(void) {
  static struct lconv lc = {
    .decimal_point      = ".",
    .thousands_sep      = "",
    .grouping           = "",
    .int_curr_symbol    = "",
    .currency_symbol    = "",
    .mon_decimal_point  = "",
    .mon_thousands_sep  = "",
    .mon_grouping       = "",
    .positive_sign      = "",
    .negative_sign      = "",
    .int_frac_digits    = CHAR_MAX,
    .frac_digits        = CHAR_MAX,
    .p_cs_precedes      = CHAR_MAX,
    .p_sep_by_space     = CHAR_MAX,
    .n_cs_precedes      = CHAR_MAX,
    .n_sep_by_space     = CHAR_MAX,
    .p_sign_posn        = CHAR_MAX,
    .n_sign_posn        = CHAR_MAX,
    .int_p_cs_precedes  = CHAR_MAX,
    .int_n_cs_precedes  = CHAR_MAX,
    .int_p_sep_by_space = CHAR_MAX,
    .int_n_sep_by_space = CHAR_MAX,
    .int_p_sign_posn    = CHAR_MAX,
    .int_n_sign_posn    = CHAR_MAX,
  };

  return &lc;
}


struct lconv*
localeconv_l(locale_t loc) {
  return localeconv();
}


size_t
mbrlen_l(const char *s, size_t n, mbstate_t *ps, locale_t loc) {
  return mbrlen(s, n, ps);
}


size_t
mbrtowc_l(wchar_t *pwc, const char *s, size_t n, mbstate_t *ps, locale_t loc) {
  return mbrtowc(pwc, s, n, ps);
}


int
mbtowc_l(wchar_t *pwc, const char *s, size_t n, locale_t loc) {
  return mbtowc(pwc, s, n);
}


unsigned long long
strtoull_l(const char *nptr, char **endptr, int base, locale_t loc) {
  return strtoull(nptr, endptr, base);
}


size_t
wcrtomb_l(char *s, wchar_t wc, mbstate_t *ps, locale_t loc) {
  return wcrtomb(s, wc, ps);
}


int
wctob_l(wint_t c, locale_t loc) {
  return wctob(c);
}


int
__toupper_l(int c, locale_t loc) {
  return toupper(c);
}


__ct_rune_t
___toupper_l(__ct_rune_t c, locale_t loc) {
  return ___toupper(c);
}


int
__tolower_l(int c, locale_t loc) {
  return tolower(c);
}


__ct_rune_t
___tolower_l(__ct_rune_t c, locale_t loc) {
  return ___tolower(c);
}


// Sony's mbrtowc() and wcrtomb() always convert UTF-8; wchar_t has 16 bits, so they use 3 bytes at most.
int
___mb_cur_max(void) {
  return 4;
}


int
___mb_cur_max_l(locale_t loc) {
  return 4;
}


_RuneLocale*
__runes_for_locale(locale_t locale, int *mb_sb_limit) {
  // bytes from 128 are not characters, as in libSceLibcInternal
  if(mb_sb_limit) {
    *mb_sb_limit = 128;
  }
  return (_RuneLocale*)&_DefaultRuneLocale;
}


const _RuneLocale*
__getCurrentRuneLocale(void) {
  return &_DefaultRuneLocale;
}



unsigned long
___runetype_l(__ct_rune_t c, locale_t loc) {
  return ___runetype(c);
}
