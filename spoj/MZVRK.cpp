#include <bits/stdc++.h>
using namespace std;

// Returns sum of lowbit(i) for i = 1..n.
// lowbit(i) is the largest power of two dividing i.
long long prefixSum(long long n) {
    if (n <= 0) return 0;

    long long oddCount = (n + 1) / 2;
    return oddCount + 2LL * prefixSum(n / 2);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long A, B;
    cin >> A >> B;

    cout << prefixSum(B) - prefixSum(A - 1) << '\n';
    return 0;
}
