#include <bits/stdc++.h>
using namespace std;
static const int MAXC=100005;
static int bit[MAXC+2];
static int stored[MAXC+2];
static void add(int x,int v){
    for(; x<=MAXC; x+=x&-x) bit[x]+=v;
}
static int query(int x){
    int s=0;
    for(; x>0; x-=x&-x) s+=bit[x];
    return s;
}
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    for(int i=1;i<=N;i++){
        int L,R; scanf("%d %d",&L,&R);
        int nf=(query(L)-stored[L])+(query(R)-stored[R]);
        printf("%d\n",nf);
        add(L,1); add(R+1,-1);
        stored[L]=query(L);
        stored[R]=query(R);
    }
    return 0;
}
