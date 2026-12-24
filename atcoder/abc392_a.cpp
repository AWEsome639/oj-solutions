#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long a[3];
    if (!(cin >> a[0] >> a[1] >> a[2])) return 0;
    bool ok = false;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) if (i != j) {
            int k = 3 - i - j;
            if (a[i] * a[j] == a[k]) ok = true;
        }
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
