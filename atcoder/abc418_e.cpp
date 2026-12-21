#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll mygcd(ll a,ll b){while(b){ll t=a%b;a=b;b=t;}return a;}
int main(){int N;scanf("%d",&N);vector<ll>X(N),Y(N);for(int i=0;i<N;i++)scanf("%lld %lld",&X[i],&Y[i]);
 int P=N*(N-1)/2; vector<ll> dir(P), mid(P); int idx=0;
 for(int i=0;i<N;i++)for(int j=i+1;j<N;j++){ ll dx=X[j]-X[i], dy=Y[j]-Y[i]; ll g=mygcd(llabs(dx),llabs(dy)); dx/=g; dy/=g; if(dx<0||(dx==0&&dy<0)){dx=-dx;dy=-dy;} dir[idx]=(dx+10000000LL)*20000001LL+(dy+10000000LL); mid[idx]=(X[i]+X[j])*20000001LL+(Y[i]+Y[j]); idx++; }
 sort(dir.begin(),dir.end()); sort(mid.begin(),mid.end()); ll ans=0;
 for(int i=0;i<P;){int j=i;while(j<P&&dir[j]==dir[i])j++; ll k=j-i; ans+=k*(k-1)/2; i=j;}
 for(int i=0;i<P;){int j=i;while(j<P&&mid[j]==mid[i])j++; ll k=j-i; ans-=k*(k-1)/2; i=j;}
 printf("%lld\n",ans);return 0;}
