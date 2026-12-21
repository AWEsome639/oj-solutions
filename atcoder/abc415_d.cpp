#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){ll N;int M;if(scanf("%lld %d",&N,&M)!=2)return 0;vector<pair<ll,ll>> v(M);for(int i=0;i<M;i++){ll A,B;scanf("%lld %lld",&A,&B);v[i]=make_pair(A,A-B);}sort(v.begin(),v.end());
 vector<ll> cm(M);for(int i=0;i<M;i++)cm[i]=i?min(cm[i-1],v[i].second):v[i].second;
 ll cur=N,ans=0;
 while(true){int idx=(int)(upper_bound(v.begin(),v.end(),make_pair(cur,LLONG_MAX))-v.begin())-1;if(idx<0)break;ll c=cm[idx];ll a=v[idx].first;ll t=(cur-a)/c+1;ans+=t;cur-=t*c;}
 printf("%lld\n",ans);return 0;}
