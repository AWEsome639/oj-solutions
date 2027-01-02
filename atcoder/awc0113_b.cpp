#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,K;cin>>N>>K;vector<ll>T(N+1);for(int i=1;i<=N;i++)cin>>T[i];
 vector<ll>d(N+3,0);ll cur=0;bool ok=true;
 for(int i=1;i<=N;i++){
  cur+=d[i];
  ll need=T[i]-cur;
  if(need<0){ok=false;break;}
  if(need>0){
   if(i+K-1>N){ok=false;break;}
   d[i]+=need;d[i+K]-=need;cur+=need;
  }
 }
 cout<<(ok?"Yes":"No")<<endl;return 0;}
