#include <stdio.h>
int a[105][105];
int main(){
    int t;
    if(scanf("%d", &t) != 1) return 0;
    while(t--){
        int n;
        scanf("%d", &n);
        int i, j, k;
        for(i = 0; i < n; i++) for(j = 0; j < n; j++) scanf("%d", &a[i][j]);
        for(k = 0; k < n; k++)
            for(i = 0; i < n; i++) if(a[i][k])
                for(j = 0; j < n; j++) if(a[k][j]) a[i][j] = 1;
        for(i = 0; i < n; i++){
            for(j = 0; j < n; j++){
                if(j) printf(" ");
                printf("%d", a[i][j]);
            }
            printf("\n");
        }
    }
    return 0;
}
