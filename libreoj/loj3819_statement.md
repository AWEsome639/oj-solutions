# LOJ #3819 「SDOI2012」Longge 的问题

> 题面来源：`POST https://api.loj.ac/api/problem/getProblem`，请求体
> `{"id":42100,"localizedContentsOfLocale":"zh_CN","samples":true,"judgeInfo":true}`（2026-12-07 抓取，逐字保留）。
>
> - displayId = **3819**，API `meta.id` = **42100**（二者不同，检查已做集合必须用 API id）。
> - 统计：提交 **121** / 通过 **89**，AC 率 **73.55%**。
> - 标签：SDOI、2012。类型 Traditional，`submittable = true`，无文件 IO，无 Special Judge。
> - 本人历史提交：`querySubmission(problemId=42100, submitter=Andrew_Oscar)` 返回 `submissions: []`（零提交）。
> - 本地旧稿：`work/easy/` 下无 `loj-3819.cpp` / `loj3819_statement.md`，`grep -x 42100` 未命中已完成表。

## 题目描述

Longge 的数学成绩非常好，并且他非常乐于挑战高难度的数学问题。

现在问题来了：给定一个整数 $n$，你需要求出

$$
\sum\limits_{i=1}^n \gcd(i, n)
$$

其中 $\gcd(i, n)$ 表示 $i$ 和 $n$ 的最大公因数。

## 输入格式

输入只有一行一个整数，表示 $n$。

## 输出格式

输出一行一个整数表示答案。

## 样例

### 样例 1 输入

```
6
```

### 样例 1 输出

```
15
```

## 数据范围与提示

- 对于 $60\%$ 的数据，保证 $n\leq 2^{16}$；
- 对于 $100\%$ 的数据，保证 $1\leq n< 2^{32}$。

## 评测信息（judgeInfo）

- 时间限制：**1000 ms**
- 空间限制：**512 MiB**
- checker：`lines`，`caseSensitive = false`（逐行比较，无 SPJ）
- 子任务：`subtasks = null`（无子任务，全部数据一组判分）
- `runSamples = true`

## 选题理由

- 单整数输入、单整数输出，checker 是 `lines` 非 SPJ，无交互、无文件 IO、无浮点；
- 省选原题但核心只有一条恒等式，推导可完整写进注释，正确性可对拍、可闭合公式双验；
- 数据上界 $n<2^{32}$ 恰好卡在 32 位溢出边界，是考点之一，适合做边界验证；
- AC 率 73.55%（89/121），不是小样本（>120 次提交），也不是被写烂的模板题。

## 算法

**分组计数。** 按 $\gcd(i,n)$ 的取值分组。对每个 $d\mid n$，

$$
\#\{1\le i\le n:\gcd(i,n)=d\}=\varphi(n/d),
$$

因为令 $i=d\cdot j$ 后条件等价于 $1\le j\le n/d$ 且 $\gcd(j,n/d)=1$。各组不重不漏，于是

$$
\text{ans}=\sum_{d\mid n} d\cdot\varphi(n/d).
$$

**实现。**

1. 试除分解 $n$（$n<2^{32}$，试除到 $\sqrt n$ 即可；循环条件用 `long long` 算 $p\cdot p$ 防 32 位溢出）。
2. 由质因子幂次枚举全部约数。
3. 对每个约数 $d$，$m=n/d$ 必整除 $n$，用 $n$ 的质因子直接算
   $\varphi(m)=m\prod_{p\mid m}(1-1/p)$（`if (m % p == 0)` 判断）。

复杂度 $O(\sqrt n+\tau(n)\,\omega(n))$ 时间、$O(\tau(n)+\omega(n))$ 空间；$n<2^{32}$ 时试除至多 $2^{16}$ 次，$\tau(n)\le 1536$、$\omega(n)\le 10$。

**溢出界。** 答案 $=\sum_{d\mid n}d\varphi(n/d)\le n\cdot\tau(n)<2^{32}\cdot1536<2^{45}$，`long long` 足够；中间量 $p\cdot p\le n<2^{32}$ 也在 64 位内。

**闭合公式（用于独立校验）。** 由 Dirichlet 卷积的乘性，

$$
f(p^a)=\sum_{k=0}^{a}p^{a-k}\varphi(p^k)=p^{a-1}\bigl(p+a(p-1)\bigr),\qquad
\text{ans}=\prod_{p^a\parallel n}p^{a-1}\bigl(p+a(p-1)\bigr).
$$

端点：$n=1$ 空乘积为 $1$（与 $\varphi(1)=1$ 一致）；$n=p$ 时为 $2p-1$；$n=p^a$ 上式给出 $p^{a-1}(p+a(p-1))$，与程序逐项核对一致。

## 自造反例

| $n$ | 期望输出 | 说明 |
|---|---|---|
| 1 | 1 | 最小端点，空约数集合 |
| 6 | 15 | 官方样例；三条错误路径（漏 $\varphi$、漏 $d$）都会在此处现形 |
| 1024 = $2^{10}$ | 6144 | 抓到「只枚举 $p^1$ 约数」的错误（该变异实测输出 1024，正确 6144） |
| 4294967294 = $2\cdot(2^{31}-1)$ | 12884901879 | 最大偶数边界，含大素数因子，检查 $p\cdot p$ 溢出 |
| 4294967295 = $3\cdot5\cdot17\cdot257\cdot65537$ | 99852066765 | 最大合法输入 $2^{32}-1$，五个质因子 |
| 3212537328 | 1457998542000 | 高约数个数样本 $2^4\cdot3^3\cdot7\cdot11\cdot13\cdot17\cdot19\cdot23$（$\tau=1280$），检查枚举规模 |

## 子任务覆盖表

| 子任务 | 数据范围 | 本解法 | 验证 |
|---|---|---|---|
| （唯一一组，`subtasks = null`） | $1\le n<2^{32}$ | 完整解 | 见下 |

60% 部分分 $n\le 2^{16}$ 是完整解的子集，无需单独分支。

## 自检打勾

- [x] 题面逐字落盘（含官方样例 `6 → 15`）
- [x] 已完成表用 **API id 42100** 查：未命中；displayId 3819 同步查文件：无旧稿
- [x] 双查：`submittable=true`；本人该题历史提交为 0
- [x] 编译：`g++ -std=c++14 -O2 -I/tmp/gshim -o /tmp/loj3819 work/easy/loj-3819.cpp`，无警告无错误
- [x] 官方样例：`6 → 15` 实测一致
- [x] 对拍（暴力 $\gcd$ 逐项求和，C++）：$n=1..3000$ 全过；另 328 组随机/特殊 $n\le 2\cdot10^6$ 全过
- [x] 大数独立实现（Python Miller-Rabin + Pollard-Rho + 乘性闭合公式）：408 组（含 $2^{32}-1$、$2^{31}$、$3212537328$、$4029152448$ 与 400 组随机）全过
- [x] ASan + UBSan：`n=1,2,4294967295,3212537328,4029152448` 运行无任何报告
- [x] 最大输入计时：`n=4294967295` 实测 2 ms（限制 1000 ms）
- [x] 变异测试（每组 646 个用例，负对照 = 原解 0 失败）：
  - `m1` 去掉 $(p-1)$：645/646 失败
  - `m2` 答案漏乘 $d$：645/646 失败
  - `m3` 约数只枚举一次幂：258/646 失败（只打中指数 $\ge2$ 的 $n$，符合预期）
  - `m4` 等价变异 `phi/p*(p-1)` → `phi-phi/p`：0 失败（原理：初值 $p\mid\varphi$，两种写法恒等，属预期零失败）
- [x] 纯 ASCII：`wc -c == wc -m`（见交付摘要）
- [x] 无 `int>>b`、无浮点、无模意义下求逆、无静默 clamp

## 提交物

- `work/easy/loj-3819.cpp`（纯 ASCII）
- `work/easy/loj3819_statement.md`（本文件）
