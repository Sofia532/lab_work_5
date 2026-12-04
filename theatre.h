#ifndef THEATRE_H
#define THEATRE_H
typedef struct play {
    int id;
    char name[100];
    char author[100];
    char genre[100];
    int duration;
    double ticket_price;
    struct play* next;
} play;

typedef struct repertoire {
    play* first;
    play* last;
    int n;
} repertoire;

int lengthRepertoire(repertoire* list);
play* getPlay(repertoire* list, int index);

void appendRepertoire(repertoire* list, int id, const char* name, const char* author, const char* genre,int duration, double ticket_price);
void delPlay(repertoire* list, int index);
void editPlay(repertoire* list, int index);
void printRepertoire(repertoire* list);
void findPlaybyauthor(repertoire* list, const char* author);
void findPlaybygenre(repertoire* list, const char* genre);
void findPlaybymaxprice(repertoire* list, double max_price);
void findPlaybyduration(repertoire* list, int min_d, int max_d);
void saveRepertoire(repertoire* list, const char* filename);
void loadRepertoire(repertoire* list, const char* filename);

#endif