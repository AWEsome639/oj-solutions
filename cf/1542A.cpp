#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int t; cin >> t;
    while (t--) {
        int n, x, odd = 0, even = 0;
        cin >> n;
        for (int i = 0; i < 2 * n; ++i) {
            cin >> x;
            if (x % 2) ++odd;
            else ++even;
        }
        cout << (odd == even ? "Yes\n" : "No\n");
    }
    return 0;
}