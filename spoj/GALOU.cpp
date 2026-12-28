#include <bits/stdc++.h>
using namespace std;
int dx[6]={1,1,0,-1,-1,0};
int dy[6]={0,-1,-1,0,1,1};
int R,C;
char a[105][105];
bool jam;
void dfs(int x,int y,char c){
    if(c=='('){
        if(a[x][y]==')'){jam=true;return;}
        if(a[x][y]=='(')return;
        a[x][y]='(';
        for(int i=0;i<6;i++){
            int x2=x+dx[i],y2=y+dy[i];
            if(x2>=0&&x2<C&&y2>=0&&y2<R&&a[x2][y2]!='.'){
                dfs(x2,y2,')');
                if(jam)return;
            }
        }
    }else{
        if(a[x][y]=='('||a[x][y]=='I'){jam=true;return;}
        if(a[x][y]==')')return;
        a[x][y]=')';
        for(int i=0;i<6;i++){
            int x2=x+dx[i],y2=y+dy[i];
            if(x2>=0&&x2<C&&y2>=0&&y2<R&&a[x2][y2]!='.'){
                dfs(x2,y2,'(');
                if(jam)return;
            }
        }
    }
}
void dfsjam(int x,int y){
    a[x][y]='B';
    for(int i=0;i<6;i++){
        int x2=x+dx[i],y2=y+dy[i];
        if(x2>=0&&x2<C&&y2>=0&&y2<R&&a[x2][y2]!='.'&&a[x2][y2]!='B')
            dfsjam(x2,y2);
    }
}
int main(){
    while(scanf("%d %d",&R,&C)==2){
        if(R==0&&C==0)return 0;
        for(int y=0;y<R;y++){
            char row[120]; scanf("%s",row);
            for(int x=0;x<C;x++) a[x][y]=row[x];
        }
        for(int x=0;x<C;x++)
            for(int y=0;y<R;y++)
                if(a[x][y]=='I'){
                    jam=false;
                    dfs(x,y,'(');
                    if(jam) dfsjam(x,y);
                }
        putchar('\n');
        for(int y=0;y<R;y++){
            for(int x=0;x<C;x++){
                char ch=a[x][y];
                if(ch=='*'||ch=='I') putchar('F');
                else putchar(ch);
            }
            putchar('\n');
        }
    }
    return 0;
}
