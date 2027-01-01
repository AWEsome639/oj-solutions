#include <bits/stdc++.h>
using namespace std;
int main(){ string s; if(!(cin>>s)) return 0; int N=(int)s.size();
  vector<int> O; for(int i=0;i<N;i++) if(s[i]=='o') O.push_back(i);
  int best=N+1;
  for(int mask=1; mask<(1<<N); mask+=2){
    int c=__builtin_popcount((unsigned)mask);
    if(c>=best) continue;
    bool all=true;
    for(int r=0;r<N && all;r++){
      bool cov=false;
      for(int o: O){ if(mask>>((r-o+N)%N)&1){ cov=true; break; } }
      if(!cov) all=false;
    }
    if(all) best=c;
  }
  cout<<best<<endl;
  return 0; }
