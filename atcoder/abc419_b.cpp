#include <bits/stdc++.h>
using namespace std;
int main(){int Q;scanf("%d",&Q);priority_queue<int,vector<int>,greater<int>> pq;while(Q--){int t;scanf("%d",&t);if(t==1){int x;scanf("%d",&x);pq.push(x);}else{printf("%d\n",pq.top());pq.pop();}}return 0;}
