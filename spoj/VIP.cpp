#include <bits/stdc++.h>
using namespace std;
int main(){int d;if(scanf("%d",&d)!=1)return 0;while(d--){int n;scanf("%d",&n);vector<vector<int>> a(n,vector<int>(n));for(int i=0;i<n;i++)for(int j=0;j<n;j++)scanf("%d",&a[i][j]);int ans=-1;for(int i=0;i<n&&ans<0;i++){bool ok=true;for(int j=0;j<n;j++){if(j==i)continue;if(a[i][j]!=0){ok=false;break;}}if(!ok)continue;for(int j=0;j<n;j++)if(a[j][i]!=1){ok=false;break;}if(ok)ans=i+1;}printf("%d\n",ans);}return 0;}
