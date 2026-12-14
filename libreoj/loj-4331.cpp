#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
const int B = 61;
const ull BASE = 1ULL << B;

struct Big {
    ull a[2005];
    int L;
    Big() { L = 0; memset(a, 0, sizeof(a)); }
    void rmove() {
        for (int i = L; i >= 0; --i) {
            ull ov = a[i] >> (B - 1);
            a[i] <<= 1;
            if (ov) a[i + 1] |= 1;
        }
        if (a[L + 1]) ++L;
    }
    void lmove() {
        for (int i = 0; i <= L; ++i) {
            if ((a[i] & 1) && i) a[i - 1] |= (1ULL << (B - 1));
            a[i] >>= 1;
        }
        if (!a[L] && L) --L;
    }
    void push() {
        int carry = 0;
        a[0]++;
        for (int i = 0; i <= L; ++i) {
            if (a[i] >= BASE) {
                a[i] -= BASE;
                carry = 1;
            } else break;
        }
        if (carry) a[++L] = 1;
    }
    void idk() {
        int borrow = 1;
        for (int i = 0; i <= L; ++i) {
            if (borrow) {
                if (a[i] == 0) { a[i] = BASE - 1; borrow = 1; }
                else { a[i]--; borrow = 0; }
            }
        }
        while (!a[L] && L) --L;
    }
    int highbit() const {
        for (int i = B - 1; i >= 0; --i)
            if (a[L] & (1ULL << i)) return i + L * B;
        return -1;
    }
    void operator=(Big const& s) {
        L = s.L;
        for (int i = 0; i <= L; ++i) a[i] = s.a[i];
    }
    Big operator-(Big const& s) const {
        Big ans;
        ans.L = L;
        int borrow = 0;
        for (int i = 0; i <= L; ++i) {
            ull x = a[i] - s.a[i] - borrow;
            borrow = (a[i] < s.a[i]) || (borrow && a[i] == s.a[i]);
            ans.a[i] = x;
        }
        while (!ans.a[ans.L] && ans.L) --ans.L;
        return ans;
    }
};

int cmp(Big const& x, Big const& y) {
    int hx = x.highbit(), hy = y.highbit();
    if (hx != hy) return hx > hy ? 1 : -1;
    for (int i = x.L; i >= 0; --i)
        if (x.a[i] != y.a[i]) return x.a[i] > y.a[i] ? 1 : -1;
    return 0;
}

long long solve(Big A, Big B) {
    int AA = A.highbit(), BB = B.highbit();
    long long ans = 0;
    if (AA < BB) { swap(A, B); swap(AA, BB); }
    while (AA > BB) { ++ans; A.lmove(); --AA; }
    if (cmp(A, B) == 0) return ans;
    if (cmp(A, B) < 0) swap(A, B);
    long long num = 0, an = (long long)4e18;
    int o = 0;
    while (1) {
        Big C = A - B;
        if (C.highbit() < 0) break;
        o = 1;
        if (!C.L) an = min(num + (long long)C.a[0], an);
        A.lmove();
        B.lmove();
        num += 2;
    }
    return ans + an * o;
}

int main() {
    char sa[200005], sb[200005];
    scanf("%s %s", sa, sb);
    Big A, B;
    A.a[0] = 1; B.a[0] = 1;
    for (int i = 0; sa[i]; ++i) {
        if (sa[i] == '1') A.rmove();
        else if (sa[i] == '2') { A.rmove(); A.push(); }
        else if (sa[i] == 'U') A.lmove();
        else if (sa[i] == 'L') A.idk();
        else A.push();
    }
    for (int i = 0; sb[i]; ++i) {
        if (sb[i] == '1') B.rmove();
        else if (sb[i] == '2') { B.rmove(); B.push(); }
        else if (sb[i] == 'U') B.lmove();
        else if (sb[i] == 'L') B.idk();
        else B.push();
    }
    printf("%lld\n", solve(A, B));
    return 0;
}
// Time: O(|S|^2 / w), Memory: O(|S| / w)
