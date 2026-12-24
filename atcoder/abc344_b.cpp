#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<long long> a;
    long long x;
    while (cin >> x) { a.push_back(x); if (x == 0) break; }
    for (int i = (int)a.size() - 1; i >= 0; --i) cout << a[i] << "\n";
    return 0;
}
