#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <algorithm>
using namespace std;
int n,m;static int c[50005],cnt[50005];static long long cur=0;
struct Q{int l,r,id,blk;};
static void add(int x){cur+=cnt[x];cnt[x]++;}
static void del(int x){cnt[x]--;cur-=cnt[x];}
static long long g(long long a,long long b){while(b){long long t=a%b;a=b;b=t;}return a;}
int main(){scanf("%d %d",&n,&m);for(int i=1;i<=n;i++)scanf("%d",&c[i]);
 int B=max(1,(int)sqrt((double)n));
 vector<Q> qs(m);for(int i=0;i<m;i++){int l,r;scanf("%d %d",&l,&r);qs[i]={l,r,i,l/B};}
 sort(qs.begin(),qs.end(),[](const Q&a,const Q&b){
  if(a.blk!=b.blk)return a.blk<b.blk;
  return (a.blk&1)?(a.r>b.r):(a.r<b.r);});
 vector<long long> num(m,0),den(m,1);
 int L=1,R=0;
 for(int i=0;i<m;i++){
  while(R<qs[i].r)add(c[++R]);
  while(R>qs[i].r)del(c[R--]);
  while(L<qs[i].l)del(c[L++]);
  while(L>qs[i].l)add(c[--L]);
  long long len=qs[i].r-qs[i].l+1;
  if(len<2){num[qs[i].id]=0;den[qs[i].id]=1;continue;}
  long long total=len*(len-1)/2;
  long long gg=g(cur,total);
  num[qs[i].id]=cur/gg;den[qs[i].id]=total/gg;}
 for(int i=0;i<m;i++)printf("%lld/%lld\n",num[i],den[i]);}
