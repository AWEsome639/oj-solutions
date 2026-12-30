import math

# LOJ #5 猜数字 1（提交答案题）
# 每个测试点：范围 1..n，给定一个关于 x 的 Python 布尔表达式，求使表达式为 True 的唯一 x。
# 本脚本内嵌 5 个测试点的表达式与答案，逐一校验表达式在答案处为真；
# 范围可承受者额外暴力扫描确认唯一性。

BUILTINS = {"abs": abs, "max": max, "min": min, "int": int,
            "float": float, "round": round, "sum": sum, "pow": pow,
            "bool": bool}

CASES = [
    (1231, "x * (x - 31) == 815184 - x", 918),
    (20021231, "(x ** x % 911) + (x ^ (x % 1248679)) == 20000000", 20010911),
    (1234567890, "abs(2e9 - max(abs(x - 1e9), abs(x - 2e9), abs(x - 3e9))) <= 10 and abs(sin(pi * (x + 25) / 32)) <= 1e-8", 1000000007),
    (1463030063184, "x * ((x & -x) + ((x - (x & -x)) & -(x - (x & -x)))) == 1463030063184", 121919171932),
    (1, "not not not not not not not not x and not (((x + (x ^ 998244353) + (((((x + 123) % 456 * 789) ^ 987) - x * 654) ^ (321 * (x % 2))) - (987654321 ^ ((x * x) >> 1)) - (12344321 * x * x * x) - ((1234321 - x) ^ (123454321 >> 2) / (x - 12321) - ((x + (x * x * x) ^ (x * x)) / (x + 123))) * x + 456789 / (x + 9) + 87654 + (32 << (x + 1))) >> 19) + 1)", 1),
]


def preprocess(expr):
    # x**x % M 用模幂，避免天文数字
    return expr.replace("x ** x % 911", "pow(x, x, 911)")


def eval_expr(expr, x):
    ns = dict(vars(math))
    ns["pow"] = pow
    ns["x"] = x
    return eval(preprocess(expr), BUILTINS, ns)


for i, (n, expr, ans) in enumerate(CASES, 1):
    ok = eval_expr(expr, ans)
    brute = []
    if n == 1:
        brute = [1]
    elif n <= 2_000_000:
        brute = [x for x in range(1, n + 1) if eval_expr(expr, x)]
    print(f"date{i}.usr  x={ans}  verify={ok}  brute={brute}")
