#include <stdio.h>
#include <stdlib.h>
#include "theatre.h"
int main() {
    repertoire r = { NULL, NULL, 0 };
    loadRepertoire(&r, "repertoire.txt");
    int choice = -1;
    while (choice != 0) {
        printf("\n1. print repertoire\n");
        printf("2. add play\n");
        printf("3. delete play\n");
        printf("4. edit play\n");
        printf("5. find by author\n");
        printf("6. find by genre\n");
        printf("7. find by max price\n");
        printf("8. find by duration range\n");
        printf("9. save\n");
        printf("0. exit\n");
        printf("enter number: ");
        scanf("%d", &choice);
        
        if (choice == 1) {
            printRepertoire(&r);
        } else if (choice == 2) {
            int id = r.n > 0 ? r.last->id + 1 : 1;
            char name[100], author[100], genre[100];
            int duration;
            double ticket_price;
            printf("name: ");
            scanf("%s", name);
            printf("author: ");
            scanf("%s", author);
            printf("genre: ");
            scanf("%s", genre);
            printf("duration: ");
            scanf("%d", &duration);
            printf("ticket price: ");
            scanf("%lf", &ticket_price);
            appendRepertoire(&r, id, name, author, genre, duration, ticket_price);
        } else if (choice == 3) {
            printRepertoire(&r);
            int index;
            printf("index to delete: ");
            scanf("%d", &index);
            delPlay(&r, index);
        } else if (choice == 4) {
            printRepertoire(&r);
            int index;
            printf("index to edit: ");
            scanf("%d", &index);
            editPlay(&r, index);
        } else if (choice == 5) {
            char author[100];
            printf("author: ");
            scanf("%s", author);
            findPlaybyauthor(&r, author);
        } else if (choice == 6) {
            char genre[100];
            printf("genre: ");
            scanf("%s", genre);
            findPlaybygenre(&r, genre);
        } else if (choice == 7) {
            double max_price;
            printf("max price: ");
            scanf("%lf", &max_price);
            findPlaybymaxprice(&r, max_price);
        } else if (choice == 8) {
            int min_d, max_d;
            printf("min duration: ");
            scanf("%d", &min_d);
            printf("max duration: ");
            scanf("%d", &max_d);
            findPlaybyduration(&r, min_d, max_d);
        } else if (choice == 9) {
            saveRepertoire(&r, "repertoire.txt");
            printf("saved\n");
        }
    }
    saveRepertoire(&r, "repertoire.txt");
    return 0;
}
