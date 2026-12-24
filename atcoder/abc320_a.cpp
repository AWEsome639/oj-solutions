#include <bits/stdc++.h>
using namespace std;
static long long pw(long long x, int y) {
    long long r = 1;
    for (int i = 0; i < y; ++i) r *= x;
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int A, B;
    if (!(cin >> A >> B)) return 0;
    cout << pw(A, B) + pw(B, A) << "\n";
    return 0;
}
