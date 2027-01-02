#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N, M; cin >> N >> M;
    vector<long long> P(N);
    for (int i=0;i<N;i++) cin >> P[i];
    for (int j=0;j<M;j++){
        int t; long long v; cin >> t >> v;
        P[t-1] = max(P[t-1] + v, 0LL);
    }
    for (int i=0;i<N;i++){
        if (i) cout << " ";
        cout << P[i];
    }
    cout << "\n";
    return 0;
}
