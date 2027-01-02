#include <bits/stdc++.h>
using namespace std;
int main(){int n,s;scanf("%d %d",&n,&s);vector<int>a(n);for(auto&v:a)scanf("%d",&v);
vector<char> dp(s+1,0);dp[0]=1;
for(int v:a)for(int j=s;j>=v;j--)if(dp[j-v])dp[j]=1;
printf("%s\n",dp[s]?"Yes":"No");}
