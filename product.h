#ifndef OBI_H
#define OBI_H

typedef struct ObiItem {
    int id;
    char name[100];
    char brand[100];
    char category[50];
    float price;
    int quant;

    struct ObiItem *next;
    struct ObiItem *prev;
} obi_item;

typedef struct {
    obi_item *fr;
    obi_item *lt;
    int n;
} obi_list;

void load_OBI (obi_list *list, const char *filename);
void save_OBI (obi_list *list, const char *filename);
void free_OBI (obi_list *list);
void add_OBI  (obi_list *list, int id, const char *name, const char *brand,
               const char *category, float price, int quant);
void print_OBI(obi_list *list);
void del_OBI  (obi_list *list, int index);
void edit_OBI (obi_list *list);
void search_OBI(obi_list *list);

#endif // OBI_H