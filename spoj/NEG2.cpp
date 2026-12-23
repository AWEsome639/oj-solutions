#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    if (!(cin >> n)) return 0;

    // 0 is represented as a single "0"
    if (n == 0) {
        cout << 0 << "\n";
        return 0;
    }

    string digits;
    while (n != 0) {
        // C++ truncating division may give a negative remainder,
        // so normalize it into {0, 1}
        long long r = n % 2;
        if (r < 0) r += 2;
        digits.push_back((char)('0' + r));
        // Move to the next position: n = (n - r) / (-2)
        n = (n - r) / (-2);
    }

    reverse(digits.begin(), digits.end());
    cout << digits << "\n";
    return 0;
}
