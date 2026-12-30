#include <cstdio>
#include <vector>
int main(){
  int n; scanf("%d",&n);
  std::vector<char> s(n+2,0);
  scanf("%s",s.data()+1);
  std::vector<int> nxt(n+1,-1), prv(n+1,-1);
  int head=0;
  for(int i=1;i<=n;i++){
    if(s[i]=='L'){
      int l=prv[i-1];
      prv[i]=l; nxt[i]=i-1; prv[i-1]=i;
      if(l==-1) head=i; else nxt[l]=i;
    } else {
      int r=nxt[i-1];
      nxt[i]=r; prv[i]=i-1; nxt[i-1]=i;
      if(r!=-1) prv[r]=i;
    }
  }
  int c=0;
  for(int x=head;x!=-1;x=nxt[x],c++) printf("%d%c",x,c==n?'\n':' ');
  return 0;
}
