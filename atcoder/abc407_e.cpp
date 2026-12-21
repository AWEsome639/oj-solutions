#include <bits/stdc++.h>
using namespace std;
int main(){int T;scanf("%d",&T);while(T--){int N;scanf("%d",&N);priority_queue<long long> pq;long long sum=0,total=0;for(int i=1;i<=2*N;i++){long long a;scanf("%lld",&a);total+=a;pq.push(a);sum+=a;if((int)pq.size()>i/2){sum-=pq.top();pq.pop();}}printf("%lld\n",total-sum);}return 0;}
