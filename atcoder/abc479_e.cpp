#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(!(cin>>N)) return 0;
    vector<int> A(N-1),B(N-1);
    vector<vector<pair<int,int>>> g(N+1);
    for(int i=1;i<=N-1;i++){
        cin>>A[i-1]>>B[i-1];
        g[A[i-1]].push_back({B[i-1],i});
        g[B[i-1]].push_back({A[i-1],i});
    }
    vector<int> par(N+1,0), parE(N+1,0), order; order.reserve(N);
    vector<int> tin(N+1,0), tout(N+1,0), sz(N+1,0);
    // iterative dfs from 1
    vector<int> it(N+1,0);
    vector<int> st; st.push_back(1); par[1]=0; parE[1]=0;
    while(!st.empty()){
        int v=st.back();
        if(it[v]==0){ tin[v]= (int)order.size(); order.push_back(v); }
        if(it[v] < (int)g[v].size()){
            auto [to,e]=g[v][it[v]++];
            if(to==par[v]) continue;
            par[to]=v; parE[to]=e; st.push_back(to);
        } else {
            tout[v]=(int)order.size();
            sz[v]=tout[v]-tin[v];
            st.pop_back();
        }
    }
    long long M = (long long)(N-1)*N/2; // sum 1..N-1
    (void)M;
    vector<long long> diff(N+1,0);
    long long base=0;
    for(int v=2; v<=N; v++){
        int e = parE[v];
        long long s = sz[v];
        if(s*2 > N){ // larger side is subtree
            diff[tin[v]] += e;
            diff[tout[v]] += -e;
        } else {
            base += e;
            diff[tin[v]] -= e;
            diff[tout[v]] += e;
        }
    }
    vector<long long> x(N+1,0);
    long long cur=0;
    for(int i=0;i<N;i++){
        cur += diff[i];
        x[order[i]] = base + cur;
    }
    for(int i=1;i<=N;i++){
        if(i>1) cout<<' ';
        cout<<x[i];
    }
    cout<<"\n";
    return 0;
}
