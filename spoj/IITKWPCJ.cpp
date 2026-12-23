#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        string A, B;
        cin >> A >> B;
        string AB = A + B;
        string BA = B + A;
        cout << (AB == BA ? "YES\n" : "NO\n");
    }
    return 0;
}
