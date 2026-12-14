#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
map<ll,ll> memo;
ll f(ll n){
  if(n==1) return 1;
  auto it=memo.find(n); if(it!=memo.end()) return it->second;
  ll res=0, k=2;
  while(k<=n){
    ll q=n/k, last=n/q;
    res += f(q)*(last-k+1);
    k=last+1;
  }
  return memo[n]=res;
}
int main(){
  ll n; cin>>n;
  cout<<f(n)<<"\n";
}
// Time: O(n^{2/3}) memoized, Memory: O(n^{2/3})
