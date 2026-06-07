#include "spod.h"

typedef enum {
    SONG_TAB = 0,
    ALBUM_TAB,
    PLAYLIST_TAB,
    INFO_TAB,
    NUM_TABS //Current num of tabs
} Tab;
const char *tab_names[NUM_TABS] = {"Songs", "Albums", "Playlists", "Info"};

void die(const char *msg) {
    endwin();
    fprintf(stderr, "[ERR]: %s\n", msg);
    exit(EXIT_FAILURE);
}

void draw_navbar(int current_tab) {
    int x = 0;

    for (int i = 0; i < NUM_TABS; i++) {
        if (i == current_tab) attron(A_REVERSE); //If we're drawing the selected tab, we invert colors
        mvprintw(0, x, " %s ", tab_names[i]); // Prints tab name and updates 'x'
        x += strlen(tab_names[i]) + 2;

        if (i == current_tab) attroff(A_REVERSE);
        mvprintw(0, x, " |");
        x += 2;
    }

    mvprintw(0, COLS - 20, "['q' to exit]");
}

void format_col(char *dest, const char *src, int width) {
    int len = strlen(src);
    if (len > width) {
        snprintf(dest, width + 1, "%.*s...", width - 3, src);
    } else {
        snprintf(dest, width + 1, "%-*s", width, src);
    }
}

void draw_content(int tab, Itdb_iTunesDB *itdb, int selected, int scroll, int scroll_x) {
    int row = 2;
    int max_visible = LINES - 4;
    char line[1024];

    if (tab == SONG_TAB) {
        attron(A_BOLD);
        snprintf(line, sizeof(line), "%-25s | %-30s | %-20s | %s", "Artist", "Title", "Album", "Length");
        int len = strlen(line);
        int start = (scroll_x < len) ? scroll_x : len;

        mvprintw(row++, 0, "%.*s", COLS, line + start); //Limits printing to number of cols
        attroff(A_BOLD);

        GList *list = g_list_nth(itdb->tracks, scroll);

        for (int i = 0; list != NULL && i < max_visible; list = list->next, i++) {
            int current_idx = scroll + i;
            Itdb_Track *track = list->data;

            if (current_idx == selected) attron(A_REVERSE);

            const char *art = track->artist ? track->artist : "Unknown";
            const char *tit = track->title  ? track->title  : "Unknown";
            const char *alb = track->album  ? track->album  : "Unknown";
            int tot_secs    = track->tracklen / 1000;

            char f_art[26], f_tit[31], f_alb[21];

            format_col(f_art, art, 25);
            format_col(f_tit, tit, 30);
            format_col(f_alb, alb, 20);

            snprintf(line, sizeof(line), "%s | %s | %s | %d:%02d",
                     f_art, f_tit, f_alb, tot_secs / 60, tot_secs % 60);

            len = strlen(line);
            start = (scroll_x < len) ? scroll_x : len;

            mvprintw(row++, 0, "%.*s", COLS, line + start); //Prevents newline

            if (current_idx == selected) attroff(A_REVERSE);
        }
    }
    else if (tab == INFO_TAB) {
        char b1[128], b2[128], b3[128];
        snprintf(b1, sizeof(b1), "Device: iPod (using libgpod)");
        snprintf(b2, sizeof(b2), "Total tracks: %d", g_list_length(itdb->tracks));
        snprintf(b3, sizeof(b3), "sPod v0.1a");

        char *info_lines[] = {b1, b2, b3};

        for (int i = 0; i < 3; i++) {
            int len = strlen(info_lines[i]);
            int start = (scroll_x < len) ? scroll_x : len;
            mvprintw(row++, 2, "%.*s", COLS - 2, info_lines[i] + start);
        }
    }
    else mvprintw(row + 2, COLS/2 - 15, "Under development...");
}

void run_tui(Itdb_iTunesDB *itdb) {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);
    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);

    int current_tab = SONG_TAB;
    int running = 1;
    int selected[NUM_TABS] = {0};
    int scroll[NUM_TABS] = {0};
    int scroll_x[NUM_TABS] = {0};
    int scroll_step = 10;

    while (running) {
        clear();
        draw_navbar(current_tab);
        draw_content(current_tab, itdb, selected[current_tab], scroll[current_tab], scroll_x[current_tab]);
        refresh();

        int ch = getch();
        int max_items = 0;
        if (current_tab == SONG_TAB) {
            max_items = g_list_length(itdb->tracks);
        } else if (current_tab == INFO_TAB) max_items = 3;
        int max_visible = LINES - 4;

        switch (ch) {
            case 'q':
            case 'Q':
                running = 0;
                break;
            case '\t':
                current_tab = (current_tab + 1) % NUM_TABS;
                break;
            case KEY_BTAB:
                if (current_tab > 0) current_tab--;
                else current_tab = NUM_TABS - 1;
                break;
            case KEY_LEFT:
                scroll_x[current_tab] -= scroll_step;
                if (scroll_x[current_tab] < 0) scroll_x[current_tab] = 0;
                break;
            case KEY_RIGHT:
                scroll_x[current_tab] += scroll_step;
                break;
            case KEY_UP:
                if (selected[current_tab] > 0) {
                    selected[current_tab]--;
                    if (selected[current_tab] < scroll[current_tab]) scroll[current_tab] = selected[current_tab];
                }
                break;
            case KEY_DOWN:
                if (selected[current_tab] < max_items - 1) {
                    selected[current_tab]++;
                    if (selected[current_tab] >= scroll[current_tab] + max_visible) scroll[current_tab] = selected[current_tab] - max_visible + 1;
                }
                break;
            case KEY_MOUSE: {
                MEVENT event;
                if (getmouse(&event) == OK) {
                    #if NCURSES_MOUSE_VERSION > 1
                    if (event.bstate & BUTTON4_PRESSED) {
                        //Scroll wheel up
                        if (scroll[current_tab] > 0) {
                            scroll[current_tab]--;
                            if (selected[current_tab] > scroll[current_tab]) selected[current_tab]--;
                        }
                    }
                    else if (event.bstate & BUTTON5_PRESSED) {
                        //Scroll wheel down
                        if (scroll[current_tab] + max_visible < max_items) {
                            scroll[current_tab]++;
                            if (selected[current_tab] < scroll[current_tab] + max_visible - 1) selected[current_tab]++;
                        }
                    }
                    #endif
                }
                break;
            }
        }
    }

    endwin();
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <ipod_mount_point>\n", argv[0]);
        return 1;
    }

    GError *error = NULL;
    const char *mountpoint = argv[1];

    printf("Welcome to sPod, simple Pod\n");
    printf("Reading iPod database at %s...", mountpoint);

    Itdb_iTunesDB *itdb = itdb_parse(mountpoint, &error);
    if (!itdb) {
        if (error) die(error->message);
        die("\nError while reading the database. Ensure the specified mount point is correct.");
    } else {
        printf(" Done\n");
    }

    run_tui(itdb);

    itdb_free(itdb);
    return 0;
}
