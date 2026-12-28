#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    while(T--){
        int n; cin>>n;
        int m=n-2;
        vector<array<int,3>> tri(m);
        for(int i=0;i<m;i++) cin>>tri[i][0]>>tri[i][1]>>tri[i][2];
        unordered_map<long long,int> em;
        em.reserve((size_t)(3*m*2+10));
        vector<int> deg(m,0);
        auto addEdge=[&](int u,int v,int idx){
            if(u>v) swap(u,v);
            long long key=(long long)u*100000LL+v;
            auto it=em.find(key);
            if(it==em.end()) em.emplace(key,idx);
            else { int other=it->second; deg[idx]++; deg[other]++; }
        };
        for(int i=0;i<m;i++){
            int a=tri[i][0], b=tri[i][1], c=tri[i][2];
            addEdge(a,b,i); addEdge(b,c,i); addEdge(c,a,i);
        }
        int d=deg[0];
        bool ans = (d<=1) || ((n-3)%2==1);
        cout << (ans?"YES":"NO") << "\n";
    }
    return 0;
}
