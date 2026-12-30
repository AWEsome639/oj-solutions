#include <cstdio>
int main(){
    int a[4][4];
    for(int i=0;i<4;i++) for(int j=0;j<4;j++) if(scanf("%d",&a[i][j])!=1) return 0;
    bool cont=false;
    for(int i=0;i<4;i++) for(int j=0;j<4;j++){
        if(j+1<4 && a[i][j]==a[i][j+1]) cont=true;
        if(i+1<4 && a[i][j]==a[i+1][j]) cont=true;
    }
    printf("%s\n", cont?"CONTINUE":"GAMEOVER");
    return 0;
}
