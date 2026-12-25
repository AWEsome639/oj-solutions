#include <bits/stdc++.h>
using namespace std;
int main() {
    int D, N;
    cin >> D >> N;
    // Numbers divisible by 100 exactly D times are base * 100^D where
    // base is not divisible by 100. For N <= 99 the N-th such base is N;
    // the 100-th such base is 101 (100 itself is skipped).
    long long base = (N == 100 ? 101 : N);
    long long ans = base;
    for (int i = 0; i < D; i++) ans *= 100;
    cout << ans << '\n';
    return 0;
}
