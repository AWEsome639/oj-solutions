#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<long long> fib;
    fib.push_back(1);
    fib.push_back(2);
    while (fib.back() <= 1000000000000LL) {
        int sz = (int)fib.size();
        fib.push_back(fib[sz - 1] + fib[sz - 2]);
    }

    int m;
    cin >> m;
    while (m--) {
        long long a, b;
        cin >> a >> b;

        while (a != b) {
            if (a > b) {
                int pos = (int)(lower_bound(fib.begin(), fib.end(), a) - fib.begin()) - 1;
                a -= fib[pos];
            } else {
                int pos = (int)(lower_bound(fib.begin(), fib.end(), b) - fib.begin()) - 1;
                b -= fib[pos];
            }
        }

        cout << a << '\n';
    }

    return 0;
}
