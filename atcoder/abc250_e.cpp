#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    vector<int> a(N), b(N);
    for(int i=0;i<N;i++) scanf("%d",&a[i]);
    for(int i=0;i<N;i++) scanf("%d",&b[i]);
    unordered_map<int,int> fA, fB;
    fA.reserve(N*2+10); fB.reserve(N*2+10);
    for(int i=0;i<N;i++){ if(!fA.count(a[i])) fA[a[i]]=i+1; }
    for(int i=0;i<N;i++){ if(!fB.count(b[i])) fB[b[i]]=i+1; }
    const int INF=1e9;
    vector<int> maxfb(N+1,0), disA(N+1,0), disB(N+1,0);
    int cur=0, cnt=0;
    for(int x=1;x<=N;x++){
        if(fA[a[x-1]]==x){
            auto it=fB.find(a[x-1]);
            int p = (it==fB.end()? INF : it->second);
            if(p>cur) cur=p;
            cnt++;
        }
        maxfb[x]=cur; disA[x]=cnt;
    }
    cnt=0;
    for(int y=1;y<=N;y++){
        if(fB[b[y-1]]==y) cnt++;
        disB[y]=cnt;
    }
    int Q; scanf("%d",&Q);
    while(Q--){
        int x,y; scanf("%d %d",&x,&y);
        if(maxfb[x]<=y && disA[x]==disB[y]) printf("Yes\n");
        else printf("No\n");
    }
    return 0;
}
