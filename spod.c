#include "spod.h" 

void die(const char *msg) {
    fprintf(stderr, "[ERR]: %s\n", msg);
    exit(EXIT_FAILURE);
}

void execute(const char *action, Itdb_iTunesDB *itdb) {
    if (action == NULL) {
        die("Invalid operation.");
    }


	if (strcmp(action, "info") == 0) {
		info(itdb);
	} else if (strcmp(action, "exit") == 0) {
		printf("Goodbye\n");
        exit(EXIT_SUCCESS);
    } else {
        printf("Invalid operation.\n");
    }
}

char *read_string() {
	//Ssize is extended by the input with the value of the provisional
	size_t size = 16;
    char *str = realloc(NULL, sizeof(*str)*size);	//Size is start size
    int ch;
    size_t len = 0;
    
    if (!str) return str;
    
    while ((ch = getchar()) != '\n' && ch != EOF) {
        str[len++] = ch;
        
        if (len == size){
            str = realloc(str, sizeof(*str) * (size *= 2));
            if(!str) return str;
        }
    }
    
    str[len++] = '\0';
    return realloc(str, sizeof(*str) * len);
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

    printf("%s%*s%s%*s%s%*s%-12s\n", 
           "Artist", w_art - 6, "", 
           "Title",  w_tit - 5, "", 
           "Album",  w_alb - 5, "", 
           "Duration");

    for (GList *l = itdb->tracks; l != NULL; l = l->next) {
        Itdb_Track *t = l->data;
        
        const char *str_art = t->artist ? t->artist : "";
        const char *str_tit = t->title ? t->title : "";
        const char *str_alb = t->album ? t->album : "";

        int len_art = t->artist ? g_utf8_strlen(t->artist, -1) : 0;
        int len_tit = t->title ? g_utf8_strlen(t->title, -1) : 0;
        int len_alb = t->album ? g_utf8_strlen(t->album, -1) : 0;

        int tot_secs = t->tracklen / 1000;
        int mins = tot_secs / 60;
        int secs = tot_secs % 60;

        int len_dur = (mins < 10) ? 4 : 5; 

        printf("%s%*s"
               "%s%*s"
               "%s%*s"
               "%d:%02d%*s\n",
               str_art, w_art - len_art, "",
               str_tit, w_tit - len_tit, "",
               str_alb, w_alb - len_alb, "",
               mins, secs, 12 - len_dur, "");
    }
}

int main(int argc, char *argv[]) {
    if (argc == 1 || argc > 3) {
        fprintf(stderr, "Usage: %s <ipod_mount_point> [operation]\n", argv[0]);
        return 1;
    } 

    GError *error = NULL;
    char *op = NULL;
    const char *mountpoint = argv[1];

    printf("Welcome to sPod, simple Pod\n");
    printf("Reading iPod database at %s...", mountpoint);
    
    /* Reading the iPod's internal database */
    Itdb_iTunesDB *itdb = itdb_parse(mountpoint, &error);
    if (!itdb) {
        if (error) die(error->message);
        die("\nError while reading the database. Ensure the specified mount point is correct.");
    } else {
    	printf(" Done\n");
    }

    if (argc == 2) {
        while(1) {
        	printf("> ");
        	op = read_string();
            execute(op, itdb);
        }
    } else if (argc == 3) {
    	op = argv[2];
        execute(op, itdb);
    }
    
    itdb_free(itdb);
    free(op);

    return 0;
}
