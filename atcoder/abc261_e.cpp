#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; unsigned int C; scanf("%d %u",&N,&C);
    unsigned int zero=0, one=0xffffffffu;
    unsigned int X=C;
    for(int i=0;i<N;i++){
        int t; unsigned int a; scanf("%d %u",&t,&a);
        if(t==1){ zero&=a; one&=a; }
        else if(t==2){ zero|=a; one|=a; }
        else { zero^=a; one^=a; }
        X = (X & one) | (~X & zero);
        printf("%u\n",X);
    }
    return 0;
}
