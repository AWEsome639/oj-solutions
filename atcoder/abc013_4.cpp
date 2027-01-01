#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M; long long D;
    if(!(cin>>N>>M>>D)) return 0;
    vector<int> a(N);                      // a[line] = thread id currently on that line
    for(int i=0;i<N;i++) a[i]=i;
    for(int i=0;i<M;i++){ int t; cin>>t; --t; swap(a[t],a[t+1]); }
    vector<int> perm(N);                   // perm[start] = end line after one amida
    for(int line=0;line<N;line++) perm[a[line]]=line;
    vector<char> vis(N,0);
    vector<int> ans(N);
    for(int i=0;i<N;i++){
        if(vis[i]) continue;
        vector<int> cyc; int u=i;
        while(!vis[u]){ vis[u]=1; cyc.push_back(u); u=perm[u]; }
        int L=cyc.size(); long long sh=D%L;
        for(int j=0;j<L;j++) ans[cyc[j]]=cyc[(j+sh)%L];
    }
    for(int i=0;i<N;i++) cout<<ans[i]+1<<"\n";
    return 0;
}
