#include <stdio.h>
#include "phonebook.h"

int main() {
    int choice;
    while (1) {
        printf("\n===== ТЕЛЕФОННЫЙ СПРАВОЧНИК =====\n");
        printf("1. Добавить запись\n");
        printf("2. Вывести все записи\n");
        printf("3. Поиск по кусочку номера телефона\n");
        printf("4. Редактировать запись\n");
        printf("5. Удалить запись\n");
        printf("0. Выход\n");
        printf("Выберите действие: ");

        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода! Введите число\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                add_contact();
                break;
            case 2:
                print_all_contacts();
                break;
            case 3:
                search_contact();
                break;
            case 4:
                edit_contact();
                break;
            case 5:
                delete_contact();
                break;
            case 0:
                printf("Выход из программы\n");
                return 0;
            default:
                printf("Неверный пункт меню. Попробуйте снова\n");
        }
    }
}