#include <bits/stdc++.h>
using namespace std;
int main(){
  int Q; if(scanf("%d",&Q)!=1) return 0;
  deque<string> fr, bk;
  for(int i=0;i<Q;i++){
    char t[4]; scanf("%s",t);
    if(t[0]=='A'){ char x[16]; scanf("%s",x); bk.push_back(x); }
    else if(t[0]=='B'){ char x[16]; scanf("%s",x); fr.push_back(x); }
    else if(t[0]=='C'){ if(!fr.empty()) fr.pop_front(); }
    else { printf("%s\n", fr.empty()? "" : fr.front().c_str()); }
    int n=(int)(fr.size()+bk.size());
    int need=(n+1)/2;
    while((int)fr.size()<need){ if(bk.empty()) break; fr.push_back(bk.front()); bk.pop_front(); }
    while((int)fr.size()>need){ bk.push_front(fr.back()); fr.pop_back(); }
  }
  return 0;
}
