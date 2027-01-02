#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<char>c(N+1,1);c[0]=c[1]=0;
for(int i=2;(long long)i*i<=N;i++)if(c[i])for(long long j=(long long)i*i;j<=N;j+=i)c[j]=0;
for(int i=2;i<=N;i++)if(c[i])printf("%d\n",i);return 0;}
