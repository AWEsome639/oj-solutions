#include <bits/stdc++.h>
typedef long long ll;
int main(){int N;ll K;if(scanf("%d %lld",&N,&K)!=2)return 0;
std::vector<ll> A(N);for(int i=0;i<N;i++)scanf("%lld",&A[i]);
int h=N/2,n2=N-h;
std::vector<ll> s1(1<<h,0),s2(1<<n2,0);
for(int m=1;m<(1<<h);m++){int b=__builtin_ctz(m);s1[m]=s1[m^(1<<b)]+A[b];}
for(int m=1;m<(1<<n2);m++){int b=__builtin_ctz(m);s2[m]=s2[m^(1<<b)]+A[h+b];}
std::sort(s2.begin(),s2.end());
for(auto v:s1){ll need=K-v;if(need<0)continue;
 auto it=std::lower_bound(s2.begin(),s2.end(),need);
 if(it!=s2.end()&&*it==need){printf("Yes\n");return 0;}}
printf("No\n");return 0;}
