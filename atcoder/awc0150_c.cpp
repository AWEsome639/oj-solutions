#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n,m;scanf("%d %d",&n,&m);vector<char> occ(m+1,0);
int cnt=0;
for(int i=0;i<n;i++){int p;scanf("%d",&p);
int pos=-1;
for(int j=p;j<=m;j++)if(!occ[j]){pos=j;break;}
if(pos>0){occ[pos]=1;cnt++;}}
printf("%d\n",cnt);return 0;}
