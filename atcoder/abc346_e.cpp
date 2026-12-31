#include <bits/stdc++.h>
using namespace std;
int main(){int H,W,M;scanf("%d %d %d",&H,&W,&M);
vector<int>T(M),A(M),X(M);
for(int i=0;i<M;i++)scanf("%d %d %d",&T[i],&A[i],&X[i]);
vector<char> rp(H+1,0),cp(W+1,0);
long long rows=0,cols=0;
map<int,long long> cnt;
for(int i=M-1;i>=0;i--){
 if(T[i]==1){if(rp[A[i]])continue;rp[A[i]]=1;rows++;long long c=(long long)W-cols;if(c>0)cnt[X[i]]+=c;}
 else{if(cp[A[i]])continue;cp[A[i]]=1;cols++;long long c=(long long)H-rows;if(c>0)cnt[X[i]]+=c;}}
long long rem=((long long)H-rows)*((long long)W-cols);
if(rem>0)cnt[0]+=rem;
vector<pair<int,long long>> out;
for(auto&kv:cnt)if(kv.second>0)out.push_back(kv);
printf("%d\n",(int)out.size());
for(size_t i=0;i<out.size();i++)printf("%d %lld\n",out[i].first,out[i].second);
return 0;}
