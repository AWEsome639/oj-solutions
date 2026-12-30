#include <cstdio>
#include <string>
#include <set>
int main(){
  int n; scanf("%d",&n);
  std::set<std::string> used;
  std::string prev; bool decided=false;
  for(int i=0;i<n;i++){
    char w[64]; scanf("%s",w);
    std::string cur(w);
    bool bad=false;
    if(used.count(cur)) bad=true;
    if(i>0 && prev[prev.size()-1]!=cur[0]) bad=true;
    used.insert(cur);
    if(bad && !decided){
      decided=true;
      printf("%s\n", (i%2==0)?"LOSE":"WIN");
    }
    prev=cur;
  }
  if(!decided) printf("DRAW\n");
}
