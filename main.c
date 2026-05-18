#include <stdio.h>
#include <stdlib.h>
#include <glib.h>
#include <gpod/itdb.h>
#include <string.h>

void die(const char *msg) {
    fprintf(stderr, "[ERR]: %s\n", msg);
    exit(1);
}


void info(Itdb_iTunesDB *itdb) {
    printf("Info operation selected\n");

    int w_art = 6, w_tit = 5, w_alb = 5; 

    for (GList *l = itdb->tracks; l != NULL; l = l->next) {
        Itdb_Track *t = l->data;
        
        int len_art = t->artist ? g_utf8_strlen(t->artist, -1) : 0;
        int len_tit = t->title ? g_utf8_strlen(t->title, -1) : 0;
        int len_alb = t->album ? g_utf8_strlen(t->album, -1) : 0;

        if (len_art > w_art) w_art = len_art + 3;
        if (len_tit > w_tit) w_tit = len_tit + 3;
        if (len_alb > w_alb) w_alb = len_alb + 3;
    }

	printf("%s%*s%s%*s%s%*s%-12s%-12s\n", 
           "Artist", w_art - 6, "", 
           "Title",  w_tit - 5, "", 
           "Album",  w_alb - 5, "", 
           "Duration", "Play count");

    for (GList *l = itdb->tracks; l != NULL; l = l->next) {
        Itdb_Track *t = l->data;
        
        const char *str_art = t->artist ? t->artist : "";
        const char *str_tit = t->title ? t->title : "";
        const char *str_alb = t->album ? t->album : "";

        int len_art = t->artist ? g_utf8_strlen(t->artist, -1) : 0;
        int len_tit = t->title ? g_utf8_strlen(t->title, -1) : 0;
        int len_alb = t->album ? g_utf8_strlen(t->album, -1) : 0;
        
        printf("%s%*s"
               "%s%*s"
               "%s%*s"
               "%-12d%-12d\n",
               str_art, w_art - len_art, "",
               str_tit, w_tit - len_tit, "",
               str_alb, w_alb - len_alb, "",
               t->tracklen, t->playcount2);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s ipod_mount_point> <operation>\n", argv[0]);
        fprintf(stderr, "Example: %s /media/ipod info\n", argv[0]);
        return 1;
    }

    const char *mountpoint = argv[1];
    const char *op = argv[2];
    GError *error = NULL;

    printf("Reading iPod database at %s...\n", mountpoint);
    
    /* Reading the iPod's internal database */
    Itdb_iTunesDB *itdb = itdb_parse(mountpoint, &error);
    if (!itdb) {
        if (error) die(error->message);
        die("Error while reading the database. Ensure the specified mount point is correct.");
    }

    if (strcmp(op, "info") == 0) {
    	info(itdb);
    } else {
    	die("Invalid operation.");
    }

	/*
    printf("Uploading file: %s...\n", audio_file);
    
    //Creation of new empty record
    Itdb_Track *track = itdb_track_new();
    
    //Copying the track onto the iPod
    if (!itdb_cp_track_to_ipod(track, audio_file, &error)) {
        if (error) die(error->message);
        die("Error while uploading the file.");
    }

    // Adding new track to the database
    itdb_track_add(itdb, track, -1);
    
    // Also adding it to "Master Playlist", otherwise it won't be showed
    Itdb_Playlist *mpl = itdb_playlist_mpl(itdb);
    if (mpl) {
        itdb_playlist_add_track(mpl, track, -1);
    }

    printf("Syncing device...\n");
    
    // Writing the updated database to the iPod
    if (!itdb_write(itdb, &error)) {
        if (error) die(error->message);
        die("Error while sysncing the device");
    }

    itdb_free(itdb);
    printf("Done. New track succesfully uploaded to device.\n");
    */

    return 0;
}
