#include "product.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
#include <windows.h>
#endif

void read_line(char *buf, int size) {
    if (fgets(buf, size, stdin)) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n')
            buf[len - 1] = '\0';
    } else {
        buf[0] = '\0';
    }
}

Product input_product(void) {
    Product p;
    char buf[256];
    printf("ID: ");
    read_line(buf, sizeof(buf));
    p.id = atoi(buf);
    printf("Название: ");
    read_line(p.name, MAX_NAME);
    printf("Категория: ");
    read_line(p.category, MAX_CATEGORY);
    printf("Цена: ");
    read_line(buf, sizeof(buf));
    p.price = atof(buf);
    printf("Количество: ");
    read_line(buf, sizeof(buf));
    p.quantity = atoi(buf);
    printf("Производитель: ");
    read_line(p.manufacturer, MAX_MANUFACTURER);
    return p;
}

void edit_product(Product *p) {
    char buf[256];
    printf("Текущие данные: ID=%d, Название=%s, Категория=%s, Цена=%.2f, Количество=%d, Производитель=%s\n",
           p->id, p->name, p->category, p->price, p->quantity, p->manufacturer);

    printf("Новое ID (Enter - оставить %d): ", p->id);
    read_line(buf, sizeof(buf));
    if (strlen(buf) > 0) p->id = atoi(buf);

    printf("Новое название (Enter - оставить %s): ", p->name);
    read_line(buf, sizeof(buf));
    if (strlen(buf) > 0) strcpy(p->name, buf);

    printf("Новая категория (Enter - оставить %s): ", p->category);
    read_line(buf, sizeof(buf));
    if (strlen(buf) > 0) strcpy(p->category, buf);

    printf("Новая цена (Enter - оставить %.2f): ", p->price);
    read_line(buf, sizeof(buf));
    if (strlen(buf) > 0) p->price = atof(buf);

    printf("Новое количество (Enter - оставить %d): ", p->quantity);
    read_line(buf, sizeof(buf));
    if (strlen(buf) > 0) p->quantity = atoi(buf);

    printf("Новый производитель (Enter - оставить %s): ", p->manufacturer);
    read_line(buf, sizeof(buf));
    if (strlen(buf) > 0) strcpy(p->manufacturer, buf);
}

void search_products(ProductDB *db) {
    char name_sub[MAX_NAME] = "";
    char cat_sub[MAX_CATEGORY] = "";
    float max_price = 0;
    char line[256];

    printf("Введите подстроку названия (Enter - пропустить): ");
    read_line(name_sub, MAX_NAME);
    printf("Введите подстроку категории (Enter - пропустить): ");
    read_line(cat_sub, MAX_CATEGORY);
    printf("Введите максимальную цену (0 - пропустить): ");
    read_line(line, sizeof(line));
    max_price = atof(line);

    int found = 0;
    printf("\nРезультаты поиска:\n");
    for (int i = 0; i < db->count; i++) {
        Product *p = &db->items[i];
        if (strlen(name_sub) > 0 && strstr(p->name, name_sub) == NULL) continue;
        if (strlen(cat_sub) > 0 && strstr(p->category, cat_sub) == NULL) continue;
        if (max_price > 0 && p->price > max_price) continue;
        printf("Индекс: %d, ID: %d, Название: %s, Категория: %s, Цена: %.2f, Количество: %d, Производитель: %s\n",
               i, p->id, p->name, p->category, p->price, p->quantity, p->manufacturer);
        found = 1;
    }
    if (!found) printf("Ничего не найдено.\n");
}

int main(void) {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    ProductDB db;
    db_init(&db);
    db_load(&db, "products.txt");

    int choice;
    char line[256];

    do {
        printf("\n--- Магазин ОБИ ---\n");
        printf("1. Вывести все товары\n");
        printf("2. Поиск товаров\n");
        printf("3. Добавить товар\n");
        printf("4. Удалить товар\n");
        printf("5. Редактировать товар\n");
        printf("0. Выход (с сохранением)\n");
        printf("Выберите действие: ");
        read_line(line, sizeof(line));
        choice = atoi(line);

        switch (choice) {
            case 1:
                db_print(&db);
                break;
            case 2:
                search_products(&db);
                break;
            case 3: {
                Product p = input_product();
                db_add(&db, p);
                printf("Товар добавлен.\n");
                break;
            }
            case 4: {
                db_print(&db);
                printf("Введите индекс для удаления: ");
                read_line(line, sizeof(line));
                int idx = atoi(line);
                if (db_delete(&db, idx) == 0)
                    printf("Удалено.\n");
                else
                    printf("Ошибка удаления.\n");
                break;
            }
            case 5: {
                db_print(&db);
                printf("Введите индекс для редактирования: ");
                read_line(line, sizeof(line));
                int idx = atoi(line);
                if (idx >= 0 && idx < db.count) {
                    Product p = db.items[idx];
                    edit_product(&p);
                    db_edit(&db, idx, p);
                    printf("Товар отредактирован.\n");
                } else {
                    printf("Неверный индекс.\n");
                }
                break;
            }
            case 0:
                break;
            default:
                printf("Неверный выбор.\n");
        }
    } while (choice != 0);

    db_save(&db, "products.txt");
    db_free(&db);
    return 0;
}
