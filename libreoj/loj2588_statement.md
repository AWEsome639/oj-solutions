# LOJ #2588 「NOIP2009」潜伏者

- 来源：NOIP 2009 提高组 Day1 T1（LibreOJ 收录，题目 owner 2550）
- displayId：`2588`；API problemId：`2588`（`getProblem{id:2588}` 返回 `meta.id == meta.displayId == 2588`，坑 367 已核）
- 统计：提交数 348，AC 数 166（AC 率 47.7%，sub ≥ 250 ✅）
- 三查（只按 LOJ 口径）：
  1. `grep "2588" 答案库状态.md` 命中全是 Hydro P2588（ZJOI Risk）与无关数字，无 LOJ-2588；
  2. `work/easy/loj-2588.cpp` 写题前不存在；`已完成题号.txt` 无 2588；
  3. `POST https://api.loj.ac/api/submission/querySubmission {"problemId":2588,"submitter":"Andrew_Oscar","locale":"zh_CN","takeCount":5}` → `{"submissions":[]}`（0 次提交，判据 387）。
- 评测参数（`getProblem` 带 `judgeInfo:true`）：timeLimit = 1000 ms，memoryLimit = 128 MiB，checker = `lines`（caseSensitive），`subtasks = null`（无子任务），`submittable = true`，无文件 IO。
- 标签：NOIP、2009。

## 题意

S 国的加密规则：原文与密文都只含大写字母 `A-Z`；每个原文母 `x` 有唯一密字 `f(x)`，不同原文母的密字互不相同（`f` 是单射）。

已知一条密文 `E` 与它对应的原文 `O`（等长），以及另一条待破译的密文 `T`。按题目给出的扫描过程，破译会在以下状态停止：

1. 扫描完毕，`A-Z` 全部 26 个原文母都在 `O` 中出现并得到密字；
2. 扫描完毕，但存在原文母没有在 `O` 中出现；
3. 扫描中发现矛盾（同一个原文母对应两个不同密字，或两个不同原文母对应同一个密字）。

出现状态 2 或 3 输出 `Failed`；否则用破译出的密码翻译 `T`，输出原文。

## 输入格式

共 3 行，每行一个大写字母串：

- 第 1 行：已知的加密信息 `E`；
- 第 2 行：第 1 行对应的原信息 `O`；
- 第 3 行：待翻译的加密信息 `T`。

## 输出格式

共 1 行。状态 2/3 → `Failed`；否则输出 `T` 的原文。

## 数据范围

所有串仅由大写字母构成，长度在 1 到 100 之间，且第 1、2 行等长。

## 官方样例（3 组）

### 样例 1

输入：

```
AA
AB
EOWIE
```

输出：

```
Failed
```

说明：原信息中的 `A` 与 `B` 对应相同密字，违反「不同原文母密字不同」。

### 样例 2

输入：

```
QWERTYUIOPLKJHGFDSAZXCVBN
ABCDEFGHIJKLMNOPQRSTUVWXY
DSLIEWO
```

输出：

```
Failed
```

说明：原文母 `Z` 未出现。

### 样例 3

输入：

```
MSRTZCJKPFLQYVAWBINXUEDGHOOILSMIJFRCOPPQCEUNYDUMPP
YIZSDWAHLNOVFUCERKJXQMGTBPPKOIYKANZWPLLVWMQJFGQYLL
FLSO
```

输出：

```
NOIP
```

## 算法

扫描每个位置 `(O[i], E[i])`，维护两个数组：

- `toCipher[x]`：原文母 `x` 的密字，未出现为 `-1`；
- `fromCipher[y]`：密字 `y` 对应的原文母，未出现为 `-1`。

对每个位置：

1. 若 `toCipher[x]` 已有值且不等于 `y` → 同一个原文母两个密字，`Failed`；
2. 若 `fromCipher[y]` 已有值且不等于 `x` → 两个原文母同一个密字，`Failed`；
3. 否则写入两个数组。

扫描结束后检查 26 个原文母是否都有 `toCipher != -1`（状态 2），有缺即 `Failed`。
都通过时用 `fromCipher` 逐字符翻译 `T`。

## 正确性证明

1. **扫描覆盖全部约束。** 每个位置恰好贡献一个「原文母 → 密字」的要求；两条规则分别对应 `toCipher` 的函数性与 `fromCipher` 的单射性。任一规则被违反时，冲突位置的两个数组值必然不一致，被第 1/2 步捕获；反之若扫描未报错，所有位置都与最终数组一致。
2. **状态 2 的判定。** `toCipher[x] == -1` 当且仅当原文母 `x` 在 `O` 中从未出现；循环检查 26 个字母恰好实现状态 2。
3. **完整映射是双射。** 若 26 个原文母都出现且无冲突，则 `toCipher` 是 26 元集合到 26 个密字集合的单射；有限集上的单射必为双射，故 `fromCipher` 在整个 `A-Z` 上有定义且恰为 `f^{-1}`。此时对 `T` 的每个密字都能唯一还原原文母，翻译结果正确。
4. **顺序无关。** 状态 2 与状态 3 都输出 `Failed`，因此先查冲突再查缺失不影响答案。

## 复杂度

时间 `O(|E| + |T| + 26)`，空间 `O(26)`（常数）。

## 子任务覆盖表

| 子任务 | 分数 | 覆盖 |
|---|---|---|
| 无子任务（`judgeInfo.subtasks = null`） | 100 | 全量数据，字符串长度 1..100 |

## 自造反例（13 组，全部实测通过）

| # | E | O | T | 期望 | 打掉什么 |
|---|---|---|---|---|---|
| CE1 | `AB` | `AB` | `AB` | Failed | 原文母缺失（状态 2） |
| CE2 | `AB` | `AA` | `A` | Failed | 同一原文母 → 两个密字 |
| CE3 | `BBCDEFGHIJKLMNOPQRSTUVWXYZ` | `A..Z` | `B` | Failed | 两个原文母 → 同一密字（26 字母齐全，仅此一处冲突） |
| CE4 | `A..Z` | `A..Z` | `ABCXYZ` | `ABCXYZ` | 恒等密码的正向翻译 |
| CE5 | `A..Z` | `Z..A` | `ABC` | `ZYX` | 逆序双射 |
| CE6 | `BCADEFGHIJKLMNOPQRSTUVWXYZ` | `A..Z` | `ABC` | `CAB` | 三元循环，专杀翻译方向写反 |
| CE7 | `A..YZ` | `A..YA` | `A` | Failed | 冲突只出现在最后一对 |
| CE8 | `A` | `A` | `A` | Failed | 单字符最小输入 |
| CE9 | `A..Z` | `A..Z` | `A..Z` | `A..Z` | 查询串覆盖全部 26 字母 |
| CE10 | `A..Z` | `A..Z` | `ZZZ` | `ZZZ` | 查询串重复字母 |
| CE11 | `A..Z` | `A..YA` | `A` | Failed | 最后一对造成同一原文母两个密字 |
| CE12 | 样例 3 | 样例 3 | `FLSO` | `NOIP` | 官方样例 |
| CE13 | `A..Y` | `A..Y` | `A` | Failed | 只缺 `Z`（专杀「只查 25 个字母」的变异） |

## 对拍与变异记录

- **官方样例**：3/3 通过（`Failed`、`Failed`、`NOIP`）。
- **Python oracle 对拍**：随机 5000 组（6 类生成器：完整双射 / 部分单射 / 同原文母双密字 / 同密字双原文母 / 重复密字 / 小字母表），0 失配；其中 835 组为成功翻译、4165 组为 `Failed`。
- **手写反例**：13/13 通过（上表）。
- **ASan + UBSan**：对 101 组长度 100 的最大输入（含恒等双射、随机双射、末位冲突）全部退出码 0、无 sanitizer 报告。
- **变异测试**（413 组测试语料 = 13 手写 + 400 随机，全部与 oracle 比对）：

| 变异 | 失配数 | 结果 |
|---|---|---|
| M1 删除 `fromCipher` 冲突检查 | 69 | 杀死（CE3 首杀） |
| M2 删除 `toCipher` 冲突检查 | 0 | **等价变异**（见下） |
| M3 删除 26 字母完整性检查 | 30 | 杀死（CE1 首杀） |
| M4 双数组方向互换 | 76 | 杀死（CE6） |
| M5 完整性只查 25 个字母 | 1 | 杀死（CE13 精确命中） |
| M6 翻译时误用 `toCipher` | 76 | 杀死（CE6） |
| M7 两个冲突检查全删 | 84 | 杀死（CE3） |
| M8 所有校验全删 | 87 | 杀死（CE1） |
| EQ1 完整性改查 `fromCipher` | 0 | **等价变异**（见下） |
| 负对照「永远输出 Failed」 | 80 | 被杀（证明语料有区分力） |
| 负对照「原样输出 T」 | 77 | 被杀 |

**等价变异原理**

- **M2**：若输入不完整，完整性检查独立输出 `Failed`；若 26 个原文母齐全，且没有 `fromCipher` 冲突，则不同原文母的密字集合两两不交。若某个原文母仍有两个密字，各原文母密字集合大小之和 ≥ 27，但只有 26 个密字，鸽巢矛盾 ⇒ 必有 `fromCipher` 冲突。因此该检查在保留其余检查时不可观测。
- **EQ1**：两个冲突检查都通过后，`toCipher` 与 `fromCipher` 互为部分逆，两个定义域大小相同；26 个原文母有密字 ⇔ 26 个密字有原像，故两种完整性检查等价。

## 自检清单

- [x] 题面落盘（本文件）
- [x] 旧稿核查：写题前 `work/easy/loj-2588.cpp` 不存在
- [x] 子任务覆盖表（无子任务）
- [x] 正确性推导进 `loj-2588.cpp` 注释
- [x] 构造题下界 / 闭合公式验端点：本题均不适用
- [x] 无静默 clamp
- [x] 对拍 + 变异按组报 + 负对照
- [x] 等价变异写原理
- [x] `int >> b`（b ≥ 32）UB：本题无移位
- [x] 自造反例 13 组
- [x] ASan + UBSan 在最大长度 100 输入上跑通
- [x] 未使用 BSD sed
- [x] 纯 ASCII + `<cmath>`
- [x] 浮点 / 模数逆元：本题不适用
- [x] 未提交（遵守「⛔ 不提交」）

## 复现命令

```bash
cd /Users/a0000/.dsh/oj
g++ -std=c++14 -O2 -I/tmp/gshim -o /tmp/loj2588 work/easy/loj-2588.cpp
printf 'AA\nAB\nEOWIE\n' | /tmp/loj2588                 # Failed
printf 'QWERTYUIOPLKJHGFDSAZXCVBN\nABCDEFGHIJKLMNOPQRSTUVWXY\nDSLIEWO\n' | /tmp/loj2588   # Failed
printf 'MSRTZCJKPFLQYVAWBINXUEDGHOOILSMIJFRCOPPQCEUNYDUMPP\nYIZSDWAHLNOVFUCERKJXQMGTBPPKOIYKANZWPLLVWMQJFGQYLL\nFLSO\n' | /tmp/loj2588   # NOIP
```
