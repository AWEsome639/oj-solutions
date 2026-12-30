#include <cstdio>
#include <vector>
#include <unordered_map>
#include <deque>
using namespace std;
int main(){
    int M, N;
    if (scanf("%d %d", &M, &N) != 2) return 0;
    vector<int> fr(M), to_(M), lb(M);
    vector<vector<int>> out(N);
    unordered_map<long long, vector<int>> by;
    by.reserve((size_t)M*4+10);
    for (int i=0;i<M;i++){
        scanf("%d %d %d", &fr[i], &to_[i], &lb[i]);
        out[fr[i]].push_back(i);
        by[(long long)fr[i]*2005 + lb[i]].push_back(i);
    }
    vector<char> vis0((size_t)N*N, 0), vis1((size_t)N*N, 0);
    deque<pair<int,int>> q0, q1;
    vis0[0] = 1; q0.push_back({0,0});
    bool found = false;
    while ((!q0.empty() || !q1.empty()) && !found){
        int u, v, flag;
        if (!q0.empty()){ pair<int,int> s=q0.front(); q0.pop_front(); u=s.first; v=s.second; flag=0; }
        else { pair<int,int> s=q1.front(); q1.pop_front(); u=s.first; v=s.second; flag=1; }
        for (int ei : out[u]){
            int L = lb[ei];
            auto it = by.find((long long)v*2005 + L);
            if (it == by.end()) continue;
            for (int e2 : it->second){
                int nu = to_[ei], nv = to_[e2];
                int nf = flag;
                if (!nf) nf = (u != v) ? 1 : (ei != e2 ? 1 : 0);
                size_t idx = (size_t)nu*N + nv;
                if (nf){ if (!vis1[idx]){ vis1[idx]=1; q1.push_back({nu,nv}); } if (nu==1&&nv==1) found=true; }
                else { if (!vis0[idx]){ vis0[idx]=1; q0.push_back({nu,nv}); } }
                if (found) break;
            }
            if (found) break;
        }
    }
    printf("%s\n", found ? "YES" : "NO");
    return 0;
}
