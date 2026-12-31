#include <bits/stdc++.h>
using namespace std;
int main(){int n,m;scanf("%d %d",&n,&m);vector<vector<int>> job(m+1);for(int i=0;i<n;i++){int a,b;scanf("%d %d",&a,&b);if(a<=m)job[a].push_back(b);}priority_queue<int> pq;long long ans=0;for(int d=1;d<=m;d++){for(int x:job[d])pq.push(x);if(!pq.empty()){ans+=pq.top();pq.pop();}}printf("%lld\n",ans);}
