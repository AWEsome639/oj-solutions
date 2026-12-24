#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int A, B, C;
    if (!(cin >> A >> B >> C)) return 0;
    bool awake;
    if (C < B) awake = (C <= A && A < B);
    else awake = (A >= C || A < B);
    cout << (awake ? "Yes" : "No") << "\n";
    return 0;
}
