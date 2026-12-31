#include <bits/stdc++.h>
using namespace std;
int seglo[1<<20], seghi[1<<20], SZ=1;
int N,Q;
void update(int p,int v){
    int i=p+SZ; if(v==-1){seglo[i]=INT_MAX; seghi[i]=INT_MIN;} else {seglo[i]=seghi[i]=v;}
    for(i>>=1;i>=1;i>>=1){ seglo[i]=min(seglo[2*i],seglo[2*i+1]); seghi[i]=max(seghi[2*i],seghi[2*i+1]); }
}
pair<int,int> qry(int l,int r){
    int lo=INT_MAX,hi=INT_MIN; l+=SZ; r+=SZ;
    while(l<=r){ if(l&1){lo=min(lo,seglo[l]); hi=max(hi,seghi[l]); l++;} if(!(r&1)){lo=min(lo,seglo[r]); hi=max(hi,seghi[r]); r--;} l>>=1; r>>=1;}
    return {lo,hi};
}
int main(){
    scanf("%d %d",&N,&Q);
    while(SZ<N) SZ<<=1;
    for(int i=0;i<2*SZ;i++){seglo[i]=INT_MAX; seghi[i]=INT_MIN;}
    for(int i=1;i<=N;i++){int v;scanf("%d",&v); update(i,v);}
    for(int q=0;q<Q;q++){
        int t;scanf("%d",&t);
        if(t==1){int i,x;scanf("%d %d",&i,&x); update(i,x);}
        else {int l,r;scanf("%d %d",&l,&r); auto p=qry(l,r); puts(p.first==INT_MAX||p.first==p.second?"Yes":"No");}
    }
    return 0;
}
