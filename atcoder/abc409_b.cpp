#include <bits/stdc++.h>
using namespace std;
int main(){int n;cin>>n;vector<long long>a(n);for(int i=0;i<n;i++)cin>>a[i];int best=0;for(int x=0;x<=n;x++){int c=0;for(int i=0;i<n;i++)if(a[i]>=x)c++;if(c>=x&&x>best)best=x;}cout<<best<<"\n";return 0;}
