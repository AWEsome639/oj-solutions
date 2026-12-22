#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    int rows = 2 * n - 1;
    for (int i = 0; i < rows; ++i) {
        int lead = 2 * abs(n - 1 - i);
        for (int j = 0; j < lead; ++j) cout << ' ';
        if (i == 0 || i == rows - 1) {
            cout << "*\n";
        } else {
            cout << '*';
            int inner = 4 * min(i, rows - 1 - i) - 1;
            for (int j = 0; j < inner; ++j) cout << ' ';
            cout << "*\n";
        }
    }
    return 0;
}