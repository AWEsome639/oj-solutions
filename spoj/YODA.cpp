#include <bits/stdc++.h>
using namespace std;

struct BigInt {
    static const uint32_t BASE = 1000000000;
    vector<uint32_t> d;
    BigInt() : d(1, 0) {}
    BigInt(uint64_t x) {
        while (x) { d.push_back(x % BASE); x /= BASE; }
        if (d.empty()) d.push_back(0);
    }
    void mulSmall(uint32_t m) {
        uint64_t carry = 0;
        for (size_t i = 0; i < d.size(); ++i) {
            uint64_t cur = (uint64_t)d[i] * m + carry;
            d[i] = (uint32_t)(cur % BASE);
            carry = cur / BASE;
        }
        while (carry) { d.push_back((uint32_t)(carry % BASE)); carry /= BASE; }
    }
    void divSmall(uint32_t m) {
        uint64_t rem = 0;
        for (size_t i = d.size(); i-- > 0; ) {
            uint64_t cur = rem * BASE + d[i];
            d[i] = (uint32_t)(cur / m);
            rem = cur % m;
        }
        while (d.size() > 1 && d.back() == 0) d.pop_back();
    }
    string toString() const {
        string s;
        for (size_t i = d.size(); i-- > 0; ) {
            if (i == d.size() - 1) s += to_string(d[i]);
            else {
                string t = to_string(d[i]);
                s += string(9 - t.size(), '0') + t;
            }
        }
        return s;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    while (getline(cin, line)) {
        int cnt[26] = {0};
        for (char ch : line) {
            if (ch >= 'A' && ch <= 'Z') cnt[ch - 'A']++;
            else if (ch >= 'a' && ch <= 'z') cnt[ch - 'a']++;
        }
        int odd = 0;
        for (int i = 0; i < 26; ++i) if (cnt[i] & 1) odd++;
        if (odd > 1) {
            cout << "0\n";
            continue;
        }
        int total = 0;
        for (int i = 0; i < 26; ++i) total += cnt[i];
        int H = total / 2;
        int h[26];
        for (int i = 0; i < 26; ++i) h[i] = cnt[i] / 2;
        BigInt res(1);
        int rem = H;
        for (int i = 0; i < 26; ++i) {
            int k = h[i];
            if (k > 0) {
                for (int t = 1; t <= k; ++t) {
                    res.mulSmall((uint32_t)(rem - k + t));
                    res.divSmall((uint32_t)t);
                }
                rem -= k;
            }
        }
        cout << res.toString() << "\n";
    }
    return 0;
}
