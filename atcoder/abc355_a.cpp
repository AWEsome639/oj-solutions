#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int A, B;
    if (!(cin >> A >> B)) return 0;
    cout << (A == B ? -1 : 6 - A - B) << "\n";
    return 0;
}
