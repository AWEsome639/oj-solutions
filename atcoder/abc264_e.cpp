#include <bits/stdc++.h>
using namespace std;
int par[200005], sz[200005];
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
void uni(int a,int b){a=find(a);b=find(b);if(a==b)return;if(sz[a]<sz[b])swap(a,b);par[b]=a;sz[a]+=sz[b];}
int U[500005],V[500005];
int main(){
    int N,M,E; scanf("%d %d %d",&N,&M,&E);
    for(int i=1;i<=N+M;i++){par[i]=i;sz[i]=(i<=N)?1:0;}
    int P=M? N+1: N+1; // representative power plant node
    int pp=N+1;
    for(int i=1;i<=E;i++){
        int u,v; scanf("%d %d",&u,&v);
        U[i]=u;V[i]=v;
        if(u>N) u=pp;
        if(v>N) v=pp;
        U[i]= (U[i]>N)? pp: U[i];
        V[i]= (V[i]>N)? pp: V[i];
    }
    int Q; scanf("%d",&Q);
    vector<int> X(Q); vector<char> broken(E+1,0);
    for(int i=0;i<Q;i++){ scanf("%d",&X[i]); broken[X[i]]=1; }
    for(int i=1;i<=E;i++) if(!broken[i]) uni(U[i],V[i]);
    int root=find(pp);
    vector<int> ans(Q);
    for(int i=Q-1;i>=0;i--){
        ans[i]=sz[find(pp)];
        uni(U[X[i]],V[X[i]]);
    }
    for(int i=0;i<Q;i++) printf("%d\n",ans[i]);
    return 0;
}
