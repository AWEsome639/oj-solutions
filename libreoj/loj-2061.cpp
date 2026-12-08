// LOJ 2061 「HAOI2016」放棋子
// obstacles are one per row and per column => a permutation b[i].
// Need permutations sigma with sigma[i] != b[i] for all i => derangements D_N.
// N <= 200, output big integer: D_n = (n-1)*(D_{n-1}+D_{n-2}).
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;

typedef vector<int> Big; // base 1e9, little endian

static void addTo(Big &a, const Big &b) {
    if (a.size() < b.size()) a.resize(b.size(), 0);
    int carry = 0;
    for (size_t i = 0; i < a.size(); i++) {
        int s = a[i] + (i < b.size() ? b[i] : 0) + carry;
        a[i] = s % 1000000000;
        carry = s / 1000000000;
    }
    if (carry) a.push_back(carry);
}
static Big mulSmall(const Big &a, int m) {
    Big r(a.size());
    long long carry = 0;
    for (size_t i = 0; i < a.size(); i++) {
        long long cur = (long long)a[i] * m + carry;
        r[i] = (int)(cur % 1000000000);
        carry = cur / 1000000000;
    }
    while (carry) { r.push_back((int)(carry % 1000000000)); carry /= 1000000000; }
    return r;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    // consume matrix
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) { int x; if (scanf("%d", &x) != 1) return 0; }
    if (n == 0) { printf("0\n"); return 0; }
    if (n == 1) { printf("0\n"); return 0; }
    Big d0(1, 1), d1(1, 0); // D_0 = 1, D_1 = 0
    for (int i = 2; i <= n; i++) {
        Big t = d0;
        addTo(t, d1);
        Big d2 = mulSmall(t, i - 1);
        d0 = d1;
        d1 = d2;
    }
    // print d1
    printf("%d", d1.back());
    for (int i = (int)d1.size() - 2; i >= 0; i--) printf("%09d", d1[i]);
    printf("\n");
    return 0;
}
