#include <cstdio>
#include <cstdlib>
using namespace std;
typedef long long ll;
ll r[5];
int qs[5][3]={{1,0,0},{0,1,0},{0,0,1},{1,1,1},{1,2,3}};
ll det3(ll a1,ll a2,ll a3,ll b1,ll b2,ll b3,ll c1,ll c2,ll c3){
    return a1*(b2*c3-b3*c2) - a2*(b1*c3-b3*c1) + a3*(b1*c2-b2*c1);
}
int main(){
    for(int i=0;i<5;i++){
        printf("%d %d %d\n", qs[i][0], qs[i][1], qs[i][2]);
        fflush(stdout);
        if(scanf("%lld",&r[i])!=1) return 0;
    }
    for(int a=0;a<5;a++)for(int b=a+1;b<5;b++)for(int c=b+1;c<5;c++){
        ll A[3][3]={{qs[a][0],qs[a][1],qs[a][2]},
                    {qs[b][0],qs[b][1],qs[b][2]},
                    {qs[c][0],qs[c][1],qs[c][2]}};
        ll R[3]={r[a],r[b],r[c]};
        ll D=det3(A[0][0],A[0][1],A[0][2], A[1][0],A[1][1],A[1][2], A[2][0],A[2][1],A[2][2]);
        if(D==0) continue;
        ll Dx=det3(R[0],A[0][1],A[0][2], R[1],A[1][1],A[1][2], R[2],A[2][1],A[2][2]);
        ll Dy=det3(A[0][0],R[0],A[0][2], A[1][0],R[1],A[1][2], A[2][0],R[2],A[2][2]);
        ll Dz=det3(A[0][0],A[0][1],R[0], A[1][0],A[1][1],R[1], A[2][0],A[2][1],R[2]);
        // 需整除
        if(D<0){ D=-D; Dx=-Dx; Dy=-Dy; Dz=-Dz; }
        if(Dx%D || Dy%D || Dz%D) continue;
        ll x=Dx/D, y=Dy/D, z=Dz/D;
        if(x<0||y<0||z<0) continue;
        int match=0;
        for(int i=0;i<5;i++){
            if((ll)qs[i][0]*x + (ll)qs[i][1]*y + (ll)qs[i][2]*z == r[i]) match++;
        }
        if(match>=4){
            printf("%lld %lld %lld\n", x, y, z);
            fflush(stdout);
            return 0;
        }
    }
    // 兜底
    printf("0 0 0\n");
    fflush(stdout);
    return 0;
}
