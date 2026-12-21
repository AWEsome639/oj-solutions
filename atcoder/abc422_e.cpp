#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<ll>x(N),y(N);for(int i=0;i<N;i++)scanf("%lld %lld",&x[i],&y[i]);
 mt19937_64 rng(123456789ULL);
 for(int it=0;it<100;it++){int i=(int)(rng()%N);int j=(int)(rng()%N);while(j==i)j=(int)(rng()%N);
   ll dx=x[j]-x[i],dy=y[j]-y[i];ll a=dy,b=-dx;__int128 c=-((__int128)a*x[i]+(__int128)b*y[i]);
   int cnt=0;for(int k=0;k<N;k++){__int128 v=(__int128)a*x[k]+(__int128)b*y[k]+c;if(v==0)cnt++;}
   if(cnt*2>N){printf("Yes\n%lld %lld %lld\n",a,b,(ll)c);return 0;}
 }
 printf("No\n");return 0;}
