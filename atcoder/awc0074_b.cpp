#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N; if(!(cin>>N)) return 0;
long long cur=0,best=0;
for(int i=0;i<N;i++){
  long long a; cin>>a;
  cur+=a;
  if(cur>best) best=cur;
  if(cur<0) cur=0;
}
cout<<best<<'\n';
return 0;}
