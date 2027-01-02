#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; cin >> N;
    vector<int> P(N+1, 0);
    vector<long long> D(N+1, 0);
    vector<vector<int>> ch(N+1);
    for (int i=1;i<=N;i++){
        cin >> P[i] >> D[i];
        ch[P[i]].push_back(i);
    }
    // BFS order from root 0
    vector<int> order; order.reserve(N+1);
    vector<int> q; q.push_back(0); order.push_back(0);
    for (size_t h=0; h<q.size(); h++){
        int v = q[h];
        for (int c : ch[v]) { q.push_back(c); order.push_back(c); }
    }
    vector<char> inf(N+1, 0);
    for (int i=1;i<=N;i++) if (D[i] > 0) inf[i] = 1;
    for (int k=(int)order.size()-1; k>=1; k--){
        int v = order[k];
        int a=0, b=0;
        for (int c : ch[v]) { if (inf[c]) a++; else b++; }
        if (!inf[v] && a > b) inf[v] = 1;
    }
    long long ans=0;
    for (int i=1;i<=N;i++) if (inf[i]) ans++;
    cout << ans << "\n";
    return 0;
}
