#define _POSIX_C_SOURCE 200809L

#include "notes.h"

#include <ncurses.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static const char *weekdays[] = {
    "Sunday",
    "Monday",
    "Tuesday",
    "Wednesday",
    "Thursday",
    "Friday",
    "Saturday"
};

/*
static const char *months[] = {
    "0",
    "1",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
    "9",
    "10",
    "11"
};
*/

static const char *months[] = {
    "January",
    "February",
    "March",
    "April",
    "May",
    "June",
    "July",
    "August",
    "September",
    "October",
    "November",
    "December"
};

static int directory(char *out, size_t size)
{
    const char *home = getenv("HOME");

    if (!home || snprintf(out, size, "%s%s", home, NOTES_DIRECTORY) >= (int)size) return -1;

    return 0;
}

static int exists(const char *path)
{
    struct stat st;

    return stat(path, &st) == 0 && S_ISREG(st.st_mode);
}

int note_path(struct date d, char *path, size_t size, int create)
{
    char dir[4096], name[64];

    if (directory(dir, sizeof dir) < 0) return -1;

    snprintf(name, sizeof name, "%04d-%02d-%02d", d.year, d.month, d.day);

    // lol
    for (const char **s = (const char *[]){ "a", "b", "c", "" , NULL }; *s; s++)
    {
        if (snprintf(path, size, "%s/%s%s.md", dir, name, *s) >= (int)size) return -1;
        if (exists(path)) return 1;
    }

    if (!create) return 0;

    struct date now = today();

    const char *suffix = compare_dates(d, now) == 0 ? "a" : compare_dates(d, now) < 0 ? "b" : "c";

    if (snprintf(path, size, "%s/%s%s.md", dir, name, suffix) >= (int)size) return -1;

    return 0;
}

//int balls_create(struct date d, const char *path)
int note_create(struct date d, const char *path)
{
    char dir[4096];
    if (directory(dir, sizeof dir) < 0) return -1;

    char parent[4096];
    const char *home = getenv("HOME");

    if (snprintf(parent, sizeof parent, "%s/notes", home) >= (int)sizeof parent) return -1;
    if (mkdir(parent, 0755) < 0 && errno != EEXIST) return -1;
    if (mkdir(dir, 0755) < 0 && errno != EEXIST) return -1;

    FILE *f = fopen(path, "wx");
    if (!f) return -1;

    int wd = weekday(d);
    int ok = fprintf(f, "# %s, %d %s %d\n\n\n", weekdays[wd], d.day, months[d.month - 1], d.year) >= 0;

    if (fclose(f) != 0) ok = 0;
    if (!ok) { unlink(path); return -1; }

    return 0;
}

// i didnt wrote this block so...
// TODO: simplify this mess
int note_read(const char *path, char ***lines, size_t *count)
{
    FILE *f = fopen(path, "r");
    if (!f) return -1;

    char **v = NULL;
    size_t n = 0, cap = 0;
    char *line = NULL;
    size_t len = 0;
    ssize_t got;

    while ((got = getline(&line, &len, f)) >= 0)
    {
        if (got && line[got - 1] == '\n') line[--got] = '\0';

        if (n == cap)
        {
            cap = cap ? cap * 2 : 16;
            char **next = realloc(v, cap * sizeof *v);
            if (!next) goto fail;
            v = next;
        }
        v[n] = strdup(line);
        if (!v[n++]) goto fail;
    }
    free(line);
    fclose(f);
    *lines = v; *count = n;
    return 0;

// what even is this fuckass classic looking shit
fail:
    free(line); fclose(f); note_free(v, n); return -1;
}

void note_free(char **lines, size_t count)
{
    for (size_t i = 0; i < count; i++) free(lines[i]);
    free(lines);
}

int note_edit(const char *path, int fresh)
{
    (void)fresh; // turns out appending 2 newlines wont put your cursor directly in the bottom, at least not on helix, idk bruh

    endwin();

    pid_t pid = fork();

    if (pid == 0) { execlp(DEFAULT_EDITOR, DEFAULT_EDITOR, path, (char *)NULL); _exit(127); }
    if (pid < 0) return -1;

    int status;

    while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {}

    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}
