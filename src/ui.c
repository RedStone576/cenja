#define _POSIX_C_SOURCE 200809L
#include "ui.h"
#include "notes.h"

#include <ncurses.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define DEFAULT_FIRST_DAY 1

static const char *months[] = { "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December" };
static const char *days[] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };

static int same(struct date a, struct date b) { return compare_dates(a, b) == 0; }

static int future_note(struct date d, char *path, size_t size)
{
    struct date now = today();
    if (compare_dates(d, now) <= 0 || note_path(d, path, size, 0) != 1) return 0;
    size_t len = strlen(path);
    return len >= 4 && strcmp(path + len - 4, "c.md") == 0;
}

// i did not write this
// TODO: simplify later
static void draw(struct date selected)
{
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    werase(stdscr);
    if (rows < 14 || cols < 28) {
        mvaddstr(0, 0, "Terminal too small; resize to at least 28x14. Press q to quit.");
        refresh(); return;
    }
    mvprintw(0, 0, "%s %d", months[selected.month - 1], selected.year);
    static const char *headers[] = { "Su Mo Tu We Th Fr Sa", "Mo Tu We Th Fr Sa Su" };
    mvaddstr(1, 0, headers[DEFAULT_FIRST_DAY]);
    struct date first = { selected.year, selected.month, 1 };
    int offset = (weekday(first) - DEFAULT_FIRST_DAY + 7) % 7, total = days_in_month(first.year, first.month);
    for (int day = 1; day <= total; day++) {
        int cell = offset + day - 1, y = 2 + cell / 7, x = (cell % 7) * 3;
        struct date d = { first.year, first.month, day }, now = today();
        char path[8192];
        int future = future_note(d, path, sizeof path), is_today = same(d, now), past = compare_dates(d, now) < 0;
        if (same(d, selected)) attron(A_REVERSE);
        if (has_colors() && future) attron(COLOR_PAIR(3) | A_BOLD);
        else if (has_colors() && is_today) attron(COLOR_PAIR(2) | A_BOLD);
        else if (has_colors() && past) attron(COLOR_PAIR(1) | A_DIM);
        mvprintw(y, x, "%2d", day);
        if (has_colors() && past && !future) attroff(COLOR_PAIR(1) | A_DIM);
        if (has_colors() && (is_today || future)) attroff(COLOR_PAIR(is_today && !future ? 2 : 3) | A_BOLD);
        if (same(d, selected)) attroff(A_REVERSE);
    }

    ///////////////////////////////

    int separator = 9;

    mvhline(separator, 0, '-', cols);
    mvprintw(separator + 2, 0, "%s, %d %s %d", days[weekday(selected)], selected.day, months[selected.month - 1], selected.year);

    char path[8192];
    int found = note_path(selected, path, sizeof path, 0);

    /////////////////
    if (found == 1) {
        int future = compare_dates(selected, today()) > 0 && strlen(path) >= 4 && strcmp(path + strlen(path) - 4, "c.md") == 0;
        if (future && has_colors()) attron(COLOR_PAIR(3) | A_BOLD);
        mvaddnstr(separator + 3, 0, strrchr(path, '/') + 1, cols);
        if (future && has_colors()) attroff(COLOR_PAIR(3) | A_BOLD);
        char **lines = NULL; size_t count = 0;
        if (note_read(path, &lines, &count) == 0) {
            for (size_t i = 1; i < count && (int)(i - 1) < rows - (separator + 5); i++)
                mvaddnstr(separator + 5 + (int)(i - 1), 0, lines[i], cols);
            note_free(lines, count);
        }
    } else mvaddstr(separator + 3, 0, "No notes for this day.");
    refresh();
}

int ui_run(void)
{
    // nope
    initscr(); set_escdelay(25); cbreak(); noecho(); keypad(stdscr, TRUE); curs_set(0);
    if (has_colors()) { start_color(); use_default_colors(); init_pair(1, COLOR_WHITE, -1); init_pair(2, COLOR_GREEN, -1); init_pair(3, COLOR_YELLOW, -1); }

    struct date selected = today();

    // best one i think but idk
    for (;;)
    {
        draw(selected);

        int key = getch();

        if      (key == 'q'       || key == 27)  break;
        if      (key == KEY_LEFT  || key == 'h') selected = add_days(selected, -1);
        else if (key == KEY_RIGHT || key == 'l') selected = add_days(selected, 1);
        else if (key == KEY_UP    || key == 'k') selected = add_days(selected, -7);
        else if (key == KEY_DOWN  || key == 'j') selected = add_days(selected, 7);
        else if (key == KEY_PPAGE)               selected = add_months(selected, -1);
        else if (key == KEY_NPAGE)               selected = add_months(selected, 1);
        else if (key == KEY_HOME)                selected = today();

        else if (key == '\n' || key == KEY_ENTER)
        {
            char path[8192]; int found = note_path(selected, path, sizeof path, 1);

            if (found >= 0) {
                int fresh = found == 0;

                if (fresh && note_create(selected, path) < 0) { beep(); continue; }
                if (note_edit(path, fresh) < 0) beep();

                clear();
            }
        }
    }

    endwin();

    return 0;
}
