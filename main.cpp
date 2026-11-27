
#include <iostream>
#include <cmath>
#include <iomanip>
#include <clocale>
#include <sstream>
#include <string>

using namespace std;

// Функція введення цілого числа
int inputInt(string message, int minValue, int maxValue)
{
    int value;
    string line;
    char extra;

    while (true)
    {
        cout << message;
        getline(cin, line);

        istringstream stream(line);

        if (stream >> value &&
            !(stream >> extra) &&
            value >= minValue &&
            value <= maxValue)
        {
            return value;
        }

        cout << "Помилка! Повторіть введення." << endl;
    }
}

// Функція введення дійсного числа
double inputDouble(string message, bool positive = false)
{
    double value;
    string line;
    char extra;

    while (true)
    {
        cout << message;
        getline(cin, line);

        istringstream stream(line);

        if (stream >> value &&
            !(stream >> extra) &&
            isfinite(value) &&
            (!positive || value > 0))
        {
            return value;
        }

        cout << "Помилка! Повторіть введення." << endl;
    }
}

// Завдання 1. Варіант 29
void task1()
{
    cout << "\nЗавдання 1. Варіант 29" << endl;

    double r = inputDouble(
        "Введіть радіус кола r: ", true);

    int n = inputInt(
        "Введіть кількість точок n: ", 1, 100000);

    int count = 0;

    // Допуск для компенсації похибки округлення
    const double tol = 1e-12;

    for (int i = 1; i <= n; i++)
    {
        cout << "Точка " << i << endl;

        double x = inputDouble("x = ");
        double y = inputDouble("y = ");

        double dx = x / r + 1.0;
        double dy = y / r;

        bool inCircle =
            dx * dx + dy * dy <= 1.0 + tol;

        bool lowerHalf = (y <= 0);

        bool outsideSquare =
            fabs(dx) + fabs(dy) > 1.0 + tol;

        if (inCircle && lowerHalf && outsideSquare)
        {
            count++;
        }
    }

    cout << "Кількість точок у чорній області: "
         << count << endl;
}

// Завдання 2. Варіант 3
void task2()
{
    cout << "\nЗавдання 2. Варіант 3" << endl;

    double x = inputDouble(
        "Введіть дійсне число x: ");

    int n = inputInt(
        "Введіть натуральне число n: ", 1, 100000);

    double sum = 0.0;
    double powerTerm = 1.0;
    double invFactorial = 1.0;
    double element;

    cout << fixed << setprecision(6);

    for (int i = 1; i <= n; i++)
    {
        powerTerm *= x / i;
        invFactorial /= i;

        element = powerTerm - i * invFactorial;
        sum += element;

        if (!isfinite(element) || !isfinite(sum))
        {
            cout << "Переповнення при обчисленні!"
                 << endl;
            return;
        }

        if (i % 4 == 0)
        {
            cout << "Елемент " << i
                 << " = " << element << endl;
        }
    }

    cout << "Сума ряду S = " << sum << endl;
}

// Завдання 3. Варіант 5
void task3()
{
    cout << "\nЗавдання 3. Варіант 5" << endl;

    int n = 1;
    double u = 0.01;
    double sum = u;

    const double eps = 1e-10;
    const double g = 1e3;

    cout << fixed << setprecision(15);

    cout << "Дослідження ряду на збіжність"
         << endl;

    cout << "n = " << n
         << "  u = " << u
         << "  S = " << sum << endl;

    while (fabs(u) >= eps && fabs(u) <= g)
    {
        u *= (3.0 * n - 1) *
             (3.0 * n) *
             (3.0 * n + 1) /
             (100.0 + 2 * n);

        n++;
        sum += u;

        cout << "n = " << n
             << "  u = " << u
             << "  S = " << sum << endl;
    }

    if (fabs(u) > g)
    {
        cout << "Ряд розбіжний." << endl;
    }
    else
    {
        cout << "Досягнуто порога eps." << endl;
    }

    cout << "Кількість елементів: " << n << endl;
    cout << "Часткова сума: " << sum << endl;
}

// Завдання 4. Загальне меню
int main()
{
    setlocale(LC_ALL, "");

    int choice;

    do
    {
        cout << "\n================================"
             << endl;
        cout << "ЛАБОРАТОРНА РОБОТА №5" << endl;
        cout << "Варіанти: 29 - 3 - 5" << endl;
        cout << "================================"
             << endl;

        cout << "1. Завдання 1" << endl;
        cout << "2. Завдання 2" << endl;
        cout << "3. Завдання 3" << endl;
        cout << "0. Вихід" << endl;

        choice = inputInt(
            "Оберіть завдання: ", 0, 3);

        switch (choice)
        {
            case 1:
                task1();
                break;

            case 2:
                task2();
                break;

            case 3:
                task3();
                break;

            case 0:
                cout << "Роботу програми завершено."
                     << endl;
                break;
        }

    } while (choice != 0);

    return 0;
}
