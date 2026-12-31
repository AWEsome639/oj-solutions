#include <bits/stdc++.h>
using namespace std;
static int par[100005], sz[100005];
static int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){
    int N,M,Q;
    while(scanf("%d %d %d",&N,&M,&Q)==3){
        vector<array<int,3>> e(M);
        for(int i=0;i<M;i++){ int a,b,x; scanf("%d %d %d",&a,&b,&x); e[i]={x,a,b}; }
        vector<array<int,3>> qs(Q);
        for(int i=0;i<Q;i++){ int a,y; scanf("%d %d",&a,&y); qs[i]={y,a,i}; }
        vector<int> ans(Q,0);
        sort(e.begin(), e.end(), [](const array<int,3>&u,const array<int,3>&v){ return u[0]>v[0]; });
        sort(qs.begin(), qs.end(), [](const array<int,3>&u,const array<int,3>&v){ return u[0]>v[0]; });
        for(int i=0;i<N;i++){ par[i]=i; sz[i]=1; }
        int ptr=0;
        for(int i=0;i<Q;i++){
            int y=qs[i][0], a=qs[i][1], id=qs[i][2];
            while(ptr<M && e[ptr][0]>=y){
                int ra=find(e[ptr][1]), rb=find(e[ptr][2]);
                if(ra!=rb){ if(sz[ra]<sz[rb]) swap(ra,rb); par[rb]=ra; sz[ra]+=sz[rb]; }
                ptr++;
            }
            ans[id]=sz[find(a)];
        }
        for(int i=0;i<Q;i++) printf("%d\n",ans[i]);
    }
    return 0;
}
