#include <bits/stdc++.h>
using namespace std;
int N,Q;
char S[500005];
int seg[1<<21], SZ=1;
void setv(int i,int mask){ int p=i+SZ; seg[p]=mask; for(p>>=1;p>=1;p>>=1) seg[p]=seg[2*p]|seg[2*p+1]; }
int qry(int l,int r){ int res=0; l+=SZ; r+=SZ; while(l<=r){ if(l&1) res|=seg[l++]; if(!(r&1)) res|=seg[r--]; l>>=1; r>>=1;} return res; }
int main(){
    scanf("%d",&N); scanf("%s",S);
    while(SZ<N) SZ<<=1;
    for(int i=0;i<N;i++) setv(i, 1<<(S[i]-'a'));
    scanf("%d",&Q);
    for(int q=0;q<Q;q++){
        int t; scanf("%d",&t);
        if(t==1){ int i; char c[4]; scanf("%d %s",&i,c); i--; setv(i, 1<<(c[0]-'a')); }
        else { int l,r; scanf("%d %d",&l,&r); l--;r--; printf("%d\n", __builtin_popcount(qry(l,r))); }
    }
    return 0;
}
