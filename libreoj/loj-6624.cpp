#include <bits/stdc++.h>
using namespace std;

static int dow(int y, int m, int d) {
    static const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    if (m < 3) y--;
    return (y + y / 4 - y / 100 + y / 400 + t[m - 1] + d) % 7;
}

int main() {
    int y;
    if (!(cin >> y)) return 0;
    int cnt = 0;
    for (int d = 1; d <= 14; d++) {
        if (dow(y, 5, d) == 0) {
            cnt++;
            if (cnt == 2) { cout << d << "\n"; return 0; }
        }
    }
    return 0;
}
