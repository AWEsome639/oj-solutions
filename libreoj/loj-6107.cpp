#include <bits/stdc++.h>
// 6107: count Boolean functions in the set described by a Z/P/D/A expression.
// Z: f(0...0)=0; P: f(1...1)=1; D: f(~x)=~f(x);
// A: every variable is either irrelevant or flips the output in every context,
//    i.e. f(x)=c xor xor_{i in S} x_i.
// We split all 2^(2^n) functions into 16 atoms over (Z,P,D,A) and evaluate
// set expressions (intersection ^, union v, difference \, complement !).
using namespace std;

const long long MOD = 1000003;
const long long PHI = MOD - 1;

long long pw(long long a, long long e, long long mod) {
    long long r = 1 % mod;
    a %= mod;
    while (e > 0) {
        if (e & 1) r = r * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return r;
}

long long pow2Exponent(long long eMod) {
    // 2^e modulo MOD, e reduced modulo PHI (MOD is prime)
    return pw(2, eMod, MOD);
}

// expression parser: works on 16-bit atom sets
string s;
int pos;

int classMask[4]; // filled in main before parsing

int parseExpr();

int parseFactor() {
    if (s[pos] == '!') {
        pos++;
        int m = parseFactor();
        return 0xFFFF ^ m;
    }
    if (s[pos] == '(') {
        pos++;
        int m = parseExpr();
        pos++; // ')'
        return m;
    }
    char c = s[pos++];
    if (c == 'Z') return classMask[0];
    if (c == 'P') return classMask[1];
    if (c == 'D') return classMask[2];
    return classMask[3]; // A
}

int parseExpr() {
    int m = parseFactor();
    while (pos < (int)s.size() &&
           (s[pos] == '^' || s[pos] == 'v' || s[pos] == '\\')) {
        char op = s[pos++];
        int r = parseFactor();
        if (op == '^') m &= r;
        else if (op == 'v') m |= r;
        else m &= (0xFFFF ^ r);
    }
    return m;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n >> s;

    long long E = pw(2, n, PHI);            // 2^n mod PHI
    long long E2 = pw(2, n - 1, PHI);       // 2^(n-1) mod PHI

    // B[u]: size of intersection of the Z/P/D classes indicated by u (0..7)
    // A[u]: size of A functions inside that intersection
    vector<long long> B(8), A(8);
    B[0]   = pow2Exponent(E);
    B[1]   = pow2Exponent((E - 1 + PHI) % PHI);          // Z
    B[2]   = pow2Exponent((E - 1 + PHI) % PHI);          // P
    B[4]   = pow2Exponent(E2);                           // D
    B[3]   = pow2Exponent((E - 2 + PHI) % PHI);         // ZP
    B[5]   = pow2Exponent((E2 - 1 + PHI) % PHI);          // ZD
    B[6]   = pow2Exponent((E2 - 1 + PHI) % PHI);        // PD
    B[7]   = pow2Exponent((E2 - 1 + PHI) % PHI);         // ZPD

    A[0]   = pw(2, n + 1, MOD);
    A[1]   = pw(2, n, MOD);
    A[2]   = pw(2, n, MOD);
    A[4]   = pw(2, n, MOD);
    A[3]   = pw(2, n - 1, MOD);
    A[5]   = pw(2, n - 1, MOD);
    A[6]   = pw(2, n - 1, MOD);
    A[7]   = pw(2, n - 1, MOD);

    // exact atom sizes via inclusion-exclusion over the Z/P/D lattice
    vector<long long> bAtom(8, 0), aAtom(8, 0);
    for (int t = 0; t < 8; t++) {
        for (int u = t; u < 8; u = (u + 1) | t) {
            int sign = (__builtin_popcount(u) - __builtin_popcount(t)) & 1;
            if (sign == 0) {
                bAtom[t] = (bAtom[t] + B[u]) % MOD;
                aAtom[t] = (aAtom[t] + A[u]) % MOD;
            } else {
                bAtom[t] = (bAtom[t] - B[u] + MOD) % MOD;
                aAtom[t] = (aAtom[t] - A[u] + MOD) % MOD;
            }
        }
    }

    // atom[mask]: mask bit0 Z, bit1 P, bit2 D, bit3 A
    vector<long long> atom(16, 0);
    for (int t = 0; t < 8; t++) {
        atom[t]        = (bAtom[t] - aAtom[t] + MOD) % MOD; // not A
        atom[t | 8]    = aAtom[t];                          // A
    }

    for (int c = 0; c < 4; c++) {
        classMask[c] = 0;
        for (int i = 0; i < 16; i++) if (i & (1 << c)) classMask[c] |= 1 << i;
    }

    pos = 0;
    int mask = parseExpr();

    long long ans = 0;
    for (int i = 0; i < 16; i++) {
        if ((mask >> i) & 1) ans = (ans + atom[i]) % MOD;
    }
    cout << ans << "\n";
    return 0;
}
