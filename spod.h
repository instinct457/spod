#ifndef SPOD_H
#define SPOD_H

#include <stdio.h>
#include <stdlib.h>
#include <glib.h>
#include <gpod/itdb.h>
#include <string.h>
#include <ncurses.h>

void die(const char *msg);

void draw_navbar(int current_tab);
void draw_content(int tab, Itdb_iTunesDB *itdb, int selected, int scroll, int scroll_x);
void run_tui(Itdb_iTunesDB *itdb);

#endif //SPOD_H
