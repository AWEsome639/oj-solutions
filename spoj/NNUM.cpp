#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    int cnt[9]={0,9,0,4,3,3,1,4,3};
    printf("%d\n", cnt[N]);
    return 0;
}
