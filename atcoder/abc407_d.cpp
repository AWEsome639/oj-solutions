#include <bits/stdc++.h>
using namespace std;
int H,W,N; unsigned long long A[20]; unsigned long long best=0;
void dfs(int idx, unsigned int used, unsigned long long cur){
  if(idx==N){ if(cur>best)best=cur; return; }
  if(used>>idx & 1){ dfs(idx+1, used, cur); return; }
  dfs(idx+1, used, cur ^ A[idx]);
  if(idx%W != W-1 && !((used>>(idx+1))&1)) dfs(idx+1, used | (1u<<(idx+1)), cur);
  if(idx+W < N && !((used>>(idx+W))&1)) dfs(idx+1, used | (1u<<(idx+W)), cur);
}
int main(){ scanf("%d %d",&H,&W); N=H*W; for(int i=0;i<N;i++) scanf("%llu",&A[i]); dfs(0,0,0); printf("%llu\n",best); return 0; }
