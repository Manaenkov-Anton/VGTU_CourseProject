#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>
#include <stdbool.h>

// --- Прототипы функций ---
double f(double x);
bool isDefined(double x);
double getDouble(const char* message);
void taskValues();
void taskTable();
void taskMinMax();
void taskFindX();
void taskDerivative();

// --- Реализация функций ---

/*
 * Функция вычисления значения f(x) согласно заданию.
 * Вход: x - аргумент функции.
 * Выход: значение функции или NAN, если x не входит в ОДЗ.
 */
double f(double x) {
    // Ветвь 1: x < -1
    if (x < -1) {
        return pow(x, 3) - 2 * x + 5;
    }
    
    // Ветвь 2: -1 <= x < 1
    // Особенность: точка x = 0 исключена (деление на ноль)
    if (x >= -1 && x < 1) {
        if (fabs(x) < 1e-9) { // Проверка на 0 с учетом погрешности double
            return NAN; // Значение не определено
        }
        return (exp(x) - exp(-x)) / (2 * x);
    }
    
    // Ветвь 3: x >= 1 (Ряд Тейлора для косинуса, согласно формуле)
    // 1 - x^2/2! + x^4/4! - x^6/6! + x^8/8!
    if (x >= 1) {
        double term2 = (x * x) / 2.0;
        double term4 = (pow(x, 4)) / 24.0;
        double term6 = (pow(x, 6)) / 720.0;
        double term8 = (pow(x, 8)) / 40320.0;
        return 1.0 - term2 + term4 - term6 + term8;
    }

    return 0.0; // Недостижимый код, но нужен для компилятора
}

/*
 * Проверка принадлежности x области определения функции.
 */
bool isDefined(double x) {
    if (x >= -1 && x < 1 && fabs(x) < 1e-9) {
        return false;
    }
    return true;
}

/*
 * Безопасный ввод вещественного числа с проверкой.
 */
double getDouble(const char* message) {
    double value;
    int result;
    char buffer[100];

    do {
        printf("%s", message);
        result = scanf("%lf", &value);
        
        // Очистка буфера ввода
        fgets(buffer, sizeof(buffer), stdin);

        if (result != 1) {
            printf("Ошибка: введите корректное число!\n");
        }
    } while (result != 1);

    return value;
}

// 1. Вычисление значения в точке
void taskValues() {
    printf("\n--- Вычисление значения f(x) ---\n");
    double x = getDouble("Введите x: ");
    
    if (isDefined(x)) {
        printf("f(%.4f) = %.4f\n", x, f(x));
    } else {
        printf("f(%.4f) не определена (точка разрыва)\n", x);
    }
}

// 2. Табуляция функции
void taskTable() {
    printf("\n--- Табулирование функции ---\n");
    double a = getDouble("Введите начало интервала a: ");
    double b = getDouble("Введите конец интервала b: ");
    double h = getDouble("Введите шаг h: ");

    if (h <= 0 || a > b) {
        printf("Ошибка: неверные границы или шаг.\n");
        return;
    }

    printf("\n|   x   |   f(x)   |\n");
    printf("|-------|----------|\n");
    
    for (double x = a; x <= b + h / 2; x += h) {
        if (isDefined(x)) {
            printf("| %5.2f | %8.4f |\n", x, f(x));
        } else {
            printf("| %5.2f |   undef  |\n", x);
        }
    }
}

// 3. Поиск минимума и максимума
void taskMinMax() {
    printf("\n--- Поиск Min/Max ---\n");
    double a = getDouble("Введите a: ");
    double b = getDouble("Введите b: ");
    
    if (a >= b) {
        printf("Ошибка: a должно быть меньше b.\n");
        return;
    }

    double minVal = 1e9, maxVal = -1e9;
    double xMin = a, xMax = a;
    double h = 0.01; // Шаг сканирования
    bool found = false;

    for (double x = a; x <= b; x += h) {
        if (isDefined(x)) {
            double y = f(x);
            if (!found) { // Инициализация первыми найденными значениями
                minVal = maxVal = y;
                xMin = xMax = x;
                found = true;
            } else {
                if (y < minVal) { minVal = y; xMin = x; }
                if (y > maxVal) { maxVal = y; xMax = x; }
            }
        }
    }

    if (found) {
        printf("Min: f(%.2f) = %.4f\n", xMin, minVal);
        printf("Max: f(%.2f) = %.4f\n", xMax, maxVal);
    } else {
        printf("На заданном интервале функция не определена.\n");
    }
}

// 4. Поиск аргумента x по значению y
void taskFindX() {
    printf("\n--- Поиск x по значению f(x) ---\n");
    double targetY = getDouble("Введите искомое значение Y: ");
    double epsilon = getDouble("Введите точность (например, 0.1): ");
    
    double a = -5.0, b = 5.0; // Область поиска
    double h = 0.01;
    bool found = false;

    printf("Найденные значения x:\n");
    for (double x = a; x <= b; x += h) {
        if (isDefined(x)) {
            if (fabs(f(x) - targetY) < epsilon) {
                printf("x ~= %.2f (f(x) = %.4f)\n", x, f(x));
                found = true;
            }
        }
    }
    if (!found) printf("Значений не найдено на интервале [-5; 5].\n");
}

// 5. Численная производная
void taskDerivative() {
    printf("\n--- Производная f'(x) в точке ---\n");
    double x = getDouble("Введите x: ");
    double h = 1e-5; // Малое приращение

    if (isDefined(x) && isDefined(x + h) && isDefined(x - h)) {
        // Формула центральной разности
        double deriv = (f(x + h) - f(x - h)) / (2 * h);
        printf("f'(%.2f) ~= %.4f\n", x, deriv);
    } else {
        printf("Невозможно вычислить производную (разрыв или граница ОДЗ).\n");
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    int choice;

    do {
        printf("\n=== МЕНЮ КУРСОВОГО ПРОЕКТА ===\n");
        printf("1. Значение f(x) в точке\n");
        printf("2. Таблица значений на интервале\n");
        printf("3. Поиск Min/Max на отрезке\n");
        printf("4. Поиск x по значению y\n");
        printf("5. Производная f'(x)\n");
        printf("0. Выход\n");
        printf("==============================\n");
        
        choice = (int)getDouble("Выберите действие: ");

        switch (choice) {
            case 1: taskValues(); break;
            case 2: taskTable(); break;
            case 3: taskMinMax(); break;
            case 4: taskFindX(); break;
            case 5: taskDerivative(); break;
            case 0: printf("Выход из программы...\n"); break;
            default: printf("Неверный пункт меню. Повторите ввод.\n");
        }
    } while (choice != 0);

    return 0;
}
