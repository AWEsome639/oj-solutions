#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    while(scanf("%d",&N)==1 && N!=0){
        long long sum=0;
        for(int i=1;i<=N;i++){
            int v; scanf("%d",&v);
            if(i>N/2) sum+=v;
        }
        printf("%lld\n",sum);
    }
    return 0;
}
