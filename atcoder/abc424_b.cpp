#include <bits/stdc++.h>
using namespace std;
int main(){int N,M,K;scanf("%d %d %d",&N,&M,&K);vector<vector<char>> done(N+1,vector<char>(M+1,0));vector<int> cnt(N+1,0),when(N+1,-1);
 for(int i=1;i<=K;i++){int a,b;scanf("%d %d",&a,&b);if(!done[a][b]){done[a][b]=1;cnt[a]++;if(cnt[a]==M&&when[a]<0)when[a]=i;}}
 vector<pair<int,int>> v;for(int i=1;i<=N;i++)if(when[i]>=0)v.push_back(make_pair(when[i],i));sort(v.begin(),v.end());
 if(v.empty())return 0;for(size_t i=0;i<v.size();i++){if(i)printf(" ");printf("%d",v[i].second);}printf("\n");return 0;}
