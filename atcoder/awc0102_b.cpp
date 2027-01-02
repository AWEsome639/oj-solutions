#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N, M; cin >> N >> M;
    vector<long long> R(N);
    for (int i=0;i<N;i++) cin >> R[i];
    long long mn = -1;
    for (int j=0;j<M;j++){ long long s; cin >> s; if (mn < 0 || s < mn) mn = s; }
    long long cnt = 0;
    for (int i=0;i<N;i++) if (R[i] <= mn) cnt++;
    cout << cnt << "\n";
    return 0;
}
