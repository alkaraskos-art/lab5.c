#include <stdio.h>
#include "obi.h"

int main()
{
    obi_list list;
    list.lt = NULL;
    list.fr = NULL;
    list.n = 0;
    int choice = -1;

    load_OBI(&list, "obi.txt");
    while (choice != 0) {
        printf("\n========== OBI ==========\n");
        printf("1. Display all products\n");
        printf("2. Add product\n");
        printf("3. Delete product\n");
        printf("4. Edit product\n");
        printf("5. Found product\n");
        printf("6. Save\n");
        printf("0. Exit\n");
        printf("\nYour choice: ");
        scanf("%i", &choice);
        printf("\n");

        if (choice == 1) {
            print_OBI(&list);
        } else if (choice == 2) {
            int id, quant;
            float price;
            char name[100], brand[100], category[50];

            printf("Enter id : ");       scanf("%i", &id);
            printf("Enter name : ");     scanf("%99s", name);
            printf("Enter brand : ");    scanf("%99s", brand);
            printf("Enter category : "); scanf("%49s", category);
            printf("Enter price : ");    scanf("%f", &price);
            printf("Enter quantity : "); scanf("%i", &quant);

            add_OBI(&list, id, name, brand, category, price, quant);
        } else if (choice == 3) {
            int index;
            printf("Which number to delete? "); scanf("%i", &index);
            del_OBI(&list, index - 1);
        } else if (choice == 4) {
            edit_OBI(&list);
        } else if (choice == 5) {
            search_OBI(&list);
        } else if (choice == 6) {
            save_OBI(&list, "obi.txt");
            printf("Save successfully.\n");
        }
    }
    free_OBI(&list);
    return 0;
}