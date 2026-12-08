# LOJ 2363 「NOIP2016」愤怒的小鸟

| 项 | 值 |
|---|---|
| displayId | 2363 |
| API id (meta.id) | 2363（与 displayId 同号） |
| 来源 | LibreOJ https://loj.ac/p/2363 |
| 类型 / 公开 / 可提交 | Traditional / True / True |
| 时间 / 内存限制 | 2000 ms / 512 MiB |
| checker | `{"type": "lines", "caseSensitive": true}` |
| 标签 | DP, 状态压缩, 2016, NOIP |
| 实时统计 2026-12-05 | AC 597 / 提交 1378 = 43.32% |
| 抓取方式 | problem/getProblem (samples=true, judgeInfo=true) + queryProblemSet，2026-12-05 |

> 以下正文逐字取自 LOJ `problem/getProblem` 的 `localizedContentsOfLocale.contentSections`，未改写、未截断。

## 题目描述

Kiana 最近沉迷于一款神奇的游戏无法自拔。  
简单来说，这款游戏是在一个平面上进行的。有一架弹弓位于 $ (0, 0) $ 处，每次 Kiana 可以用它向第一象限发射一只小鸟，小鸟们的飞行轨迹均为形如 $ y = ax ^ 2 + bx $ 的曲线，其中 $ a $，$ b $ 是 Kiana 指定的参数，且必须满足 $ a < 0 $。当小鸟落回地面（即 $ x $ 轴）时，它就会瞬间消失。

在游戏的某个关卡里，平面的第一象限中有 $ n $ 只猪，其中第 $ i $ 只猪所在的坐标为 $ (x_i, y_i) $。如果某只小鸟的飞行轨迹经过了 $ (x_i, y_i) $，那么第 $ i $ 只猪就会被消灭掉，同时小鸟将会沿着原先的轨迹继续飞行；如果一只小鸟的飞行轨迹没有经过 $ (x_i, y_i) $，那么这只小鸟飞行的全过程就不会对第 $ i $ 只猪产生任何影响。
例如，若两只猪分别位于 $ (1, 3) $ 和 $ (3, 3) $，Kiana 可以选择发射一只飞行轨迹为 $ y = -x ^ 2 + 4x $ 的小鸟，这样两只猪就会被这只小鸟一起消灭。  
而这个游戏的目的，就是通过发射小鸟消灭所有的猪。

这款神奇游戏的每个关卡对来说都很难，所以 Kiana 还输入了一些神秘的指令，使得自己能更轻松地完成这个游戏。这些指令将在「输入格式」中详述。  
假设这款游戏一共有 $ T $ 个关卡，现在 Kiana 想知道，对于每一个关卡，至少需要发射多少只小鸟才能消灭所有的猪。由于她不会算，所以希望由你告诉她。

## 输入格式

第一行包含一个正整数 $ T $，表示游戏的关卡总数。

下面依次输入这 $ T $ 个关卡的信息。每个关卡第一行包含两个非负整数 $ n $，$ m $，分别表示该关卡中的猪数量和 Kiana 输入的神秘指令类型。

接下来的 $ n $ 行中，第 $ i $ 行包含两个正实数 $ (x_i, y_i) $，表示第 $ i $ 只猪坐标为 $ (x_i, y_i) $。数据保证同一个关卡中不存在两只坐标完全相同的猪。

如果 $ m = 0 $，表示 Kiana 输入了一个没有任何作用的指令。  
如果 $ m = 1 $，则这个关卡将会满足：至多用 $ \lceil \frac{n}{3} + 1 \rceil $ 只小鸟即可消灭所有猪。  
如果 $ m = 2 $，则这个关卡将会满足：一定存在一种最优解，其中有一只小鸟消灭了至少 $ \lfloor \frac{n}{3} \rfloor $ 只猪。

保证 $ 1 \leq n \leq 18 $，$ 0 \leq m \leq 2 $，$ 0 < x_i, y_i < 10 $，输入中的实数均保留到小数点后两位。

上文中，符号 $ \lceil x \rceil $ 和 $ \lfloor x \rfloor $ 分别表示对 $ x $ 向上取整和向下取整。

## 输出格式

对每个关卡依次输出一行答案。

输出的每一行包含一个正整数，表示相应的关卡中，消灭所有猪最少需要的小鸟数量。

## 样例说明（样例 1）

这组数据中一共有两个关卡。

第一个关卡与「问题描述」中的情形相同，$ 2 $ 只猪分别位于 $ (1.00, 3.00) $ 和 $ (3.00, 3.00) $，只需发射一只飞行轨迹为 $ y = -x ^ 2 + 4x $ 的小鸟即可消灭它们。

第二个关卡中有 $ 5 $ 只猪，但经过观察我们可以发现它们的坐标都在抛物线 $ y = -x ^ 2 + 6x $ 上，故 Kiana 只需要发射一只小鸟即可消灭所有猪。

## 数据范围与提示


| 测试点编号 |   $n\leqslant$ |   $m=$ |  $T\leqslant$ |
| :----------: | :----------: | :----------: | :----------: |
|   $1$ |   $2$ |   $0$ |  $10$ |
|   $2$ |   $2$ |   $0$ |  $30$ |
|   $3$ |   $3$ |   $0$ |  $10$ |
|   $4$ |   $3$ |   $0$ |  $30$ |
|   $5$ |   $4$ |   $0$ |  $10$ |
|   $6$ |   $4$ |   $0$ |  $30$ |
|   $7$ |   $5$ |   $0$ |  $10$ |
|   $8$ |   $6$ |   $0$ |  $10$ |
|   $9$ |   $7$ |   $0$ |  $10$ |
|   $10$ |   $8$ |   $0$ |  $10$ |
|   $11$ |   $9$ |   $0$ |  $30$ |
|   $12$ |   $10$ |   $0$ |  $30$ |
|   $13$ |   $12$ |   $1$ |  $30$ |
|   $14$ |   $12$ |   $2$ |  $30$ |
|   $15$ |   $15$ |   $0$ |  $15$ |
|   $16$ |   $15$ |   $1$ |  $15$ |
|   $17$ |   $15$ |   $2$ |  $15$ |
|   $18$ |   $18$ |   $0$ |  $5$ |
|   $19$ |   $18$ |   $1$ |  $5$ |
|   $20$ |   $18$ |   $2$ |  $5$ |

## 官方样例（共 3 组）

### 样例 1 输入

```plain
2
2 0
1.00 3.00
3.00 3.00
5 2
1.00 5.00
2.00 8.00
3.00 9.00
4.00 8.00
5.00 5.00
```

### 样例 1 输出

```plain
1
1
```

### 样例 2 输入

```plain
3
2 0
1.41 2.00
1.73 3.00
3 0
1.11 1.41
2.34 1.79
2.98 1.49
5 0
2.72 2.72
2.72 3.14
3.14 2.72
3.14 3.14
5.00 5.00
```

### 样例 2 输出

```plain
2
2
3
```

### 样例 3 输入

```plain
1
10 0
7.16 6.28
2.02 0.38
8.33 7.78
7.68 2.09
7.46 7.86
5.77 7.44
8.24 6.72
4.42 5.11
5.42 7.79
8.15 4.99
```

### 样例 3 输出

```plain
6
```

## 评测信息（judgeInfo，逐字）

```json
{
  "timeLimit": 2000,
  "memoryLimit": 512,
  "runSamples": true,
  "subtasks": [
    {
      "scoringType": "Sum",
      "points": 100,
      "testcases": [
        {
          "inputFile": "angrybirds1.in",
          "outputFile": "angrybirds1.ans"
        },
        {
          "inputFile": "angrybirds2.in",
          "outputFile": "angrybirds2.ans"
        },
        {
          "inputFile": "angrybirds3.in",
          "outputFile": "angrybirds3.ans"
        },
        {
          "inputFile": "angrybirds4.in",
          "outputFile": "angrybirds4.ans"
        },
        {
          "inputFile": "angrybirds5.in",
          "outputFile": "angrybirds5.ans"
        },
        {
          "inputFile": "angrybirds6.in",
          "outputFile": "angrybirds6.ans"
        },
        {
          "inputFile": "angrybirds7.in",
          "outputFile": "angrybirds7.ans"
        },
        {
          "inputFile": "angrybirds8.in",
          "outputFile": "angrybirds8.ans"
        },
        {
          "inputFile": "angrybirds9.in",
          "outputFile": "angrybirds9.ans"
        },
        {
          "inputFile": "angrybirds10.in",
          "outputFile": "angrybirds10.ans"
        },
        {
          "inputFile": "angrybirds11.in",
          "outputFile": "angrybirds11.ans"
        },
        {
          "inputFile": "angrybirds12.in",
          "outputFile": "angrybirds12.ans"
        },
        {
          "inputFile": "angrybirds13.in",
          "outputFile": "angrybirds13.ans"
        },
        {
          "inputFile": "angrybirds14.in",
          "outputFile": "angrybirds14.ans"
        },
        {
          "inputFile": "angrybirds15.in",
          "outputFile": "angrybirds15.ans"
        },
        {
          "inputFile": "angrybirds16.in",
          "outputFile": "angrybirds16.ans"
        },
        {
          "inputFile": "angrybirds17.in",
          "outputFile": "angrybirds17.ans"
        },
        {
          "inputFile": "angrybirds18.in",
          "outputFile": "angrybirds18.ans"
        },
        {
          "inputFile": "angrybirds19.in",
          "outputFile": "angrybirds19.ans"
        },
        {
          "inputFile": "angrybirds20.in",
          "outputFile": "angrybirds20.ans"
        }
      ]
    }
  ],
  "checker": {
    "type": "lines",
    "caseSensitive": true
  }
}
```

## 说明

- 子任务结构：单个子任务，`scoringType = Sum`，100 分，20 个测试点（angrybirds1..angrybirds20）。
- `m` 只是数据性质提示（m=1/2 给出更优解的结构保证），不影响本题正确性；程序可以忽略 m，只需按 n<=18 完整求解。
- 官方样例共 3 组，见上。
