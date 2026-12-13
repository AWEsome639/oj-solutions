#include <bits/stdc++.h>
using namespace std;
int main(){
  ios::sync_with_stdio(false); cin.tie(nullptr);
  int n; cin>>n;
  vector<int> m(n), t(n);
  for(int i=0;i<n;i++) cin>>m[i];
  int cur=0;
  for(int i=n-1;i>=0;i--){
    cur=max(0,cur-1);
    cur=max(cur,m[i]+1);
    t[i]=cur;
  }
  long long ans=0; cur=0;
  for(int i=0;i<n;i++){ cur=max(cur,t[i]); ans+=cur; }
  for(int i=0;i<n;i++) ans-=m[i]+1;
  cout<<ans<<"\n";
}
// Time: O(n), Memory: O(n)
