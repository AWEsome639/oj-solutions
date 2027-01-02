#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,M;ll S;cin>>N>>M>>S;ll a=0,b=0;
 for(int i=0;i<N;i++){ll x;cin>>x;a+=x;}for(int j=0;j<M;j++){ll x;cin>>x;b+=x;}
 ll d=a-b;
 if(d>=0){cout<<-1<<endl;return 0;}
 ll loss=-d;cout<<(S/loss)<<endl;return 0;}
