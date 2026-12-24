#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, X;
    if (!(cin >> N >> X)) return 0;
    cout << char('A' + (X - 1) / N) << "\n";
    return 0;
}
