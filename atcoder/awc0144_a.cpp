#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n,m;scanf("%d %d",&n,&m);int mn=1000;
for(int i=0;i<n;i++){int x;scanf("%d",&x);mn=min(mn,x);}
int cnt=0;for(int i=0;i<m;i++){int s;scanf("%d",&s);if(s<=mn)cnt++;}
printf("%d\n",cnt);return 0;}
