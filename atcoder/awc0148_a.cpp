#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n,d,k;scanf("%d %d %d",&n,&d,&k);vector<int> cnt(n+1,0);
for(int j=0;j<d;j++){int m;scanf("%d",&m);vector<char> seen(n+1,0);
for(int i=0;i<m;i++){int s;scanf("%d",&s);if(!seen[s]){seen[s]=1;cnt[s]++;}}}
vector<int> res;for(int i=1;i<=n;i++)if(cnt[i]>=k)res.push_back(i);
if(res.empty()){printf("-1\n");return 0;}
for(size_t i=0;i<res.size();i++)printf("%d%c",res[i],i+1==res.size()?'\n':' ');
return 0;}
