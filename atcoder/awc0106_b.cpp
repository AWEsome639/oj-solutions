#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N, M, K; cin >> N >> M >> K;
    vector<long long> H(N), W(N);
    for (int i=0;i<N;i++) cin >> H[i];
    vector<double> w(N);
    for (int i=0;i<N;i++){ cin >> W[i]; w[i] = (double)W[i]; }
    vector<vector<int>> adj(N);
    for (int j=0;j<M;j++){
        int u,v; cin >> u >> v; --u; --v;
        adj[u].push_back(v); adj[v].push_back(u);
    }
    vector<char> dam(N, 0);
    for (int k=0;k<K;k++){ int s; cin >> s; dam[s-1] = 1; }
    vector<int> ord(N);
    for (int i=0;i<N;i++) ord[i] = i;
    sort(ord.begin(), ord.end(), [&](int a, int b){ return H[a] > H[b]; });
    for (int idx : ord){
        if (dam[idx]) continue;
        vector<int> down;
        for (int nb : adj[idx]) if (H[nb] < H[idx]) down.push_back(nb);
        if (down.empty()) continue;
        double share = w[idx] / (double)down.size();
        for (int nb : down) w[nb] += share;
        w[idx] = 0.0;
    }
    cout.setf(ios::fixed); cout << setprecision(10);
    for (int i=0;i<N;i++){
        if (i) cout << " ";
        cout << w[i];
    }
    cout << "\n";
    return 0;
}
