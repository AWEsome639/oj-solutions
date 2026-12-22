#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<pair<int,int>> st;
 for(int i=0;i<N;i++){int x;scanf("%d",&x);if(!st.empty()&&st.back().first==x)st.back().second++;else st.push_back(make_pair(x,1));
   while(!st.empty()&&st.back().second>=4){st.back().second-=4;if(st.back().second==0)st.pop_back();}}
 long long tot=0;for(size_t i=0;i<st.size();i++)tot+=st[i].second;printf("%lld\n",tot);return 0;}
