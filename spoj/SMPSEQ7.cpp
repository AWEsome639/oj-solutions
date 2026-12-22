#include <bits/stdc++.h>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;vector<int>s(n);for(int i=0;i<n;i++)scanf("%d",&s[i]);for(int i=1;i<n;i++){bool ok=true;for(int j=1;j<i;j++)if(s[j-1]<=s[j]){ok=false;break;}if(!ok)continue;for(int j=i+1;j<n;j++)if(s[j-1]>=s[j]){ok=false;break;}if(ok){puts("Yes");return 0;}}puts("No");return 0;}
