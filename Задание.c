#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EPS 1e-9
#define MAX_FLIGHTS 10

/* Описание структуры «Рейс» (Вариант 22 из работы 18) */
struct Flight {
    char flight_no[20];     /* № Авиарейса */
    int dep_hour;           /* Час вылета */
    int dep_min;            /* Минута вылета */
    int arr_hour;           /* Час прилёта */
    int arr_min;            /* Минута прилёта */
    char destination[50];   /* Направление */
    char aircraft[30];      /* Марка самолёта */
    float distance;         /* Расстояние (км) */
};
typedef struct Flight Flight;

/* ==================== ПРОТОТИПЫ ФУНКЦИЙ ==================== */

/* Прототипы для Задания 1 */
int write_int_to_file(char fname[], char mode[], int val);
int append_double_to_file(char fname[], char mode[], double val);

/* Прототипы для Задания 2 */
double calc_func(double x);
int tabulate_to_file(char fname[], char mode[], double x_start, double x_end, double step);

/* Прототипы для Задания 3 */
int writefile(char* fname, Flight* flights, int size);

int main() {
    /* Переменные для Задания 1 */
    char num_fname[20] = "number.txt";

    /* Переменные для Задания 2 */
    char tab_fname[20] = "temp.txt";
    double x_start, x_end, step;
    int choice, tab_res;

    /* Переменные для Задания 3 */
    char fl_fname[30] = "flights.txt";
    Flight flights[MAX_FLIGHTS];
    int n, i;

    printf("========== ЛАБОРАТОРНАЯ РАБОТА 19 ==========\n\n");

    /* ЗАДАНИЕ 1 */
    printf("--- ЗАДАНИЕ 1 (Работа с number.txt) ---\n");
    if (write_int_to_file(num_fname, "wt", 5) != 0) {
        printf("Ошибка открытия файла %s для записи!\n", num_fname);
        return 1;
    }
    printf("Пункт А: в новый файл %s записано число 5.\n", num_fname);

    if (append_double_to_file(num_fname, "at", 12.56) != 0) {
        printf("Ошибка открытия файла %s для дозаписи!\n", num_fname);
        return 1;
    }
    printf("Пункты Б и В: в файл %s с новой строки добавлено число 12.56.\n\n", num_fname);

    /* ЗАДАНИЕ 2 */
    printf("--- ЗАДАНИЕ 2 (Табулирование в temp.txt) ---\n");
    printf("Введите начало интервала (x_start): ");
    scanf("%lf", &x_start);

    printf("Введите конец интервала (x_end): ");
    scanf("%lf", &x_end);

    printf("Введите шаг табуляции (step > 0): ");
    scanf("%lf", &step);

    if (step <= 0.0 || x_start > x_end) {
        printf("Ошибка: некорректный интервал или шаг табуляции.\n");
        return 1;
    }

    printf("\nВыберите действие для файла %s:\n", tab_fname);
    printf("1) Запись в новый файл\n");
    printf("2) Дозапись в существующий файл\n");
    printf("Ваш выбор (1 или 2): ");
    scanf("%d", &choice);

    if (choice == 1) {
        tab_res = tabulate_to_file(tab_fname, "wt", x_start, x_end, step);
    }
    else if (choice == 2) {
        tab_res = tabulate_to_file(tab_fname, "at", x_start, x_end, step);
    }
    else {
        printf("Ошибка: выбран неверный пункт меню.\n");
        return 1;
    }

    if (tab_res == -1) {
        printf("Ошибка открытия файла %s!\n", tab_fname);
        return 1;
    }
    printf("Табулирование завершено. Записано строк: %d (файл %s).\n\n", tab_res, tab_fname);

    /* ЗАДАНИЕ 3 */
    printf("--- ЗАДАНИЕ 3 (Вариант 22: запись в flights.txt) ---\n");
    printf("Введите количество авиарейсов (от 1 до %d): ", MAX_FLIGHTS);
    scanf("%d", &n);

    if (n < 1 || n > MAX_FLIGHTS) {
        printf("Ошибка: некорректное количество записей.\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("\nВвод данных для рейса %d:\n", i + 1);

        printf("No Авиарейса (без пробелов, например SU-1234): ");
        scanf("%19s", flights[i].flight_no);

        printf("Время вылета (часы и минуты через пробел): ");
        scanf("%d %d", &flights[i].dep_hour, &flights[i].dep_min);

        printf("Время прилета (часы и минуты через пробел): ");
        scanf("%d %d", &flights[i].arr_hour, &flights[i].arr_min);

        printf("Направление (без пробелов, например Москва_Сочи): ");
        scanf("%49s", flights[i].destination);

        printf("Марка самолета (без пробелов, например Airbus_A320): ");
        scanf("%29s", flights[i].aircraft);

        printf("Расстояние (км): ");
        scanf("%f", &flights[i].distance);
    }

    if (writefile(fl_fname, flights, n) == 0) {
        printf("\nОшибка открытия файла %s для записи!\n", fl_fname);
        return 1;
    }

    printf("\nДанные (%d записей) успешно записаны в файл %s.\n", n, fl_fname);

    return 0;
}

/* Задание 1 (А): запись целого числа в файл */
int write_int_to_file(char fname[], char mode[], int val) {
    FILE* out;
    if ((out = fopen(fname, mode)) == NULL) {
        return -1;
    }
    fprintf(out, "%d\n", val);
    fclose(out);
    return 0;
}

/* Задание 1 (Б, В): добавление вещественного числа в файл с новой строки */
int append_double_to_file(char fname[], char mode[], double val) {
    FILE* out;
    if ((out = fopen(fname, mode)) == NULL) {
        return -1;
    }
    fprintf(out, "%.2f\n", val);
    fclose(out);
    return 0;
}

/* Задание 2: вычисление значения функции y = x^2 + 2 * pi * cos(pi * x) */
double calc_func(double x) {
    return x * x + 2.0 * PI * cos(PI * x);
}

/* Задание 2: табулирование функции на [x_start, x_end] с шагом step и запись в файл */
int tabulate_to_file(char fname[], char mode[], double x_start, double x_end, double step) {
    FILE* out;
    double x, y;
    int count = 0;

    if ((out = fopen(fname, mode)) == NULL) {
        return -1;
    }

    fprintf(out, "-----------------------------\n");
    fprintf(out, "|     x      |      y       |\n");
    fprintf(out, "-----------------------------\n");

    for (x = x_start; x <= x_end + EPS; x += step) {
        y = calc_func(x);
        fprintf(out, "| %10.4f | %12.4f |\n", x, y);
        count++;
    }

    fprintf(out, "-----------------------------\n\n");
    fclose(out);

    return count;
}

/* Задание 3: запись массива структур Flight в текстовый файл */
int writefile(char* fname, Flight* flights, int size) {
    FILE* out;
    int i;

    if ((out = fopen(fname, "wt")) == NULL) {
        return 0;
    }

    for (i = 0; i < size; i++) {
        fprintf(out, "Рейс: %s ; Вылет: %02d:%02d ; Прилет: %02d:%02d ; Направление: %s ; Самолет: %s ; Расстояние: %.1f\n",
            flights[i].flight_no,
            flights[i].dep_hour, flights[i].dep_min,
            flights[i].arr_hour, flights[i].arr_min,
            flights[i].destination,
            flights[i].aircraft,
            flights[i].distance);
    }

    fclose(out);
    return 1;
}
