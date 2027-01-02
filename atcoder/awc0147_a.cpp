#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n;scanf("%d",&n);vector<int> a(n+1);
for(int i=1;i<=n;i++)scanf("%d",&a[i]);
vector<int> cur;for(int i=1;i<=n;i++)cur.push_back(i);
while(cur.size()>1){vector<int> nx;
for(size_t k=0;k+1<cur.size();k+=2)nx.push_back(a[cur[k]]>a[cur[k+1]]?cur[k]:cur[k+1]);
cur=nx;}
printf("%d\n",cur[0]);return 0;}
