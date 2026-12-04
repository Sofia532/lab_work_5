#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "theatre.h"

int lengthRepertoire(repertoire* list) {
    int n = 0;
    play* current = list->first;
    while (current) {
        current = current->next;
        n++;
    }
    return n;
}

play* getPlay(repertoire* list, int index) {
    if (index < 0 || index > list->n - 1) {
        return NULL;
    }

    play* current = list->first;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return current;
}
void delPlay(repertoire* list, int index) {
    if (!list->first) {
        return;
    }
    play* current;
    play* prev = NULL;
    if (index == 0) {
        current = list->first; 
    } else {
        prev = getPlay(list, index - 1);
        current = prev->next;
    }
    if (prev == NULL) {
        list->first = current->next;
    } else {
        prev->next = current->next;
    }
    if (current == list->last) {
        list->last = prev;
    }
    free(current);
    list->n--;
}

void appendRepertoire(repertoire* list, int id, const char* name, const char* author, const char* genre, int duration, double ticket_price) {
    play* new = (play*)calloc(1, sizeof(play));
    new->id = id;
    strcpy(new->name, name);
    strcpy(new->author, author);
    strcpy(new->genre, genre);
    new->duration = duration;
    new->ticket_price = ticket_price;
    new->next = NULL;

    if (!list->first) {
        list->first = new;
        list->last = new;
    } else {
        list->last->next = new;
        list->last = new;
    }
    list->n++;
}

void editPlay(repertoire* list, int index) {
    play* p = getPlay(list, index);
    if (!p) {
        return;
    }
    printf("new name (%s): ", p->name);
    scanf("%s", p->name);
    printf("new author (%s): ", p->author);
    scanf("%s", p->author);
    printf("new genre (%s): ", p->genre);
    scanf("%s", p->genre);
    printf("new duration (%d): ", p->duration);
    scanf("%d", &p->duration);
    printf("new ticket price (%.f): ", p->ticket_price);
    scanf("%lf", &p->ticket_price);
}

void printRepertoire(repertoire* list) {
    play* current = list->first;
    while (current) {
        printf("ID: %d, %s, %s, %s, %d, %.f\n",
            current->id, current->name, current->author,current->genre, current->duration, current->ticket_price);
            current = current->next;
        }
}

void findPlaybyauthor(repertoire* list, const char* author) {
    play* current = list->first;
    while (current) {
        if (strcmp(current->author, author) == 0) {
            printf("ID: %d, %s, %s, %s, %d, %.f\n",
                current->id, current->name, current->author, current->genre, current->duration, current->ticket_price);
            }
            current = current->next;
        }
}

void findPlaybygenre(repertoire* list, const char* genre) {
    play* current = list->first;
    while (current) {
        if (strcmp(current->genre, genre) == 0) {
            printf("ID: %d, %s, %s, %s, %d, %.f\n",
                current->id, current->name, current->author, current->genre, current->duration, current->ticket_price);
            }
            current = current->next;
        }
}

void findPlaybymaxprice(repertoire* list, double max_price) {
    play* current = list->first;
    while (current) {
        if (current->ticket_price <= max_price) {
            printf("ID: %d, %s, %s, %s, %d, %.f\n",
                current->id, current->name, current->author, current->genre, current->duration, current->ticket_price);
            }
            current = current->next;
        }
}

void findPlaybyduration(repertoire* list, int min_d, int max_d) {
    play* current = list->first;
    while (current) {
        if (current->duration >= min_d && current->duration <= max_d) {
            printf("ID: %d, %s, %s, %s, %d, %.f\n",
                current->id, current->name, current->author, current->genre, current->duration, current->ticket_price);
            }
            current = current->next;
        }
}

void saveRepertoire(repertoire* list, const char* filename) {
    FILE* f = fopen(filename, "w");
    if (!f) {
        return;
    }
    play* current = list->first;
    while (current) {
        fprintf(f, "%d %s %s %s %d %.f\n",
            current->id, current->name, current->author, current->genre, current->duration, current->ticket_price);
            current = current->next;
        }
        fclose(f);
}

void loadRepertoire(repertoire* list, const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        return;
    }
    int id, duration;
    char name[100], author[100], genre[100];
    double ticket_price;
    while (fscanf(f, "%d %s %s %s %d %lf",
        &id, name, author, genre, &duration, &ticket_price) == 6) {
            appendRepertoire(list, id, name, author, genre, duration, ticket_price);
        }
        fclose(f);
}