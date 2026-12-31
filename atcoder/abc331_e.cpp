#include <bits/stdc++.h>
using namespace std;
int main(){int N,M,L;scanf("%d %d %d",&N,&M,&L);
vector<long long>a(N),b(M);
for(int i=0;i<N;i++)scanf("%lld",&a[i]);
for(int i=0;i<M;i++)scanf("%lld",&b[i]);
vector<unordered_set<int>> bad(N);
for(int i=0;i<L;i++){int c,d;scanf("%d %d",&c,&d);--c;--d;bad[c].insert(d);}
vector<int> ord(M);iota(ord.begin(),ord.end(),0);
sort(ord.begin(),ord.end(),[&](int x,int y){return b[x]>b[y];});
long long best=0;
for(int i=0;i<N;i++){for(int j:ord){if(bad[i].count(j))continue;long long s=a[i]+b[j];if(s>best)best=s;break;}}
printf("%lld\n",best);return 0;}
