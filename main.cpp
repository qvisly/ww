#include <iostream>
#include <random>
#include <chrono>
#include <cmath>
#include <string>
#include <cstdlib>

using namespace std;

const int N = 100, K = 1000;

int readInt() {
    int x;
    while (!(cin >> x)) {
        if (cin.eof() || cin.bad()) exit(0);
        cin.clear();
        string s;
        getline(cin, s);
        cout << "Введите целое число: ";
    }
    return x;
}

void print(int a[]) {
    for (int i = 0; i < N; i++) {
        cout << a[i] << " ";
        if (i % 10 == 9) cout << endl;
    }
}

void change(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

void bubble(int a[]) {
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - i - 1; j++)
            if (a[j] > a[j + 1]) change(a[j], a[j + 1]);
}

void insertion(int a[]) {
    for (int i = 1; i < N; i++) {
        int x = a[i], j = i - 1;
        while (j >= 0 && a[j] > x) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = x;
    }
}

void selection(int a[]) {
    for (int i = 0; i < N - 1; i++) {
        int k = i;
        for (int j = i + 1; j < N; j++)
            if (a[j] < a[k]) k = j;
        change(a[i], a[k]);
    }
}

void gnome(int a[]) {
    int i = 1;
    while (i < N) {
        if (i == 0 || a[i - 1] <= a[i]) i++;
        else {
            change(a[i - 1], a[i]);
            i--;
        }
    }
}

void quickSort(int a[], int l, int r) {
    int i = l, j = r, x = a[(l + r) / 2];
    while (i <= j) {
        while (a[i] < x) i++;
        while (a[j] > x) j--;
        if (i <= j) {
            change(a[i], a[j]);
            i++;
            j--;
        }
    }
    if (l < j) quickSort(a, l, j);
    if (i < r) quickSort(a, i, r);
}

bool binarySearch(int a[], int x) {
    int l = 0, r = N - 1;
    while (l <= r) {
        int m = (l + r) / 2;
        if (a[m] == x) return true;
        if (a[m] < x) l = m + 1;
        else r = m - 1;
    }
    return false;
}

void makeSorted(int arr[], int s[]) {
    for (int i = 0; i < N; i++) s[i] = arr[i];
    quickSort(s, 0, N - 1);
}

void compareSorts(int arr[], int s[]) {
    string name[] = {"Пузырьковая", "Вставками", "Выбором", "Гномья", "Быстрая"};
    for (int j = 0; j < 5; j++) {
        chrono::steady_clock::duration sum(0);
        for (int n = 0; n < K; n++) {
            // Копируем до замера, чтобы сортировки получили одинаковые данные
            for (int i = 0; i < N; i++) s[i] = arr[i];
            auto t1 = chrono::steady_clock::now();
            switch (j) {
                case 0: bubble(s); break;
                case 1: insertion(s); break;
                case 2: selection(s); break;
                case 3: gnome(s); break;
                case 4: quickSort(s, 0, N - 1); break;
            }
            auto t2 = chrono::steady_clock::now();
            sum += t2 - t1;
        }
        auto us = chrono::duration_cast<chrono::microseconds>(sum).count();
        cout << name[j] << ": " << (double)us / K << " мкс" << endl;
    }
    cout << "Отсортированный массив:" << endl;
    print(s);
}

void printTime(double us) {
    if (us == 0) cout << "< " << 1.0 / K;
    else cout << us / K;
    cout << " мкс" << endl;
}

int main() {
    mt19937 gen(random_device{}());
    uniform_int_distribution<> d(-99, 99);
    int arr[N], s[N];
    bool ready = false;
    cout << "Время в мкс, среднее по " << K << " запускам" << endl;

    while (true) {
        cout << endl << "1 - Создать массив, 2 - Сортировки" << endl;
        cout << "3 - Min и max, 4 - Среднее и индексы" << endl;
        cout << "5 - Сколько меньше a, 6 - Сколько больше b" << endl;
        cout << "7 - Найти число, 8 - Поменять элементы местами" << endl;
        cout << "9 - Индивидуальное задание 1" << endl;
        cout << "Номер пункта (0 - выход): ";
        int k = readInt();
        if (k == 0) break;

        if (k == 1) {
            cout << "1 - случайные числа, 2 - вручную: ";
            int m = readInt();
            if (m == 1) {
                for (int i = 0; i < N; i++) arr[i] = d(gen);
            } else if (m == 2) {
                cout << "Введите 100 целых чисел:" << endl;
                for (int i = 0; i < N; i++) arr[i] = readInt();
            } else continue;
            ready = true;
            cout << "Исходный массив:" << endl;
            print(arr);
            makeSorted(arr, s);
            continue;
        }
        if (!ready) {
            cout << "Сначала создайте массив" << endl;
            continue;
        }

        if (k == 2) {
            compareSorts(arr, s);
        }
        else if (k == 3) {
            int mn = 0, mx = 0;
            auto t1 = chrono::steady_clock::now();
            for (int j = 0; j < K; j++) {
                mn = mx = arr[0];
                for (int i = 1; i < N; i++) {
                    if (arr[i] < mn) mn = arr[i];
                    if (arr[i] > mx) mx = arr[i];
                }
            }
            auto t2 = chrono::steady_clock::now();
            auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
            cout << "Исходный: min = " << mn << ", max = " << mx << endl;
            printTime(us);

            t1 = chrono::steady_clock::now();
            for (int j = 0; j < K; j++) {
                mn = s[0];
                mx = s[N - 1];
            }
            t2 = chrono::steady_clock::now();
            us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
            cout << "Отсортированный: min = " << mn << ", max = " << mx << endl;
            printTime(us);
        }
        else if (k == 4) {
            int avg = round((s[0] + (double)s[N - 1]) / 2);
            int ind[N], cnt = 0;
            auto t1 = chrono::steady_clock::now();
            for (int j = 0; j < K; j++) {
                cnt = 0;
                for (int i = 0; i < N; i++)
                    if (arr[i] == avg) ind[cnt++] = i;
            }
            auto t2 = chrono::steady_clock::now();
            auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
            cout << "Среднее: " << avg << endl << "Индексы с 0: ";
            for (int i = 0; i < cnt; i++) cout << ind[i] << " ";
            if (cnt == 0) cout << "нет";
            cout << endl << "Количество: " << cnt << endl;
            cout << "Время поиска: ";
            printTime(us);
        }
        else if (k == 5) {
            cout << "a = ";
            int a = readInt(), cnt = 0;
            while (cnt < N && s[cnt] < a) cnt++;
            cout << "Меньше a: " << cnt << endl;
        }
        else if (k == 6) {
            cout << "b = ";
            int b = readInt(), cnt = 0;
            while (cnt < N && s[N - 1 - cnt] > b) cnt++;
            cout << "Больше b: " << cnt << endl;
        }
        else if (k == 7) {
            cout << "Какое число найти? ";
            int x = readInt(), cnt = 0;
            auto t1 = chrono::steady_clock::now();
            for (int j = 0; j < K; j++)
                if (binarySearch(s, x)) cnt++;
            auto t2 = chrono::steady_clock::now();
            auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
            cout << "Бинарный поиск: " << (cnt ? "найдено" : "не найдено") << ", ";
            printTime(us);

            cnt = 0;
            t1 = chrono::steady_clock::now();
            for (int j = 0; j < K; j++) {
                for (int i = 0; i < N; i++) {
                    if (s[i] == x) {
                        cnt++;
                        break;
                    }
                }
            }
            t2 = chrono::steady_clock::now();
            us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
            cout << "Линейный поиск: " << (cnt ? "найдено" : "не найдено") << ", ";
            printTime(us);
        }
        else if (k == 8) {
            cout << "Введите два индекса от 0 до 99: ";
            int i = readInt(), j = readInt();
            if (i < 0 || i >= N || j < 0 || j >= N) {
                cout << "Неверные индексы" << endl;
                continue;
            }
            auto t1 = chrono::steady_clock::now();
            for (int n = 0; n < K; n++) change(arr[i], arr[j]);
            auto t2 = chrono::steady_clock::now();
            auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
            // После чётного числа обменов элементы вернулись на свои места
            if (K % 2 == 0) change(arr[i], arr[j]);
            cout << "Время обмена: ";
            printTime(us);
            cout << "Массив после обмена:" << endl;
            print(arr);
        }
        else if (k == 9) {
            cout << "Что прибавить к чётным элементам? ";
            int x = readInt(), cnt = 0;
            for (int i = 0; i < N; i++) {
                if (arr[i] % 2 == 0) arr[i] += x;
                else arr[i] /= 2;
                if (arr[i] % 3 != 0 && arr[i] % 5 != 0 &&
                    arr[i] % 7 != 0 && arr[i] % 9 != 0) cnt++;
            }
            makeSorted(arr, s);
            cout << "Изменённый массив:" << endl;
            print(arr);
            cout << "Не делятся ни на 3, ни на 5, ни на 7, ни на 9: " << cnt << endl;
            for (int m = 3; m <= 9; m += 2) {
                cnt = 0;
                for (int i = 0; i < N; i++)
                    if (arr[i] % m != 0) cnt++;
                cout << "Не делятся на " << m << ": " << cnt << endl;
            }
        }
        else cout << "Нет такого пункта" << endl;
    }
    return 0;
}
