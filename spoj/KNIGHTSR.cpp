#include <bits/stdc++.h>
using namespace std;
int main(){
    static double H[10001];
    H[0]=0;
    for(int i=1;i<=10000;i++) H[i]=H[i-1]+1.0/i;
    int c;
    while(scanf("%d",&c)==1 && c!=0){
        double ans=H[c]-1.0;
        printf("With %d competitors, a Jedi Knight will be replaced approximately %.2f times.\n\n", c, ans);
    }
    return 0;
}
