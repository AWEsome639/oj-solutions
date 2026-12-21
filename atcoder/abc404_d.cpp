#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;scanf("%d %d",&N,&M);vector<long long>C(N);for(int i=0;i<N;i++)scanf("%lld",&C[i]);
 vector<vector<int>> A(M);for(int j=0;j<M;j++){int k;scanf("%d",&k);A[j].resize(k);for(int t=0;t<k;t++){scanf("%d",&A[j][t]);--A[j][t];}}
 long long best=LLONG_MAX;int states=1;for(int i=0;i<N;i++)states*=3;
 for(int s=0;s<states;s++){int t=s;long long cost=0;int cnt[10];for(int i=0;i<N;i++){cnt[i]=t%3;t/=3;cost+=cnt[i]*C[i];}
   if(cost>=best)continue;
   bool ok=true;for(int j=0;j<M&&ok;j++){int sum=0;for(int z:A[j])sum+=cnt[z];if(sum<2){ok=false;break;}}
   if(ok)best=cost;
 }
 printf("%lld\n",best);return 0;}
