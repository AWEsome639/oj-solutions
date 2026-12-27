#include <bits/stdc++.h>
using namespace std;

// Names in order, 0-based index
const string names[6] = {"Anjan", "Sufian", "Alim", "Shipu", "Sohel", "Sumon"};

int main() {
    int n, kase = 1;
    while (cin >> n && n != 0) {
        // n-1 because day 1 is index 0
        cout << "Case " << kase++ << ": " << names[(n - 1) % 6] << endl;
    }
    return 0;
}
