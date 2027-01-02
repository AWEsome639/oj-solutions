#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N;cin>>N;vector<long long> A(N);for(auto&x:A)cin>>x;
sort(A.rbegin(),A.rend());long long ans=0;
for(int i=0;i<N;i++){if(i%2==0)ans+=A[i];else ans-=A[i];}
cout<<ans<<"\n";return 0;}
