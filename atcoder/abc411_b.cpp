#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);vector<int>d(n);for(int i=1;i<n;i++)scanf("%d",&d[i]);
 for(int i=1;i<n;i++){long long s=0;for(int j=i+1;j<=n;j++){s+=d[j-1];printf("%lld%c",s,j==n?'\n':' ');}}
 return 0;}
