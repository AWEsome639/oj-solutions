#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,K,M;if(scanf("%d %d %d",&N,&K,&M)!=3)return 0;vector<pair<ll,int>> J(N);for(int i=0;i<N;i++){int c;ll v;scanf("%d %lld",&c,&v);J[i]=make_pair(v,c);}sort(J.begin(),J.end(),greater<pair<ll,int>>());
 vector<int> cnt(N+1,0);ll sum=0;vector<ll> dup;
 for(int i=0;i<K;i++){int c=J[i].second;sum+=J[i].first;if(cnt[c]==0)cnt[c]=1;else dup.push_back(J[i].first);}
 int distinct=0;for(int c=1;c<=N;c++)if(cnt[c]==1)distinct++;
 // candidates: new colors from remaining
 vector<ll> cand;vector<char> used(N+1,0);for(int c=1;c<=N;c++)if(cnt[c])used[c]=1;
 for(int i=K;i<N;i++){int c=J[i].second;if(!used[c]){used[c]=1;cand.push_back(J[i].first);}}
 sort(dup.begin(),dup.end(),greater<ll>()); // largest first; pop from back = smallest
 size_t di=0,ci=0;
 while(distinct<M&&di<dup.size()&&ci<cand.size()){sum+=cand[ci]-dup[dup.size()-1-di];di++;ci++;distinct++;}
 printf("%lld\n",sum);return 0;}
