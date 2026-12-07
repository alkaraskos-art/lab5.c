#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "obi.h"

void load_OBI(obi_list *list, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return;
    int id, quant;
    float price;
    char name[100], brand[100], category[50];
    while (fscanf(f, "%i %99s %99s %49s %f %i",
                  &id, name, brand, category, &price, &quant) == 6) {
        add_OBI(list, id, name, brand, category, price, quant);
    }
    fclose(f);
}

void save_OBI(obi_list *list, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) { printf("Cannot open file\n"); return; }
    for (obi_item *p = list->fr; p; p = p->next) {
        fprintf(f, "%i %s %s %s %.2f %i\n",
                p->id, p->name, p->brand, p->category, p->price, p->quant);
    }
    fclose(f);
}

void free_OBI(obi_list *list) {
    obi_item *p = list->fr;
    while (p) {
        obi_item *n = p->next;
        free(p);
        p = n;
    }
    list->fr = list->lt = NULL;
    list->n = 0;
}

void add_OBI(obi_list *list, int id, const char *name, const char *brand,
             const char *category, float price, int quant) {
    obi_item *p = malloc(sizeof(obi_item));
    if (!p) return;
    p->id = id;
    strncpy(p->name, name, 99);         p->name[99] = 0;
    strncpy(p->brand, brand, 99);       p->brand[99] = 0;
    strncpy(p->category, category, 49); p->category[49] = 0;
    p->price = price;
    p->quant = quant;
    p->next = NULL;
    p->prev = list->lt;
    if (list->lt) list->lt->next = p;
    else          list->fr = p;
    list->lt = p;
    list->n++;
}

void print_OBI(obi_list *list) {
    if (!list->fr) { printf("List is empty.\n"); return; }
    printf("%-4s %-20s %-15s %-15s %-10s %-6s\n",
           "N", "Name", "Brand", "Category", "Price", "Qty");
    int i = 1;
    for (obi_item *p = list->fr; p; p = p->next, i++) {
        printf("%-4i %-20s %-15s %-15s %-10.2f %-6i\n",
               i, p->name, p->brand, p->category, p->price, p->quant);
    }
}

void del_OBI(obi_list *list, int index) {
    if (index < 0 || index >= list->n) { printf("Invalid index.\n"); return; }
    obi_item *p = list->fr;
    for (int i = 0; i < index && p; i++) p = p->next;
    if (!p) return;
    if (p->prev) p->prev->next = p->next;
    else         list->fr = p->next;
    if (p->next) p->next->prev = p->prev;
    else         list->lt = p->prev;
    free(p);
    list->n--;
    printf("Deleted.\n");
}

void edit_OBI(obi_list *list) {
    int index;
    printf("Which number to edit? "); scanf("%i", &index);
    if (index < 1 || index > list->n) { printf("Invalid.\n"); return; }
    obi_item *p = list->fr;
    for (int i = 0; i < index - 1 && p; i++) p = p->next;
    if (!p) return;

    int id, quant; float price;
    char name[100], brand[100], category[50];
    printf("Enter id : ");       scanf("%i", &id);
    printf("Enter name : ");     scanf("%99s", name);
    printf("Enter brand : ");    scanf("%99s", brand);
    printf("Enter category : "); scanf("%49s", category);
    printf("Enter price : ");    scanf("%f", &price);
    printf("Enter quantity : "); scanf("%i", &quant);

    p->id = id;
    strncpy(p->name, name, 99);         p->name[99] = 0;
    strncpy(p->brand, brand, 99);       p->brand[99] = 0;
    strncpy(p->category, category, 49); p->category[49] = 0;
    p->price = price;
    p->quant = quant;
    printf("Edited.\n");
}

void search_OBI(obi_list *list) {
    int id;
    printf("Enter id to search: "); scanf("%i", &id);
    for (obi_item *p = list->fr; p; p = p->next) {
        if (p->id == id) {
            printf("Found: %i | %s | %s | %s | %.2f | %i\n",
                   p->id, p->name, p->brand, p->category, p->price, p->quant);
            return;
        }
    }
    printf("Not found.\n");
}
