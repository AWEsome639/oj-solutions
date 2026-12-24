#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int A, B, D;
    if (!(cin >> A >> B >> D)) return 0;
    bool first = true;
    for (int x = A; x <= B; x += D) { if (!first) cout << ' '; first = false; cout << x; }
    cout << "\n";
    return 0;
}
