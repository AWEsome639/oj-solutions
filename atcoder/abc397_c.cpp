#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);vector<int> a(n);for(auto&x:a)scanf("%d",&x);vector<int> pre(n),suf(n),cnt(n+1,0);int d=0;for(int i=0;i<n;i++){if(cnt[a[i]]++==0)d++;pre[i]=d;}fill(cnt.begin(),cnt.end(),0);d=0;for(int i=n-1;i>=0;i--){if(cnt[a[i]]++==0)d++;suf[i]=d;}int ans=0;for(int i=0;i<n-1;i++)ans=max(ans,pre[i]+suf[i+1]);printf("%d\n",ans);return 0;}
