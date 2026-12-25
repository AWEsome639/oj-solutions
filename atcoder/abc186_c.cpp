#include <bits/stdc++.h>
using namespace std;

// Check if x contains digit 7 in base 'base'
bool has_seven(int x, int base) {
    while (x > 0) {
        if (x % base == 7) return true;
        x /= base;
    }
    return false;
}

int main() {
    int N;
    cin >> N;
    int ans = 0;
    for (int i = 1; i <= N; ++i) {
        if (!has_seven(i, 10) && !has_seven(i, 8)) {
            ++ans;
        }
    }
    cout << ans << endl;
    return 0;
}
