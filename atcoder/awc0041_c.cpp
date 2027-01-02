#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;long long K;cin>>N>>K;vector<long long>A(N);for(auto&x:A)cin>>x;
sort(A.begin(),A.end());long long ans=0;int i=0,j=N-1;
while(i<j){if(A[i]+A[j]>=K){ans+=j-i;j--;}else i++;}
cout<<ans<<"\n";return 0;}
