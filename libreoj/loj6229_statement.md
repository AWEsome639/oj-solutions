# LibreOJ #6229 这是一道简单的数学题

- 题目页：<https://loj.ac/p/6229>
- API：`POST https://api.loj.ac/api/problem/getProblem`，body
  `{"id":6229,"localizedContentsOfLocale":"zh_CN","tagsOfAllLocales":true,"samples":true}`
- 抓取时间：2026-12-05（本机）
- 返回 `meta`：`{"id":6229,"displayId":6229,"type":"Traditional","publicTime":null,"isPublic":true,"ownerId":510,"locales":["zh_CN"]}`
- 标题核对：`这是一道简单的数学题` ✅（与任务给定标题一致，非 `NO_SUCH_PROBLEM`）

## 题目描述

这是一道非常简单的数学题。

最近 $LzyRapx$ 正在看 *mathematics for computer science* 这本书，在看到数论那一章的时候， $LzyRapx$ 突然想到这样一个问题。

设

$$
F(n)=\sum_{i=1}^n\sum_{j=1}^i\frac{\mathrm{lcm}(i,j)}{\mathrm{gcd}(i,j)}
$$

其中，$\mathrm{lcm}(a,b)$ 表示 $a$ 和 $b$ 的最小公倍数，$\mathrm{gcd}(a,b)$ 表示 $a$ 和 $b$ 的最大公约数。

给定 $n$ ，让你求： $F(n) \bmod 1000000007$。

$L$ 同学太菜啦，QAQ，并不会做这道简单题，所以他想请你帮他解决这个问题。

## 输入格式

输入一行，一个正整数 $ n\,(1 \le n \le 10^9)$。

## 输出格式

输出 $F(n)$ ，对 $10^9 + 7$ 取模。

## 样例

样例 1：

输入：

```
5
```

输出：

```
84
```

（API `samples` 字段：`[{"inputData":"5","outputData":"84"}]`）

## 数据范围与提示

对于所有数据，$1 \le n \le 10^9$。

## 标签

数学（Math）；数论（Number Theory）；莫比乌斯反演（Möbius Inversion）

## 原始 API 响应（存档）

```json
{"meta":{"id":6229,"displayId":6229,"type":"Traditional","publicTime":null,"isPublic":true,"ownerId":510,"locales":["zh_CN"]},"localizedContentsOfLocale":{"locale":"zh_CN","title":"这是一道简单的数学题","contentSections":[{"sectionTitle":"题目描述","type":"Text","text":"这是一道非常简单的数学题。\r\n\r\n最近 $LzyRapx$ 正在看 *mathematics for computer science* 这本书，在看到数论那一章的时候， $LzyRapx$ 突然想到这样一个问题。\r\n\r\n设 \r\n$$\r\nF(n)=\\sum_{i=1}^n\\sum_{j=1}^i\\frac{\\mathrm{lcm}(i,j)}{\\mathrm{gcd}(i,j)}\r\n$$\r\n\r\n其中，$\\mathrm{lcm}(a,b)$ 表示 $a$ 和 $b$ 的最小公倍数，$\\mathrm{gcd}(a,b)$ 表示 $a$ 和 $b$ 的最大公约数。\r\n\r\n给定 $n$ ，让你求： $F(n) \\bmod1000000007$。\r\n\r\n$L$ 同学太菜啦，QAQ，并不会做这道简单题，所以他想请你帮他解决这个问题。\r\n\r\n"},{"sectionTitle":"输入格式","type":"Text","text":"输入一行，一个正整数 $ n\\,(1 \\le n \\le 10^9)$。"},{"sectionTitle":"输出格式","type":"Text","text":"输出 $F(n)$ ，对 $10^9 + 7$ 取模。"},{"sectionTitle":"样例","type":"Sample","sampleId":0,"text":""},{"sectionTitle":"数据范围与提示","type":"Text","text":"对于所有数据，$1 \\le n \\le 10^9$。"}]},"samples":[{"inputData":"5","outputData":"84"}],"tagsOfAllLocales":[{"id":12,"color":"pink","localizedNames":[{"locale":"en_US","name":"Math"},{"locale":"zh_CN","name":"数学"}]},{"id":19,"color":"pink","localizedNames":[{"locale":"en_US","name":"Number Theory"},{"locale":"zh_CN","name":"数论"}]},{"id":35,"color":"olive","localizedNames":[{"locale":"en_US","name":"Möbius Inversion"},{"locale":"zh_CN","name":"莫比乌斯反演"}]}]}
```
