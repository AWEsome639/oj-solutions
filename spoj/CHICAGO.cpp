#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    while(scanf("%d",&n)==1 && n){
        int m; scanf("%d",&m);
        vector<vector<double>> g(n+1, vector<double>(n+1, 0.0));
        for(int i=1;i<=n;i++) g[i][i]=1.0;
        for(int i=0;i<m;i++){
            int a,b,p; scanf("%d %d %d",&a,&b,&p);
            double prob=p/100.0;
            if(prob>g[a][b]) g[a][b]=g[b][a]=prob;
        }
        for(int k=1;k<=n;k++)
            for(int i=1;i<=n;i++)
                if(g[i][k]>0)
                    for(int j=1;j<=n;j++)
                        if(g[k][j]>0 && g[i][k]*g[k][j]>g[i][j])
                            g[i][j]=g[i][k]*g[k][j];
        printf("%.6f percent\n", g[1][n]*100.0);
    }
    return 0;
}
