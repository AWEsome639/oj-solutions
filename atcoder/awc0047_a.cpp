#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long K;cin>>N>>K;vector<long long>T(N);for(auto&x:T)cin>>x;
int c=0;for(int i=1;i<N;i++)if(llabs(T[i]-T[i-1])>=K)c++;
cout<<c<<"\n";return 0;}
