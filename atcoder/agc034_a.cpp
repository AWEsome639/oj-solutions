#include <cstdio>
int main(){
  int n,a,b,c,d; char s[200006];
  if(scanf("%d %d %d %d %d",&n,&a,&b,&c,&d)!=5) return 0;
  if(scanf("%200000s", s)!=1) return 0;
  int ok=1;
  for(int i=a;i<c;i++) if(s[i-1]=='#'&&s[i]=='#') ok=0;
  for(int i=b;i<d;i++) if(s[i-1]=='#'&&s[i]=='#') ok=0;
  if(ok && c>d){
    int good=0;
    int lo=b-1, hi=d-1;
    for(int i=lo;i<=hi && i+2<=n;i++) if(s[i-1]=='.'&&s[i]=='.'&&s[i+1]=='.'){ good=1; break; }
    if(!good) ok=0;
  }
  printf(ok?"Yes\n":"No\n");
  return 0;
}
