#include <bits/stdc++.h>
using namespace std;

static const unsigned int BASE = 1000000000u;

struct Big {
    int sign;
    vector<unsigned int> a;

    Big() : sign(0) {}
    Big(long long v) { set(v); }

    void set(long long v) {
        sign = 0;
        a.clear();
        if (v == 0) return;

        unsigned long long x;
        if (v < 0) {
            sign = -1;
            x = (unsigned long long)(-(v + 1)) + 1ULL;
        } else {
            sign = 1;
            x = (unsigned long long)v;
        }

        while (x) {
            a.push_back((unsigned int)(x % BASE));
            x /= BASE;
        }
    }
};

static int cmpMag(const Big &x, const Big &y) {
    if (x.a.size() != y.a.size())
        return x.a.size() < y.a.size() ? -1 : 1;

    for (int i = (int)x.a.size() - 1; i >= 0; --i) {
        if (x.a[i] != y.a[i])
            return x.a[i] < y.a[i] ? -1 : 1;
    }
    return 0;
}

static Big addBig(const Big &x, const Big &y) {
    if (x.sign == 0) return y;
    if (y.sign == 0) return x;

    if (x.sign == y.sign) {
        Big z;
        z.sign = x.sign;
        size_t n = max(x.a.size(), y.a.size());
        z.a.assign(n, 0);

        unsigned long long carry = 0;
        for (size_t i = 0; i < n; ++i) {
            unsigned long long cur = carry;
            if (i < x.a.size()) cur += x.a[i];
            if (i < y.a.size()) cur += y.a[i];
            z.a[i] = (unsigned int)(cur % BASE);
            carry = cur / BASE;
        }

        if (carry) z.a.push_back((unsigned int)carry);
        return z;
    }

    int cmp = cmpMag(x, y);
    if (cmp == 0) return Big(0);

    const Big *p = &x;
    const Big *q = &y;
    int s;

    if (cmp > 0) {
        p = &x;
        q = &y;
        s = x.sign;
    } else {
        p = &y;
        q = &x;
        s = y.sign;
    }

    Big z;
    z.sign = s;
    z.a.resize(p->a.size());

    long long borrow = 0;
    for (size_t i = 0; i < p->a.size(); ++i) {
        long long cur = (long long)p->a[i] - borrow;
        if (i < q->a.size()) cur -= (long long)q->a[i];

        if (cur < 0) {
            cur += (long long)BASE;
            borrow = 1;
        } else {
            borrow = 0;
        }

        z.a[i] = (unsigned int)cur;
    }

    while (z.a.size() > 1 && z.a.back() == 0) z.a.pop_back();
    return z;
}

static Big mulSmall(const Big &x, long long m) {
    if (x.sign == 0 || m == 0) return Big(0);

    Big z;
    z.sign = x.sign * (m < 0 ? -1 : 1);

    unsigned long long um;
    if (m < 0) um = (unsigned long long)(-(m + 1)) + 1ULL;
    else um = (unsigned long long)m;

    z.a.resize(x.a.size());

    unsigned long long carry = 0;
    for (size_t i = 0; i < x.a.size(); ++i) {
        unsigned long long cur = (unsigned long long)x.a[i] * um + carry;
        z.a[i] = (unsigned int)(cur % BASE);
        carry = cur / BASE;
    }

    while (carry) {
        z.a.push_back((unsigned int)(carry % BASE));
        carry /= BASE;
    }

    while (z.a.size() > 1 && z.a.back() == 0) z.a.pop_back();
    return z;
}

static Big evalPoly(const vector<long long> &p, long long b) {
    Big r(0);

    for (int i = (int)p.size() - 1; i >= 0; --i) {
        r = mulSmall(r, b);
        r = addBig(r, Big(p[i]));
    }

    return r;
}

static vector<long long> addPoly(const vector<long long> &a, const vector<long long> &b) {
    size_t n = max(a.size(), b.size());
    vector<long long> c(n, 0);

    for (size_t i = 0; i < a.size(); ++i) c[i] += a[i];
    for (size_t i = 0; i < b.size(); ++i) c[i] += b[i];

    return c;
}

static vector<long long> mulPoly(const vector<long long> &a, const vector<long long> &b) {
    vector<long long> c(a.size() + b.size() - 1, 0);

    for (size_t i = 0; i < a.size(); ++i) {
        for (size_t j = 0; j < b.size(); ++j) {
            c[i + j] += a[i] * b[j];
        }
    }

    return c;
}

static vector<long long> parseFactor(const string &s, int &pos) {
    int start = pos;

    while (pos < (int)s.size() && isdigit((unsigned char)s[pos])) {
        ++pos;
    }

    int len = pos - start;
    vector<long long> p(len, 0);

    for (int i = 0; i < len; ++i) {
        p[len - 1 - i] = s[start + i] - '0';
    }

    return p;
}

static vector<long long> parseTerm(const string &s, int &pos) {
    vector<long long> res = parseFactor(s, pos);

    while (pos < (int)s.size() && s[pos] == '*') {
        ++pos;
        vector<long long> f = parseFactor(s, pos);
        res = mulPoly(res, f);
    }

    return res;
}

static vector<long long> parseExpr(const string &s, int &pos) {
    vector<long long> res = parseTerm(s, pos);

    while (pos < (int)s.size() && s[pos] == '+') {
        ++pos;
        vector<long long> t = parseTerm(s, pos);
        res = addPoly(res, t);
    }

    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;

    while (getline(cin, line)) {
        string s;

        for (char ch : line) {
            if (!isspace((unsigned char)ch)) {
                s.push_back(ch);
            }
        }

        if (s == "=") break;
        if (s.empty()) continue;

        size_t eq = s.find('=');
        string left = s.substr(0, eq);
        string right = s.substr(eq + 1);

        int pos = 0;
        vector<long long> L = parseExpr(left, pos);

        pos = 0;
        vector<long long> R = parseExpr(right, pos);

        int maxDigit = 0;

        for (char ch : s) {
            if (ch >= '0' && ch <= '9') {
                maxDigit = max(maxDigit, ch - '0');
            }
        }

        int minBase = max(2, maxDigit + 1);

        int n = (int)max(L.size(), R.size());
        vector<long long> F(n, 0);

        for (size_t i = 0; i < L.size(); ++i) F[i] += L[i];
        for (size_t i = 0; i < R.size(); ++i) F[i] -= R[i];

        int low = 0;

        while (low < n && F[low] == 0) {
            ++low;
        }

        if (low == n) {
            cout << minBase << "+\n";
            continue;
        }

        vector<long long> G(F.begin() + low, F.end());

        while (G.size() > 1 && G.back() == 0) {
            G.pop_back();
        }

        long long c = G[0];
        if (c < 0) c = -c;

        vector<long long> ans;

        for (long long d = 1; d <= c / d; ++d) {
            if (c % d != 0) continue;

            long long candidates[2] = {d, c / d};

            for (int k = 0; k < 2; ++k) {
                long long b = candidates[k];

                if (k == 1 && b == d) continue;
                if (b < 2 || b < minBase) continue;

                if (evalPoly(G, b).sign == 0) {
                    ans.push_back(b);
                }
            }
        }

        sort(ans.begin(), ans.end());
        ans.erase(unique(ans.begin(), ans.end()), ans.end());

        if (ans.empty()) {
            cout << "*\n";
        } else {
            for (size_t i = 0; i < ans.size(); ++i) {
                if (i) cout << ' ';
                cout << ans[i];
            }
            cout << '\n';
        }
    }

    return 0;
}
