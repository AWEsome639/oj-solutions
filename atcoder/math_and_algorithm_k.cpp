#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);vector<char> ok(n+1,1);int f=1;
for(int i=2;i<=n;i++)if(ok[i]){if(!f)printf(" ");f=0;printf("%d",i);
for(long long j=(long long)i*i;j<=n;j+=i)ok[j]=0;}
printf("\n");}
