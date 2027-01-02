#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n,k;scanf("%d %d",&n,&k);vector<pair<int,int>> v;
for(int i=1;i<=n;i++){int s;scanf("%d",&s);v.push_back({-s,i});}
sort(v.begin(),v.end());printf("%d\n",v[k-1].second);return 0;}
