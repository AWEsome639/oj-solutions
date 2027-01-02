#include <bits/stdc++.h>
using namespace std;
int par[200005];
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
void uni(int a,int b){ a=find(a); b=find(b); if(a!=b) par[a]=b; }
int main(){
    int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
    for(int i=1;i<=N+M;i++) par[i]=i;
    for(int i=1;i<=N;i++){
        int k; scanf("%d",&k);
        for(int j=0;j<k;j++){ int l; scanf("%d",&l); uni(i, N+l); }
    }
    int r=find(1);
    for(int i=2;i<=N;i++) if(find(i)!=r){ puts("NO"); return 0; }
    puts("YES");
    return 0;
}
