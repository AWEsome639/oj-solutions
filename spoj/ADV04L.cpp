#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const long long LIMIT = 1000000000000000LL;

    vector<long long> fib;
    fib.push_back(0);
    fib.push_back(1);
    fib.push_back(1);

    while (fib.back() <= LIMIT) {
        int n = (int)fib.size();
        fib.push_back(fib[n - 1] + fib[n - 2]);
    }

    int t;
    cin >> t;

    while (t--) {
        long long m;
        cin >> m;

        long long kilometers = 0;
        long long remaining = m;

        while (remaining > 0) {
            int pos = int(upper_bound(fib.begin(), fib.end(), remaining) - fib.begin()) - 1;
            kilometers += fib[pos + 1];
            remaining -= fib[pos];
        }

        cout << kilometers << '\n';
    }

    return 0;
}
