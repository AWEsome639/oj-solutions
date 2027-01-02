#include <bits/stdc++.h>
using namespace std;
int main(){
  int N; if(scanf("%d",&N)!=1) return 0;
  set<string> used;
  for(int i=1;i<=N;i++){
    char buf[32]; scanf("%s",buf); string s=buf;
    if(used.find(s)==used.end()){ used.insert(s); printf("%d\n",i); }
  }
  return 0;
}
