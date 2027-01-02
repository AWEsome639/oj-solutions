#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
unsigned long long N;cin>>N;unsigned long long r=(unsigned long long)sqrtl((long double)N);
while((r+1)<=N/(r+1))r++;while(r>0&&r>N/r)r--;
cout<<r<<"\n";return 0;}
