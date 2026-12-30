#include <cstdio>
int n; char buf[15];
void dfs(int d){
  if(d==n){ buf[n]=0; printf("%s\n",buf); return; }
  for(char ch='a';ch<='c';ch++){ buf[d]=ch; dfs(d+1); }
}
int main(){ scanf("%d",&n); dfs(0); }
