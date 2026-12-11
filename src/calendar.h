#ifndef CALENDAR_H
#define CALENDAR_H

#include <time.h>

struct date { int year, month, day; };

struct date today(void);
struct date add_days(struct date date, int days);
struct date add_months(struct date date, int months);

int weekday(struct date date);
int days_in_month(int year, int month);
int compare_dates(struct date a, struct date b);

#endif
