#include <stdio.h>
#include <stdlib.h>

void createInputFile() {
    FILE *file = fopen("numbers.txt", "w");

    int n, num;

    if (file == NULL) {
        printf("Помилка створення файлу!\n");
        return;
    }

    printf("Скільки чисел записати у файл? ");
    scanf("%d", &n);

    printf("Введіть числа:\n");

    for (int i = 0; i < n; i++) {
        scanf("%d", &num);
        fprintf(file, "%d ", num);
    }

    fclose(file);

    printf("Файл numbers.txt створено!\n");
}

void processFile() {
    FILE *in = fopen("numbers.txt", "r");
    FILE *out = fopen("result_numbers.txt", "w");

    int x;

    if (in == NULL || out == NULL) {
        printf("Помилка відкриття файлів!\n");
        return;
    }

    while (fscanf(in, "%d", &x) == 1) {

        if (x < 0)
            x = abs(x);

        if (x % 2 == 0)
            x = x * 2;
        else
            x = x + 1;

        fprintf(out, "%d ", x);
    }

    fclose(in);
    fclose(out);

    printf("Готово! Перевір result_numbers.txt\n");
}

int main() {
    int choice;

    do {
        printf("\n===== МЕНЮ (ЧИСЛА) =====\n");
        printf("1. Створити файл\n");
        printf("2. Обробити файл\n");
        printf("3. Вихід\n");
        printf("Ваш вибір: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                createInputFile();
                break;

            case 2:
                processFile();
                break;

            case 3:
                printf("Програма завершена.\n");
                break;

            default:
                printf("Неправильний вибір!\n");
        }

    } while (choice != 3);

    return 0;
}