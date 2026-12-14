#include <stdio.h>
#include <math.h>
#include <locale.h>

float func_z2(int i);

int main() {
    setlocale(LC_ALL, "RU");

    int choice;
    char ch;

    do {
        printf("\n=== МЕНЮ ===\n");
        printf("1 - Задание 1\n");
        printf("2 - Задание 2\n");
        printf("3 - Задание 3 (вариант 6)\n");
        printf("0 - Выход\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода пункта меню.\n");
            do {
                scanf("%c", &ch);
            } while (ch != '\n');
            choice = -1;
            continue;
        }

        if (choice == 1) {
            float A[10];
            float orig[10];
            float temp;
            int input_ok = 1;

            // Ввод массива
            for (int i = 0; i < 10; i++) {
                printf("a[%d] = ", i + 1);
                if (scanf("%f", &temp) != 1) {
                    printf("Ошибка ввода элемента.\n");
                    do {
                        scanf("%c", &ch);
                    } while (ch != '\n');
                    input_ok = 0;
                    break;
                }
                A[i] = temp;
                orig[i] = temp;
            }
            if (!input_ok) continue;

            // Преобразование (пример: удвоение)
            for (int i = 0; i < 10; i++)
                A[i] = A[i] * 2.0f;

            // Вывод таблицы
            printf("\n| индекс | исходное значение | новое значение |\n");
            printf("|--------|-------------------|----------------|\n");
            for (int i = 0; i < 10; i++)
                printf("| %6d | %17.4f | %14.4f |\n", i, orig[i], A[i]);

            // Среднее арифметическое исходного массива
            float sum = 0.0f;
            for (int i = 0; i < 10; i++)
                sum += orig[i];
            printf("\nСреднее арифметическое исходного массива: %.4f\n", sum / 10.0f);

        } else if (choice == 2) {
            float B[100];
            float pos_sum = 0.0f, neg_sum = 0.0f;
            int pos_count = 0, neg_count = 0;

            for (int i = 0; i < 100; i++) {
                B[i] = func_z2(i);
                if (B[i] > 0.0f) {
                    pos_sum += B[i];
                    pos_count++;
                } else if (B[i] < 0.0f) {
                    neg_sum += B[i];
                    neg_count++;
                }
            }

            float pos_avg = 0.0f;
            if (pos_count > 0)
                pos_avg = pos_sum / pos_count;

            printf("\nМассив B; накопленное (+): %.4f, накопленное (-): %.4f; "
                   "кол-во (+): %d, кол-во (-): %d; среднее (+): %.4f\n",
                   pos_sum, neg_sum, pos_count, neg_count, pos_avg);

        } else if (choice == 3) {
            int n;
            printf("Введите количество элементов n: ");
            if (scanf("%d", &n) != 1) {
                printf("Ошибка ввода количества элементов.\n");
                do {
                    scanf("%c", &ch);
                } while (ch != '\n');
                continue;
            }

            if (n <= 0 || n > 1000) {
                printf("Некорректный размер массива.\n");
                continue;
            }

            int arr[1000];
            int input_ok = 1;
            for (int i = 0; i < n; i++) {
                printf("arr[%d] = ", i);
                if (scanf("%d", &arr[i]) != 1) {
                    printf("Ошибка ввода элемента массива.\n");
                    do {
                        scanf("%c", &ch);
                    } while (ch != '\n');
                    input_ok = 0;
                    break;
                }
            }
            if (!input_ok) continue;

            // Поиск 1-го и 2-го отрицательных элементов
            int first_neg = -1;
            int second_neg = -1;

            for (int i = 0; i < n; i++) {
                if (arr[i] < 0) {
                    if (first_neg == -1)
                        first_neg = i;
                    else {
                        second_neg = i;
                        break;
                    }
                }
            }

            if (first_neg == -1 || second_neg == -1) {
                printf("В массиве меньше двух отрицательных элементов.\n");
            } else if (second_neg - first_neg <= 1) {
                printf("Между ними нет других элементов.\n");
            } else {
                int sum = 0;
                int count = 0;
                for (int i = first_neg + 1; i < second_neg; i++) {
                    sum += arr[i];
                    count++;
                }
                double avg = (double)sum / count;
                printf("Среднее значение элементов между индексами %d и %d: %.4f\n",
                       first_neg, second_neg, avg);
            }

        } else if (choice == 0) {
            printf("Выход из программы.\n");
        } else {
            printf("Неверный пункт меню.\n");
        }
    } while (choice != 0);

    return 0;
}

// Вариант 6: y = x^3 - 4x^2 + 2 на [1; 3]
float func_z2(int i) {
    float a = 1.0f;
    float b = 3.0f;
    float x = a + (b - a) * i / 99.0f;
    return x * x * x - 4.0f * x * x + 2.0f;
}
