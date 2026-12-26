#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; scanf("%d",&n);
        int xr=0; bool big=false;
        for(int i=0;i<n;i++){
            int a; scanf("%d",&a);
            xr^=a;
            if(a>1) big=true;
        }
        bool win;
        if(!big) win = (n%2==0);
        else win = (xr!=0);
        printf("%s\n", win?"John":"Brother");
    }
    return 0;
}
