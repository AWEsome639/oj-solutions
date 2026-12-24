#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int a[5];
    for (int i = 0; i < 5; ++i) cin >> a[i];
    for (int i = 0; i < 4; ++i) {
        swap(a[i], a[i + 1]);
        bool ok = true;
        for (int j = 0; j < 5; ++j) if (a[j] != j + 1) { ok = false; break; }
        swap(a[i], a[i + 1]);
        if (ok) { cout << "Yes\n"; return 0; }
    }
    cout << "No\n";
    return 0;
}
