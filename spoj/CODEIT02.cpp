#include <bits/stdc++.h>
using namespace std;
int n,K;int arr[24];int best;
void dfs(int idx,int left,int x){if(left==0){if(x>best)best=x;return;}if(idx>=n||n-idx<left)return;dfs(idx+1,left-1,x^arr[idx]);dfs(idx+1,left,x);}
int main(){int t;if(scanf("%d",&t)!=1)return 0;while(t--){scanf("%d %d",&n,&K);for(int i=0;i<n;i++)scanf("%d",&arr[i]);best=0;dfs(0,K,0);printf("%d\n",best);}return 0;}
