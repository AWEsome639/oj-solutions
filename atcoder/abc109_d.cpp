#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int h,w; scanf("%d %d",&h,&w);
    vector<vector<int>> a(h, vector<int>(w));
    for(int i=0;i<h;i++) for(int j=0;j<w;j++) scanf("%d",&a[i][j]);
    vector<int> oy,ox,ty,tx;
    for(int i=0;i<h;i++){
        if(i%2==0){
            for(int j=0;j<w;j++){
                if(a[i][j]%2==1){
                    if(j+1<w){ a[i][j+1]++; a[i][j]--; oy.push_back(i);ox.push_back(j);ty.push_back(i);tx.push_back(j+1); }
                    else if(i+1<h){ a[i+1][j]++; a[i][j]--; oy.push_back(i);ox.push_back(j);ty.push_back(i+1);tx.push_back(j); }
                }
            }
        } else {
            for(int j=w-1;j>=0;j--){
                if(a[i][j]%2==1){
                    if(j-1>=0){ a[i][j-1]++; a[i][j]--; oy.push_back(i);ox.push_back(j);ty.push_back(i);tx.push_back(j-1); }
                    else if(i+1<h){ a[i+1][j]++; a[i][j]--; oy.push_back(i);ox.push_back(j);ty.push_back(i+1);tx.push_back(j); }
                }
            }
        }
    }
    printf("%d\n",(int)oy.size());
    for(size_t k=0;k<oy.size();k++) printf("%d %d %d %d\n", oy[k]+1, ox[k]+1, ty[k]+1, tx[k]+1);
    return 0;
}
