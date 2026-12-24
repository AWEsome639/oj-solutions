#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    if (!(cin >> N)) return 0;
    while (N % 2 == 0) N /= 2;
    while (N % 3 == 0) N /= 3;
    cout << (N == 1 ? "Yes" : "No") << "\n";
    return 0;
}
