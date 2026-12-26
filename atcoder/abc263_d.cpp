#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long L, R;
    cin >> N >> L >> R;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];

    // best[i] = minimum sum of A[0..i-1] after choosing x in [0, i]
    // i.e., we may replace a prefix of length x (0 <= x <= i) with L
    vector<long long> best(N + 1, 0);
    {
        long long cur = 0;
        for (int i = 0; i < N; i++) {
            cur += A[i];
            best[i + 1] = min(best[i], cur);
            // best[i+1] = min over x in [0, i+1] of (sum of A[0..i] with first x replaced by L)
            // = min(best[i], sum_{j=0}^{i} A[j] with all replaced? no)
            // Actually: best[i+1] = min(best[i], (i+1)*L) is wrong because we can only replace prefix.
            // Let's redo properly below.
        }
    }

    // Redo: best[i] = min over x in [0, i] of (x*L + sum_{j=x}^{i-1} A[j])
    // = min over x in [0, i] of (x*L + (prefix[i] - prefix[x]))
    // = prefix[i] + min over x in [0, i] of (x*L - prefix[x])
    // where prefix[0] = 0, prefix[k] = sum of A[0..k-1]
    vector<long long> prefix(N + 1, 0);
    for (int i = 0; i < N; i++) prefix[i + 1] = prefix[i] + A[i];

    vector<long long> bestPrefix(N + 1, 0);
    {
        long long minVal = 0; // x=0: 0*L - prefix[0] = 0
        bestPrefix[0] = 0;
        for (int i = 1; i <= N; i++) {
            // consider x = i: i*L - prefix[i]
            minVal = min(minVal, i * L - prefix[i]);
            bestPrefix[i] = prefix[i] + minVal;
        }
    }

    // bestSuffix[i] = min over y in [0, N-i] of (y*R + sum_{j=i}^{N-1-y} A[j])
    // = min over y in [0, N-i] of (y*R + (suffix[i] - suffix[N-y]))
    // where suffix[i] = sum of A[i..N-1]
    // = suffix[i] + min over y in [0, N-i] of (y*R - suffix[N-y])
    vector<long long> suffix(N + 1, 0);
    for (int i = N - 1; i >= 0; i--) suffix[i] = suffix[i + 1] + A[i];

    vector<long long> bestSuffix(N + 1, 0);
    {
        long long minVal = 0; // y=0: 0*R - suffix[N] = 0
        bestSuffix[N] = 0;
        for (int i = N - 1; i >= 0; i--) {
            // consider y = N-i: (N-i)*R - suffix[i]
            minVal = min(minVal, (long long)(N - i) * R - suffix[i]);
            bestSuffix[i] = suffix[i] + minVal;
        }
    }

    // Now we need to choose x and y such that x + y <= N (they don't overlap)
    // Actually they can overlap: if x + y > N, the middle part is fully covered.
    // Wait, let's re-read: replace A_1..A_x with L, then replace A_N..A_{N-y+1} with R.
    // The second operation overwrites the first if they overlap.
    // So the final array is:
    //   A[0..x-1] = L, but A[N-y..N-1] = R (overwrites if overlap)
    //   So effectively: A[0..min(x, N-y)-1] = L, A[N-y..N-1] = R, middle unchanged.
    // Let's define: left part length = min(x, N-y), right part length = y.
    // If x <= N-y: no overlap, left = x, right = y, middle = N-x-y.
    // If x > N-y: overlap, left = N-y, right = y, middle = 0.
    // So the final array is: first min(x, N-y) elements = L, last y elements = R, rest = A.
    // Let's denote a = min(x, N-y), b = y.
    // Then sum = a*L + b*R + sum of A[a..N-b-1].
    // We need to minimize over a, b >= 0 with a + b <= N.
    // Actually a can be 0..N, b can be 0..N, and a + b <= N.
    // Wait, is that right? If x = 5, y = 3, N = 10: a = min(5, 7) = 5, b = 3, a+b = 8 <= 10.
    // If x = 8, y = 3, N = 10: a = min(8, 7) = 7, b = 3, a+b = 10 <= 10.
    // If x = 10, y = 3, N = 10: a = min(10, 7) = 7, b = 3, a+b = 10.
    // So indeed a + b <= N always, and a = min(x, N-y) can be any value in [0, N-y].
    // For fixed b = y, a can be 0..N-b.
    // So we need: min over b in [0, N], a in [0, N-b] of (a*L + b*R + sum A[a..N-b-1]).
    // = min over b in [0, N] of (b*R + min over a in [0, N-b] of (a*L + sum A[a..N-b-1])).
    // For fixed b, let M = N-b. Then min over a in [0, M] of (a*L + sum A[a..M-1]).
    // = min over a in [0, M] of (a*L + prefix[M] - prefix[a])
    // = prefix[M] + min over a in [0, M] of (a*L - prefix[a])
    // = bestPrefix[M] (as defined above).
    // So answer = min over b in [0, N] of (b*R + bestPrefix[N-b]).
    // But wait, we also need to consider the suffix part. Let me re-derive.
    // sum = a*L + b*R + sum_{j=a}^{N-b-1} A[j]
    // = a*L + b*R + prefix[N-b] - prefix[a]
    // = b*R + (prefix[N-b] + min over a in [0, N-b] of (a*L - prefix[a]))
    // = b*R + bestPrefix[N-b].
    // So answer = min over b in [0, N] of (b*R + bestPrefix[N-b]).
    // Let's verify with sample 1: N=5, L=4, R=3, A=[5,5,0,6,3].
    // prefix = [0,5,10,10,16,19].
    // bestPrefix[0] = 0.
    // bestPrefix[1] = prefix[1] + min(0, 1*4 - 5) = 5 + min(0, -1) = 5 - 1 = 4.
    // bestPrefix[2] = prefix[2] + min(0, -1, 2*4-10) = 10 + min(0,-1,-2) = 10-2 = 8.
    // bestPrefix[3] = prefix[3] + min(0,-1,-2, 3*4-10) = 10 + min(0,-1,-2,2) = 10-2 = 8.
    // bestPrefix[4] = prefix[4] + min(0,-1,-2,2, 4*4-16) = 16 + min(0,-1,-2,2,0) = 16-2 = 14.
    // bestPrefix[5] = prefix[5] + min(0,-1,-2,2,0, 5*4-19) = 19 + min(0,-1,-2,2,0,1) = 19-2 = 17.
    // Now b=0: 0 + bestPrefix[5] = 17.
    // b=1: 3 + bestPrefix[4] = 3+14 = 17.
    // b=2: 6 + bestPrefix[3] = 6+8 = 14.
    // b=3: 9 + bestPrefix[2] = 9+8 = 17.
    // b=4: 12 + bestPrefix[1] = 12+4 = 16.
    // b=5: 15 + bestPrefix[0] = 15+0 = 15.
    // Min = 14. Correct!

    long long ans = LLONG_MAX;
    for (int b = 0; b <= N; b++) {
        ans = min(ans, b * R + bestPrefix[N - b]);
    }
    cout << ans << "\n";

    return 0;
}
