#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll NEG = LLONG_MIN/4;
int N,Q,sz;
vector<ll> t0,t1,t2,t3;
void upd(int pos, ll x, ll y){
    int i = pos + sz;
    t0[i]=x+y; t1[i]=x-y; t2[i]=-x+y; t3[i]=-x-y;
    for(i>>=1; i>=1; i>>=1){
        t0[i]=max(t0[2*i],t0[2*i+1]);
        t1[i]=max(t1[2*i],t1[2*i+1]);
        t2[i]=max(t2[2*i],t2[2*i+1]);
        t3[i]=max(t3[2*i],t3[2*i+1]);
    }
}
int main(){
    if(scanf("%d %d",&N,&Q)!=2) return 0;
    vector<ll> X(N),Y(N);
    sz=1; while(sz<N) sz<<=1;
    t0.assign(2*sz,NEG); t1.assign(2*sz,NEG); t2.assign(2*sz,NEG); t3.assign(2*sz,NEG);
    for(int i=0;i<N;i++){ scanf("%lld %lld",&X[i],&Y[i]); upd(i,X[i],Y[i]); }
    while(Q--){
        int ty; scanf("%d",&ty);
        if(ty==1){ int i; ll x,y; scanf("%d %lld %lld",&i,&x,&y); i--; upd(i,x,y); }
        else {
            int L,R; ll x,y; scanf("%d %d %lld %lld",&L,&R,&x,&y); L--; R--;
            ll a0=NEG,a1=NEG,a2=NEG,a3=NEG;
            int l=L+sz, r=R+sz+1;
            while(l<r){
                if(l&1){ a0=max(a0,t0[l]); a1=max(a1,t1[l]); a2=max(a2,t2[l]); a3=max(a3,t3[l]); l++; }
                if(r&1){ r--; a0=max(a0,t0[r]); a1=max(a1,t1[r]); a2=max(a2,t2[r]); a3=max(a3,t3[r]); }
                l>>=1; r>>=1;
            }
            ll best=max(max(a0-(x+y), a1-(x-y)), max(a2-(-x+y), a3-(-x-y)));
            printf("%lld\n", best);
        }
    }
    return 0;
}
