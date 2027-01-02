#include <bits/stdc++.h>
using namespace std;
static int p_[200005];
int find_(int x){ while(p_[x]!=x){ p_[x]=p_[p_[x]]; x=p_[x]; } return x; }
int main(){
    int N,Q; if(scanf("%d %d",&N,&Q)!=2) return 0;
    for(int i=0;i<N;i++) p_[i]=i;
    for(int i=0;i<Q;i++){
        int P,A,B; if(scanf("%d %d %d",&P,&A,&B)!=3) break;
        if(P==0){ int a=find_(A), b=find_(B); if(a!=b) p_[a]=b; }
        else printf("%s\n", find_(A)==find_(B)?"Yes":"No");
    }
    return 0;
}
