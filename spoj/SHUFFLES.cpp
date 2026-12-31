#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    vector<int> pos(n+1,0);
    for(int i=0;i<n;i++){int c; if(scanf("%d",&c)!=1) return 0; pos[c]=i;}
    long long desc=0;
    for(int v=1;v<n;v++) if(pos[v]>pos[v+1]) desc++;
    long long r=desc+1;
    long long p2=1; int k=0;
    while(p2<r){p2<<=1;k++;}
    printf("%d\n",k);
    return 0;
}
