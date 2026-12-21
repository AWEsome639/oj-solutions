#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;string S;cin>>N>>S;vector<ll> pos;for(int i=0;i<2*N;i++)if(S[i]=='A')pos.push_back(i);ll c1=0,c2=0;for(size_t k=0;k<pos.size();k++){c1+=llabs(pos[k]-(ll)(2*k));c2+=llabs(pos[k]-(ll)(2*k+1));}printf("%lld\n",min(c1,c2));return 0;}
