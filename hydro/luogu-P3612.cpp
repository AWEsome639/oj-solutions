#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    long long n;
    cin >> s >> n;

    long long len = (long long)s.size();

    // Find the shortest doubled string whose length is at least n.
    while (len < n) {
        len <<= 1;
    }

    long long base = (long long)s.size();

    // Trace the position back into the original string.
    while (n > base) {
        long long half = len >> 1;

        if (n > half) {
            if (n == half + 1) {
                n = half;          // Last character rotates to the front.
            } else {
                n = n - half - 1;  // Shift back into the first half.
            }
        }

        len = half;
    }

    cout << s[(size_t)(n - 1)] << '\n';
    return 0;
}
