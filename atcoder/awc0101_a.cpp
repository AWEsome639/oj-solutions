#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N, M; cin >> N >> M;
    vector<long long> need(N);
    for (int i=0;i<N;i++) cin >> need[i];
    vector<long long> T(N, 0);
    for (int j=0;j<M;j++){
        int u,v; long long w; cin >> u >> v >> w;
        T[u-1] += w; T[v-1] += w;
    }
    long long cnt=0;
    for (int i=0;i<N;i++) if (T[i] < need[i]) cnt++;
    cout << cnt << "\n";
    return 0;
}
