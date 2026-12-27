#include <bits/stdc++.h>
// FIBEZ - Fibonacci Modulo
// Precompute fib[0..500000] modulo 100000007
// Fast I/O

using namespace std;

const int MAXN = 500000 + 5;
const int MOD = 100000007;

int fib[MAXN];

int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Precompute Fibonacci numbers
    fib[0] = 0;
    fib[1] = 1;
    for (int i = 2; i < MAXN; ++i) {
        fib[i] = (fib[i-1] + fib[i-2]) % MOD;
    }

    int T;
    cin >> T;
    // Prepare output buffer
    string out;
    out.reserve(T * 8); // Each number up to 8 chars + space

    for (int i = 0; i < T; ++i) {
        int n;
        cin >> n;
        out += to_string(fib[n]);
        out += '\n';
    }
    cout << out;
    return 0;
}
