#include <cstdio>
#include <algorithm>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    static int A[1005],B[1005];
    for(int i=0;i<n;i++) scanf("%d",&A[i]);
    for(int i=0;i<n;i++) scanf("%d",&B[i]);
    const int NEG=-1000000000;
    int f=NEG,g=NEG; // f: last bought Samuel(A), g: last bought Sebastian(B)
    for(int i=0;i<n;i++){
        int nf=max(f, max(A[i], g>NEG? g+A[i] : NEG));
        int ng=max(g, max(B[i], f>NEG? f+B[i] : NEG));
        f=nf; g=ng;
    }
    printf("%d\n", max(0,max(f,g)));
    return 0;
}
