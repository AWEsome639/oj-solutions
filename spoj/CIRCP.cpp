#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;for(int tc=0;tc<T;tc++){int N,M;scanf("%d %d",&N,&M);vector<long long> cx(N),cy(N),r2(N);for(int i=0;i<N;i++){long long a,b,r;scanf("%lld %lld %lld",&a,&b,&r);cx[i]=a;cy[i]=b;r2[i]=r*r;}if(tc)putchar('\n');for(int i=0;i<M;i++){long long x,y;scanf("%lld %lld",&x,&y);int c=0;for(int j=0;j<N;j++){long long dx=x-cx[j],dy=y-cy[j];if(dx*dx+dy*dy<r2[j])c++;}printf("%d\n",c);}}return 0;}
