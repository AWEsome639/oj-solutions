#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> power3(64);
    power3[0] = "1";

    for (int i = 1; i < 64; ++i) {
        string cur = power3[i - 1];
        int carry = 0;

        for (int j = (int)cur.size() - 1; j >= 0; --j) {
            int value = (cur[j] - '0') * 3 + carry;
            cur[j] = char('0' + value % 10);
            carry = value / 10;
        }

        while (carry > 0) {
            cur.insert(cur.begin(), char('0' + carry % 10));
            carry /= 10;
        }

        power3[i] = cur;
    }

    unsigned long long n;

    while (cin >> n && n != 0) {
        unsigned long long index = n - 1;
        bool first = true;

        cout << "{";

        for (int i = 0; i < 64; ++i) {
            if ((index >> i) & 1ULL) {
                if (first) {
                    cout << " " << power3[i];
                    first = false;
                } else {
                    cout << ", " << power3[i];
                }
            }
        }

        cout << " }\n";
    }

    return 0;
}
