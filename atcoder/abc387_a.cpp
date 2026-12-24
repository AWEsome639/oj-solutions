#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long A, B;
    if (!(cin >> A >> B)) return 0;
    long long s = A + B;
    cout << s * s << "\n";
    return 0;
}
