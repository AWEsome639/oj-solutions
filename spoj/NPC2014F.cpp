#include <bits/stdc++.h>
using namespace std;
static char s[100005];
static int needCnt[26], cur[26];
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    scanf("%s",s);
    int K; scanf("%d",&K);
    int met=0, total=0;
    for(int i=0;i<K;i++){
        int x; char ch[4];
        scanf("%d %3s",&x,ch);
        int c=ch[0]-'a';
        if(needCnt[c]==0) total++;   /* distinct required types */
        needCnt[c]=x;
        if(needCnt[c]<=0) { }
    }
    /* recompute total & met properly */
    total=0;
    for(int c=0;c<26;c++) if(needCnt[c]>0) total++;
    for(int c=0;c<26;c++) if(needCnt[c]>0 && cur[c]>=needCnt[c]) met++;
    int ans=N+1, r=0;
    for(int l=0;l<N;l++){
        while(r<N && met<total){
            int c=s[r]-'a';
            if(needCnt[c]>0){ cur[c]++; if(cur[c]==needCnt[c]) met++; }
            r++;
        }
        if(met==total){
            if(r-l<ans) ans=r-l;
        } else break;
        int c=s[l]-'a';
        if(needCnt[c]>0){ if(cur[c]==needCnt[c]) met--; cur[c]--; }
    }
    if(ans==N+1) printf("Andy rapopo\n");
    else printf("%d\n",ans);
    return 0;
}
