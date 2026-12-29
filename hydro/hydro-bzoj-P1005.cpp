#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static const int BASE = 1000000000;
struct BigInt {
    vector<int> d;
    BigInt() { d.push_back(1); }
    void mulSmall(int v) {
        if (v == 0) { d.assign(1, 0); return; }
        long long carry = 0;
        for (size_t i = 0; i < d.size(); i++) {
            long long cur = (long long)d[i] * v + carry;
            d[i] = (int)(cur % BASE);
            carry = cur / BASE;
        }
        while (carry > 0) { d.push_back((int)(carry % BASE)); carry /= BASE; }
    }
    void print() {
        printf("%d", d.back());
        for (int i = (int)d.size() - 2; i >= 0; i--) printf("%09d", d[i]);
        printf("\n");
    }
};
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> deg(n + 1);
    for (int i = 1; i <= n; i++) cin >> deg[i];
    if (n == 1) {
        cout << ((deg[1] == -1 || deg[1] == 0) ? 1 : 0) << "\n";
        return 0;
    }
    if (n == 2) {
        bool ok = true;
        for (int i = 1; i <= 2; i++) if (deg[i] != -1 && deg[i] != 1) ok = false;
        cout << (ok ? 1 : 0) << "\n";
        return 0;
    }
    vector<int> cs;
    int unspecified = 0;
    bool ok = true;
    for (int i = 1; i <= n; i++) {
        if (deg[i] == -1) unspecified++;
        else {
            if (deg[i] < 1 || deg[i] > n - 1) ok = false;
            cs.push_back(deg[i] - 1);
        }
    }
    if (!ok) { cout << 0 << "\n"; return 0; }
    int total = n - 2;
    int sumC = 0;
    for (int c : cs) sumC += c;
    int rem = total - sumC;
    if (rem < 0) { cout << 0 << "\n"; return 0; }
    if (unspecified == 0 && rem > 0) { cout << 0 << "\n"; return 0; }
    vector<int> primes;
    vector<bool> comp(n + 1, false);
    for (int i = 2; i <= n; i++) {
        if (!comp[i]) {
            primes.push_back(i);
            if (1LL * i * i <= n)
                for (int j = i * i; j <= n; j += i) comp[j] = true;
        }
    }
    auto factExp = [](int m, int p) -> int {
        int s = 0;
        while (m > 0) { m /= p; s += m; }
        return s;
    };
    BigInt res;
    for (int p : primes) {
        int e = factExp(total, p) - factExp(rem, p);
        if (e < 0) { cout << 0 << "\n"; return 0; }
        for (int c : cs) e -= factExp(c, p);
        if (e < 0) { cout << 0 << "\n"; return 0; }
        for (int t = 0; t < e; t++) res.mulSmall(p);
    }
    if (unspecified > 0) {
        for (int t = 0; t < rem; t++) res.mulSmall(unspecified);
    }
    res.print();
    return 0;
}
