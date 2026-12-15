#include <stdio.h>
#include "phonebook.h"
#include <string.h>

// Функция для определения длины строки
int my_strlen(const char* str) {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

// Функция для сравнения двух строк
int my_strcmp(const char* str1, const char* str2) {
    int i = 0;
    while (str1[i] == str2[i] && str1[i] != '\0') {
        i++;
    }

    return str1[i] - str2[i];
}

// Функция поиска символа в строке
int my_strcspn(const char* str, const char* symbols) {
    int i = 0;
    int j;
    while (str[i] != '\0') {
        j = 0;
        while (symbols[j] != '\0') {
            if (str[i] == symbols[j]) {
                return i;
            }
            j++;
        }
        i++;
    }

    return i;
}

// Функция для ввода строки без '\n'
void read_line(char* buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[my_strcspn(buffer, "\n")] = '\0';
    }
}

// Функция для красивого вывода
void print_col(const char* str, int width) {
    int real_len = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if ((str[i] & 0xC0) != 0x80) {
            real_len++;
        }
    }
    int diff = my_strlen(str) - real_len;
    printf("%-*s", width + diff, str);
}


// Функция добавления контаката в БД
void add_contact() {
    Contact user;
    printf("\n=====Добавление контакта=====\n");
    printf("Введите фамилию: ");
    read_line(user.surname, MAX_STR);
    printf("Введите адресс: ");
    read_line(user.address, MAX_STR);
    printf("Введите номер телефона: ");
    read_line(user.phone, MAX_STR);

    FILE* file = fopen(DB_FILE, "ab");
    if (file == NULL) {
        printf("\nОшибка при открытии файла для записи контакта!\n");
        return;
    }

    fwrite(&user, sizeof(Contact), 1, file);
    fclose(file);
    printf("\nКонтакт успешно добавлен!\n");
}

// Функция поиска контаката в БД
void search_contact() {
    FILE* file = fopen(DB_FILE, "rb");
    if (file == NULL) {
        printf("\nБаза данных пуста, попробуйте создать контакт!\n");
        return;
    }

    char target_phone[MAX_STR];
    printf("\nВведите телефон для поиска: ");
    read_line(target_phone, MAX_STR);

    Contact user;
    int index = 1, found = 0;

    printf("\n=====Результаты поиска=====\n");
    while (fread(&user, sizeof(Contact), 1, file) == 1) {
        if (strstr(user.phone, target_phone)) {
            printf("№%d | Фамилия: %s | Адресс: %s | Телефон: %s\n",
                index, user.surname, user.address, user.phone);
            found = 1;
        }
        index++;
    }

    if (!found) {
        printf("Контакта с телефоном / его кусочком \"%s\" не существует!\n", target_phone);
    }
    fclose(file);
}

// Функция для вывода всех контактов
void print_all_contacts() {
    FILE* file = fopen(DB_FILE, "rb");
    if (file == NULL) {
        printf("\nБаза данных пуста, попробуйте создать контакт!\n");
        return;
    }

    Contact user;
    int index = 1;
    printf("\n");
    print_col("№", 4);       printf(" | ");
    print_col("Фамилия", 20); printf(" | ");
    print_col("Адрес", 30);   printf(" | ");
    print_col("Телефон", 15); printf("\n");

    printf("-----------------------------------------------------------------------------\n");

    while (fread(&user, sizeof(user), 1, file) == 1) {
        printf("%-4d | ", index++);
        print_col(user.surname, 20); printf(" | ");
        print_col(user.address, 30); printf(" | ");
        print_col(user.phone, 15);   printf("\n");
    }

    if (index == 1) {
        printf("Контактов нет\n");
    }
    fclose(file);
}

// Функция для изменения определённого контакта
void edit_contact() {
    FILE* file = fopen(DB_FILE, "r+b");
    if (file == NULL) {
        printf("\nБаза данных пуста, попробуйте создать контакт!\n");
        return;
    }

    print_all_contacts();

    int num;
    printf("\nВведите номер записи для редактирования (0 - отмена): ");
    if (scanf("%d", &num) != 1 || num <= 0) {
        while (getchar() != '\n');
        fclose(file);
        return;
    }
    while (getchar() != '\n');

    if (fseek(file, (num - 1) * sizeof(Contact), SEEK_SET) != 0) {
        printf("Неверный номер контаката\n");
        fclose(file);
        return;
    }

    Contact user;
    if (fread(&user, sizeof(Contact), 1, file) != 1) {
        printf("Контакт с таким номером не найден\n");
        fclose(file);
        return;
    }

    printf("Текущие данные: %s | %s | %s\n", user.surname, user.address, user.phone);
    printf("Введите новую фамилию: ");
    read_line(user.surname, MAX_STR);
    printf("Введите новый адрес: ");
    read_line(user.address, MAX_STR);
    printf("Введите новый телефон: ");
    read_line(user.phone, MAX_STR);

    fseek(file, (num - 1) * sizeof(Contact), SEEK_SET);
    fwrite(&user, sizeof(Contact), 1, file);
    fclose(file);
    printf("Контакт успешно обновлён\n");
}

// Функция для удаления контакта
void delete_contact() {
    FILE* file = fopen(DB_FILE, "rb");
    if (file == NULL) {
        printf("\nБаза данных пуста, попробуйте создать контакт!\n");
        return;
    }

    print_all_contacts();

    int num;
    printf("\nВведите номер контакта для удаления (0 - отмена): ");
    if (scanf("%d", &num) != 1 || num <= 0) {
        while (getchar() != '\n');
        fclose(file);
        return;
    }
    while (getchar() != '\n');

    FILE* temp = fopen("temp.dat", "wb");
    if (temp == NULL) {
        printf("Ошибка создания временного файла\n");
        fclose(file);
        return;
    }

    Contact user;
    int index = 1, deleted = 0;

    while (fread(&user, sizeof(Contact), 1, file) == 1) {
        if (index != num) {
            fwrite(&user, sizeof(Contact), 1, temp);
        }
        else {
            deleted = 1;
        }
        index++;
    }

    fclose(file);
    fclose(temp);

    if (deleted) {
        remove(DB_FILE);
        rename("temp.dat", DB_FILE);
        printf("Контакт №%d удален\n", num);
    }
    else {
        remove("temp.dat");
        printf("Контакта с таким номером не найден\n");
    }
}