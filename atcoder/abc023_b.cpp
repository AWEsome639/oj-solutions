#include <cstdio>
#include <cstring>
#include <string>
int main(){
  int L; scanf("%d",&L);
  char s[1005]; scanf("%s",s);
  if((int)strlen(s)!=L || L%2==0){ printf("-1\n"); return 0; }
  int steps=(L-1)/2;
  std::string cur="b"; int step=0;
  while(step<steps){
    step++; int t=step%3; char l,r;
    if(t==1){ l='a'; r='c'; } else if(t==2){ l='c'; r='a'; } else { l='b'; r='b'; }
    cur = l + cur + r;
  }
  if(cur==std::string(s)) printf("%d\n",step); else printf("-1\n");
}
