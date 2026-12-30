// LOJ 6 猜数字 2（交互题）
// 使用题目提供的 interaction.h：get_num / guess(i,x) / submit(vector)。
// guess 返回：-1 偏小，1 偏大，0 命中。对每个序号在 [0,1e6] 二分。
#include "interaction.h"
#include <vector>
using namespace std;

int main() {
    int n = get_num();
    vector<int> ans(n);
    for (int i = 0; i < n; ++i) {
        int l = 0, r = 1000000;
        while (l < r) {
            int mid = l + (r - l) / 2;
            if (guess(i, mid) >= 0) r = mid;  // 命中或偏大，目标不超过 mid
            else l = mid + 1;                // 偏小
        }
        ans[i] = l;
    }
    submit(ans);
    return 0;
}
