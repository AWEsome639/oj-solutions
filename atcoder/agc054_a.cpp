#include <cstdio>
int main(){
  int N; scanf("%d",&N);
  char s[100005]; scanf("%s",s);
  if(s[0]!=s[N-1]){ printf("1\n"); return 0; }
  for(int i=1;i+1<=N-2;i++){
    if(s[i]!=s[0] && s[i+1]!=s[0]){ printf("2\n"); return 0; }
  }
  printf("-1\n");
  return 0;
}
