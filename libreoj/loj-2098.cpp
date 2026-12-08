#include <cstdio>
#include <cstring>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
typedef unsigned long long u64;
typedef unsigned __int128 u128;
static const u64 BASE = 1000000000ULL;

typedef vector<unsigned int> Big; // little endian, base 1e9

static Big bigFromStr(const char* s) {
    int len = (int)strlen(s);
    Big r;
    for (int i = len; i > 0; i -= 9) {
        int st = i - 9; if (st < 0) st = 0;
        unsigned int v = 0;
        for (int k = st; k < i; k++) v = v * 10 + (s[k] - '0');
        r.push_back(v);
    }
    while (!r.empty() && r.back() == 0) r.pop_back();
    return r;
}
static void trim(Big& a) { while (!a.empty() && a.back() == 0) a.pop_back(); }
static Big addSmall(const Big& a, u64 k) {
    Big r = a;
    u128 carry = k;
    for (size_t i = 0; i < r.size() && carry; i++) {
        u128 cur = (u128)r[i] + carry;
        r[i] = (unsigned int)(cur % BASE);
        carry = cur / BASE;
    }
    while (carry) { r.push_back((unsigned int)(carry % BASE)); carry /= BASE; }
    if (r.empty()) r.push_back(0);
    return r;
}
static Big mulSmall(const Big& a, u128 k) {
    Big r;
    r.reserve(a.size() + 4);
    u128 carry = 0;
    for (size_t i = 0; i < a.size(); i++) {
        u128 cur = (u128)a[i] * k + carry;
        r.push_back((unsigned int)(cur % BASE));
        carry = cur / BASE;
    }
    while (carry) { r.push_back((unsigned int)(carry % BASE)); carry /= BASE; }
    trim(r);
    return r;
}
static Big mulBig(const Big& a, const Big& b) {
    if (a.empty() || b.empty()) return Big();
    vector<u64> tmp(a.size() + b.size(), 0);
    for (size_t i = 0; i < a.size(); i++) {
        if (!a[i]) continue;
        u64 carry = 0;
        for (size_t j = 0; j < b.size(); j++) {
            u64 cur = (u64)a[i] * b[j] + tmp[i + j] + carry;
            tmp[i + j] = cur % BASE;
            carry = cur / BASE;
        }
        size_t idx = i + b.size();
        while (carry) {
            u64 cur = tmp[idx] + carry;
            tmp[idx] = cur % BASE;
            carry = cur / BASE;
            idx++;
        }
    }
    Big r(tmp.size());
    for (size_t i = 0; i < tmp.size(); i++) r[i] = (unsigned int)tmp[i];
    trim(r);
    return r;
}
static Big divSmall(const Big& a, u64 d) {
    Big r(a.size());
    u64 rem = 0;
    for (int i = (int)a.size() - 1; i >= 0; i--) {
        u128 cur = (u128)rem * BASE + a[i];
        r[i] = (unsigned int)(cur / d);
        rem = (u64)(cur % d);
    }
    trim(r);
    return r;
}
static Big addBig(const Big& a, const Big& b) {
    Big r;
    size_t n = max(a.size(), b.size());
    r.resize(n);
    u64 carry = 0;
    for (size_t i = 0; i < n; i++) {
        u64 cur = carry + (i < a.size() ? a[i] : 0) + (i < b.size() ? b[i] : 0);
        r[i] = (unsigned int)(cur % BASE);
        carry = cur / BASE;
    }
    if (carry) r.push_back((unsigned int)carry);
    return r;
}
static void printBig(const Big& a) {
    if (a.empty()) { printf("0\n"); return; }
    printf("%u", a.back());
    for (int i = (int)a.size() - 2; i >= 0; i--) printf("%09u", a[i]);
    printf("\n");
}

int main() {
    static char nStr[4000], mStr[4000];
    long long t;
    if (scanf("%s", nStr) != 1) return 0;
    if (scanf("%lld", &t) != 1) return 0;
    if (scanf("%s", mStr) != 1) return 0;
    // d = n - m (0..5)
    int d = 0;
    while (strcmp(nStr, mStr) != 0) {
        int L = (int)strlen(nStr);
        int i = L - 1;
        while (i >= 0 && nStr[i] == '0') { nStr[i] = '9'; i--; }
        if (i >= 0) nStr[i]--;
        // strip leading zeros
        int st = 0;
        while (nStr[st] == '0' && nStr[st + 1] != 0) st++;
        if (st > 0) memmove(nStr, nStr + st, strlen(nStr + st) + 1);
        d++;
        if (d > 10) break;
    }
    // period of a_k
    int seq[4000];
    seq[0] = 1;
    int x = 1, P = 0;
    for (int i = 1; i < 4000; i++) {
        x = (int)((1234LL * x + 5678) % 3389);
        seq[i] = x;
        if (x == 1) { P = i; break; }
    }
    if (P == 0) P = 3389;
    // m mod P
    int r = 0;
    for (const char* p = mStr; *p; p++) r = (int)(((long long)r * 10 + (*p - '0')) % P);
    Big m = bigFromStr(mStr);
    Big sum;
    Big numer = {1};
    u64 fact = 1;
    u128 tp = 1;
    for (int j = 0; j <= d; j++) {
        if (j > 0) {
            Big mpj = addSmall(m, (u64)j);
            numer = mulBig(numer, mpj);
            fact *= (u64)j;
        }
        Big C = fact > 1 ? divSmall(numer, fact) : numer;
        int aj = seq[(r + j) % P];
        Big term = mulSmall(C, (u128)aj);
        if (tp > 1) term = mulSmall(term, tp);
        sum = addBig(sum, term);
        tp *= (u128)t;
    }
    printBig(sum);
    return 0;
}
