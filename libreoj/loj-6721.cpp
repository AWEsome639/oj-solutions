#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;ll L;if(scanf("%d %lld",&N,&L)!=2)return 0;vector<ll> p(N+1);for(int i=1;i<=N;i++)scanf("%lld",&p[i]);vector<int> d(N+1);for(int i=1;i<=N;i++)scanf("%d",&d[i]);
 vector<pair<ll,char>> ev;ev.reserve(N);
 for(int i=1;i<=N;i++){if(d[i]==1)ev.push_back(make_pair(L-p[i],'W'));else ev.push_back(make_pair(p[i],'E'));}
 sort(ev.begin(),ev.end());
 vector<ll> ans(N+1,0);deque<int> ids;for(int i=1;i<=N;i++)ids.push_back(i);
 for(size_t k=0;k<ev.size();k++){ll t=ev[k].first;if(ev[k].second=='W'){int id=ids.back();ids.pop_back();ans[id]=t;}else{int id=ids.front();ids.pop_front();ans[id]=t;}}
 string out;out.reserve((size_t)N*8);for(int i=1;i<=N;i++){out+=to_string(ans[i]);out+=(i==N?'\n':' ');}
 fputs(out.c_str(),stdout);return 0;}
