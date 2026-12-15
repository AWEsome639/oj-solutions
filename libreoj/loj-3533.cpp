#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    int idx, size;
    char buf[BUFSIZE];
    FastScanner() : idx(0), size(0) {}
    inline char getChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }
    int nextInt() {
        char c;
        do { c = getChar(); } while (c <= ' ' && c);
        int x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + (c - '0');
            c = getChar();
        }
        return x;
    }
};

struct Matrix {
    int r, c;
    vector<int> a;
    Matrix() : r(0), c(0) {}
    Matrix(int r_, int c_) : r(r_), c(c_), a(r_ * c_, 0) {}
    inline int &at(int i, int j) { return a[i * c + j]; }
    inline int at(int i, int j) const { return a[i * c + j]; }
};

static Matrix multiply(const Matrix &A, const Matrix &B) {
    int ra = A.r, mid = A.c, cb = B.c;
    Matrix C(ra, cb);
    const int *pa = A.a.data();
    const int *pb = B.a.data();
    int *pc = C.a.data();
    static unsigned long long acc[205];
    for (int i = 0; i < ra; ++i) {
        for (int j = 0; j < cb; ++j) acc[j] = 0;
        const int *rowA = pa + i * mid;
        int k = 0;
        while (k < mid) {
            int bend = k + 16;
            if (bend > mid) bend = mid;
            for (; k < bend; ++k) {
                unsigned long long aik = (unsigned long long)rowA[k];
                if (!aik) continue;
                const int *rowB = pb + k * cb;
                for (int j = 0; j < cb; ++j) {
                    acc[j] += aik * (unsigned long long)rowB[j];
                }
            }
            if (k < mid) {
                for (int j = 0; j < cb; ++j) acc[j] %= (unsigned long long)MOD;
            }
        }
        int *rowC = pc + i * cb;
        for (int j = 0; j < cb; ++j) rowC[j] = (int)(acc[j] % (unsigned long long)MOD);
    }
    return C;
}

static long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

static int determinant(Matrix A) {
    int n = A.r;
    long long det = 1;
    for (int i = 0; i < n; ++i) {
        int piv = -1;
        for (int r = i; r < n; ++r) if (A.at(r, i) != 0) { piv = r; break; }
        if (piv == -1) return 0;
        if (piv != i) {
            for (int j = 0; j < n; ++j) swap(A.at(i, j), A.at(piv, j));
            det = (MOD - det) % MOD;
        }
        int pv = A.at(i, i);
        det = det * pv % MOD;
        long long inv = modpow(pv, MOD - 2);
        for (int r = i + 1; r < n; ++r) {
            long long f = (long long)A.at(r, i) * inv % MOD;
            if (f == 0) continue;
            for (int j = i; j < n; ++j) {
                int val = (int)((A.at(r, j) - f * A.at(i, j) % MOD + MOD) % MOD);
                A.at(r, j) = val;
            }
        }
    }
    return (int)det;
}

int main() {
    freopen("xpath.in", "r", stdin);
    freopen("xpath.out", "w", stdout);
    FastScanner fs;
    int T = fs.nextInt();
    while (T--) {
        int k = fs.nextInt();
        vector<int> n(k + 1);
        for (int i = 1; i <= k; ++i) n[i] = fs.nextInt();
        vector<int> m(k);
        for (int j = 1; j < k; ++j) m[j] = fs.nextInt();
        vector<Matrix> A(k);
        for (int j = 1; j < k; ++j) {
            A[j] = Matrix(n[j], n[j + 1]);
            for (int e = 0; e < m[j]; ++e) {
                int u = fs.nextInt(), v = fs.nextInt();
                A[j].at(u - 1, v - 1) = 1;
            }
        }
        Matrix M = A[1];
        for (int j = 2; j < k; ++j) M = multiply(M, A[j]);
        printf("%d\n", determinant(M));
    }
    return 0;
}
