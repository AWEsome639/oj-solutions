# LOJ #10213 「一本通 6.4 例 5」Strange Way to Express Integers

- API id: `10213` ｜ displayId: `10213` ｜ type: Traditional ｜ public: True
- 限制: 1000 ms / 512 MiB ｜ checker: {"type": "lines", "caseSensitive": true}
- 子任务: [{"scoringType": "Sum", "points": 97, "testcases": [{"inputFile": "1.in", "outputFile": "1.out"}, {"inputFile": "2.in", "outputFile": "2.out"}, {"inputFile": "3.in", "outputFile": "3.out"}, {"inputFile": "4.in", "outputFile": "4.out"}, {"inputFile": "5.in", "outputFile": "5.out"}]}, {"scoringType": "GroupMin", "points": 3, "testcases": [{"inputFile": "6.in", "outputFile": "6.out"}]}]
- 标签: 扩展欧几里德算法, 中国剩余定理

## 题目描述

**原题来自：[POJ 2891](http://poj.org/problem?id=2891)**

给定 $2n$ 个正整数 $a_1,a_2,\cdots ,a_n$ 和 $m_1,m_2,\cdots ,m_n$，求一个最小的正整数 $x$，满足 $\forall i\in[1,n],x\equiv a_i\ (\bmod m_i\ )$，或者给出无解。

## 输入格式

多组数据。

每组数据第一行一个整数 $n$；  
接下来 $n$ 行，每行两个整数 $m_i,a_i$。

## 输出格式

对于每组数据，若无解，输出 $-1$；否则输出一个非负整数，若有多解，输出最小的满足条件的答案。

## 样例

(官方样例见文末)

## 数据范围与提示

对于全部数据，所有的输入都是非负的，并且可以用 $64$ 位有符号整数表示。保证 $1\le n\le 10^5,m_i\gt a_i$。

## 官方样例

### 样例 1 输入
```
2
8 7
11 9
```

### 样例 1 输出
```
31
```
