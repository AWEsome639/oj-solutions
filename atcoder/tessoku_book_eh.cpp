#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<int>d(N+1,0);
for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b);d[a]++;d[b]++;}
int best=1;for(int i=2;i<=N;i++)if(d[i]>d[best])best=i;
printf("%d\n",best);return 0;}
