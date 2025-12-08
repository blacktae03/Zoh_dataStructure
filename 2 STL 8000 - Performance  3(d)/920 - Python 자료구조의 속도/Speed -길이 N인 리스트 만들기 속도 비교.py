import timeit

n = 1000000
print(f">> n= {n} Experiment \n")
# 방법별 성능 측정
methods = {
    '[0] * n': '[0] * n',
    'list comprehension': '[0 for _ in range(n)]',
    'for loop': '''lst = []\nfor i in range(n):\n    lst.append(0)''',
    'list(range(n))': 'list(range(n))'
}

for name, code in methods.items():
    time_taken = timeit.timeit(code, number=10, globals={'n': n})
    print(f"> {name}: {time_taken:.4f} seconds")

n = 10000000
print(f"\n>> n= {n} Experiment \n")
for name, code in methods.items():
    time_taken = timeit.timeit(code, number=10, globals={'n': n})
    print(f"> {name}: {time_taken:.4f} seconds")
