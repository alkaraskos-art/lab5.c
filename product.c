#include "product.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void ensure_capacity(ProductDB *db, int needed) {
    if (db->capacity >= needed) return;
    int new_cap = db->capacity == 0 ? 4 : db->capacity * 2;
    while (new_cap < needed) new_cap *= 2;
    Product *new_items = realloc(db->items, new_cap * sizeof(Product));
    if (!new_items) {
        fprintf(stderr, "Ошибка выделения памяти\n");
        exit(1);
    }
    db->items = new_items;
    db->capacity = new_cap;
}

void db_init(ProductDB *db) {
    db->items = NULL;
    db->count = 0;
    db->capacity = 0;
}

void db_free(ProductDB *db) {
    free(db->items);
    db->items = NULL;
    db->count = 0;
    db->capacity = 0;
}

int db_add(ProductDB *db, Product p) {
    ensure_capacity(db, db->count + 1);
    db->items[db->count++] = p;
    return 0;
}

int db_delete(ProductDB *db, int index) {
    if (index < 0 || index >= db->count) return -1;
    for (int i = index; i < db->count - 1; i++) {
        db->items[i] = db->items[i + 1];
    }
    db->count--;
    return 0;
}

int db_edit(ProductDB *db, int index, Product p) {
    if (index < 0 || index >= db->count) return -1;
    db->items[index] = p;
    return 0;
}

int db_load(ProductDB *db, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return -1;
    char line[512];
    while (fgets(line, sizeof(line), f)) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        Product p;
        int res = sscanf(line, "%d;%99[^;];%49[^;];%f;%d;%49[^\n]",
                         &p.id, p.name, p.category, &p.price, &p.quantity, p.manufacturer);
        if (res == 6) {
            db_add(db, p);
        } else {
            fprintf(stderr, "Ошибка чтения строки: %s\n", line);
        }
    }
    fclose(f);
    return 0;
}

int db_save(ProductDB *db, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) return -1;
    for (int i = 0; i < db->count; i++) {
        Product *p = &db->items[i];
        fprintf(f, "%d;%s;%s;%.2f;%d;%s\n",
                p->id, p->name, p->category, p->price, p->quantity, p->manufacturer);
    }
    fclose(f);
    return 0;
}

void db_print(const ProductDB *db) {
    if (db->count == 0) {
        printf("База данных пуста.\n");
        return;
    }
    printf("\nСписок товаров:\n");
    printf("%-5s %-5s %-30s %-20s %-10s %-10s %-20s\n",
           "Индекс", "ID", "Название", "Категория", "Цена", "Кол-во", "Производитель");
    for (int i = 0; i < db->count; i++) {
        Product *p = &db->items[i];
        printf("%-5d %-5d %-30s %-20s %-10.2f %-10d %-20s\n",
               i, p->id, p->name, p->category, p->price, p->quantity, p->manufacturer);
    }
}
