#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){ll X;if(scanf("%lld",&X)!=1)return 0;int Q;scanf("%d",&Q);
 priority_queue<ll> low; priority_queue<ll,vector<ll>,greater<ll>> high;
 auto add=[&](ll v){ if(low.empty()||v<=low.top())low.push(v); else high.push(v); };
 auto rebal=[&](){ while(low.size()>high.size()+1){high.push(low.top());low.pop();} while(low.size()<high.size()){low.push(high.top());high.pop();} };
 add(X);rebal();
 string out;out.reserve((size_t)Q*12);
 for(int qi=0;qi<Q;qi++){ll a,b;scanf("%lld %lld",&a,&b);add(a);add(b);rebal();out+=to_string(low.top());out+='\n';}
 fputs(out.c_str(),stdout);return 0;}
