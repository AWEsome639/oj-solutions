#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M; long long P; if(!(cin>>N>>M>>P)) return 0;
    vector<int> A(M),B(M); vector<long long> C(M);
    vector<vector<int>> radj(N);
    for(int i=0;i<M;i++){cin>>A[i]>>B[i]>>C[i]; --A[i]; --B[i]; radj[B[i]].push_back(A[i]);}
    // nodes that can reach N-1
    vector<char> toN(N,0); queue<int> q; toN[N-1]=1; q.push(N-1);
    while(!q.empty()){int u=q.front();q.pop(); for(int v:radj[u]) if(!toN[v]){toN[v]=1;q.push(v);} }
    const long long NEG = -(long long)4e18;
    vector<long long> d(N, NEG); d[0]=0;
    bool negcyc=false;
    for(int it=0; it<N; it++){
        bool upd=false;
        for(int i=0;i<M;i++){
            int u=A[i], v=B[i];
            if(!toN[v]) continue;              // useless edge (cannot lead to goal)
            if(d[u]==NEG) continue;
            long long w = P - C[i];            // cost added per traversal
            long long nd = d[u] - w;           // maximize coins -> cost = P - C, we maximize (C-P) accumulated
            if(nd > d[v]){ d[v]=nd; upd=true; if(it==N-1){ negcyc=true; } }
        }
        if(!upd) break;
    }
    if(negcyc) cout<<-1<<"\n"; else cout<<(d[N-1]<0?0LL:d[N-1])<<"\n";
    return 0;
}
