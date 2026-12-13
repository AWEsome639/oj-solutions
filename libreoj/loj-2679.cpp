#include <bits/stdc++.h>
using namespace std;

int M, N;
vector<int> A;
int L[1005], R[1005];

bool ok(int k) {
    int sl = 0, sr = 0;
    for (int t = M; t >= 1; --t) {
        sl += L[t];
        sr += R[t];
        // inner boxes of size >= t must be packed into outer boxes of size > t
        if (sl > sr - R[t]) return false;
    }
    return true;
}

int main() {
    scanf("%d%d", &M, &N);
    A.resize(N);
    for (int i = 0; i < N; ++i) scanf("%d", &A[i]);
    int ans = 0;
    for (int k = 1; k <= N / 2; ++k) {
        L[A[k - 1]]++;
        R[A[k - 1]]--;
        R[A[2 * k - 2]]++;
        R[A[2 * k - 1]]++;
        if (ok(k)) ans = k;
    }
    printf("%d\n", ans);
    return 0;
}
// Time: O(N * M), Memory: O(M)
