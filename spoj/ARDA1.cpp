#include <bits/stdc++.h>
using namespace std;
static char a[305][305], b[2005][2005];
int main(){
    int n1,n2;
    if(scanf("%d %d",&n1,&n2)!=2) return 0;
    for(int i=0;i<n1;i++) scanf("%s",a[i]);
    int m1,m2; scanf("%d %d",&m1,&m2);
    for(int i=0;i<m1;i++) scanf("%s",b[i]);
    string out;
    bool any=false;
    for(int i=0;i+n1<=m1;i++)for(int j=0;j+n2<=m2;j++){
        bool ok=true;
        for(int x=0;x<n1&&ok;x++)for(int y=0;y<n2;y++)
            if(a[x][y]!=b[i+x][j+y]){ok=false;break;}
        if(ok){any=true;printf("(%d,%d)\n",i+1,j+1);}
    }
    if(!any) printf("NO MATCH FOUND...\n");
    return 0;
}
