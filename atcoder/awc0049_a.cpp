#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long L,P,Q;cin>>N>>L>>P>>Q;
for(int i=0;i<N;i++){long long S;cin>>S;long long t;
 if(S<=L)t=S*P/100; else t=(L*P+(S-L)*Q)/100;
 cout<<t<<"\n";}
return 0;}
