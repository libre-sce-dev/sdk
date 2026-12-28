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

#include <stdint.h>
#include <string.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <sys/time.h>

#include <net/if.h>


size_t __sce_if_data_size(const void *data);
struct if_data *__sce_if_data(const void *data);


// The struct if_data of the PS4 is that of FreeBSD 9, and the one of the PS5 is
// that of FreeBSD 11, but both have three more counters before ifi_ipackets.
struct ps4_if_data {
  uint8_t type, physical, addrlen, hdrlen, link_state, spare[2], datalen;
  uint64_t mtu, metric, baudrate, unknown[3];
  uint64_t ipackets, ierrors, opackets, oerrors, collisions, ibytes, obytes;
  uint64_t imcasts, omcasts, iqdrops, noproto, hwassist;
  time_t epoch;
  struct timeval lastchange;
};

struct ps5_if_data {
  uint8_t type, physical, addrlen, hdrlen, link_state, vhid;
  uint16_t datalen;
  uint32_t mtu, metric;
  uint64_t baudrate, unknown[3];
  uint64_t ipackets, ierrors, opackets, oerrors, collisions, ibytes, obytes;
  uint64_t imcasts, omcasts, iqdrops, oqdrops, noproto, hwassist;
  time_t epoch;
  struct timeval lastchange;
};

_Static_assert(sizeof(struct ps4_if_data) == 176, "PS4 if_data size");
_Static_assert(sizeof(struct ps5_if_data) == 176, "PS5 if_data size");


#define COPY(to, from) do {                 \
    (to)->ifi_type = (from)->type;             \
    (to)->ifi_physical = (from)->physical;     \
    (to)->ifi_addrlen = (from)->addrlen;       \
    (to)->ifi_hdrlen = (from)->hdrlen;         \
    (to)->ifi_link_state = (from)->link_state; \
    (to)->ifi_mtu = (from)->mtu;               \
    (to)->ifi_metric = (from)->metric;         \
    (to)->ifi_baudrate = (from)->baudrate;     \
    (to)->ifi_ipackets = (from)->ipackets;     \
    (to)->ifi_ierrors = (from)->ierrors;       \
    (to)->ifi_opackets = (from)->opackets;     \
    (to)->ifi_oerrors = (from)->oerrors;       \
    (to)->ifi_collisions = (from)->collisions; \
    (to)->ifi_ibytes = (from)->ibytes;         \
    (to)->ifi_obytes = (from)->obytes;         \
    (to)->ifi_imcasts = (from)->imcasts;       \
    (to)->ifi_omcasts = (from)->omcasts;       \
    (to)->ifi_iqdrops = (from)->iqdrops;       \
    (to)->ifi_noproto = (from)->noproto;       \
    (to)->ifi_hwassist = (from)->hwassist;     \
    (to)->ifi_epoch = (from)->epoch;           \
    (to)->ifi_lastchange = (from)->lastchange; \
  } while(0)


// The size of the struct that the kernel gave.
size_t
__sce_if_data_size(const void *data) {
#ifdef __ORBIS__
  return ((const struct ps4_if_data*)data)->datalen;
#else
  return ((const struct ps5_if_data*)data)->datalen;
#endif
}


// Translate the struct that the kernel gave to the one in net/if.h, which is
// valid until the next call. Without one, as for addresses, it is all zeros.
struct if_data*
__sce_if_data(const void *data) {
  static _Thread_local struct if_data res;

  memset(&res, 0, sizeof(res));
  res.ifi_datalen = sizeof(res);
  if(data) {
#ifdef __ORBIS__
    COPY(&res, (const struct ps4_if_data*)data);
#else
    COPY(&res, (const struct ps5_if_data*)data);
    res.ifi_vhid = ((const struct ps5_if_data*)data)->vhid;
    res.ifi_oqdrops = ((const struct ps5_if_data*)data)->oqdrops;
#endif
  }

  return &res;
}
