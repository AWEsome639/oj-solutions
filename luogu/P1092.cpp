#include <cstdio>
#include <cstring>
static int n;static char s[3][32];static int val[26],used[16];static bool done=false;
static void dfs(int col,int carry){
 if(done)return;
 if(col<0){if(carry==0){done=true;}return;}
 int ids[3];for(int r=0;r<3;r++)ids[r]=s[r][col]-'A';
 // try assign unassigned letters in this column
 int unk[3],cnt=0;for(int r=0;r<3;r++)if(val[ids[r]]<0){bool dup=false;for(int k=0;k<cnt;k++)if(unk[k]==ids[r])dup=true;if(!dup)unk[cnt++]=ids[r];}
 if(cnt==0){
  int sum=val[ids[0]]+val[ids[1]]-val[ids[2]]+carry;
  if(sum%n==0){dfs(col-1,sum/n);}
  return;}
 // assign the first unknown, then recurse (branch)
 int L=unk[0];
 for(int d=0;d<n;d++){if(used[d])continue;
  if(col==0&&d==0){bool head=false;for(int r=0;r<3;r++)if(ids[r]==L)head=true;if(head)continue;}
  val[L]=d;used[d]=1;dfs(col,carry);val[L]=-1;used[d]=0;
  if(done)return;}
}
int main(){if(scanf("%d",&n)!=1)return 0;for(int r=0;r<3;r++)if(scanf("%s",s[r])!=1)return 0;
memset(val,-1,sizeof(val));memset(used,0,sizeof(used));
dfs(n-1,0);
for(int i=0;i<n;i++)printf("%d%c",val[i],i+1<n?' ':'\n');return 0;}
