#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        int odd = 0;
        for (int i = 0; i < N; ++i) {
            long long a;
            cin >> a;
            if (a & 1LL) ++odd;
        }
        cout << odd << "\n";
    }
    return 0;
}
