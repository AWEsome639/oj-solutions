#include <bits/stdc++.h>
typedef long long ll;typedef __int128 i128;
int main(){int N;if(scanf("%d",&N)!=1)return 0;
std::vector<ll> a(N),b(N),c(N);
for(int i=0;i<N;i++){long long x,y,z;scanf("%lld %lld %lld",&x,&y,&z);a[i]=x;b[i]=y;c[i]=z;}
double best=-1e30;
for(int i=0;i<N;i++)for(int j=i+1;j<N;j++){
  i128 det=(i128)a[i]*b[j]-(i128)a[j]*b[i];
  if(det==0)continue;
  i128 xn=(i128)c[i]*b[j]-(i128)c[j]*b[i];
  i128 yn=(i128)a[i]*c[j]-(i128)a[j]*c[i];
  if(det<0){det=-det;xn=-xn;yn=-yn;}
  if(xn<0||yn<0)continue;
  bool ok=true;
  for(int k=0;k<N&&ok;k++){
    i128 lhs=(i128)a[k]*xn+(i128)b[k]*yn;
    i128 rhs=(i128)c[k]*det;
    if(lhs>rhs)ok=false;
  }
  if(ok){double v=(double)((long long)0)+(double)(xn+yn)/(double)det;if(v>best)best=v;}
}
printf("%.10f\n",best);return 0;}
