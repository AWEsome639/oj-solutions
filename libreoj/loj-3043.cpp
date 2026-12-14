#include <bits/stdc++.h>
using namespace std;
const long long MOD = 998244353;
int n, m;
vector<long long> A, S, mul;
void applyMul(int u, long long c){
    A[u]=A[u]*c%MOD;
    S[u]=S[u]*c%MOD;
    mul[u]=mul[u]*c%MOD;
}
void push(int u){
    if(mul[u]!=1){
        applyMul(u<<1, mul[u]);
        applyMul(u<<1|1, mul[u]);
        mul[u]=1;
    }
}
void build(int u,int l,int r){
    mul[u]=1; A[u]=S[u]=0;
    if(l==r) return;
    int mid=(l+r)>>1;
    build(u<<1,l,mid);
    build(u<<1|1,mid+1,r);
}
void modify(int u,int l,int r,int ql,int qr,long long a,long long b){
    if(ql<=l && r<=qr){
        A[u]=(a*A[u]%MOD+b)%MOD;
        S[u]=A[u];
        if(l!=r) S[u]=(S[u]+S[u<<1]+S[u<<1|1])%MOD;
        return;
    }
    push(u);
    int mid=(l+r)>>1;
    if(ql<=mid) modify(u<<1,l,mid,ql,qr,a,b);
    if(qr>mid) modify(u<<1|1,mid+1,r,ql,qr,a,b);
    S[u]=(A[u]+S[u<<1]+S[u<<1|1])%MOD;
}
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin>>n>>m;
    A.assign(4*n+5,0); S.assign(4*n+5,0); mul.assign(4*n+5,1);
    build(1,1,n);
    long long inv2=(MOD+1)/2;
    long long T=1;
    while(m--){
        int op; cin>>op;
        if(op==1){
            int l,r; cin>>l>>r;
            T=T*2%MOD;
            applyMul(1,2);
            modify(1,1,n,l,r,inv2,T*inv2%MOD);
        } else {
            cout<<S[1]<<"\n";
        }
    }
    return 0;
}
// Time: O(m log n), Memory: O(n)
