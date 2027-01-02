#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;
 vector<long long>a(N),b(N);for(int i=0;i<N;i++)scanf("%lld",&a[i]);for(int i=0;i<N;i++)scanf("%lld",&b[i]);
 sort(a.begin(),a.end());sort(b.begin(),b.end());
 long long ans=0;for(int i=0;i<N;i++)ans+=llabs(a[i]-b[i]);
 printf("%lld\n",ans);return 0;}
