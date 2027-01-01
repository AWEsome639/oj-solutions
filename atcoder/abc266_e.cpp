#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N;
    if(!(cin>>N)) return 0;
    double E=3.5;
    for(int k=N-1;k>=1;k--){
        double s=0;
        for(int x=1;x<=6;x++) s += max((double)x, E);
        E = s/6.0;
    }
    printf("%.10f\n", E);
    return 0;
}
