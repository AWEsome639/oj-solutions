#include <bits/stdc++.h>
using namespace std;
int main(){int n;string t,a;cin>>n>>t>>a;bool ok=false;for(int i=0;i<n;i++)if(t[i]=='o'&&a[i]=='o')ok=true;cout<<(ok?"Yes":"No")<<"\n";return 0;}
