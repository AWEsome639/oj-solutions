#include <bits/stdc++.h>
using namespace std;
struct Big {
    static const int BASE = 1000000000;
    vector<int> d; // little endian base 1e9
    Big(long long x = 0) { if (x == 0) d.push_back(0); while (x > 0) { d.push_back((int)(x % BASE)); x /= BASE; } }
    void mulSmall(int m) {
        long long carry = 0;
        for (size_t i = 0; i < d.size(); ++i) {
            long long cur = (long long)d[i] * m + carry;
            d[i] = (int)(cur % BASE);
            carry = cur / BASE;
        }
        while (carry > 0) { d.push_back((int)(carry % BASE)); carry /= BASE; }
    }
    static Big powSmall(int b, int e) {
        Big r(1);
        for (int i = 0; i < e; ++i) r.mulSmall(b);
        return r;
    }
    static Big sub(Big a, const Big &b) { // assumes a>=b
        long long borrow = 0;
        for (size_t i = 0; i < a.d.size(); ++i) {
            long long cur = (long long)a.d[i] - (i < b.d.size() ? b.d[i] : 0) - borrow;
            if (cur < 0) { cur += BASE; borrow = 1; } else borrow = 0;
            a.d[i] = (int)cur;
        }
        while (a.d.size() > 1 && a.d.back() == 0) a.d.pop_back();
        return a;
    }
    string toString() const {
        string s = to_string(d.back());
        char buf[16];
        for (int i = (int)d.size() - 2; i >= 0; --i) {
            sprintf(buf, "%09d", d[i]);
            s += buf;
        }
        return s;
    }
};
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int n, i;
        scanf("%d %d", &n, &i);
        Big a = Big::powSmall(n, i);
        Big b = Big::powSmall(n - 2, i);
        Big c = Big::sub(a, b);
        out += c.toString();
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
