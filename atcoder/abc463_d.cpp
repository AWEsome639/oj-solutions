#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,K;if(scanf("%d %d",&N,&K)!=2)return 0;vector<pair<ll,ll>> seg(N);for(int i=0;i<N;i++)scanf("%lld %lld",&seg[i].second,&seg[i].first); // store (R,L)
 sort(seg.begin(),seg.end()); // by R asc
 auto can=[&](ll D)->bool{ll last=-(1LL<<60);int cnt=0;for(int i=0;i<N;i++){ll L=seg[i].second,R=seg[i].first;if(L>=last+D){cnt++;last=R;if(cnt>=K)return true;}}return false;};
 if(!can(1)){puts("-1");return 0;}
 ll lo=1,hi=(ll)1e9+1;
 while(lo+1<hi){ll mid=(lo+hi)/2;if(can(mid))lo=mid;else hi=mid;}
 printf("%lld\n",lo);return 0;}
