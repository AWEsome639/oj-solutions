#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;long long tot=0;
for(int i=0;i<N;i++){string t;long long p;cin>>t>>p;tot+=(t=="normal"?p:p/2);}
cout<<tot<<"\n";return 0;}
