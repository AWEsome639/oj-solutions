#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    while(scanf("%d",&N)==1 && N!=0){
        vector<int> m(N);
        for(int i=0;i<N;i++) scanf("%d",&m[i]);
        sort(m.rbegin(), m.rend());
        int h=0;
        for(int i=0;i<N;i++){
            if(m[i]>=i+1) h=i+1;
            else break;
        }
        printf("%d\n", h);
    }
    return 0;
}
