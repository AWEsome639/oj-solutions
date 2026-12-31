#include <bits/stdc++.h>
using namespace std;
int bit[400005]; int n2;
void add(int i,int v){for(;i<=n2;i+=i&-i)bit[i]+=v;}
int qr(int i){int s=0;for(;i>0;i-=i&-i)s+=bit[i];return s;}
int openAt[400005], closeAt[400005], Aof[200005];
int main(){
    int N; scanf("%d",&N); n2=2*N;
    for(int i=0;i<N;i++){int a,b;scanf("%d %d",&a,&b); if(a>b)swap(a,b); Aof[i]=a; openAt[a]=i+1; closeAt[b]=i+1;}
    int yes=0;
    for(int t=1;t<=n2;t++){
        if(openAt[t]) add(t,1);
        if(closeAt[t]){
            int a=Aof[closeAt[t]-1];
            if(qr(t-1)-qr(a)>0){ yes=1; break; }
            add(a,-1);
        }
    }
    printf("%s\n",yes?"Yes":"No");
    return 0;
}
