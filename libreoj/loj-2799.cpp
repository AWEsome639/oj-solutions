#include <bits/stdc++.h>
using namespace std;
int main(){
  int N; long long T;
  cin>>N>>T;
  string s; cin>>s;
  vector<int> cur(N), nxt(N);
  for(int i=0;i<N;i++) cur[i]=s[i]-'0';
  for(int b=0;b<60;b++){
    if(!((T>>b)&1)) continue;
    long long d=1LL<<b;
    for(int i=0;i<N;i++){
      int l=((i-d)%N+N)%N, r=(i+d)%N;
      nxt[i]=cur[l]^cur[r];
    }
    cur.swap(nxt);
  }
  for(int i=0;i<N;i++) cout<<cur[i];
  cout<<"\n";
}
// Time: O(N log T), Memory: O(N)
