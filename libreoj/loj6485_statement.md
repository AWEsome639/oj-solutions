# LJJ 学二项式定理

- 来源：LibreOJ **#6485**（displayId=6485，type=Traditional）
- 题面地址：https://loj.ac/p/6485
- 获取方式：`POST https://api.loj.ac/api/problem/getProblem`，body `{"id":6485,"localizedContentsOfLocale":"zh_CN","tagsOfAllLocales":true,"samples":true}`
- 获取时间：2026-12-05 12:51（Asia/Shanghai）
- 模数：**998244353**（素数，998244353 = 119·2^23 + 1，存在 4 次本原单位根）
- 标签：（无）

## 题目描述

LJJ 学完了二项式定理，发现这太简单了，于是他将二项式定理等号右边的式子修改了一下，代入了一定的值，并算出了答案。

但人口算毕竟会失误，他请来了你，让你求出这个答案来验证一下。

一共有 $ T $ 组数据，每组数据如下：

输入以下变量的值：$ n, s , a_0 , a_1 , a_2 , a_3$，求以下式子的值：
$$\Large \left[ \sum_{i=0}^n \left( {n\choose i} \cdot s^{i} \cdot a_{i\bmod 4} \right)     \right] \bmod 998244353 $$

其中 $ n\choose i $ 表示 $ \frac{n!}{i!(n-i)!} $。

## 输入格式

第一行一个整数 $T$，之后 $T$ 行，一行六个整数 $n, s, a_0, a_1, a_2, a_3$。

## 输出格式

一共 $T$ 行，每行一个整数表示答案。

## 样例

见文末「样例（API 原始数据，逐字节）」一节。

## 数据范围与提示

对于 $ 50\% $ 的数据，$ T \times n \leq 10^5 $；  

对于 $ 100\% $ 的数据，$ 1 \leq T \leq 10^5, 1 \leq n \leq 10 ^ {18}, 1 \leq s, a_0, a_1, a_2, a_3 \leq 10^{8} $。

## 样例（API 原始数据，逐字节）

### 样例 1 输入
```text
6
1 2 3 4 5 6
2 3 4 5 6 1
3 4 5 6 1 2
4 5 6 1 2 3
5 6 1 2 3 4
6 1 2 3 4 5
```

### 样例 1 输出
```text
11
88
253
5576
31813
232
```

## 算法推导（自证）

记 $p=998244353$，$\omega$ 为 $p$ 的 $4$ 次本原单位根。

**引理（单位根反演）** 对任意整数 $i,r$：
$$[i\equiv r\ (\mathrm{mod}\ 4)] = \frac14\sum_{j=0}^{3}\omega^{j(i-r)} .$$
*证明*：若 $i\equiv r$，每项 $\omega^{0}=1$，和为 $4$，右端 $=1$。若 $d=i-r\not\equiv 0\ (\mathrm{mod}\ 4)$，则 $\omega^{d}\ne 1$ 且 $\omega^{4d}=1$，几何级数给出
$\sum_{j=0}^{3}\omega^{jd}=\frac{1-\omega^{4d}}{1-\omega^{d}}=0$，右端 $=0$。
（$4\mid p-1$，故 $4$ 在 $\mathbb{F}_p$ 中可逆。）$\square$

**定理**
$$S=\sum_{i=0}^{n}\binom{n}{i}s^{i}a_{i\bmod 4}=\frac14\sum_{j=0}^{3}\Big(\sum_{r=0}^{3}a_r\omega^{-jr}\Big)\big(1+s\omega^{j}\big)^{n}\pmod p .$$
*证明*：由引理，$a_{i\bmod 4}=\sum_{r=0}^{3}a_r[i\equiv r]$，代入并交换有限和：
$$S=\frac14\sum_{j=0}^{3}\sum_{r=0}^{3}a_r\omega^{-jr}\sum_{i=0}^{n}\binom{n}{i}\big(s\omega^{j}\big)^{i}.$$
最后一个内和由**二项式定理**等于 $(1+s\omega^{j})^{n}$（二项式定理是 $\mathbb{Z}$ 上的恒等式，模 $p$ 后仍成立）。$\square$

**单位根取值**：$\omega=3^{(p-1)/4}=911660635$，实测 $\omega^2\equiv p-1\equiv-1$、$\omega^4\equiv1$，故阶为 $4$；$4^{-1}\equiv748683265$。

**指数与零底数**：$n\le10^{18}$，对 $1+s\omega^{j}\not\equiv0$ 用 Fermat 小定理 $b^{n}\equiv b^{n\bmod(p-1)}$；对 $1+s\omega^{j}\equiv0$ 且 $n\ge1$ 该项为 $0$（单独判，不可直接套 Fermat）；$n=0$ 时答案为 $a_0$（代码整体特判）。

## 子任务覆盖表

| 子任务 | 限制 | 本解做法 | 复杂度 | 状态 |
|---|---|---|---|---|
| 50% | $T\times n\le10^{5}$ | 可直接 $O(n)$ 展开；本解同样正确（与 $n$ 无关） | $O(T\log p)$ | 覆盖 |
| 100% | $T\le10^{5},\ n\le10^{18},\ s,a_i\le10^{8}$ | 单位根反演 + 4 次快速幂 | $O(T\log p)$，$\approx4$ 次幂/询问 | 覆盖 |

## 自检记录

- 官方样例 6 组：输出 `11 / 88 / 253 / 5576 / 31813 / 232`，逐行一致。
- 极端：$n=0$（答案 $a_0$）、$n=1$、$n=10^{18}$、$s=10^8$、$a_i=10^8$、$s\equiv1$（$j=2$ 底数为 0）、$s=86583718$（$j=3$ 底数为 0）、$n$ 为 $p-1$ 倍数。
- 随机对拍：$n\le12$ 用 `math.comb` 精确暴力作 oracle，含变异组与负对照（详见交付说明）。
