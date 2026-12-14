#include <iostream>


void task1() {
    int energy, delta;
    std::cin >> energy >> delta;

    int& service = energy;
    const int& display = energy;

    service += delta;
    std::cout << energy << ' ' << display << '\n';
}

void increase(int x) {
    x += 10;
    std::cout << x << '\n';
}

void task2() {
    int a;
    std::cin >> a;
    int& alias = a;

    increase(alias);
    std::cout << a << '\n';
}

void exchange(int& a, int& b) {
    int tmp = a;
    a = b;
    b = tmp;
}

void task3() {
    int left, right;
    std::cin >> left >> right;

    exchange(left, right);
    std::cout << left << ' ' << right << '\n';
}

void split(int boxes, int capacity, int& full, int& rest) {
    full = boxes / capacity;
    rest = boxes % capacity;
}

void task4() {
    int boxes, capacity;
    std::cin >> boxes >> capacity;
    int full = 0, rest = 0;

    split(boxes, capacity, full, rest);
    std::cout << full << ' ' << rest << '\n';
}


void task5() {
    int readings[5]{};
    for (auto& x : readings) {
        std::cin >> x;
    }
    int delta;
    std::cin >> delta;

    for (auto& x : readings) {
        x += delta;
    }

    int sum = 0;
    for (const auto& x : readings) {
        std::cout << x << ' ';
        sum += x;
    }
    std::cout << '\n' << sum << '\n';
}


void adjust(double& x) { 
    x += 0.5;
}

void task6() {
    double value = 2.5;
    adjust(value);
    std::cout << value << '\n';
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
