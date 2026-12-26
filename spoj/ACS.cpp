#include <bits/stdc++.h>
using namespace std;
int main(){
    const int R=1234, C=5678;
    vector<int> row(R+1), col(C+1), posRow(R+1), posCol(C+1);
    for(int i=1;i<=R;i++){ row[i]=i; posRow[i]=i; }
    for(int j=1;j<=C;j++){ col[j]=j; posCol[j]=j; }
    char op;
    while(cin >> op){
        if(op=='R'){
            int x,y; cin >> x >> y;
            int a=row[x], b=row[y];
            swap(row[x], row[y]);
            posRow[a]=y; posRow[b]=x;
        } else if(op=='C'){
            int x,y; cin >> x >> y;
            int a=col[x], b=col[y];
            swap(col[x], col[y]);
            posCol[a]=y; posCol[b]=x;
        } else if(op=='Q'){
            int x,y; cin >> x >> y;
            long long v=(long long)(row[x]-1)*C + col[y];
            cout << v << '\n';
        } else if(op=='W'){
            long long z; cin >> z;
            int origR=(int)((z-1)/C)+1;
            int origC=(int)((z-1)%C)+1;
            cout << posRow[origR] << ' ' << posCol[origC] << '\n';
        }
    }
    return 0;
}
