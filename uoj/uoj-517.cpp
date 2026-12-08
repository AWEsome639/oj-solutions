// UOJ #517 【美团杯2020测试赛】交互测试
// 形态：函数式（find.h + grader.cpp），不写 main。
// 模型：数组非降序，query(i) = A[i]。求 #{i : A[i] <= x} = 最后一个 A[i] <= x 的下标（没有则 0）。
// 做法：在 [1,n] 上二分，判定 query(mid) <= x。
// 询问次数上界：对长度 n 的区间二分至 lo>hi，迭代数 = floor(log2(n)) + 1。
//   n <= 1e5  =>  floor(log2(1e5)) = 16  =>  <= 17 次，满足 <= 20 的限制。
// 下标安全：mid 恒在 [1,n] 内（lo>=1, hi<=n, lo<=hi），不会越界调用 query。
#include "find.h"

int find_pos(int n, int x)
{
	int lo = 1, hi = n, ans = 0; // ans = 已确认满足 A[ans] <= x 的最大下标
	while (lo <= hi) {
		int mid = lo + ((hi - lo) >> 1); // 防溢出写法；mid ∈ [lo,hi] ⊆ [1,n]
		if (query(mid) <= x) {
			ans = mid;
			lo = mid + 1;
		} else {
			hi = mid - 1;
		}
	}
	return ans;
}
