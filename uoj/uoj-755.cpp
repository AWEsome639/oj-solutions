#include <vector>
std::vector<int> construct_permutation(long long k);

// ===== 原语（两种，都只加一个元素）=====
//  在位置 idx 插入"当前最大值"(= 当前长度)：新增子序列数 = 前 idx 个元素的递增子序列数 C(idx)
//       idx=0 -> +1, idx=1 -> +2, idx=2 -> +3 (只需前两个元素递减), idx=size -> 总数翻倍
//  在位置 idx 插入"新最小值 0"（其余值 +1）：新增子序列数 = 后缀 [idx..n-1] 的递增子序列数 S(idx)
//       idx=size -> +1, idx=size-1 -> +2, idx=size-2 -> +3 (只需最后两个元素递减)
// 两种原语里数值 0..n-1 的排列性质都保持。基 4：每数位 = 2 次翻倍 + 1 次加法 ⇒ ~1.5 元素/bit。
std::vector<int> construct_permutation(long long k)
{
	std::vector<int> p;
	if (k <= 1) return p;                       // 总数 1 <=> 空排列
	int dig[40], nd = 0;
	for (unsigned long long v = (unsigned long long)k; v; v >>= 2) dig[nd++] = (int)(v & 3ull);
	auto insMaxAt = [&](std::size_t idx) { p.insert(p.begin() + (long)idx, (int)p.size()); };
	auto insMinAt = [&](std::size_t idx) { for (int& x : p) x++; p.insert(p.begin() + (long)idx, 0); };
	bool A, B;                                   // A: 前两个递减 (前缀 3 可用)  B: 后两个递减 (后缀 3 可用)
	auto refr = [&]() {
		A = (p.size() >= 2 && p[0] > p[1]);
		B = (p.size() >= 2 && p[p.size() - 2] > p[p.size() - 1]);
	};
	for (int t = 1; t < dig[nd - 1]; t++) insMaxAt(0);   // 首位数字 r 用 r-1 次 +1 造出
	refr();
	for (int i = nd - 2; i >= 0; i--) {
		insMaxAt(p.size()); insMaxAt(p.size()); refr();  // v -> 4v
		int d = dig[i];
		if (d == 1) insMaxAt(0);                          // +1（顺带令 A=真）
		else if (d == 2) {
			// 只允许破"假"的那个标记，真标记必须留着给后面的 d=3
			if (A) insMinAt(p.size() - 1);                // A 真：破 B
			else insMaxAt(1);                             // A 假：破 A
		} else if (d == 3) {
			if (A) insMaxAt(2);
			else if (B) insMinAt(p.size() - 2);
			else { insMaxAt(0); refr(); insMinAt(p.size() - 1); }   // 双假退路：+1 再 +2
		}
		refr();
	}
	return p;
}
