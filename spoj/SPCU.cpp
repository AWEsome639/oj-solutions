#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; scanf("%d",&n);
        bool ok=true;
        for(int i=0;i<n;i++){
            int a; scanf("%d",&a);
            if(a>i) ok=false;
        }
        printf("%s\n", ok?"YES":"NO");
    }
    return 0;
}
