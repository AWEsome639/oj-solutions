#include <bits/stdc++.h>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N; scanf("%d",&N);
        vector<int> A(N),B(N);
        int ca=0,cb=0;
        for(int i=0;i<N;i++){ scanf("%d",&A[i]); ca+=A[i]; }
        for(int i=0;i<N;i++){ scanf("%d",&B[i]); cb+=B[i]; }
        if(ca!=cb){ puts("No"); continue; }
        if(ca>=2||ca==0){ puts("Yes"); continue; }
        if(A==B){ puts("Yes"); continue; }
        int pa=-1,pb=-1;
        for(int i=0;i<N;i++){ if(A[i]==1&&pa<0) pa=i; if(B[i]==1&&pb<0) pb=i; }
        bool ok = (pa>=1&&pa<=N-2&&pb>=1&&pb<=N-2);
        puts(ok?"Yes":"No");
    }
    return 0;
}
