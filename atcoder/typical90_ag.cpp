#include <bits/stdc++.h>
using namespace std;
int main(){
  int H,W; if(scanf("%d %d",&H,&W)!=2) return 0;
  if(H==1&&W==1){ printf("1\n"); return 0; }
  if(H==1){ printf("%d\n",W); return 0; }
  if(W==1){ printf("%d\n",H); return 0; }
  printf("%d\n",((H+1)/2)*((W+1)/2));
  return 0;
}
