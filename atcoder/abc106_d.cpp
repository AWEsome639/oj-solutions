#include <bits/stdc++.h>
using namespace std;
int s[505][505];
int main(){
    int n,m,q; if(scanf("%d %d %d",&n,&m,&q)!=3) return 0;
    for(int i=0;i<m;i++){int l,r;scanf("%d %d",&l,&r);s[l][r]++;}
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)
        s[i][j]+=s[i-1][j]+s[i][j-1]-s[i-1][j-1];
    while(q--){int p,qq;scanf("%d %d",&p,&qq);
        printf("%d\n",s[qq][qq]-s[p-1][qq]-s[qq][p-1]+s[p-1][p-1]);}
    return 0;
}
