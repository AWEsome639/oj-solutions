#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int C;
    cin >> C;
    while (C--) {
        int N;
        cin >> N;
        long long a = 1, b = 1;
        if (N >= 1) cout << a << " ";
        if (N >= 2) cout << b << " ";
        for (int i = 3; i <= N; ++i) {
            long long c = a + b;
            cout << c << " ";
            a = b;
            b = c;
        }
        cout << "\n";
    }
    return 0;
}
