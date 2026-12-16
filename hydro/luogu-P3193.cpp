#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<vector<int> > Matrix;

Matrix multiply(const Matrix &a, const Matrix &b, int mod) {
    int n = (int)a.size();
    Matrix c(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            if (a[i][k] == 0) continue;
            ll aik = a[i][k];
            for (int j = 0; j < n; ++j) {
                if (b[k][j] == 0) continue;
                c[i][j] = (c[i][j] + aik * b[k][j]) % mod;
            }
        }
    }
    return c;
}

vector<int> multiplyVector(const vector<int> &v, const Matrix &a, int mod) {
    int n = (int)v.size();
    vector<int> res(n, 0);
    for (int i = 0; i < n; ++i) {
        if (v[i] == 0) continue;
        ll vi = v[i];
        for (int j = 0; j < n; ++j) {
            res[j] = (res[j] + vi * a[i][j]) % mod;
        }
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n;
    int m, k;
    cin >> n >> m >> k;
    string s;
    cin >> s;

    vector<int> pi(m, 0);
    for (int i = 1; i < m; ++i) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }

    Matrix trans(m, vector<int>(m, 0));
    for (int state = 0; state < m; ++state) {
        for (char d = '0'; d <= '9'; ++d) {
            int j = state;
            while (j > 0 && s[j] != d) j = pi[j - 1];
            if (s[j] == d) ++j;
            if (j < m) {
                trans[state][j] = (trans[state][j] + 1) % k;
            }
        }
    }

    vector<int> ways(m, 0);
    ways[0] = 1 % k;

    while (n > 0) {
        if (n & 1LL) ways = multiplyVector(ways, trans, k);
        n >>= 1;
        if (n > 0) trans = multiply(trans, trans, k);
    }

    int answer = 0;
    for (int i = 0; i < m; ++i) {
        answer = (answer + ways[i]) % k;
    }
    cout << answer << '\n';
    return 0;
}
