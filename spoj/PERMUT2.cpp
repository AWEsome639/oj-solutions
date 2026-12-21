#include <bits/stdc++.h>
using namespace std;
int main(){int n;while(scanf("%d",&n)==1&&n){vector<int>p(n+1);for(int i=1;i<=n;i++)scanf("%d",&p[i]);bool ok=true;for(int i=1;i<=n;i++)if(p[p[i]]!=i){ok=false;break;}printf("%s\n",ok?"ambiguous":"not ambiguous");}return 0;}
