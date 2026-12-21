#include <bits/stdc++.h>
using namespace std;
int main(){int n;cin>>n;vector<int>a(n);for(auto&x:a)cin>>x;bool ok=false;for(int i=0;i+2<n;i++)if(a[i]==a[i+1]&&a[i+1]==a[i+2])ok=true;cout<<(ok?"Yes":"No")<<"\n";return 0;}
