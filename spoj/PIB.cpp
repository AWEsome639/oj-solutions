#include <bits/stdc++.h>
using namespace std;

struct BigInt {
    vector<int> d; // base 1e9, least significant first
    BigInt() { d.push_back(0); }
    BigInt(long long x) {
        if (x == 0) d.push_back(0);
        while (x > 0) { d.push_back(x % 1000000000); x /= 1000000000; }
    }
    void trim() {
        while (d.size() > 1 && d.back() == 0) d.pop_back();
    }
    void add(const BigInt& o) {
        int carry = 0;
        size_t n = max(d.size(), o.d.size());
        for (size_t i = 0; i < n || carry; ++i) {
            if (i == d.size()) d.push_back(0);
            long long cur = (long long)d[i] + carry;
            if (i < o.d.size()) cur += o.d[i];
            d[i] = cur % 1000000000;
            carry = cur / 1000000000;
        }
        trim();
    }
    void mulSmall(int m) {
        if (m == 0) { d.assign(1, 0); return; }
        long long carry = 0;
        for (size_t i = 0; i < d.size() || carry; ++i) {
            if (i == d.size()) d.push_back(0);
            long long cur = (long long)d[i] * m + carry;
            d[i] = cur % 1000000000;
            carry = cur / 1000000000;
        }
        trim();
    }
    void divSmall(int dv) {
        long long carry = 0;
        for (int i = (int)d.size() - 1; i >= 0; --i) {
            long long cur = (long long)d[i] + carry * 1000000000LL;
            d[i] = cur / dv;
            carry = cur % dv;
        }
        trim();
    }
    string toString() const {
        if (d.size() == 1 && d[0] == 0) return "0";
        string s = to_string(d.back());
        for (int i = (int)d.size() - 2; i >= 0; --i) {
            string t = to_string(d[i]);
            s += string(9 - t.size(), '0') + t;
        }
        return s;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const long double PI = acosl(-1.0L);
    unordered_map<int, BigInt> cache;
    int n;
    while (cin >> n && n != -1) {
        if (cache.find(n) != cache.end()) {
            string s = cache[n].toString();
            if (s.size() <= 50) cout << s << "\n";
            else {
                for (size_t i = 0; i < s.size(); i += 50)
                    cout << s.substr(i, 50) << "\n";
            }
            continue;
        }
        if (n < 4) {
            cache[n] = BigInt(1);
            cout << "1\n";
            continue;
        }
        int maxb = (int)(n / PI);
        BigInt ans(0);
        int a_cur = n, b_cur = 0;
        BigInt cur(1); // C(n,0)=1
        for (int b = 0; b <= maxb; ++b) {
            long double t = n - (long double)b * PI;
            int amax = (int)floor(t);
            // clip amax to >=0
            if (amax < 0) amax = 0;
            // decrease a from a_cur to amax
            while (a_cur > amax) {
                // F(a-1,b) = F(a,b) * a / (a+b)
                cur.mulSmall(a_cur);
                cur.divSmall(a_cur + b_cur);
                --a_cur;
            }
            // increase b if needed
            if (b > b_cur) {
                // F(a,b+1) = F(a,b) * (a+b+1) / (b+1)
                cur.mulSmall(a_cur + b_cur + 1);
                cur.divSmall(b_cur + 1);
                ++b_cur;
            }
            // now cur = C(amax+b, amax)
            BigInt term = cur;
            int limLast1 = (int)floorl(t - 3.0L);
            int limLastPi = (int)floorl(t + PI - 4.0L);
            for (int k = 0; k < 4; ++k) {
                int a = amax - k;
                if (a < 0) break;
                if (a >= 1 && a <= limLast1) {
                    BigInt c1 = term;
                    c1.mulSmall(a);
                    c1.divSmall(a + b);
                    ans.add(c1);
                }
                if (b >= 1 && a <= limLastPi) {
                    BigInt c2 = term;
                    c2.mulSmall(b);
                    c2.divSmall(a + b);
                    ans.add(c2);
                }
                if (k < 3) {
                    term.mulSmall(a);
                    term.divSmall(a + b);
                }
            }
        }
        cache[n] = ans;
        string s = ans.toString();
        if (s.size() <= 50) cout << s << "\n";
        else {
            for (size_t i = 0; i < s.size(); i += 50)
                cout << s.substr(i, 50) << "\n";
        }
    }
    return 0;
}
