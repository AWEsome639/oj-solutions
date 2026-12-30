#include <cstdio>
#include <cstring>
int main(){
  int N; scanf("%d",&N);
  char s[300005]; scanf("%s",s);
  long long a=0,b=0;
  for(int i=0;i<=N;i++){
    if(i==N || s[i]=='C'){
      long long t=2*a+b, na=t/2;
      for(long long k=0;k<na;k++) putchar('A');
      if(t%2) putchar('B');
      if(i<N) putchar('C');
      a=0;b=0;
    } else if(s[i]=='A') a++;
    else b++;
  }
  putchar('\n');
  return 0;
}
