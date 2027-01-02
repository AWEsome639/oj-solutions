#include <bits/stdc++.h>
using namespace std;
int main(){int N,K;scanf("%d %d",&N,&K);
 vector<unsigned char> cnt(N+1,0);vector<char> comp(N+1,0);
 for(int p=2;p<=N;p++){ if(comp[p])continue;
   for(int m=p;m<=N;m+=p){cnt[m]++;comp[m]=1;}
 }
 long long ans=0;for(int i=2;i<=N;i++)if(cnt[i]>=K)ans++;
 printf("%lld\n",ans);return 0;}
