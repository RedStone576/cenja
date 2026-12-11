#ifndef NOTES_H
#define NOTES_H

#include "calendar.h"
#include <stddef.h>

#define DEFAULT_EDITOR "hx"
#define NOTES_DIRECTORY "/notes/cenja"


int note_path(struct date date, char *path, size_t size, int create);
int note_create(struct date date, const char *path);
int note_read(const char *path, char ***lines, size_t *count);
void note_free(char **lines, size_t count);
int note_edit(const char *path, int fresh);

#endif
