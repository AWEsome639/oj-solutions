#include <bits/stdc++.h>
using namespace std;
int bit[500005]; int n;
void add(int i,int v){for(;i<=n;i+=i&-i)bit[i]+=v;}
int qr(int i){int s=0;for(;i>0;i-=i&-i)s+=bit[i];return s;}
char S[500005]; int d[500005], bad[500005];
void setd(int i){
    int nb = d[i]?0:1;
    add(i, nb-bad[i]); bad[i]=nb;
}
int main(){
    int Q; scanf("%d %d",&n,&Q); scanf("%s",S+1);
    for(int i=1;i<n;i++){ d[i]=(S[i]!=S[i+1]); bad[i]=0; }
    for(int i=1;i<n;i++) if(!d[i]){ bad[i]=1; add(i,1); }
    for(int q=0;q<Q;q++){
        int t,L,R; scanf("%d %d %d",&t,&L,&R);
        if(t==1){
            if(L-1>=1){ d[L-1]^=1; setd(L-1); }
            if(R<=n-1){ d[R]^=1; setd(R); }
        } else {
            if(L==R){ printf("Yes\n"); continue; }
            int b=qr(R-1)-qr(L-1);
            printf("%s\n", b==0?"Yes":"No");
        }
    }
    return 0;
}
