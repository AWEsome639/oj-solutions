#include <cstdio>
#include <algorithm>
#include <vector>
static const long long MOD=998244353;
int main(){int N;if(scanf("%d",&N)!=1)return 0;
 std::vector<std::pair<int,int> > v(N);std::vector<int> dif(2*N+3,0);
 for(int i=0;i<N;i++){int s,t;scanf("%d %d",&s,&t);v[i]=std::make_pair(s,t);dif[s]++;dif[t]--;}
 int act=0,mx=0;
 for(int i=1;i<=2*N+1;i++){act+=dif[i];if(act>mx)mx=act;}
 if(mx>=3){printf("0\n");return 0;}
 std::sort(v.begin(),v.end());
 int comps=1;int E=v[0].second;
 for(int i=1;i<N;i++){ if(v[i].first<E){ if(v[i].second>E)E=v[i].second; } else {comps++;E=v[i].second;} }
 long long ans=1;for(int i=0;i<comps;i++)ans=ans*2%MOD;
 printf("%lld\n",ans);return 0;}
