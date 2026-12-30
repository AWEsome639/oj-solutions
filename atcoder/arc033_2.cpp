#include <cstdio>
#include <unordered_set>
using namespace std;
int main(){int na,nb;if(scanf("%d %d",&na,&nb)!=2)return 0;
unordered_set<long long> sa,sb;
for(int i=0;i<na;i++){long long v;scanf("%lld",&v);sa.insert(v);}
int inter=0;for(int i=0;i<nb;i++){long long v;scanf("%lld",&v);sb.insert(v);if(sa.count(v))inter++;}
long long uni=(long long)sa.size()+(long long)sb.size()-inter;
printf("%.10f\n",(double)inter/uni);return 0;}
