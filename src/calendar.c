#define _POSIX_C_SOURCE 200809L

#include "calendar.h"

#include <time.h>

static struct tm to_tm(struct date d)
{
    struct tm t = {0};

    t.tm_year  = d.year - 1900;
    t.tm_mon   = d.month - 1;
    t.tm_mday  = d.day;
    t.tm_isdst = -1;

    mktime(&t);

    return t;
}

struct date today(void)
{
    time_t now = time(NULL);

    struct tm *t = localtime(&now);

    return (struct date){ t -> tm_year + 1900, t -> tm_mon + 1, t -> tm_mday };
}

struct date add_days(struct date d, int days)
{
    struct tm t = to_tm(d);

    t.tm_mday += days;

    mktime(&t);

    return (struct date){ t.tm_year + 1900, t.tm_mon + 1, t.tm_mday };
}

int days_in_month(int year, int month)
{
    struct tm t = to_tm((struct date){ year, month + 1, 0 });

    return t.tm_mday;
}

struct date add_months(struct date d, int months)
{
    int n = d.year * 12 + d.month - 1 + months;

    d.year  = n / 12;
    d.month = n % 12 + 1;

    if (d.day > days_in_month(d.year, d.month)) d.day = days_in_month(d.year, d.month);

    return d;
}

int weekday(struct date d)
{
    return to_tm(d).tm_wday;
}

int compare_dates(struct date a, struct date b)
{
    if (a.year != b.year) return a.year < b.year ? -1 : 1;
    if (a.month != b.month) return a.month < b.month ? -1 : 1;

    return (a.day > b.day) - (a.day < b.day);
}
