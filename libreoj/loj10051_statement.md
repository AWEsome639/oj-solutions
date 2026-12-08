# LibreOJ #10051「一本通 2.3 例 3」Nikitosh 和异或

- 题目页：<https://loj.ac/p/10051>
- 原题来源：[CODECHEF September Challenge 2015 REBXOR](https://www.codechef.com/problems/REBXOR)
- 题型：Traditional；标签：异或（XOR）、字典树（Trie）
- 取题方式：`POST https://api.loj.ac/api/problem/getProblem`，body 见文末
- 抓取时间：2026-12-04（原始 JSON 见同目录 `loj10051_statement.raw.json`）

## 题目描述

给定一个含 $N$ 个元素的数组 $A$，下标从 $1$ 开始。请找出下面式子的最大值：

$$(A[l_1]\oplus A[l_1+1]\oplus \dots \oplus A[r_1]) + (A[l_2]\oplus A[l_2+1] \oplus \dots\oplus A[r_2])$$

其中 $1\le l_1\le r_1<l_2\le r_2\le N$，$x\oplus y$ 表示 $x$ 和 $y$ 的按位异或。

## 输入格式

输入数据的第一行包含一个整数 $N$，表示数组中的元素个数。

第二行包含 $N$ 个整数 $A[1],A[2],\ldots ,A[N]$。

## 输出格式

输出一行包含给定表达式可能的最大值。

## 样例

### 样例输入

```text
5
1 2 3 1 2
```

### 样例输出

```text
6
```

### 样例解释（原题面「样例」一节全文）

满足条件的 $(l_1,r_1,l_2,r_2)$ 有：$(1,2,3,3),(1,2,4,5),(3,3,4,5)$。

## 数据范围与提示

对于 $100\%$ 的数据：

- $2\le N\le 4\times 10^5$
- $0\le A_i\le 10^9$

## 落盘备注

- 值域上界 $10^9 < 2^{30}=1073741824$，因此**每个元素与前缀异或都只有 bit 29..0 共 30 位**；trie 取 30 层即可，且答案中单个子段异或 $\le 2^{30}-1$，两项之和 $\le 2^{31}-2$（超出 32 位有符号 int 的安全感更足，累加用 64 位）。
- 允许 $r_1=l_2-1$ 之外的空隙：两个子段之间可以有空隙（只需 $r_1<l_2$），拆分点取 $s=r_1$ 时后缀从 $s+1$ 开始即可覆盖。
- 样例核对：$1\oplus2=3$，$1\oplus2=3$，$3+3=6$；$(1,2,3,3)$ 即 $3+3$，$(1,2,4,5)$ 为 $3+(1\oplus2)=3+3$，$(3,3,4,5)$ 为 $3+3$。

## 取题请求原文

```http
POST https://api.loj.ac/api/problem/getProblem
Content-Type: application/json

{"id":10051,"localizedContentsOfLocale":"zh_CN","tagsOfAllLocales":true,"samples":true}
```

返回字段：`meta`（id/displayId/type/publicTime/isPublic/ownerId/locales）、`localizedContentsOfLocale`（locale/title/contentSections）、`samples`（inputData/outputData）、`tagsOfAllLocales`。
