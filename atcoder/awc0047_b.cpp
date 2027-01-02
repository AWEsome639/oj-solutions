#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long M;cin>>N>>M;vector<int>W(N-1);for(auto&x:W)cin>>x;
long long used=0;int reach=1;
for(int i=0;i<N-1;i++){long long need=used+W[i];if(need<=M){used=need;reach=i+2;}else break;}
cout<<reach<<"\n";return 0;}
