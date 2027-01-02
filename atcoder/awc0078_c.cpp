#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N; if(!(cin>>N)) return 0;
vector<int> L(N+1), posOf(N+1);
for(int i=1;i<=N;i++){ cin>>L[i]; posOf[L[i]]=i; }
vector<int> bit(N+1,0);
for(int i=1;i<=N;i++){ int x=i; for(;x<=N;x+=x&-x) bit[x]++; }
for(int k=1;k<=N;k++){
  int p=posOf[k];
  int s=0;
  for(int x=p;x>0;x-=x&-x) s+=bit[x];
  cout<<s<<'\n';
  for(int x=p;x<=N;x+=x&-x) bit[x]--;
}
return 0;}
