#include <bits/stdc++.h>
using namespace std;
int main(){
    long long A,B,C; if(scanf("%lld %lld %lld",&A,&B,&C)!=3) return 0;
    long long need = B>A ? B-A : 0;
    printf("%lld\n", need*C);
    return 0;
}
