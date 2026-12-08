// UOJ #445 【集训队作业2018】暴躁的排序鸽
// 交互式 / 函数式：只实现 sort(int id, int n, int k, int *a)，不写 main。
//
// 思路（随机多路快排 / randomized multi-pivot quicksort）：
//   k 元排序鸽一次给出 k 个数的完整序。取 P 个枢轴（P<k），一次调用就能
//   把这批里的 k-P 个元素各自分流进 P+1 段，而代价仍是 1 次。于是
//       T(n) = (P+1) * T(n/(P+1)) + n/(k-P)
//   每层总代价 n/(k-P)，层数 ~ log_{P+1}(n)：P 大则层少、P 小则每层便宜。
//   k=16 时 P=5 附近最优。每次递归前随机打乱取枢轴，使划分在期望上平衡。
//   小 n 时"每层至少 1 次调用"的固定开销占主导，改用 P=1（一次调用塞满
//   k-1 个元素）更省，分界点由实测确定。
#include "sort.h"

#include <algorithm>
#include <chrono>
#include <cstring>
#include <random>
#include <vector>

namespace {

int cap;                       // 排序鸽容量 = 题面里的 k
std::mt19937 rng;

// 枢轴个数：k=16 时 P=5 实测最优（P=4/6/7 都略差）；k=4 时 P=1。
// 实测把"小 n 改回 P=1"反而变差（多出一层 log2 递归的代价盖过填充率），故不分段。
int pick_pivot(int n) {
	(void)n;
	if (cap >= 16) return 5;
	if (cap >= 8) return 3;
	return 1;
}

void msort(int n, int *a) {
	if (n <= 1) return;
	if (n <= cap) {                        // 一趟直接排完
		super_sort(a, n, a);
		return;
	}
	std::shuffle(a, a + n, rng);           // 随机化，保证枢轴随机

	const int P = pick_pivot(n);           // 必须是局部量：递归会改全局量
	int piv[16], buf[32];
	if (P == 1) piv[0] = a[0];             // 1 个枢轴不必浪费一次调用
	else super_sort(a, P, piv);

	std::vector<int> seg[17];
	for (int i = 0; i < P; ++i) seg[i].push_back(piv[i]);

	const int width = cap - P;             // 每次调用可额外归位的元素个数
	for (int i = P; i < n; i += width) {
		int len = std::min(width, n - i);
		std::memcpy(buf, piv, P * sizeof(int));
		std::memcpy(buf + P, a + i, len * sizeof(int));
		super_sort(buf, P + len, buf);     // 一次调用：枢轴 + len 个元素整体排序
		// 排好的 buf 里，夹在第 j-1 与第 j 个枢轴之间的元素都属于第 j 段
		int z = 0;
		for (int j = 0; j <= P; ++j) {
			if (j == P) {
				while (z < P + len) seg[j].push_back(buf[z++]);
			} else {
				while (buf[z] != piv[j]) seg[j].push_back(buf[z++]);
				++z;                       // 跳过枢轴本身
			}
		}
	}

	int *o = a;
	for (int j = 0; j <= P; ++j) {
		int m = (int)seg[j].size();
		if (m) std::memcpy(o, seg[j].data(), m * sizeof(int));
		msort(m, o);
		o += m;
	}
}

}  // namespace

void sort(int id, int n, int k, int *a) {
	(void)id;                              // 只用 k 判形态，不依赖具体子任务编号
	cap = k;
	unsigned long long seed =
	    (unsigned long long)std::chrono::high_resolution_clock::now().time_since_epoch().count();
	rng.seed((unsigned)seed ^ (unsigned)(uintptr_t)a ^ (unsigned)n);
	msort(n, a);
}
