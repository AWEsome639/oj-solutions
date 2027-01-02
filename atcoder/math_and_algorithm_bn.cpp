#include <bits/stdc++.h>
int main(){int N;if(scanf("%d",&N)!=1)return 0;
std::vector<std::pair<int,int>> f(N);
for(int i=0;i<N;i++)scanf("%d %d",&f[i].second,&f[i].first);
std::sort(f.begin(),f.end());
int cnt=0,last=-1;
for(auto&p:f){if(p.second>=last){cnt++;last=p.first;}}
printf("%d\n",cnt);return 0;}
