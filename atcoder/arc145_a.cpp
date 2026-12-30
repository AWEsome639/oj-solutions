#include <cstdio>
#include <cstring>
#include <string>
int main(){
  int n; scanf("%d",&n);
  char s[200005]; scanf("%s",s);
  bool ok;
  if(n==2){
    ok = (s[0]==s[1]);
  } else {
    ok = !(s[0]=='A' && s[n-1]=='B');
  }
  printf("%s\n", ok?"Yes":"No");
}
