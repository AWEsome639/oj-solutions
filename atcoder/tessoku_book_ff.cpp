#include <bits/stdc++.h>
using namespace std;
int main(){
  int N; if(scanf("%d",&N)!=1) return 0;
  vector<string> S(N); vector<int> T(N);
  for(int i=0;i<N;i++){ char buf[16]; scanf("%s %d",buf,&T[i]); S[i]=buf; }
  vector<string> cand;
  for(int v=0;v<10000;v++){
    char b[8]; snprintf(b,sizeof(b),"%04d",v); string s=b;
    bool ok=true;
    for(int i=0;i<N&&ok;i++){
      int d=0;
      for(int k=0;k<4;k++) if(s[k]!=S[i][k]) d++;
      if(T[i]==1){ if(d!=0) ok=false; }
      else if(T[i]==2){ if(d!=1) ok=false; }
      else { if(d<2) ok=false; }
    }
    if(ok) cand.push_back(s);
  }
  if(cand.size()==1) printf("%s\n",cand[0].c_str());
  else printf("Can't Solve\n");
  return 0;
}
