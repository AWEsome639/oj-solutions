#include <bits/stdc++.h>
typedef long long ll;typedef __int128 i128;
int main(){int N;if(scanf("%d",&N)!=1)return 0;
std::vector<ll> X(N),Y(N);
for(int i=0;i<N;i++)scanf("%lld %lld",&X[i],&Y[i]);
ll A,B;scanf("%lld %lld",&A,&B);
int cnt=0;
for(int i=0;i<N;i++){int j=(i+1)%N;
  ll y1=Y[i],y2=Y[j],x1=X[i],x2=X[j];
  bool up1=(y1>B),up2=(y2>B);
  if(up1==up2)continue;
  ll dy=y2-y1;
  i128 lhs=(i128)(A-x1)*dy;
  i128 rhs=(i128)(B-y1)*(x2-x1);
  bool cross=(dy>0)?(lhs<rhs):(lhs>rhs);
  if(cross)cnt++;
}
printf((cnt%2)?"INSIDE\n":"OUTSIDE\n");return 0;}
