#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N;cin>>N;vector<long long> s(N);for(auto&x:s)cin>>x;
vector<long long> c(N>1?N-1:0);for(auto&x:c)cin>>x;
long long cur=s[0],best=s[0];
for(int i=1;i<N;i++){cur-=c[i-1];cur+=s[i];if(cur>best)best=cur;}
cout<<best<<"\n";return 0;}
