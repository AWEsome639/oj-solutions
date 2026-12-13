#include <bits/stdc++.h>
using namespace std;
const int MAXV = 10000000;
int tauOdd[MAXV + 1];
int gcd(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }
int v2(int x) { int c=0; while ((x&1)==0) { x>>=1; c++; } return c; }
int oddpart(int x) { while ((x&1)==0) x>>=1; return x; }
int main() {
    for (int i = 1; i <= MAXV; i++) tauOdd[i] = 1;
    vector<int> primes;
    vector<char> comp(MAXV + 1, 0);
    for (int p = 2; p <= MAXV; p++) {
        if (!comp[p]) primes.push_back(p);
        for (int pr : primes) {
            if ((long long)p * pr > MAXV) break;
            comp[p * pr] = 1;
            if (p % pr == 0) break;
        }
    }
    for (int pr : primes) {
        if (pr == 2) continue;
        for (int m = pr; m <= MAXV; m += pr) {
            int e = 0, q = m;
            while (q % pr == 0) { q /= pr; e++; }
            tauOdd[m] *= (e + 1);
        }
    }
    int n;
    scanf("%d", &n);
    while (n--) {
        int x, y;
        scanf("%d %d", &x, &y);
        if (x == 0 && y == 0) { printf("0\n"); continue; }
        if (x == 0) { printf("%d\n", tauOdd[oddpart(y)]); continue; }
        if (y == 0) { printf("%d\n", tauOdd[oddpart(x)]); continue; }
        if (v2(x) != v2(y)) {
            int g = gcd(x, y);
            printf("%d\n", tauOdd[oddpart(g)]);
        } else {
            printf("0\n");
        }
    }
    return 0;
}
// Time: O(V log log V + n), Memory: O(V)
