#include <iostream>

void task1() {
    int light, delta;
    std::cin >> light >> delta;

    int& control = light;
    const int& display = light;

    std::cout << light << ' ' << display << '\n';
    control += delta;
    std::cout << light << ' ' << display << '\n';
}

void splitCharge(int total, int& first, int& second) {
    first = total / 2;
    second = total - first;
}

void task2() {
    int total;
    std::cin >> total;
    int first = 0, second = 0;

    splitCharge(total, first, second);
    std::cout << total << ' ' << first << ' ' << second << '\n';
}


void task3() {
    int a, b, mode, delta;
    std::cin >> a >> b >> mode >> delta;

    int* p = nullptr;
    if (mode == 1) {
        p = &a;
    }
    else if (mode == 2) {
        p = &b;
    }

    if (p != nullptr) {
        *p += delta;
    }
    else {
        std::cout << "Invalid\n";
    }

    std::cout << a << ' ' << b << '\n';
}


void task4() {
    int a, b, delta;
    std::cin >> a >> b >> delta;

    const int limit = 100;

    const int* reader = &a;            // чтение, адрес можно менять
    int* const fixed = &a;             // запись, адрес фиксирован
    const int* const locked = &limit;  // только чтение

    *fixed += delta;
    std::cout << *reader << ' ' << *locked << '\n';

    reader = &b;
    std::cout << *reader << ' ' << *fixed << '\n';
}


void task5() {
    int readings[5]{};
    for (int i = 0; i < 5; ++i) {
        std::cin >> readings[i];
    }
    int pos, value;
    std::cin >> pos >> value;

    int* p = readings;
    if (pos >= 1 && pos <= 5) {
        p = &readings[pos - 1];
        *p = value;
    }
    else {
        std::cout << "Invalid\n";
    }

    for (int i = 0; i < 5; ++i) {
        std::cout << readings[i] << ' ';
    }
    std::cout << '\n';
}


void task6() {
    int data[5]{};
    for (int i = 0; i < 5; ++i) {
        std::cin >> data[i];
    }
    int delta;
    std::cin >> delta;

    for (auto& x : data) {
        x += delta;
    }
    for (int i = 0; i < 5; ++i) {
        std::cout << data[i] << ' ';
    }
    std::cout << '\n';

    int sum = 0;
    int maximum = data[0];
    for (int i = 0; i < 5; ++i) {
        const int* p = &data[i];
        sum += *p;
        if (*p > maximum) {
            maximum = *p;
        }
    }
    std::cout << sum << ' ' << maximum << '\n';
}


int main() {
    int task;
    std::cin >> task;

    switch (task) {
    case 1: task1(); break;
    case 2: task2(); break;
    case 3: task3(); break;
    case 4: task4(); break;
    case 5: task5(); break;
    case 6: task6(); break;
    default: std::cout << "Неизвестный номер задания\n";
    }
}
