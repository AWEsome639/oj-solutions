#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        static char A[30005],B[205];
        scanf("%s",A);
        scanf("%s",B);
        int la=(int)strlen(A), lb=(int)strlen(B);
        int W=128;
        static int nxt[30006][128];
        for(int c=0;c<W;c++) nxt[la][c]=-1;
        for(int i=la-1;i>=0;i--){
            memcpy(nxt[i],nxt[i+1],sizeof(int)*W);
            nxt[i][(unsigned char)A[i]]=i;
        }
        int best=INT_MAX;
        for(int i=0;i<la;i++){
            if(A[i]!=B[0]) continue;
            int cur=i; bool ok=true;
            for(int j=1;j<lb;j++){
                cur=nxt[cur+1][(unsigned char)B[j]];
                if(cur<0){ ok=false; break; }
            }
            if(ok){
                int len=cur-i+1;
                if(len<best) best=len;
            }
        }
        printf("%d\n", best==INT_MAX?-1:best);
    }
    return 0;
}
