#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int Q;scanf("%d",&Q);deque<pair<ll,ll>> dq;string out;
 while(Q--){int t;scanf("%d",&t);
   if(t==1){ ll c,x;scanf("%lld %lld",&c,&x); dq.push_back(make_pair(x,c)); }
   else { ll k;scanf("%lld",&k); ll s=0; while(k>0){ ll v=dq.front().first, c=dq.front().second; ll take=min(c,k); s+=take*v; k-=take; dq.front().second-=take; if(dq.front().second==0) dq.pop_front(); } out+=to_string(s); out+='\n'; }
 }
 fputs(out.c_str(),stdout); return 0;}
