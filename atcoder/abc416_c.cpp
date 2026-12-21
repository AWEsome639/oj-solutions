#include <bits/stdc++.h>
using namespace std;
int N,K; long long X; vector<string> S; vector<string> all;
void gen(int d,string &cur){ if(d==K){ all.push_back(cur); return; } for(int i=0;i<N;i++){ size_t sz=cur.size(); cur+=S[i]; gen(d+1,cur); cur.resize(sz);} }
int main(){if(scanf("%d %d %lld",&N,&K,&X)!=3)return 0;S.resize(N);for(int i=0;i<N;i++)cin>>S[i];string cur;all.reserve(200000);gen(0,cur);sort(all.begin(),all.end());printf("%s\n",all[(size_t)(X-1)].c_str());return 0;}
