#include <bits/stdc++.h>
using namespace std;
int main(){string s,t;if(!(cin>>s))return 0;cin>>t;int n=s.size(),m=t.size();
vector<int>pre(m+1),cur(m+1);for(int j=0;j<=m;j++)pre[j]=j;
for(int i=1;i<=n;i++){cur[0]=i;for(int j=1;j<=m;j++){int c=pre[j-1]+(s[i-1]!=t[j-1]?1:0);cur[j]=min(c,min(pre[j]+1,cur[j-1]+1));}pre=cur;}
printf("%d\n",pre[m]);return 0;}
