#include <bits/stdc++.h>
using namespace std;

// ABC360 C: every box must end with exactly one item. In each box containing
// c>=2 items, at least c-1 items must leave; keeping the heaviest one and
// moving the other c-1 minimizes cost for that box. The total number of moved
// items equals the number of empty boxes, so moving them each into an empty
// box achieves the goal. Thus answer = sum over boxes of (sumWeight - maxWeight).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<int> A(N), W(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int i = 0; i < N; ++i) cin >> W[i];
    vector<long long> sumW(N + 1, 0);
    vector<int> maxW(N + 1, 0);
    for (int i = 0; i < N; ++i) {
        int b = A[i];
        sumW[b] += W[i];
        maxW[b] = max(maxW[b], W[i]);
    }
    long long ans = 0;
    for (int b = 1; b <= N; ++b) ans += sumW[b] - maxW[b];
    cout << ans << '\n';
    return 0;
}
