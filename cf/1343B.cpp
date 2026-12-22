#include <bits/stdc++.h>
using namespace std;
int main(){int t;if(scanf("%d",&t)!=1)return 0;while(t--){int n;scanf("%d",&n);if(n%4){puts("NO");continue;}puts("YES");int m=n/2;for(int i=1;i<=m;i++)printf("%d ",2*i);for(int i=1;i<m;i++)printf("%d ",2*i-1);printf("%d\n",3*m-1);}return 0;}
