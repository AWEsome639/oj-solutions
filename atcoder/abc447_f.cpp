#include <bits/stdc++.h>
using namespace std;

int main(){
    int Q;
    if(scanf("%d",&Q)!=1) return 0;
    while(Q--){
        int N; if(scanf("%d",&N)!=1) return 0;
        vector<vector<int>> g(N);
        for(int i=0;i<N-1;i++){
            int a,b; if(scanf("%d %d",&a,&b)!=2) return 0;
            --a;--b; g[a].push_back(b); g[b].push_back(a);
        }
        vector<int> par(N,-1), order; order.reserve(N);
        vector<int> st; st.reserve(N); st.push_back(0); par[0]=-2;
        while(!st.empty()){
            int v=st.back(); st.pop_back(); order.push_back(v);
            for(int to: g[v]) if(par[to]==-1){ par[to]=v; st.push_back(to); }
        }
        vector<int> D(N,0);
        int ans=0;
        for(int idx=N-1; idx>=0; --idx){
            int v=order[idx];
            int ch=0, m1=0, m2=0;
            for(int to: g[v]){
                if(to==par[v]) continue;
                ++ch;
                int d=D[to];
                if(d>m1){ m2=m1; m1=d; } else if(d>m2){ m2=d; }
            }
            int d;
            if(ch>=3 && m1>0) d=1+m1;
            else if(ch>=2) d=1;
            else d=0;
            D[v]=d;
            int deg=(int)g[v].size();
            if(deg>=2 && ans<1) ans=1;
            if(deg>=3 && m1>0 && ans<1+m1) ans=1+m1;
            if(deg>=4 && m2>0 && ans<1+m1+m2) ans=1+m1+m2;
        }
        printf("%d\n",ans);
    }
    return 0;
}
