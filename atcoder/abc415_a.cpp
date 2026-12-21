#include <bits/stdc++.h>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;vector<int>a(n);for(int i=0;i<n;i++)scanf("%d",&a[i]);int x;scanf("%d",&x);bool ok=false;for(int i=0;i<n;i++)if(a[i]==x)ok=true;printf("%s\n", ok?"Yes":"No");return 0;}
