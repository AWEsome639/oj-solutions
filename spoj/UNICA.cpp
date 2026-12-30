#include <cstdio>
typedef unsigned long long ull;
static const ull LIM=400000000000000ULL;
// state: id = c*4+w, 0<=c<=w<=3 ; c = cur-min, w = max-min
static ull g[16][205];
static int nxtState(int id,int ch){
  int c=id/4, w=id%4;
  if(ch==0){ // 'a'
    int nc=c+1, nw=(w>nc?w:nc);
    if(nw>3) return -1;
    return nc*4+nw;
  } else { // 'b'
    int nc=c-1, nw=w;
    if(nc<0){ nc=0; nw=w+1; }
    if(nw>3) return -1;
    return nc*4+nw;
  }
}
int main(){
  for(int id=0;id<16;id++){ int c=id/4,w=id%4; g[id][0]=(c<=w&&w<=3)?1:0; }
  int maxLen=200;
  for(int r=1;r<=maxLen;r++){
    for(int id=0;id<16;id++){
      int c=id/4,w=id%4; if(c>w||w>3){ g[id][r]=0; continue; }
      ull s=0;
      int a=nxtState(id,0); if(a>=0) { s+=g[a][r-1]; if(s>LIM) s=LIM; }
      int b=nxtState(id,1); if(b>=0) { s+=g[b][r-1]; if(s>LIM) s=LIM; }
      g[id][r]=s;
    }
  }
  ull N; if(scanf("%llu",&N)!=1) return 0;
  int startA=nxtState(0,0), startB=nxtState(0,1);
  int len=-1; int cur=-1;
  for(int L=1;L<=maxLen;L++){
    ull cnt=g[startA][L-1]+g[startB][L-1];
    if(cnt>LIM) cnt=LIM;
    if(N>cnt) N-=cnt;
    else {
      if(N<=g[startA][L-1]){ cur=startA; putchar('a'); }
      else { N-=g[startA][L-1]; cur=startB; putchar('b'); }
      len=L; break;
    }
  }
  for(int L=2;L<=len;L++){
    int a=nxtState(cur,0);
    int rem=len-L;
    ull ca=(a>=0?g[a][rem]:0ULL);
    if(N<=ca){ putchar('a'); cur=a; }
    else { N-=ca; int b=nxtState(cur,1); putchar('b'); cur=b; }
  }
  putchar('\n');
  return 0;
}
