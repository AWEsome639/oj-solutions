#include <bits/stdc++.h>
using namespace std;

using i128 = __int128_t;

i128 parse(const string& s) {
    i128 x = 0;
    for (char c : s) {
        x = x * 10 + (c - '0');
    }
    return x;
}

string to_string_i128(i128 x) {
    if (x == 0) return "0";
    bool neg = x < 0;
    if (neg) x = -x;
    string s;
    while (x > 0) {
        s.push_back('0' + (int)(x % 10));
        x /= 10;
    }
    if (neg) s.push_back('-');
    reverse(s.begin(), s.end());
    return s;
}

vector<int> rep(i128 x) {
    vector<int> pos;
    int idx = 0;
    while (x != 0) {
        int d = (int)(x & 1); // works for negative two's complement
        if (d == 1) {
            if (idx >= 100) return {}; // impossible
            pos.push_back(idx);
        }
        x = (x - d) / (-2);
        idx++;
        if (idx > 100) break;
    }
    if (idx > 100) return {};
    return pos;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;
        i128 N = parse(s);

        vector<int> a = rep(N);
        vector<int> b = rep(-N);

        if (a.empty()) {
            cout << "No\n";
        } else {
            for (int j = (int)a.size() - 1; j >= 0; --j) {
                if (j != (int)a.size() - 1) cout << ' ';
                cout << a[j];
            }
            cout << '\n';
        }

        if (b.empty()) {
            cout << "No\n";
        } else {
            for (int j = (int)b.size() - 1; j >= 0; --j) {
                if (j != (int)b.size() - 1) cout << ' ';
                cout << b[j];
            }
            cout << '\n';
        }
    }
    return 0;
}
