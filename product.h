#ifndef PRODUCT_H
#define PRODUCT_H

#define MAX_NAME 100
#define MAX_CATEGORY 50
#define MAX_MANUFACTURER 50

typedef struct {
    int id;
    char name[MAX_NAME];
    char category[MAX_CATEGORY];
    float price;
    int quantity;
    char manufacturer[MAX_MANUFACTURER];
} Product;

typedef struct {
    Product *items;
    int count;
    int capacity;
} ProductDB;

void db_init(ProductDB *db);
void db_free(ProductDB *db);
int db_add(ProductDB *db, Product p);
int db_delete(ProductDB *db, int index);
int db_edit(ProductDB *db, int index, Product p);
int db_load(ProductDB *db, const char *filename);
int db_save(ProductDB *db, const char *filename);
void db_print(const ProductDB *db);

#endif
