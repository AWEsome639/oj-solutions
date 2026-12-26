#include <bits/stdc++.h>
using namespace std;

static const long long BASE = 1000000000LL;

struct Big {
    vector<int> a; // little-endian base 1e9
    Big(long long v = 0) {
        if (v == 0) a.push_back(0);
        while (v > 0) { a.push_back((int)(v % BASE)); v /= BASE; }
    }
    bool isZero() const { return a.size() == 1 && a[0] == 0; }
};

static Big mulBig(const Big& A, const Big& B) {
    if (A.isZero() || B.isZero()) return Big(0);
    vector<long long> res(A.a.size() + B.a.size(), 0);
    for (size_t i = 0; i < A.a.size(); i++)
        for (size_t j = 0; j < B.a.size(); j++)
            res[i + j] += (long long)A.a[i] * B.a[j];
    Big C(0);
    C.a.assign(res.size(), 0);
    long long carry = 0;
    for (size_t i = 0; i < res.size(); i++) {
        long long cur = res[i] + carry;
        C.a[i] = (int)(cur % BASE);
        carry = cur / BASE;
    }
    while (C.a.size() > 1 && C.a.back() == 0) C.a.pop_back();
    return C;
}

static Big addBig(const Big& A, const Big& B) {
    Big C(0);
    size_t n = max(A.a.size(), B.a.size());
    C.a.assign(n + 1, 0);
    long long carry = 0;
    for (size_t i = 0; i < n; i++) {
        long long cur = carry;
        if (i < A.a.size()) cur += A.a[i];
        if (i < B.a.size()) cur += B.a[i];
        C.a[i] = (int)(cur % BASE);
        carry = cur / BASE;
    }
    C.a[n] = (int)carry;
    while (C.a.size() > 1 && C.a.back() == 0) C.a.pop_back();
    return C;
}

static Big subBig(const Big& A, const Big& B) { // assumes A >= B
    Big C(0);
    C.a.assign(A.a.size(), 0);
    long long borrow = 0;
    for (size_t i = 0; i < A.a.size(); i++) {
        long long cur = (long long)A.a[i] - borrow - (i < B.a.size() ? B.a[i] : 0);
        if (cur < 0) { cur += BASE; borrow = 1; } else borrow = 0;
        C.a[i] = (int)cur;
    }
    while (C.a.size() > 1 && C.a.back() == 0) C.a.pop_back();
    return C;
}

static Big powBig(Big b, int e) {
    Big r(1);
    for (int i = 0; i < e; i++) r = mulBig(r, b);
    return r;
}

static string toString(const Big& A) {
    string s = to_string(A.a.back());
    char buf[16];
    for (int i = (int)A.a.size() - 2; i >= 0; i--) {
        snprintf(buf, sizeof(buf), "%09d", A.a[i]);
        s += buf;
    }
    return s;
}

int main() {
    int n, d;
    while (scanf("%d %d", &n, &d) == 2 && (n != 0 || d != 0)) {
        if (d == 0) {
            printf("%d %d 1\n", n, d);
            continue;
        }
        Big gprev2(0), gprev(1), ans(0);
        for (int k = 1; k <= d; k++) {
            Big f = subBig(powBig(gprev, n), powBig(gprev2, n));
            Big gcur = addBig(gprev, f);
            gprev2 = gprev;
            gprev = gcur;
            if (k == d) ans = f;
        }
        printf("%d %d %s\n", n, d, toString(ans).c_str());
    }
    return 0;
}
