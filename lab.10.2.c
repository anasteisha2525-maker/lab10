#include <stdio.h>
#include <string.h>

void createFile() {
    FILE *f = fopen("text.txt", "w");

    char text[1000];

    if (f == NULL) {
        printf("Помилка створення файлу!\n");
        return;
    }

    getchar(); //зчитує один із символів

    printf("Введіть текст для файлу:\n");
    fgets(text, sizeof(text), stdin);

    fprintf(f, "%s", text);

    fclose(f);

    printf("Файл text.txt створено!\n");
}

void searchCombination() { //пошук комбінацій
    FILE *f = fopen("text.txt", "r");

    char text[1000];
    char search[100];

    if (f == NULL) {
        printf("Помилка відкриття файлу!\n");
        return;
    }

    fgets(text, sizeof(text), f); //зчитує один рядок тексту з файлового потоку та безпечно зберігає його в символьний масив

    fclose(f);

    getchar();

    printf("Введіть комбінацію символів: ");
    fgets(search, sizeof(search), stdin);

    search[strcspn(search, "\n")] = '\0';

    if (strstr(text, search) != NULL)
        printf("Комбінацію знайдено!\n");
    else
        printf("Не знайдено!\n");
}

void deleteSymbol() {
    FILE *f = fopen("text.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    char ch, del;

    if (f == NULL || temp == NULL) {
        printf("Помилка відкриття файлів!\n");
        return;
    }

    getchar();

    printf("Введіть символ для видалення: ");
    scanf("%c", &del);

    while ((ch = fgetc(f)) != EOF) {

        if (ch != del)
            fputc(ch, temp); 
    }

    fclose(f);
    fclose(temp);

    remove("text.txt");
    rename("temp.txt", "text.txt");

    printf("Символ видалено!\n");
}

void deleteRepeats() {
    FILE *f = fopen("text.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    char text[1000];
    int used[256] = {0};

    if (f == NULL || temp == NULL) {
        printf("Помилка відкриття файлів!\n");
        return;
    }

    fgets(text, sizeof(text), f);

    for (int i = 0; text[i] != '\0'; i++) {

        unsigned char ch = text[i];

        if (used[ch] == 0) {
            fputc(ch, temp);
            used[ch] = 1;
        }
    }

    fclose(f);
    fclose(temp);

    remove("text.txt");
    rename("temp.txt", "text.txt");

    printf("Повтори символів видалено!\n");
}

void showFile() {
    FILE *f = fopen("text.txt", "r");

    char ch;

    if (f == NULL) {
        printf("Файл не знайдено!\n");
        return;
    }

    printf("\nВміст файлу:\n");

    while ((ch = fgetc(f)) != EOF) {
        printf("%c", ch);
    }

    printf("\n");

    fclose(f);
}

int main() {

    int choice;

    do {

        printf("\n===== МЕНЮ =====\n");
        printf("1. Створити файл\n");
        printf("2. Пошук комбінації символів\n");
        printf("3. Видалити символ\n");
        printf("4. Видалити повтори символів\n");
        printf("5. Показати файл\n");
        printf("6. Вихід\n");
        printf("Ваш вибір: ");

        scanf("%d", &choice);

        switch(choice) {

            case 1:
                createFile();
                break;

            case 2:
                searchCombination();
                break;

            case 3:
                deleteSymbol();
                break;

            case 4:
                deleteRepeats();
                break;

            case 5:
                showFile();
                break;

            case 6:
                printf("Програма завершена.\n");
                break;

            default:
                printf("Неправильний вибір!\n");
        }

    } while(choice != 6);

    return 0;
}