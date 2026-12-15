// Лабораторна робота №5. Реалізація циклічних алгоритмів мовою C++
// Завдання 1 - варіант 15 (фігура), Завдання 2 - варіант 7 (ряд), Завдання 3 - варіант 29 (збіжність)
#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <limits>

using namespace std;

// ---------- Завдання 4: функції введення з перевіркою обмежень ----------

// Зчитує рядок з консолі; якщо введення закінчилось (Ctrl+Z / Ctrl+D) - завершує програму
string readLine() {
    string line;
    if (!getline(cin, line)) {
        cout << "\nКінець введення. Exit ..." << endl;
        exit(0);
    }
    return line;
}

// Введення дійсного числа з перевіркою діапазону [lo, hi]
double readDouble(const char* prompt, double lo, double hi) {
    while (true) {
        cout << prompt;
        istringstream iss(readLine());
        double v;
        // число прочитано, після нього лише пробіли (тобто "2.5abc" - помилка) і значення в діапазоні
        if (iss >> v && (iss >> ws).eof() && v >= lo && v <= hi) return v;
        if (lo <= -1e8 && hi >= 1e8)
            cout << "Помилка! Введіть дійсне число" << endl;
        else if (hi >= 1e8)
            cout << "Помилка! Введіть число не менше " << lo << endl;
        else
            cout << "Помилка! Введіть число від " << lo << " до " << hi << endl;
    }
}

// Введення цілого числа з перевіркою діапазону [lo, hi]
int readInt(const char* prompt, int lo, int hi) {
    while (true) {
        cout << prompt;
        istringstream iss(readLine());
        int v;
        if (iss >> v && (iss >> ws).eof() && v >= lo && v <= hi) return v;   // "5.7" - помилка
        if (lo == numeric_limits<int>::min() && hi == numeric_limits<int>::max())
            cout << "Помилка! Введіть ціле число" << endl;
        else
            cout << "Помилка! Введіть ціле число від " << lo << " до " << hi << endl;
    }
}

// ---------- Завдання 1: кількість точок у фігурі (варіант 15, коричневий колір) ----------
// r - радіус кола. Коло з центром (r; r) дотикається до осей координат.
// Коричнева область складається з двох частин:
//  1) чверть кола, що лежить праворуч і вище центра: x >= r, y >= r;
//  2) кутовий трикутник над колом (вершини (0;2r), (r;2r), (r;r)) без частини, що в колі.
bool inFigure15(double x, double y, double r) {
    bool inCircle = (x - r) * (x - r) + (y - r) * (y - r) <= r * r;               // всередині кола
    bool part1 = inCircle && x >= r && y >= r;                                    // чверть кола
    bool part2 = !inCircle && x >= 0 && x <= r && y <= 2 * r && x + y >= 2 * r;   // трикутник над колом
    return part1 || part2;
}

void task1() {
    cout << "\n--- Завдання 1 (варіант 15) ---" << endl;
    // введення
    double r = readDouble("Радіус r (r > 0): ", 1e-9, 1e9);
    int n = readInt("Кількість точок n (n >= 1): ", 1, 1000000);
    int count = 0;                          // лічильник точок у фігурі
    for (int i = 1; i <= n; i++) {          // параметризований цикл: i = 1..n
        cout << "Точка " << i << ":" << endl;
        double x = readDouble("  x = ", -1e9, 1e9);
        double y = readDouble("  y = ", -1e9, 1e9);
        if (inFigure15(x, y, r)) {          // перевірка належності фігурі
            count++;
            cout << "  -> у фігурі" << endl;
        } else {
            cout << "  -> поза фігурою" << endl;
        }
    }
    cout << "Кількість точок у фігурі: " << count << endl;   // виведення
}

// ---------- Завдання 2 (варіант 7) ----------
// S = sum_{k=0..n} (k(k+1) - x^k) / x^(2k+1),  2 <= x <= 5.
// Варіант непарний -> виводимо значення кожного четвертого елемента.
void task2() {
    cout << "\n--- Завдання 2 (варіант 7) ---" << endl;
    // декларація та введення
    double x = readDouble("x (2 <= x <= 5): ", 2, 5);
    int n = readInt("n (натуральне, n >= 1): ", 1, 100000);
    double sum = 0;                                    // ініціалізація суми
    cout << setprecision(10);
    for (int k = 0; k <= n; k++) {                     // цикл k = 0..n
        // (k(k+1) - x^k)/x^(2k+1) = k(k+1)/x^(2k+1) - 1/x^(k+1): так немає переповнення при великих k
        double term = k * (k + 1.0) / pow(x, 2 * k + 1) - 1.0 / pow(x, k + 1.0);
        sum += term;                                   // підрахунок суми
        int number = k + 1;                            // порядковий номер елемента (1, 2, 3, ...)
        if (number % 4 == 0)                           // кожен четвертий елемент
            cout << "Елемент №" << number << " (k=" << k << ") = " << term << endl;
    }
    cout << "Сума = " << sum << endl;                  // виведення
}

// ---------- Завдання 3 (варіант 29): дослідження збіжності ряду ----------
// sum_{n=1..inf} ((x^n + 1) / (x^n + n))^0.5
// Цикл завершується, якщо |u| < e (збіжність) або |u| > g (розбіжність).
void task3() {
    cout << "\n--- Завдання 3 (варіант 29) ---" << endl;
    // введення: x, e (мала величина), g (велика величина), крок виведення M
    double x = readDouble("x: ", -1e3, 1e3);
    double e = readDouble("e (1e-20 ... 1e-2, наприклад 1e-5): ", 1e-20, 1e-2);
    double g = readDouble("g (1e2 ... 1e5, наприклад 100): ", 1e2, 1e5);
    int M = readInt("Крок виведення M (наприклад 100): ", 1, 1000000);

    const long long NMAX = 50000000LL;     // захист від надто довгого циклу
    double u = 0, sum = 0;                 // поточний елемент і наростаюча сума
    long long n = 1;                       // номер елемента
    bool converge = false, diverge = false, undefined = false;
    cout << fixed << setprecision(15);     // 15 знаків після точки

    while (true) {
        double p = pow(x, (double)n);      // x^n
        double ratio = isfinite(p) ? (p + 1) / (p + n) : 1.0;   // при великому x^n відношення -> 1
        if (ratio < 0) {                   // корінь з від'ємного числа - елемент не визначений
            cout << "Елемент n=" << n << " не визначений (підкореневий вираз < 0)" << endl;
            undefined = true;
            break;
        }
        u = sqrt(ratio);                   // n-й елемент ряду
        sum += u;                          // наростаюча сума
        if (n <= 5 || n % M == 0)          // вивід з кроком M (та перші елементи)
            cout << "n=" << n << "  u=" << u << "  S=" << sum << endl;
        if (fabs(u) < e) { converge = true; break; }              // умова збіжності
        if (fabs(u) > g || fabs(sum) > g) { diverge = true; break; } // умова розбіжності
        if (n >= NMAX) break;              // обмеження кількості ітерацій
        n++;
    }
    cout << "Останній n=" << n << ", u=" << u << ", S=" << sum << endl;
    if (converge)       cout << "Ряд збігається: |u| < e" << endl;
    else if (diverge)   cout << "Ряд розбігається: сума/елемент перевищили g" << endl;
    else if (!undefined) cout << "Досягнуто ліміт ітерацій n = " << NMAX << endl;
    cout << "Висновок: при |x|>1 елементи прямують до 1 (необхідна умова збіжності не виконується),\n"
            "при |x|<=1 елементи ~ 1/sqrt(n) (ряд Діріхле з p=1/2) - ряд розбігається." << endl;
}

// ---------- Головна функція: меню ----------
int main() {
    int menu;                              // змінна для номера завдання
    do {                                   // початок циклу
        cout << "\n===== МЕНЮ =====\n"
                "1 - Завдання 1 (фігура)\n"
                "2 - Завдання 2 (ряд)\n"
                "3 - Завдання 3 (збіжність)\n"
                "-1 - Вихід\n";
        menu = readInt("Ваш вибір: ", numeric_limits<int>::min(), numeric_limits<int>::max());
        switch (menu) {
            case 1: task1(); break;        // 1 - завдання 1
            case 2: task2(); break;        // 2 - завдання 2
            case 3: task3(); break;        // 3 - завдання 3
            case -1: cout << "Exit ..." << endl; break;   // -1 - вихід
            default: cout << "Wrong task!" << endl;       // інший номер - повторити
        }
    } while (menu != -1);                  // умова виконання: поки не -1
    return 0;
}
