#include <bits/stdc++.h>
using namespace std;
static bool onSeg(int r,int c,int r1,int c1,int r2,int c2){
    if(r1==r2) return r==r1 && c>=min(c1,c2) && c<=max(c1,c2);
    return c==c1 && r>=min(r1,r2) && r<=max(r1,r2);
}
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){int s,i,j;if(scanf("%d %d %d",&s,&i,&j)!=3)break;int r=1,c=2;bool dot=false;
 int len=s-1;
 if(len>0){ if(onSeg(i,j,r,c,r+len-1,c)) dot=true; r=r+len-1; }
 for(int p=0; !dot; p++){
   int L=s-3-2*p; if(L<=0) break;
   if(p%2==0){
     if(onSeg(i,j,r,c+1,r,c+L)){dot=true;break;} c+=L;
     if(onSeg(i,j,r-1,c,r-L,c)){dot=true;break;} r-=L;
   } else {
     if(onSeg(i,j,r,c-L,r,c-1)){dot=true;break;} c-=L;
     if(onSeg(i,j,r+1,c,r+L,c)){dot=true;break;} r+=L;
   }
 }
 putchar(dot?'.':'*'); putchar('\n');}
 return 0;}
