#include <bits/stdc++.h>
using namespace std;
int main(){int N;long long P,Q;if(scanf("%d %lld %lld",&N,&P,&Q)!=3)return 0;
 vector<long long>a(N);for(int i=0;i<N;i++)scanf("%lld",&a[i]);
 long long cnt=0;
 for(int i=0;i<N;i++)for(int j=i+1;j<N;j++){long long p2=a[i]*a[j]%P;
  for(int k=j+1;k<N;k++){long long p3=p2*a[k]%P;
   for(int l=k+1;l<N;l++){long long p4=p3*a[l]%P;
    for(int m=l+1;m<N;m++)if(p4*a[m]%P==Q)cnt++;}}}
 printf("%lld\n",cnt);return 0;}
