#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N, M; cin >> N >> M;
    vector<long long> A(N);
    for (int i=0;i<N;i++) cin >> A[i];
    vector<long long> B(M);
    for (int j=0;j<M;j++) cin >> B[j];
    sort(B.begin(), B.end());
    long long lo = LLONG_MIN/4, hi = LLONG_MAX/4;
    for (int i=0;i<N;i++){
        // nearest restricted below/above
        // find greatest B < A[i] and smallest B > A[i]
        long long x = A[i];
        auto it = lower_bound(B.begin(), B.end(), x);
        if (it != B.end()) hi = min(hi, *it);
        if (it != B.begin()) lo = max(lo, *(it-1));
    }
    // 所有 A_i 都落在开区间 (lo, hi) 内，需存在整点 T：lo+1 <= hi-1
    if (lo + 1 > hi - 1){ cout << -1 << "\n"; return 0; }
    sort(A.begin(), A.end());
    long long med = A[N/2]; // 中位数必为某个 A_i，合法
    long long cost = 0;
    for (int i=0;i<N;i++) cost += llabs(A[i] - med);
    cout << cost << "\n";
    return 0;
}
