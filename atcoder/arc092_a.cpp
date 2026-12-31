#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);vector<pair<int,int>> red(n),blue(n);for(int i=0;i<n;i++)scanf("%d %d",&red[i].first,&red[i].second);for(int i=0;i<n;i++)scanf("%d %d",&blue[i].first,&blue[i].second);sort(blue.begin(),blue.end());vector<int> used(n,0);int ans=0;for(int i=0;i<n;i++){int best=-1,besty=-1;for(int j=0;j<n;j++){if(used[j])continue;if(red[j].first<blue[i].first&&red[j].second<blue[i].second&&red[j].second>besty){besty=red[j].second;best=j;}}if(best>=0){used[best]=1;ans++;}}printf("%d\n",ans);}
