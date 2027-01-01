#include <bits/stdc++.h>
using namespace std;
int main(){
    int H,W,Y;
    if(scanf("%d %d %d",&H,&W,&Y)!=3) return 0;
    int n=H*W;
    vector<int> A(n);
    for(int i=0;i<n;i++) scanf("%d",&A[i]);
    const long long INF=1e18;
    vector<long long> dist(n,INF);
    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
    for(int i=0;i<H;i++) for(int j=0;j<W;j++){
        if(i==0||j==0||i==H-1||j==W-1){
            int id=i*W+j;
            dist[id]=A[id];
            pq.push({dist[id],id});
        }
    }
    while(!pq.empty()){
        auto [d,id]=pq.top(); pq.pop();
        if(d!=dist[id]) continue;
        int i=id/W, j=id%W;
        int di[4]={1,-1,0,0}, dj[4]={0,0,1,-1};
        for(int k=0;k<4;k++){
            int ni=i+di[k], nj=j+dj[k];
            if(ni<0||ni>=H||nj<0||nj>=W) continue;
            int nid=ni*W+nj;
            long long nd=max((long long)A[nid], d);
            if(nd<dist[nid]){ dist[nid]=nd; pq.push({nd,nid}); }
        }
    }
    int mx=100005;
    vector<long long> cnt(mx+2,0);
    for(int i=0;i<n;i++){ int t=(int)min<long long>(dist[i],mx); cnt[t]++; }
    // prefix
    for(int i=1;i<=mx+1;i++) cnt[i]+=cnt[i-1];
    for(int y=1;y<=Y;y++){
        int yy=min(y,mx+1);
        printf("%lld\n",(long long)n-cnt[yy]);
    }
    return 0;
}
