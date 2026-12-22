#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int t;if(scanf("%d",&t)!=1)return 0;while(t--){int N,D;scanf("%d %d",&N,&D);vector<ll> pos(N);for(int i=0;i<N;i++)scanf("%lld",&pos[i]);sort(pos.begin(),pos.end());if(D<=1){printf("0\n");continue;}
 ll lo=0,hi=pos[N-1]-pos[0];while(lo<hi){ll mid=lo+(hi-lo+1)/2;int cnt=1;ll last=pos[0];for(int i=1;i<N;i++){if(pos[i]-last>=mid){cnt++;last=pos[i];}}if(cnt>=D)lo=mid;else hi=mid-1;}printf("%lld\n",lo);}return 0;}
