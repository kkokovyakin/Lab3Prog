#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Функция, описывающая кривую
double function(double x) {
    return 2 * pow(x, 3) - 2 * pow(x, 2) - 3 * x + 5;
}

// Функция вычисления интеграла методом левых прямоугольников
double LeftRectIntegral(double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0.0;
    
    for (int i = 0; i < n; i++) {
        double x = a + i * h;
        sum += function(x);
    }
    
    return sum * h;
}

// Функция для оценки погрешности методом Рунге
double EstimateError(double a, double b, int n) {
    // Вычисляем интеграл с n разбиениями
    double I_n = LeftRectIntegral(a, b, n);
    // Вычисляем интеграл с 2n разбиениями
    double I_2n = LeftRectIntegral(a, b, 2 * n);
    
    // Оценка погрешности (для метода левых прямоугольников порядок точности = 1)
    return fabs(I_2n - I_n);
}

// Процедура для вычисления площади
void Calculate() {
    double a, b;
    int n;
    
    printf("\n--- Вычисление площади ---\n");
    printf("Введите нижний предел интегрирования: ");
    scanf("%lf", &a);
    printf("Введите верхний предел интегрирования: ");
    scanf("%lf", &b);
    printf("Введите количество разбиений (чем больше, тем точнее): ");
    scanf("%d", &n);
    
    if (a >= b) {
        printf("Ошибка: нижний предел должен быть меньше верхнего!\n");
        return;
    }
    
    if (n <= 0) {
        printf("Ошибка: количество разбиений должно быть положительным!\n");
        return;
    }
    
    double area = LeftRectIntegral(a, b, n);
    double error = EstimateError(a, b, n);
    
    printf("\nРезультаты:\n");
    printf("Площадь фигуры: %.6lf\n", area);
    printf("Оценка погрешности: %.6lf\n", error);
    printf("Относительная погрешность: %.2lf%%\n", (error / fabs(area)) * 100);
}

// Процедура для вывода информации о функции
void ShowInfo() {
    printf("\n--- Информация о функции ---\n");
    printf("Функция: f(x) = 2*x^3 - 2*x^2 - 3*x + 5\n");
    printf("Интеграл от этой функции на заданном интервале [a, b]\n");
    printf("дает площадь фигуры, ограниченной кривой и осью OX\n");
    printf("(в положительной части по оси OY).\n");
    
    // Найдем корни для понимания, где функция положительна
    printf("\nФункция положительна приблизительно при x ∈ (-1.3, 1.0) и x > 1.9\n");
    printf("Рекомендуется выбирать пределы интегрирования из этих интервалов.\n");
}

// Процедура для вывода меню
void ShowMenu() {
    printf("\n===== МЕНЮ =====\n");
    printf("1. Вычислить площадь фигуры\n");
    printf("2. Показать информацию о функции\n");
    printf("3. Выйти\n");
    printf("Выберите пункт: ");
}

int main() {
    int choice;
    
    printf("Программа вычисления площади фигуры,\n");
    printf("ограниченной кривой 2*x^3 - 2*x^2 - 3*x + 5 и осью OX\n");
    printf("(в положительной части по оси OY)\n");
    
    do {
        ShowMenu();
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                Calculate();
                break;
            case 2:
                ShowInfo();
                break;
            case 3:
                printf("\nВыход из программы...\n");
                break;
            default:
                printf("\nОшибка: выберите пункт от 1 до 3!\n");
        }
        
    } while(choice != 3);
    
    return 0;
}