"""Compare the compiled solution with a small direct occupancy model."""
import random
import subprocess
import sys

executable = sys.argv[1] if len(sys.argv) > 1 else "./build/code"
rng = random.Random(1877)
for case in range(300):
    stations = rng.randint(2, 60)
    capacity = rng.randint(1, 100)
    used = [0] * stations
    orders = []
    expected = []
    for _ in range(300):
        first = rng.randrange(1, stations)
        last = rng.randint(first + 1, stations)
        count = rng.randint(0, capacity + 10)
        accepted = max(used[first:last]) + count <= capacity
        expected.append("T" if accepted else "N")
        if accepted:
            for segment in range(first, last):
                used[segment] += count
        orders.append(f"{first} {last} {count}")
    data = f"{stations} {capacity} {len(orders)}\n" + "\n".join(orders) + "\n"
    actual = subprocess.check_output([executable], input=data.encode()).decode().split()
    assert actual == expected, f"Mismatch in case {case}"
print("Passed 300 randomized cases (90,000 orders).")
