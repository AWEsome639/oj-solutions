#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;
__int128 A=1,B=0;
for(int i=0;i<N;i++){long long p,q;cin>>p>>q;
 A=A/std::gcd((long long)A,p)*p;
 if(B==0)B=q;else B=std::gcd((long long)B,q);}
__int128 g=std::gcd((long long)A,(long long)B);
A/=g;B/=g;
cout<<(long long)A<<" "<<(long long)B<<"\n";return 0;}
