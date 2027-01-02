#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N; string S;
if(!(cin>>N)) return 0;
cin>>S;
int n=S.size();
vector<char> ch; vector<long long> len;
for(int i=0;i<n;i++){
  if(ch.empty()||ch.back()!=S[i]){ ch.push_back(S[i]); len.push_back(1); }
  else len.back()++;
}
long long ans=0;
int r=ch.size();
for(int i=0;i+2<r;i++){
  if(ch[i]==ch[i+2]) ans += len[i]*len[i+2];
}
cout<<ans<<'\n';
return 0;}
