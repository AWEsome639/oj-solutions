#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    int fp[]={3,5,17,257,65537};
    while(T--){
        int n; scanf("%d",&n);
        while(n%2==0) n/=2;
        for(int p: fp) if(n%p==0) n/=p;
        puts(n==1?"Yes":"No");
    }
    return 0;
}
