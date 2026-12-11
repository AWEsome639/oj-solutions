#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<ll> A(N + 1), B(N + 1);
    for (int i = 1; i <= N; i++) cin >> A[i];
    for (int i = 1; i <= N; i++) cin >> B[i];
    map<ll, ll> cnt;
    cnt[A[1]] += 1;
    for (int j = 2; j <= N; j++) cnt[B[j]] += 1;
    for (int i = 2; i <= N; i++) cnt[A[i]] += 1;
    if (N >= 2) {
        vector<ll> PA(N + 1), PB(N + 1);
        PA[2] = A[2];
        for (int i = 3; i <= N; i++) PA[i] = max(PA[i - 1], A[i]);
        PB[2] = B[2];
        for (int j = 3; j <= N; j++) PB[j] = max(PB[j - 1], B[j]);
        vector<ll> cntPB(N + 2, 0);
        for (int i = 2; i <= N; i++) {
            int lo = 2, hi = N, j0 = N + 1;
            while (lo <= hi) {
                int mid = (lo + hi) / 2;
                if (PB[mid] >= PA[i]) { j0 = mid; hi = mid - 1; }
                else lo = mid + 1;
            }
            if (j0 > 2) cnt[PA[i]] += (ll)(j0 - 2);
            for (int j = j0; j <= N; j++) cntPB[j] += 1;
        }
        for (int j = 2; j <= N; j++)
            if (cntPB[j]) cnt[PB[j]] += cntPB[j];
    }
    ll bestc = -1, bestv = 0;
    for (map<ll, ll>::iterator it = cnt.begin(); it != cnt.end(); ++it) {
        if (it->second > bestc || (it->second == bestc && it->first > bestv)) {
            bestc = it->second;
            bestv = it->first;
        }
    }
    cout << bestv << " " << bestc << "\n";
    return 0;
}
