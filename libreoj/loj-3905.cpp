#include <bits/stdc++.h>
using namespace std;
int main(){
  int n; cin>>n;
  vector<long long> a(n);
  for(auto&x:a) cin>>x;
  auto solve=[&](int start)->int{
    vector<long long> b=a; int cnt=0;
    for(int i=1;i<n;i++){
      int rel=((i-1+start)%2==0)?0:1;
      if(rel==0){
        if(b[i]<=b[i-1]){ cnt++; b[i]=LLONG_MAX/4; }
      } else {
        if(b[i]>=b[i-1]){ cnt++; b[i]=LLONG_MIN/4; }
      }
    }
    return cnt;
  };
  cout<<min(solve(0),solve(1))<<"\n";
}
// Time: O(n), Memory: O(n)
