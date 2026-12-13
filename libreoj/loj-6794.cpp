#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
vector<ll> dd;
int n;
void addSeg(int l,int r,ll A,ll B,int sign){
    if(l>r) return;
    ll v0=A+B*l, v1=A+B*r;
    dd[l]+=sign*v0;
    if(l+1<=n+1) dd[l+1]+=sign*(B-v0);
    if(r+1<=n+1) dd[r+1]+=sign*(-v1-B);
    if(r+2<=n+1) dd[r+2]+=sign*v1;
}
int main(){
    int k; scanf("%d %d",&n,&k);
    dd.assign(n+3,0);
    for(int i=0;i<k;i++){
        char op[4]; int l,r; scanf("%s %d %d",op,&l,&r);
        if(op[0]=='R') addSeg(l,r,1,0,1);
        else if(op[0]=='D') addSeg(l,r,-1,0,1);
        else if(op[0]=='H'){
            int L=r-l+1;
            int ml=l+(L-1)/2;
            addSeg(l,ml,1-l,1,1);
            addSeg(ml+1,r,r+1,-1,1);
        } else {
            int L=r-l+1;
            int ml=l+(L-1)/2;
            addSeg(l,ml,1-l,1,-1);
            addSeg(ml+1,r,r+1,-1,-1);
        }
    }
    vector<ll> b(n+2,0), a(n+2,0);
    ll cur=0;
    for(int i=1;i<=n;i++){
        cur+=dd[i];
        b[i]=cur;
    }
    cur=0;
    for(int i=1;i<=n;i++){
        cur+=b[i];
        a[i]=cur;
    }
    for(int i=1;i<=n;i++) printf("%lld\n",a[i]);
    return 0;
}
// Time: O(n+k), Memory: O(n)
