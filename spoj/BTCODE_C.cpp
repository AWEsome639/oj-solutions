#include <cstdio>
#include <algorithm>
#include <vector>
static long long t1[100005],t2[100005],t3[100005],t4[100005];
int main(){ int n; if(scanf("%d",&n)!=1) return 0;
 int c1=0,c2=0,c3=0,c4=0; std::vector<long long> cands; cands.push_back(0);
 for(int i=0;i<n;i++){ long long t,v; scanf("%lld %lld",&t,&v);
  if(t==1) t1[c1++]=v; else if(t==2) t2[c2++]=v; else if(t==3) t3[c3++]=v; else t4[c4++]=v;
  if(v-1>0) cands.push_back(v-1); cands.push_back(v); cands.push_back(v+1);
 }
 std::sort(t1,t1+c1); std::sort(t2,t2+c2); std::sort(t3,t3+c3); std::sort(t4,t4+c4);
 std::sort(cands.begin(),cands.end()); cands.erase(std::unique(cands.begin(),cands.end()),cands.end());
 long long best=-1, bestx=0;
 for(size_t k=0;k<cands.size();k++){ long long x=cands[k];
  long long s=0;
  s += std::upper_bound(t1,t1+c1,x-1)-t1;              // x>v  <=> v<=x-1
  s += c2 - (long long)(std::lower_bound(t2,t2+c2,x+1)-t2); // x<v <=> v>=x+1
  s += std::upper_bound(t3,t3+c3,x)-std::lower_bound(t3,t3+c3,x); // x==v
  long long eq4 = std::upper_bound(t4,t4+c4,x)-std::lower_bound(t4,t4+c4,x);
  s += c4 - eq4;                                        // x!=v
  if(s>best){ best=s; bestx=x; }
 }
 printf("%lld %lld\n", best, bestx);
 return 0;}
