#include <bits/stdc++.h>
using namespace std;
static int parentArr[200005];
static int colorAns[200005];
static int findp(int x){
    int r=x;
    while(parentArr[r]!=r) r=parentArr[r];
    while(parentArr[x]!=x){ int y=parentArr[x]; parentArr[x]=r; x=y; }
    return r;
}
int main(){
    int n,q;
    if(scanf("%d %d",&n,&q)!=2) return 0;
    vector<int> L(q),R(q); vector<long long> C(q);
    for(int i=0;i<q;i++) scanf("%d %d %lld",&L[i],&R[i],&C[i]);
    for(int i=1;i<=n+1;i++) parentArr[i]=i;
    for(int i=q-1;i>=0;i--){
        int pos=findp(L[i]);
        while(pos<=R[i]){
            colorAns[pos]= (int)C[i];
            parentArr[pos]=findp(pos+1);
            pos=findp(pos);
        }
    }
    for(int i=1;i<=n;i++) printf("%d\n",colorAns[i]);
    return 0;
}
