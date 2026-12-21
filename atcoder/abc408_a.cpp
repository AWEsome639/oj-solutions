#include <bits/stdc++.h>
using namespace std;
int main(){int n,s;cin>>n>>s;int prev=0;bool ok=true;for(int i=0;i<n;i++){int t;cin>>t;if(t-prev>s)ok=false;prev=t;}cout<<(ok?"Yes":"No")<<"\n";return 0;}
