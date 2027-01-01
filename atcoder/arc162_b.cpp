#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    if(!(cin>>N)) return 0;
    vector<int> a(N);
    for(int i=0;i<N;i++) cin>>a[i];
    long long inv=0;
    for(int i=0;i<N;i++) for(int j=i+1;j<N;j++) if(a[i]>a[j]) inv++;
    if(inv&1){ cout<<"No\n"; return 0; }
    vector<int> pos(N+1);
    auto rebuild=[&](){ for(int i=0;i<N;i++) pos[a[i]]=i; };
    rebuild();
    vector<pair<int,int>> ops;
    auto apply=[&](int i,int j){
        ops.push_back({i,j});
        vector<int> rem; rem.reserve(N-2);
        for(int t=0;t<N;t++) if(t!=i && t!=i+1) rem.push_back(a[t]);
        vector<int> b; b.reserve(N);
        for(int t=0;t<j;t++) b.push_back(rem[t]);
        b.push_back(a[i]); b.push_back(a[i+1]);
        for(int t=j;t<(int)rem.size();t++) b.push_back(rem[t]);
        a=b; rebuild();
    };
    for(int v=1;v<=N-1;v++){
        int p=pos[v];
        if(p==v-1) continue;
        if(p==N-1){
            if(v==N-1){ cout<<"No\n"; return 0; }
            apply(N-2, v-1);          // pair (prev,v) lands at v-1,v -> v at index v
            p=pos[v];
        }
        if(!(p<=N-2)){ cout<<"No\n"; return 0; }
        apply(p, v-1);
    }
    for(int i=0;i<N;i++) if(a[i]!=i+1){ cout<<"No\n"; return 0; }
    if((int)ops.size()>2000){ cout<<"No\n"; return 0; }
    cout<<"Yes\n"<<ops.size()<<"\n";
    for(auto&o:ops) cout<<o.first+1<<" "<<o.second<<"\n";
    return 0;
}
