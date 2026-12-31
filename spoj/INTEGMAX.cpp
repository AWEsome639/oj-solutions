#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    static int x[10005], y[10005];
    static ll w[10005];
    while(true){
        int N; if(scanf("%d",&N)!=1) return 0;
        if(N==-1) break;
        for(int i=0;i<N;i++) scanf("%d",&x[i]);
        for(int i=0;i<N;i++) scanf("%d",&y[i]);
        /* area*2 = sum_k y_k * w_k, w_1 = d_1, w_N = d_{N-1}, w_k = d_{k-1}+d_k */
        for(int i=0;i<N;i++){
            if(i==0) w[i]=x[1]-x[0];
            else if(i==N-1) w[i]=x[N-1]-x[N-2];
            else w[i]=(ll)(x[i]-x[i-1])+(x[i+1]-x[i]);
        }
        sort(w,w+N); sort(y,y+N);
        ll s=0;
        for(int i=0;i<N;i++) s+=w[i]*(ll)y[i];
        printf("%lld.%c\n", s/2, (s%2)?'5':'0');
    }
    return 0;
}
