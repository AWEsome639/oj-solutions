#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N,M;
int par[100005]; ll pot[100005];
int find(int x){ if(par[x]==x) return x; int r=find(par[x]); pot[x]+=pot[par[x]]; par[x]=r; return r; }
int main(){
    scanf("%d %d",&N,&M);
    for(int i=1;i<=N;i++){ par[i]=i; pot[i]=0; }
    bool ok=true;
    for(int i=0;i<M;i++){
        int l,r,d; scanf("%d %d %d",&l,&r,&d);
        int a=find(l), b=find(r);
        if(a==b){ if(pot[l]-pot[r]!=d) ok=false; }
        else { par[b]=a; pot[b]=pot[l]-pot[r]-d; }
    }
    puts(ok?"Yes":"No");
    return 0;
}
