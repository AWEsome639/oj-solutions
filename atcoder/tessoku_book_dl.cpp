#include <bits/stdc++.h>
using namespace std;
int main(){int N,D;if(scanf("%d %d",&N,&D)!=2)return 0;vector<vector<int>>byX(D+1);
for(int i=0;i<N;i++){int x,y;scanf("%d %d",&x,&y);if(x<=D)byX[x].push_back(y);}
priority_queue<int>pq;long long ans=0;
for(int d=1;d<=D;d++){for(int y:byX[d])pq.push(y);if(!pq.empty()){ans+=pq.top();pq.pop();}}
printf("%lld\n",ans);return 0;}
