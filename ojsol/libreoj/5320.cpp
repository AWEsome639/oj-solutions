#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T,N; cin>>T>>N;
    vector<int> a(N), last(T,-1);
    for(int i=0;i<N;i++){ cin>>a[i]; last[a[i]]=i; }
    vector<char> vis(T,0);
    int R_min=N;
    for(int i=N-1;i>=0;i--){
        if(vis[a[i]]) break;
        vis[a[i]]=1; R_min=i;
    }
    fill(vis.begin(),vis.end(),0);
    int M=-1, bestP=-1, bestQ=R_min;
    long long bestScore=N-R_min;
    for(int p=0;p<N;p++){
        int x=a[p];
        if(vis[x]) break;
        vis[x]=1; M=max(M,last[x]);
        int q=min(N,max(R_min,M+1));
        long long score=(long long)(p+1)+(N-q);
        if(score>bestScore){ bestScore=score; bestP=p; bestQ=q; }
    }
    cout<<bestP+1<<" "<<bestQ-1<<"\n";
    return 0;
}
