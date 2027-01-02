#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N, M, Q; cin >> N >> M >> Q;
    vector<long long> A(N+1);
    for (int i=1;i<=N;i++) cin >> A[i];
    vector<int> C(M+1);
    for (int j=1;j<=M;j++) cin >> C[j];
    vector<priority_queue<long long, vector<long long>, greater<long long>>> heaps(M+1);
    for (int k=0;k<Q;k++){
        int p, d; cin >> p >> d;
        auto &h = heaps[d];
        long long pri = A[p];
        if ((int)h.size() < C[d]) h.push(pri);
        else if (!h.empty() && pri > h.top()){ h.pop(); h.push(pri); }
    }
    for (int j=1;j<=M;j++){
        if (j > 1) cout << " ";
        cout << heaps[j].size();
    }
    cout << "\n";
    return 0;
}
