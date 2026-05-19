#ifndef SPOD_H
#define SPOD_H

#include <stdio.h>
#include <stdlib.h>
#include <glib.h>
#include <gpod/itdb.h>
#include <string.h>

void die(const char *msg);
char *read_string();
void execute(const char *action, Itdb_iTunesDB *itdb);
void info(Itdb_iTunesDB *itdb);

#endif //SPOD_H
