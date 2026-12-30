#include <cstdio>
#include <cstring>
int bit[200005];
int sz;
void add(int i,int v){for(;i<=sz;i+=i&-i)bit[i]+=v;}
int q(int i){int s=0;for(;i>0;i-=i&-i)s+=bit[i];return s;}
int pos[100005];
int main(){
 int T; if(scanf("%d",&T)!=1)return 0;
 while(T--){
  int m,r; scanf("%d %d",&m,&r);
  sz=m+r+2; memset(bit,0,sizeof(int)*(sz+1));
  for(int i=1;i<=m;i++){pos[i]=m-i+1; add(pos[i],1);}
  int nxt=m+1;
  for(int k=0;k<r;k++){
   int a; scanf("%d",&a);
   int p=pos[a];
   int above=q(sz)-q(p);
   printf("%d",above);
   if(k+1<r) printf(" ");
   add(p,-1);
   pos[a]=++nxt; add(pos[a],1);
  }
  printf("\n");
 }
 return 0;
}
