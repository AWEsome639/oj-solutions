#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N,L,K,Y;cin>>N>>L>>K>>Y;long long alive=0,need=0;
for(int i=0;i<N;i++){int a;cin>>a;if(a>L){alive++;if(a<=L+Y)need++;}}
long long miss=need-K;if(miss<0)miss=0;cout<<alive-miss<<"\n";return 0;}
