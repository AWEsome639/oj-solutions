# LOJ-10214 「一本通 6.4 例 6」计算器

来源：https://loj.ac/p/10214 （API id = displayId = 10214）
原题：SDOI 2011
类型：Traditional（标准输入输出，无 fileIo），checker = lines / caseSensitive，
judgeInfo = null（采用默认限制），subtasks = null（单组 100 分），官方样例 2 组。
采集时间：2026-12-06 05:53（api.loj.ac/api/problem/getProblem，匿名可读，未登录）。

## 题目描述

**原题来自：SDOI 2011**

你被要求设计一个计算器完成以下三项任务：
1. 给定 $y,z,p$，计算 $y^z\bmod p$ 的值；
2. 给定 $y,z,p$，计算满足 $x\times y\equiv z\ (\bmod p\ )$ 的最小非负整数 $x$；
3. 给定 $y,z,p$，计算满足 $y^x\equiv z\ (\bmod p\ )$ 的最小非负整数 $x$。

## 输入格式

输入包含多组数据。

第一行包含两个正整数 $T,K$ 分别表示数据组数和询问类型（对于一个测试点内的所有数据，询问类型相同）；
以下 $T$ 行每行包含三个正整数 $y,z,p$，描述一个询问。

## 输出格式

对于每个询问，输出一行答案。

对于询问类型 $2$ 和 $3$，如果不存在满足条件的，则输出 `Orz, I cannot find x!`，注意逗号与 `I` 之间有一个空格。

## 数据范围与提示

对于全部数据，$1\le y,z,p\le 10^9,1\le T\le 10$，且保证 $p$ 为质数。

## 官方样例（共 2 组）

### 样例 1
输入：
```
3 1
2 1 3
2 2 3
2 3 3
```
输出：
```
2
1
2
```

### 样例 2
输入：
```
3 2
2 1 3
2 2 3
2 3 3
```
输出：
```
2
1
0
```

## 逐组人工核对（自己算，不抄样例）

- 样例 1（K=1，y=2,p=3）：
  2^1 mod 3 = 2；2^2 mod 3 = 4 mod 3 = 1；2^3 mod 3 = 8 mod 3 = 2。 与输出 2 / 1 / 2 一致。
- 样例 2（K=2，p=3）：
  (y,z,p)=(2,1,3)：x*2≡1 (mod 3)，x=2 时 4≡1 ✓，x=0 时 0≠1，x=1 时 2≠1 ⇒ 答案 2。
  (y,z,p)=(2,2,3)：x*2≡2 (mod 3)，x=1 ✓ ⇒ 答案 1。
  (y,z,p)=(2,3,3)：z≡0 (mod 3)，x*2≡0 ⇒ x=0 ✓（最小非负） ⇒ 答案 0。
  与输出 2 / 1 / 0 一致。

## 限制与判题（接口原文）

- timeLimit = 1000 ms
- memoryLimit = 512 MiB（接口返回 512*1024 KiB 口径）
- checker：type=lines，caseSensitive=true
- fileIo：无
- submittable=true，isPublic=true，problemType=Traditional
