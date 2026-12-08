#include <cstdio>
#include <algorithm>
using namespace std;

static int a[2005][2005], up[2005][2005], le[2005][2005], ri[2005][2005];

int main(){
    int n,m;
    if(scanf("%d%d",&n,&m)!=2) return 0;
    for(int i=1;i<=n;i++) for(int j=1;j<=m;j++) scanf("%d",&a[i][j]);

    int sq=0, rect=0;
    for(int i=1;i<=n;i++){
        // 当前行内连续交替的左右端点
        int l=1, r=m;
        for(int j=1;j<=m;j++){
            if(j==1 || a[i][j]==a[i][j-1]) l=j;
            if(i==1 || a[i][j]==a[i-1][j]) up[i][j]=1, le[i][j]=l;
            else {
                up[i][j]=up[i-1][j]+1;
                le[i][j]=max(l,le[i-1][j]);
            }
        }
        for(int j=m;j>=1;j--){
            if(j==m || a[i][j]==a[i][j+1]) r=j;
            if(i==1 || a[i][j]==a[i-1][j]) ri[i][j]=r;
            else ri[i][j]=min(r,ri[i-1][j]);
            int h=up[i][j], w=ri[i][j]-le[i][j]+1;
            rect=max(rect,h*w);
            int s=min(h,w);
            sq=max(sq,s*s);
        }
    }
    printf("%d\n%d\n",sq,rect);
    return 0;
}
