#include "time_impl.h"
#include <errno.h>

/* SCE: see time_impl.h */
#include "__month_to_secs.c"
#include "__year_to_secs.c"
#include "__secs_to_tm.c"
#include "__tm_to_secs.c"
#include "gmtime_r.c"

struct tm *gmtime(const time_t *t)
{
	static struct tm tm;
	return gmtime_r(t, &tm);
}

#include "timegm.c"
