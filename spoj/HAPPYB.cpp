#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int d, m;
    while (cin >> d >> m) {
        if (d == 7 && m == 1) {
            cout << "Happy Birthday To Shipu.\n";
        } else if (d == 29 && m == 4) {
            cout << "Happy Birthday To Dipu Sir.\n";
        } else if (d == 30 && m == 5) {
            cout << "Happy Birthday To Fahad vai.\n";
        } else if (d == 21 && m == 6) {
            cout << "Happy Birthday To Sufian.\n";
        } else if (d == 11 && m == 12) {
            cout << "Happy Birthday To Alim.\n";
        } else {
            cout << "This is an ordinary day.\n";
        }
    }

    return 0;
}
