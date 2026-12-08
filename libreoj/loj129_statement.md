# LibreOJ #129. Lyndon 分解（题面原文落盘）

- 题目页: <https://loj.ac/p/129>
- 类型: Traditional；时间限制 **233 ms**；内存限制 **233 MiB**（题目页显示值）
- 标签: 模板（Templete）、字符串（Strings）
- 抓取方式: `POST https://api.loj.ac/api/problem/getProblem`，body `{"id":129,"localizedContentsOfLocale":"zh_CN","tagsOfAllLocales":true,"localizedContentsOfAllLocales":true}`；样例取自题目页渲染结果。抓取日期 2026-12-04。
- 提交/通过: 437 AC / 734 提交（题目页显示）

---

## 题目描述（原文）

这是一道模板题。

读入一个由大小写英文字母或数字组成的字符串 $s$ ，请把这个字符串分成若干部分 $s=s_1s_2s_3\dots s_m$，使得每个 $s_i$ 都是 [Lyndon Word](https://en.wikipedia.org/wiki/Lyndon_word)，且 $\forall 1\leq i <n:s_i \geq s_{i+1}$。输出 $s_1$ 到 $s_m$ 这些串长度的右端点的位置。位置编号为 $1$ 到 $n$。

一个字符串 $s$ 是一个 Lyndon Word 表示 $s$ 是其所有后缀中的最小者。

## 输入格式（原文）

一行一个长度为 $n$ 的仅包含大小写英文字母或数字的字符串 $s$。

## 输出格式（原文）

一行若干个整数，第 $i$ 个表示 $s_i$ 的右端点在 $s$ 中的位置。

## 样例 1

输入：

```
ababa
```

输出：

```
2 4 5
```

## 样例 2

输入：

```
bbababaabaaabaaaab
```

输出：

```
1 2 4 6 9 13 18
```

## 样例 3

输入：

```
azAZ0129
```

输出：

```
2 4 8
```

## 数据范围与提示（原文）

$1 \leq |s|\leq 2^{20} $

---

## 落盘备注（非原文，写解答前核对用）

1. 原题条件写作 `∀1≤i<n`，按上下文应为 `∀1≤i<m`（原文如此，照录不改）。
2. **Lyndon 词按官方链接的严格定义**：`w` 严格小于它的每个非空真后缀。
   依据：样例 2 以 `bb` 开头而输出前两项是 `1 2`，说明 `bb` 不是一个 Lyndon 词；
   若按「非严格最小」定义，`bb` 会成为最小后缀而被当成一个词，输出首项就不是 `1`。
   因此全同串 `aaa` 的分解是 `a|a|a`，应输出 `1 2 3`。
3. 字符比较即 **ASCII 码**比较：`0`-`9`(0x30–0x39) < `A`-`Z`(0x41–0x5A) < `a`-`z`(0x61–0x7A)。
   样例 3 `azAZ0129 → 2 4 8` 正是按 ASCII 序（`az ≥ AZ ≥ 0129`）切出来的。
4. 输出要求：一行、空格分隔、严格升序，最后一项必为 `n`。
5. 无「样例解释」等其他正文。
