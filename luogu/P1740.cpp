// P1740 Diamond A&B(1)
// 输入是「菱形」形式：2n 行，每行 2n 个字符，'/' 与 '\' 表示两条方向族上的边（空格=该边被抹去）。
// 输出是把菱形逆时针转一个锐角、拉成矩形后的边表示：共 2n+1 行，交替为
//   bslash 行（n+1 行，每行 n 位）与 slash 行（n 行，每行 n+1 位）。
// 顶点记作 (i,j)，0<=i,j<=n；'/' 边 = (i,j)-(i+1,j)（i<n, j<=n）；'\' 边 = (i,j)-(i,j+1)（i<=n, j<n）。
//   上半第 k 行：第 t 个顶点 (k-1-t, t)，段内第 2t+1 字符是它的 '/'，第 2t+2 是它的 '\'；
//   下半第 i' 行：顶点 (n-t, i'-1+t)，t=0 只有 '\'（段首），t>=1 时第 2t 字符 '/'、第 2t+1 字符 '\'。
// 输出顺序：bslash[0], slash[0], bslash[1], slash[1], ..., bslash[n]。
#include <cstdio>
#include <cstring>
static int n;
static bool slashE[900][901];    // [i][j] i<n, j<=n
static bool bslashE[901][900];   // [i][j] i<=n, j<n
static char line[2000];
static char at(int idx){
    int L=(int)strlen(line);
    return (idx<L)? line[idx] : ' ';
}
static void readLine(){
    if(!fgets(line,sizeof(line),stdin)) line[0]=0;
    int L=(int)strlen(line);
    while(L>0 && (line[L-1]=='\n' || line[L-1]=='\r')) line[--L]=0;
}
int main(){
    if(scanf("%d",&n)!=1) return 0;
    // 吃掉第一行剩余字符
    int ch; while((ch=getchar())!='\n' && ch!=EOF){}
    for(int k=1;k<=n;k++){
        readLine();
        int start=n-k;                       // 0-based 段起点
        for(int t=0;t<k;t++){
            int i=k-1-t, j=t;
            if(at(start+2*t)=='/')   slashE[i][j]=true;
            if(at(start+2*t+1)=='\\') bslashE[i][j]=true;
        }
    }
    for(int ip=1; ip<=n; ip++){
        readLine();
        int start=ip-1;
        int len=2*(n-ip+1);
        for(int t=0; t<=n-ip+1; t++){
            int i=n-t, j=ip-1+t;
            if(t==0){
                if(at(start)=='\\') bslashE[i][j]=true;
            } else {
                if(at(start+2*t-1)=='/') slashE[i][j]=true;
                if(2*t<len && at(start+2*t)=='\\') bslashE[i][j]=true;
            }
        }
    }
    printf("%d\n", n);
    for(int k=0;k<=n;k++){
        for(int j=0;j<n;j++) putchar(bslashE[k][j]?'1':'0');
        putchar('\n');
        if(k<n){
            for(int j=0;j<=n;j++) putchar(slashE[k][j]?'1':'0');
            putchar('\n');
        }
    }
    return 0;
}
