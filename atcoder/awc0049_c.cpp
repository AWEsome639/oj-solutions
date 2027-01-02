#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long K;cin>>N>>K;vector<long long>A(N);for(auto&x:A)cin>>x;
long long ans=0,s=0;int l=0;
for(int r=0;r<N;r++){s+=A[r];while(s>K){s-=A[l];l++;}ans+=(r-l+1);}
cout<<ans<<"\n";return 0;}
