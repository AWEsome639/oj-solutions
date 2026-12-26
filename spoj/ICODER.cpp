#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    while(scanf("%d",&N)==1 && N!=0){
        int A=1;
        for(int i=0;i<N;i++){
            char op[10]; int X;
            scanf("%s %d",op,&X);
            if(op[0]=='M') A=(A*X)&65535;
        }
        int ans;
        if(A==0) ans=1;
        else ans=65536/(A & -A);
        printf("%d\n",ans);
    }
    return 0;
}
