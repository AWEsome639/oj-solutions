#include <bits/stdc++.h>
int main(){int N;if(scanf("%d",&N)!=1)return 0;
std::vector<int> R(N+1,0),C(N+1,0);
for(int i=1;i<=N;i++)for(int j=1;j<=N;j++){int a;scanf("%d",&a);R[a]=i;C[a]=j;}
long long tot=0;
for(int i=1;i<=N;i++)for(int j=i+1;j<=N;j++){if(R[i]>R[j])tot++;if(C[i]>C[j])tot++;}
printf("%lld\n",tot);return 0;}
