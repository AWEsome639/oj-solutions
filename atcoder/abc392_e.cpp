#include <bits/stdc++.h>
using namespace std;
static int par[200005];
int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
bool uni(int a,int b){a=find(a);b=find(b);if(a==b)return false;par[a]=b;return true;}
int U[200005],V[200005],spare[200005],roots[200005];
int main(){
    int N,M; scanf("%d %d",&N,&M);
    for(int i=1;i<=N;i++) par[i]=i;
    int sn=0;
    for(int i=1;i<=M;i++){scanf("%d %d",&U[i],&V[i]); if(!uni(U[i],V[i])) spare[sn++]=i;}
    int rn=0;
    for(int v=1;v<=N;v++) if(find(v)==v) roots[rn++]=v;
    vector<int> oe,of,ot;
    int sp=0;
    for(int k=0;k<rn;k++){
        int r=roots[k];
        while(find(r)!=find(1) && sp<sn){
            int e=spare[sp++];
            if(find(U[e])==find(1)){ oe.push_back(e); of.push_back(V[e]); ot.push_back(r); uni(U[e],r); }
            else { oe.push_back(e); of.push_back(V[e]); ot.push_back(1); uni(U[e],1); }
        }
    }
    printf("%d\n",(int)oe.size());
    for(int i=0;i<(int)oe.size();i++) printf("%d %d %d\n",oe[i],of[i],ot[i]);
    return 0;
}
