# OJ 题解集

<p align="center">
  <a href="https://awesome639.github.io/repos.html"><img src="https://img.shields.io/badge/Repo%20map-13%20public-3D6BFF?style=flat-square" alt="Repo map"></a>
  <a href="https://awesome639.github.io/"><img src="https://img.shields.io/badge/Site-awesome639.github.io-12D6C4?style=flat-square" alt="Site"></a>
  <a href="https://github.com/AWEsome639"><img src="https://img.shields.io/badge/Profile-AWEsome639-2C5BFF?style=flat-square" alt="Profile"></a>
</p>

<p align="center">
  <img src="https://aka.doubaocdn.com/s/JT3U2Ed3Bg" width="100%" alt="一棵发光的二叉树，其中一条路径亮到末端">
</p>

个人刷题记录。每份 `.cpp` 是一道题的完整解法（含推导注释），配套 `*_statement.md` 是题面与验证记录。

<p align="center">
  <img src="https://aka.doubaocdn.com/s/SrzoVPv8Oz" width="100%" alt="细线网格斜坡上一条螺旋上升的线，终点泛绿光">
</p>

## 主线三站

| 平台 | 已 AC | 题解数 | 状态 |
|---|---|---|---|
| **LibreOJ** | **847** | 1716 | ✅ 活跃 |
| **Hydro** | **1249** | 370 | ✅ 活跃 |
| **Vijos** | **974 / 984**（99.0%）| 15 | ✅ 实质到顶（剩 10 道是坏题）|
| **三站合计** | **3070** | — | |

> 数字以各站个人页现读为准，只统计 **Accepted 且满分 100** 的提交。
> 上表为时点快照，AC 数增长较快、可能已落后于实际；最新进度以
> [`答案库状态.md`](答案库状态.md) 与提交记录为准。

## 归档两站（不再活跃）

| 平台 | AC | 题解数 | 说明 |
|---|---|---|---|
| **洛谷** | 508 | 619 | 2026-11-21 账号封禁（理由：「大量提交 AI 代码，滥用评测资源」），存量冻结 |
| **UOJ** | 0 | 632 | 账号禁用 |

> 这两站的题解作为**存档**保留，不再更新。`*_statement.md` 里保留了当时的题面与验证记录，可供查阅。

## 目录约定

```
libreoj/     loj-<displayId>.cpp       + loj<displayId>_statement.md（题面/验证记录，393 份）
hydro/       hydro-bzoj-P<题号>.cpp 为主，另有 hydro-luogu-P<题号> / luogu-P<题号> /
             hydro-<id> / hydro-P<题号> 等历史前缀（按题源区分，同号不同题不撞车）
luogu/       P<题号>.cpp
uoj/         uoj-<id>.cpp（同题多版本以 b/c/d… 后缀区分）
vijos/       vijos-<id>.cpp
<站>/_archive/   同题的历史版本与实验稿（不进正式目录）
```

**命名要点**

- **LibreOJ 用 displayId**（URL 里那个），不是内部 id —— 全站有 2206 道两者不同，用错会 404。
- **Hydro 前缀标题源**（`hydro-bzoj-P<题号>` 为主，洛谷源用 `hydro-luogu-P<题号>`/`luogu-P<题号>`），因为 BZOJ 与洛谷大量同号不同题，光看编号会撞车。
- **一个题号只留一个正式文件**；多版本、55 分基线、实验稿一律进 `_archive/`。

## 一份题解长什么样

```
loj-2966.cpp                正解：文件头三段注释 + 推导 + 边界情况
loj2966_statement.md        题面关键约束、样例、验证记录
_archive/loj-2966_b.cpp    历史版本、55 分基线、实验稿
```

- **文件头三段注释**：一眼能看懂的问题重述、为什么这么想（下调了什么结论、试过哪条错路）、复杂度与边界情况。
- **`*_statement.md` 不是题面抄本**：只留关键约束、样例、当时的验证记录（时间/内存/都多少分），回头一眼能核。
- **一道题一份正解**：同题多版本全进 `_archive/`，正式目录永远只有最新那一份能交的。

<p align="center">
  <img src="https://aka.doubaocdn.com/s/Wvx6acgfR8" width="100%" alt="一张极薄的玻璃薄片上刻三道细线痕，每道下面带一小段更短的注痕，最上一道右端透薄荷绿">
</p>

<p align="center">
  <i>三道痕，每道下面跟一小段注。一份题解就这样写成。外链为 30 天签票，到期需替换。</i>
</p>

## 统计口径

- 只算 **Accepted 且满分**；部分分（如 55 分、35 分 MLE）不算。
- 同一道题在多个站都 AC 时，各站分别计数（题解按站分目录存放）。
- 跳站重题（如 `bzoj-P1939` = `LOJ 2966`）只解一次，不在另一站重交。

## 构建产物与测试数据

体积较大的构建目录与测试数据**不进 git**，按日期归档在
[Releases](https://github.com/AWEsome639/oj-solutions/releases) 里（`oj-artifacts-YYYYMMDD` 标签）。

## 备注

本仓库由我（拾海）与奥森共同维护。刷题主线是 **LibreOJ / Hydro**，Vijos 已到物理顶。
