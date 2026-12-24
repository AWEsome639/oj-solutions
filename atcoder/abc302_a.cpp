#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long A, B;
    if (!(cin >> A >> B)) return 0;
    cout << A / B + (A % B != 0) << "\n";
    return 0;
}
