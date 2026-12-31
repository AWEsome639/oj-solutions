#include <bits/stdc++.h>
using namespace std;
int A[305][305];
int tot[305], in[305];
int H,W,N,h,w;
int main(){
    scanf("%d %d %d %d %d",&H,&W,&N,&h,&w);
    for(int i=0;i<H;i++)for(int j=0;j<W;j++){scanf("%d",&A[i][j]);tot[A[i][j]]++;}
    int D=0; for(int v=1;v<=N;v++) if(tot[v]>0) D++;
    for(int k=0;k+h<=H;k++){
        for(int v=1;v<=N;v++) in[v]=0;
        int cur=D;
        for(int i=k;i<k+h;i++)for(int j=0;j<w;j++){int v=A[i][j]; if(in[v]==tot[v]-1) cur--; in[v]++;}
        for(int l=0;l+w<=W;l++){
            if(l>0){
                for(int i=k;i<k+h;i++){
                    int v=A[i][l-1]; if(in[v]==tot[v]) cur++; in[v]--;
                    int u=A[i][l+w-1]; if(in[u]==tot[u]-1) cur--; in[u]++;
                }
            }
            printf("%d",cur);
            if(l+w<=W-1) printf(" ");
        }
        printf("\n");
    }
    return 0;
}
