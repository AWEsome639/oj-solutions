# LibreOJ #6682 「梦中的数论」

- 来源 API：`POST https://api.loj.ac/api/problem/getProblem`
  body `{"id":6682,"localizedContentsOfLocale":"zh_CN","tagsOfAllLocales":true,"samples":true}`
- 核对：`meta.id = 6682`，`meta.displayId = 6682`，`title = 梦中的数论`，`isPublic = true`，`type = Traditional`
- 标签：数学 / 数论 / 洲阁筛
- 原始响应全文：同目录 `loj6682_raw.json`

## 题目描述

有一天 LoliconAutomaton 梦到了下面这个问题：

$$
\sum_{i=1}^{n}\sum_{j=1}^{n}\sum_{k=1}^{n}[(j \mid i) \land ((j+k) \mid i)]
$$

其中，$(j\mid i) \land ((j+k)\mid i)$ 指 $j$ 整除 $i$ 并且 $j+k$ 也整除 $i$。

但是 LoliconAutomaton 的数学实在是太差啦！你能帮一帮他吗？

## 输入格式

输入包含一个正整数 $n$。

## 输出格式

输出包含一个正整数即题目要求的答案，由于答案可能会很大，你只需要输出答案对 $998244353$ 取模后的结果即可。

## 样例

样例 0（`samples[0]`）：

```
输入：
7

输出：
13
```

## 数据范围与提示（原文全量）

对于全部数据，$1\le n\le 10^{10}$。

- 模数：$998244353$（质数，$998244353 = 119\cdot 2^{23} + 1$）
- 时间/空间限制：API 未返回，按 LOJ 传统题常规（1s~2s / 256MB 级别）设计

## 题面公式在样本上的直算校验

$i=1..7$ 的 $d(i)$：$1,2,2,3,2,4,2$；$\binom{d(i)}2$：$0,1,1,3,1,6,1$，和 $=13$ ✓ 与样例一致。

---

## 推导（自己推的，含证明）

### 1. 化简三重和

固定 $i$。条件 $j\mid i$ 且 $(j+k)\mid i$、$k\ge 1$；又 $j\le n,\ k\le n$ 是自动满足的：
$j\mid i\le n\Rightarrow j\le n$；$j+k\mid i\Rightarrow j+k\le i\le n\Rightarrow k\le n-1<n$。

令 $d_1=j,\ d_2=j+k$，则 $k\ge 1 \iff d_1<d_2$，且 $d_1,d_2$ 都是 $i$ 的约数。反过来任给 $i$ 的两个不同约数
$d_1<d_2$，取 $j=d_1,k=d_2-d_1$ 唯一还原。所以固定 $i$ 的贡献恰为

$$\binom{d(i)}{2},\qquad d(i)=\text{$i$ 的约数个数}.$$

$$\boxed{\ \text{Ans}(n)=\sum_{i=1}^{n}\frac{d(i)\bigl(d(i)-1\bigr)}{2}=\frac{T(n)-U(n)}{2}\ }$$

其中 $T(n)=\sum_{i\le n}d(i)^2,\ U(n)=\sum_{i\le n}d(i)$。

**验端点**：$n=1$，$d(1)=1\Rightarrow \binom12=0$，而 $T=U=1\Rightarrow (1-1)/2=0$ ✓。

### 2. $U(n)$ —— 约数个数和

$U(n)=\sum_{i\le n}d(i)=\sum_{d\le n}\lfloor n/d\rfloor$，整除分块 $O(\sqrt n)$ 直接算。

### 3. $T(n)$ —— 需要积性函数前缀和

$f(n)=d(n)^2$ 是积性函数（两个积性函数之积仍积性，$d$ 积性），且

$$f(p^e)=(e+1)^2,\qquad f(p)=4 .$$

$f(p)$ 是关于 $p$ 的**常数**（$0$ 次多项式），这正是 Min_25 筛（洲阁筛）的标准适用形态：只需 $G(n)=\sum_{p\le n}f(p)=4\pi(n)$。

**Min_25 的正确性（自证要点）**

- 记 $S(x,j)=\sum\{f(m): 2\le m\le x,\ m \text{ 的最小质因子}\ge p_j\}$（质数下标从 $p_0=2$ 起）。
- 第一个求和项 $\sum_{p_j\le p\le x}f(p)$：这部分全是质数，用筛出的 $G$ 直接得到，$=G(x)-\sum_{i<j}f(p_i)=G(x)-4j$。
- 剩下的 $m$ 至少两个质因子。设其最小质因子为 $p_k\ (k\ge j)$、指数为 $e\ (e\ge1)$，则 $m=p_k^e\cdot m'$，$m'$ 的最小质因子 $>p_k$：
  - $m'>1$ 时贡献 $f(p_k^e)S(x/p_k^e,k+1)$；
  - $m'=1$ 且 $e\ge2$ 时（纯质数幂，$e=1$ 已被质数项算过）贡献 $f(p_k^{e+1})$。
  所以

  $$S(x,j)=G(x)-4j+\sum_{k\ge j,\ p_k^2\le x}\ \sum_{e\ge1,\ p_k^{e+1}\le x}\Bigl[f(p_k^e)\,S(x/p_k^e,k+1)+f(p_k^{e+1})\Bigr].$$

  分类互斥且穷尽 ⇒ 递推正确；$p_k^2>x$ 时无合数可分解，递归在 $O(\log x)$ 层内终止。
- $G$ 的筛法：初值 $g(v)=4(v-1)$（$2..v$ 全按"质数"计），按质数 $p\le\sqrt n$ 依次
  $g(v)\mathrel{-}=f(p)\bigl(g(v/p)-4\,\pi(p-1)\bigr)$。每轮恰剥掉"最小质因子 $=p$ 的合数"，
  剥完所有 $p\le\sqrt n$ 后 $g(v)=4\pi(v)$（任何合数 $\le v$ 都有质因子 $\le\sqrt v\le\sqrt n$）✓。
- 所有出现的 $x$ 形如 $\lfloor n/m\rfloor$，而 $\lfloor\lfloor n/a\rfloor/b\rfloor=\lfloor n/(ab)\rfloor$，
  故取值集合只有 $O(\sqrt n)$ 个，可整除分块离散化后 $O(1)$ 定位。

最后 $T(n)=S(n,0)+f(1)=S(n,0)+1$，答案 $\dfrac{T-U}{2}\bmod 998244353$（乘 $2$ 的逆元 $499122177$；$T-U$ 在 $\mathbb{Z}$ 中必为偶数，模下乘逆元等价）。

### 复杂度

- 离散化 $O(\sqrt n)$ 个点；筛 $G$：$O\!\left(\sum_{p\le\sqrt n}\#\{v\ge p^2\}\right)=O(n^{3/4}/\log n)$；
- 递归 $S$：$O(n^{3/4}/\log n)$；$U$：$O(\sqrt n)$。
- $n=10^{10}$：$\sqrt n=10^5$，取值点 $\approx 2\cdot10^5$，素数 $9592$ 个，主循环量级 $\sim 2\times10^7$。
- 空间 $O(\sqrt n)$。

## 逐子任务覆盖表

| # | 子任务（题面/API 给出的划分） | 约束 | 本解法覆盖 | 验证方式 |
|---|---|---|---|---|
| 1 | 全部数据（题面只给一档，无子任务表） | $1\le n\le 10^{10}$ | Min_25 筛，$O(n^{3/4}/\log n)$ | 与 $O(n\log n)$ 线性筛暴力对拍 $n\le 10^7$；与三重循环暴力对拍 $n\le 40$；官方样例 $n=7$ |

> 备注：API 的 `contentSections` 只有一段「数据范围与提示：对于全部数据，$1\le n\le 10^{10}$」，无 subtask 表格，
> 故覆盖表只有一行"全部数据"。所有子任务由同一份代码覆盖，无特判分支（除 $n$ 读入外无分支）。
