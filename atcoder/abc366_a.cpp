#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, T, A;
    if (!(cin >> N >> T >> A)) return 0;
    int rem = N - T - A;
    bool decided = (T > A + rem) || (A > T + rem);
    cout << (decided ? "Yes" : "No") << "\n";
    return 0;
}
