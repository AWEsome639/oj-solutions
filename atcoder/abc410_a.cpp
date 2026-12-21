#include <bits/stdc++.h>
using namespace std;
int main(){int n;cin>>n;vector<int>a(n);for(int i=0;i<n;i++)cin>>a[i];int k;cin>>k;int c=0;for(int i=0;i<n;i++)if(a[i]>=k)c++;cout<<c<<"\n";return 0;}
