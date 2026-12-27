#include <bits/stdc++.h>
using namespace std;
static int spf[1000001];
static pair<long long,long long> canon(long long a){
    if(a==1) return {1,1};
    long long x=a; vector<pair<int,int>> f;
    while(x>1){ int p=spf[x]; int c=0; while(x%p==0){ x/=p; c++; } f.push_back({p,c}); }
    int g=0; for(auto &pr:f) g=std::gcd(g,pr.second);
    long long r=1;
    for(auto &pr:f){ for(int k=0;k<pr.second/g;k++) r*=pr.first; }
    return {r,g};
}
int main(){
    for(int i=0;i<=1000000;i++) spf[i]=i;
    spf[0]=0; spf[1]=1;
    for(int i=2;(long long)i*i<=1000000;i++) if(spf[i]==i) for(long long j=(long long)i*i;j<=1000000;j+=i) if(spf[j]==j) spf[j]=i;
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; scanf("%d",&n);
        long long bestA=0,bestB=0,bestR=0,bestE=0; bool has=false,bestOne=false; long double bestLog=0;
        for(int i=0;i<n;i++){
            long long a,b; scanf("%lld %lld",&a,&b);
            bool curOne=(a==1); long long r=1,e=1; long double lg=0;
            if(!curOne){ auto c=canon(a); r=c.first; e=c.second*b; lg=(long double)e*logl((long double)r); }
            bool better=false;
            if(!has) better=true;
            else if(bestOne && curOne) better=false;
            else if(bestOne && !curOne) better=true;
            else if(!bestOne && curOne) better=false;
            else if(r==bestR){ if(e>bestE) better=true; }
            else if(lg>bestLog) better=true;
            if(better){ has=true; bestA=a; bestB=b; bestOne=curOne; bestR=r; bestE=e; bestLog=lg; }
        }
        printf("%lld %lld\n",bestA,bestB);
    }
    return 0;
}
