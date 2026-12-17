#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 998244353;
static const long long INV2 = 499122177;

void fwt_or(vector<long long>& a, bool inv) {
    int n = (int)a.size();
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += (len << 1)) {
            for (int j = 0; j < len; ++j) {
                long long x = a[i + j];
                long long y = a[i + j + len];
                if (!inv) {
                    a[i + j + len] = (x + y) % MOD;
                } else {
                    a[i + j + len] = (y - x + MOD) % MOD;
                }
            }
        }
    }
}

void fwt_and(vector<long long>& a, bool inv) {
    int n = (int)a.size();
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += (len << 1)) {
            for (int j = 0; j < len; ++j) {
                long long x = a[i + j];
                long long y = a[i + j + len];
                if (!inv) {
                    a[i + j] = (x + y) % MOD;
                } else {
                    a[i + j] = (x - y + MOD) % MOD;
                }
            }
        }
    }
}

void fwt_xor(vector<long long>& a, bool inv) {
    int n = (int)a.size();
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += (len << 1)) {
            for (int j = 0; j < len; ++j) {
                long long x = a[i + j];
                long long y = a[i + j + len];
                if (!inv) {
                    a[i + j] = (x + y) % MOD;
                    a[i + j + len] = (x - y + MOD) % MOD;
                } else {
                    a[i + j] = (x + y) % MOD * INV2 % MOD;
                    a[i + j + len] = (x - y + MOD) % MOD * INV2 % MOD;
                }
            }
        }
    }
}

vector<long long> convolution(const vector<long long>& A,
                              const vector<long long>& B,
                              int type) {
    vector<long long> a = A;
    vector<long long> b = B;

    if (type == 0) {
        fwt_or(a, false);
        fwt_or(b, false);
    } else if (type == 1) {
        fwt_and(a, false);
        fwt_and(b, false);
    } else {
        fwt_xor(a, false);
        fwt_xor(b, false);
    }

    for (int i = 0; i < (int)a.size(); ++i) {
        a[i] = a[i] * b[i] % MOD;
    }

    if (type == 0) {
        fwt_or(a, true);
    } else if (type == 1) {
        fwt_and(a, true);
    } else {
        fwt_xor(a, true);
    }

    return a;
}

void print_vector(const vector<long long>& v) {
    for (int i = 0; i < (int)v.size(); ++i) {
        if (i > 0) cout << ' ';
        cout << v[i];
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int m = 1 << n;
    vector<long long> A(m), B(m);

    for (int i = 0; i < m; ++i) cin >> A[i];
    for (int i = 0; i < m; ++i) cin >> B[i];

    print_vector(convolution(A, B, 0));
    print_vector(convolution(A, B, 1));
    print_vector(convolution(A, B, 2));

    return 0;
}
