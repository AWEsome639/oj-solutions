#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; scanf("%d",&N);
    double e=0;
    for(int i=1;i<=N;i++){
        double s=0;
        for(int x=1;x<=6;x++) s+=max((double)x,e);
        e=s/6.0;
    }
    printf("%.10f\n",e);
    return 0;
}
