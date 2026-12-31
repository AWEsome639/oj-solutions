#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007LL;
int main(){int n;long long K;scanf("%d %lld",&n,&K);vector<long long>a(n);
 for(auto&v:a)scanf("%lld",&v);
 int zeros=0;vector<pair<long long,int>>nz;
 for(auto v:a){if(v==0)zeros++;else nz.push_back({llabs(v),v>0?1:-1});}
 long long pr=1;int cntNeg=0;
 if((long long)n==K){
  for(auto v:a){pr=pr*(llabs(v)%MOD)%MOD;if(v<0)cntNeg++;}
  if(cntNeg%2)printf("%lld\n",(MOD-pr)%MOD);else printf("%lld\n",pr%MOD);
  return 0;}
 if(K>(long long)nz.size()){printf("0\n");return 0;}
 sort(nz.begin(),nz.end(),[](const pair<long long,int>&A,const pair<long long,int>&B){return A.first>B.first;});
 for(long long i=0;i<K;i++){pr=pr*(nz[i].first%MOD)%MOD;if(nz[i].second<0)cntNeg++;}
 if(cntNeg%2==0){printf("%lld\n",pr%MOD);return 0;}
 long long bi=-1,bj=-1;long double br=-1;
 // candidate A: replace chosen negative(min abs) with unchosen positive(max abs)
 {
  long long i=-1,j=-1;for(long long t=0;t<K;t++)if(nz[t].second<0)i=t;
  for(long long t=K;t<(long long)nz.size();t++){if(nz[t].second>0){j=t;break;}}
  if(i>=0&&j>=0){long double r=(long double)nz[j].first/(long double)nz[i].first;if(r>br){br=r;bi=i;bj=j;}}
 }
 {
  long long i=-1,j=-1;for(long long t=K-1;t>=0;t--)if(nz[t].second>0){i=t;break;}
  for(long long t=K;t<(long long)nz.size();t++){if(nz[t].second<0){j=t;break;}}
  if(i>=0&&j>=0){long double r=(long double)nz[j].first/(long double)nz[i].first;if(r>br){br=r;bi=i;bj=j;}}
 }
 if(bi>=0){
  pr=1;for(long long i=0;i<K;i++){long long v=(i==bi?nz[bj].first:nz[i].first);pr=pr*(v%MOD)%MOD;}
  printf("%lld\n",pr%MOD);return 0;}
 if(zeros>0){printf("0\n");return 0;}
 vector<long long>negs;for(auto&p:nz)if(p.second<0)negs.push_back(p.first);
 sort(negs.begin(),negs.end());long long pr2=1;
 for(long long i=0;i<K&&i<(long long)negs.size();i++)pr2=pr2*(negs[i]%MOD)%MOD;
 printf("%lld\n",(MOD-pr2)%MOD);return 0;}
