#include<bits/stdc++.h>
using namespace std;
string a;
int positive;
vector<int> integer;
void print_with_zero(int a) {
    for (int i = 8, r1 = 10; i >= 0; i--, r1 *= 10) {
        if (a / r1 == 0) {
            for (int o = 0; o < i; o++) {
                std::cout << '0';
            }
            break;
        }
    }
    std::cout << a;
}
void print() {
    if (!positive) {
        std::cout << '-';
    }
    int j = static_cast<int>(integer.size());
    std::cout << integer[j - 1];
    for (int o = j - 2; o >= 0; o--) {
        print_with_zero(integer[o]);
    }
}
int main() {
    cin >> a;
    if (a[0] != '+' && a[0] != '-') {
        positive = 1;
        int j = a.size();
        int p = j / 9;
        if (j % 9 == 0) {
            integer.resize(p);
        } else {
            integer.resize(p + 1);
            integer[p] = stoi(a.substr(0, j % 9));
        }
        for (int o = 0; o < p; o++) {
            integer[o] = stoi(a.substr(j - 9 - o * 9, 9 ));
        }


    } else {
        if (a[0] == '-') {
            positive = 0;
        } else {
            positive = 1;
        }
        int j = a.size();
        int p = (j - 1) / 9;
        if (j % 9 == 1) {
            integer.resize(p);
        } else {
            integer.resize(p + 1);
            integer[p] = stoi(a.substr(1, j % 9 - 1 ));
        }
        for (int o = 0; o < p; o++) {
            integer[o] = stoi(a.substr(j - 9 - o * 9,  9  ));
        }
    }
    print();
    return 0;
}
