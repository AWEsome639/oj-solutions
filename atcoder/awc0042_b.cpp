#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long S,T;cin>>N>>S>>T;vector<long long>D(N);for(auto&x:D)cin>>x;
sort(D.begin(),D.end());
for(int i=0;i<N&&S<T;i++){if(D[i]<=S)S+=D[i];else break;}
cout<<(S>=T?"Yes":"No")<<"\n";return 0;}
