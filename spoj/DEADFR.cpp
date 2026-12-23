#include <bits/stdc++.h>
using namespace std;

static long long gcdll(long long a, long long b) {
    while (b != 0) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    while (cin >> s) {
        if (s == "0") break;

        string digits;
        size_t dot = s.find('.');
        if (dot != string::npos) {
            for (size_t i = dot + 1; i < s.size(); ++i) {
                if (s[i] >= '0' && s[i] <= '9') {
                    digits.push_back(s[i]);
                } else {
                    break;
                }
            }
        }

        int n = (int)digits.size();

        long long pow10[19];
        pow10[0] = 1;
        for (int i = 1; i <= 18; ++i) {
            pow10[i] = pow10[i - 1] * 10;
        }

        long long all = 0;
        for (int i = 0; i < n; ++i) {
            all = all * 10 + (digits[i] - '0');
        }

        long long prefix = 0;
        long long bestNum = 0;
        long long bestDen = LLONG_MAX;

        // Try every possible starting position of the repeating part.
        for (int k = 0; k < n; ++k) {
            if (k > 0) {
                prefix = prefix * 10 + (digits[k - 1] - '0');
            }

            long long num = all - prefix;
            long long den = pow10[n] - pow10[k];

            long long g = gcdll(num, den);
            num /= g;
            den /= g;

            if (den < bestDen) {
                bestDen = den;
                bestNum = num;
            }
        }

        cout << bestNum << '/' << bestDen << '\n';
    }

    return 0;
}
