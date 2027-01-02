#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;cin>>N;vector<ll>A(N);for(auto&x:A)cin>>x;
 ll best=A[0]+A[1];
 for(int i=0;i<N;i++){
  ll s=A[i];
  if(i-1>=0)s+=A[i-1];
  if(i+1<N)s+=A[i+1];
  best=max(best,s);
 }
 cout<<best<<endl;return 0;}
