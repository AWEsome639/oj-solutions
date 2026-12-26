#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];

    // Compute prefix sums P[0..N], P[0]=0
    vector<long long> P(N + 1, 0);
    for (int i = 0; i < N; i++) P[i + 1] = P[i] + A[i];

    // Without any flip: the robot visits all integers between min and max of P
    long long mn = *min_element(P.begin(), P.end());
    long long mx = *max_element(P.begin(), P.end());
    long long ans = mx - mn + 1;

    // With flipping A[i]: P'[j] = P[j] for j <= i, P'[j] = P[j] - 2*A[i] for j > i
    // We need min and max of the modified prefix array.
    // For each i, compute:
    //   min over j<=i of P[j], max over j<=i of P[j]
    //   min over j>i of (P[j] - 2*A[i]), max over j>i of (P[j] - 2*A[i])
    // Then overall min = min(min_left, min_right), overall max = max(max_left, max_right)

    // Precompute suffix min/max of P
    vector<long long> sufMin(N + 2), sufMax(N + 2);
    sufMin[N + 1] = LLONG_MAX;
    sufMax[N + 1] = LLONG_MIN;
    for (int i = N; i >= 0; i--) {
        sufMin[i] = min(P[i], sufMin[i + 1]);
        sufMax[i] = max(P[i], sufMax[i + 1]);
    }

    // Prefix min/max of P
    long long preMin = P[0], preMax = P[0];
    for (int i = 0; i < N; i++) {
        // Flip A[i]: affects P[j] for j > i
        long long shift = 2 * A[i];
        long long minRight = sufMin[i + 1] - shift;
        long long maxRight = sufMax[i + 1] - shift;
        long long curMin = min(preMin, minRight);
        long long curMax = max(preMax, maxRight);
        ans = max(ans, curMax - curMin + 1);

        // Update prefix min/max with P[i+1]
        preMin = min(preMin, P[i + 1]);
        preMax = max(preMax, P[i + 1]);
    }

    cout << ans << "\n";
    return 0;
}
