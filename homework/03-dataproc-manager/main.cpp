#include <iostream>

using Operation = int (*)(int);
using Predicate = bool (*)(int);

int increase(int x) { return x + 5; }
int negate(int x) { return -x; }
int absolute(int x) { return (x < 0) ? -x : x; }

bool isEven(int x) { return x % 2 == 0; }
bool isPositive(int x) { return x > 0; }
bool isNegative(int x) { return x < 0; }

Operation selectOperation(int mode) {
    Operation ops[3] = { increase, negate, absolute };
    if (mode < 1 || mode > 3) return nullptr;
    return ops[mode - 1];
}

Predicate selectPredicate(int mode) {
    Predicate preds[3] = { isEven, isPositive, isNegative };
    if (mode < 1 || mode > 3) return nullptr;
    return preds[mode - 1];
}

void transform(int* data, int n, Operation op) {
    int* p = data;
    for (int i = 0; i < n; i++) {
        *p = op(*p);
        p++;
    }
}

int count(const int* data, int n, Predicate pred) {
    int result = 0;
    const int* p = data;
    for (int i = 0; i < n; i++) {
        if (pred(*p)) result++;
        p++;
    }
    return result;
}

void statistics(const int* data, int n, int& sum, int& minimum, int& maximum) {
    sum = 0;
    minimum = data[0];
    maximum = data[0];
    const int* p = data;
    for (int i = 0; i < n; i++) {
        sum += *p;
        if (*p < minimum) minimum = *p;
        if (*p > maximum) maximum = *p;
        p++;
    }
}

void show(const int* data, int n) {
    for (int i = 0; i < n; i++) {
        if (i > 0) std::cout << ' ';
        std::cout << data[i];
    }
    std::cout << '\n';
}

void swapValues(int& a, int& b) {
    int t = a;
    a = b;
    b = t;
}

int main() {
    int data[20]{};
    int n;
    std::cin >> n;
    for (int i = 0; i < n; i++) std::cin >> data[i];

    int q;
    std::cin >> q;

    for (int i = 0; i < q; i++) {
        int cmd;
        std::cin >> cmd;

        if (cmd == 1) {
            int pos, value;
            std::cin >> pos >> value;
            if (pos < 1 || pos > n) {
                std::cout << "Invalid\n";
            }
            else {
                *(data + (pos - 1)) = value;
                std::cout << "OK\n";
            }
        }
        else if (cmd == 2) {
            int mode;
            std::cin >> mode;
            Operation op = selectOperation(mode);
            if (!op) {
                std::cout << "Invalid\n";
            }
            else {
                transform(data, n, op);
                show(data, n);
            }
        }
        else if (cmd == 3) {
            int mode;
            std::cin >> mode;
            Predicate pred = selectPredicate(mode);
            if (!pred) {
                std::cout << "Invalid\n";
            }
            else {
                std::cout << count(data, n, pred) << '\n';
            }
        }
        else if (cmd == 4) {
            int sum, minimum, maximum;
            statistics(data, n, sum, minimum, maximum);
            std::cout << sum << ' ' << minimum << ' ' << maximum << '\n';
        }
        else if (cmd == 5) {
            show(data, n);
        }
        else if (cmd == 6) {
            int pos1, pos2;
            std::cin >> pos1 >> pos2;
            if (pos1 < 1 || pos1 > n || pos2 < 1 || pos2 > n) {
                std::cout << "Invalid\n";
            }
            else {
                swapValues(data[pos1 - 1], data[pos2 - 1]);
                std::cout << "OK\n";
            }
        }
        else {
            std::cout << "Invalid\n";
        }
    }

    return 0;
}
