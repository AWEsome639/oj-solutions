#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static int primes_[105];
static void genprimes(){
    int c=0;
    for(int x=2;c<100;x++){
        bool ok=true;
        for(int d=2;(ll)d*d<=x;d++) if(x%d==0){ ok=false; break; }
        if(ok) primes_[c++]=x;
    }
}
static inline ll digitSum(ll x,int p){
    ll s=0;
    while(x){ s+=x%p; x/=p; }
    return s;
}
// fast input
static char *IBUF; static size_t IPOS=0, ILEN=0;
static inline int gch(){ return IPOS<ILEN ? (unsigned char)IBUF[IPOS++] : -1; }
static inline ll readint(){
    int c=gch(); while(c!=-1 && (c<'0'||c>'9')) c=gch();
    if(c==-1) return -1;
    ll x=0;
    while(c>='0'&&c<='9'){ x=x*10+(c-'0'); c=gch(); }
    return x;
}
int main(){
    genprimes();
    { size_t cap=1<<22; IBUF=(char*)malloc(cap); size_t n;
      while((n=fread(IBUF+ILEN,1,cap-ILEN,stdin))>0){ ILEN+=n; if(ILEN==cap){ cap*=2; IBUF=(char*)realloc(IBUF,cap);} } }
    ll T=readint(); if(T<0) return 0;
    string out; out.reserve(1<<20); char buf[32];
    while(T--){
        ll m=readint();
        ll ans=1;
        for(ll i=0;i<m;i++){
            ll e=readint();
            if(e==0) continue;
            ll p=primes_[i];
            ll n;
            if(e<p){ 
                n=e*p;
            } else if(p==2){
                ll E=e;
                ll lo=0, hi=(E>>1)+66;
                while(lo<hi){ ll mid=(lo+hi)>>1; ll g=2*mid-(ll)__builtin_popcountll((ull)mid); if(g>=E) hi=mid; else lo=mid+1; }
                n=2*lo;
            } else {
                ll E=e*(p-1);
                ll q=E/p; if(q*p<E) q++;
                ll s=digitSum(q,p);
                while(p*q-s<E){
                    ll t=q,k=0;
                    while(t%p==p-1){ k++; t/=p; }
                    s = s+1-(p-1)*k;
                    q++;
                }
                n=p*q;
            }
            if(n>ans) ans=n;
        }
        int len=snprintf(buf,sizeof(buf),"%lld\n",ans);
        out.append(buf,len);
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
