#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
struct P{long long v;int i;};
bool cmp(const P&a,const P&b){return a.v>b.v;}
int main(){int n,K;if(scanf("%d %d",&n,&K)!=2)return 0;
vector<long long>a(n);
for(int i=0;i<n;i++)scanf("%lld",&a[i]);
vector<P> tail,head;
for(int j=K;j<n;j++)tail.push_back((P){a[j],j});
for(int i=0;i<K;i++)head.push_back((P){a[i],i});
sort(tail.begin(),tail.end(),cmp);
sort(head.begin(),head.end(),cmp);
long long best=1LL<<62;int p=0;int minJ=1<<30;
for(size_t q=0;q<head.size();q++){
 while(p<(int)tail.size()&&tail[p].v>head[q].v){if(tail[p].i<minJ)minJ=tail[p].i;p++;}
 if(minJ<(1<<30)){long long c=(long long)minJ-head[q].i;if(c<best)best=c;}}
if(best>=(1LL<<61))printf("-1\n");else printf("%lld\n",best);
return 0;}
