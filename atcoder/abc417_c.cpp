#include <bits/stdc++.h>
using namespace std;
int main(){int N;scanf("%d",&N);vector<long long>A(N+1);for(int i=1;i<=N;i++)scanf("%lld",&A[i]);
 static long long cnt[900005]; long long ans=0; int OFF=200005;
 for(int j=1;j<=N;j++){ long long key=j-A[j]+OFF; if(key>=0&&key<900005) ans+=cnt[key]; cnt[j+A[j]+OFF]++; }
 printf("%lld\n",ans);return 0;}
