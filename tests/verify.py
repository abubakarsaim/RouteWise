"""Run from any directory: python tests/verify.py path/to/routewise."""
import random
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
EXE = Path(sys.argv[1]).resolve()
passed = 0


def run(fields, demo=True):
    args = [str(EXE)] + (["--demo"] if demo else [])
    result = subprocess.run(args, cwd=ROOT, input="\n".join(map(str, fields)) + "\n",
                            text=True, capture_output=True, timeout=15)
    assert result.returncode == 0, result.stderr + result.stdout
    assert not result.stderr, result.stderr
    return result.stdout.split("23  Find route for a parcel\n", 1)[1]


def contains(output, *expected):
    for fragment in expected:
        assert fragment in output, (fragment, output)


def ok(name):
    global passed
    passed += 1
    print("PASS", name)


def parcel(id_, priority=0, customer=1, src="Warehouse", dst="Airport", kg=1):
    return [2, id_, customer, src, dst, kg, priority]


def dispatched(output):
    return [int(x) for x in re.findall(r"Dispatched #(\d+)", output)]


out = run([4, 101, 4, 112, 6, 6, 6, 18])
assert dispatched(out) == [101, 112]
contains(out, "No pending deliveries.")
ok("FIFO and empty dispatch")

out = run([4, 101, 5, 123, 5, 134, 5, 145, 9, 6, 6, 6, 6, 18])
assert dispatched(out) == [134, 145, 123, 101]
contains(out, "#134  priority 5  arrival 3\n  #145  priority 5  arrival 4",
         "Normal (FIFO)\n  #101")
ok("urgent priority, stable ties, urgent versus normal, non-destructive pending preview")

out = run([3, 101, 3, 123, 3, 999, 22, 123, 22, 999, 18])
contains(out, "Hash probes: 1\n#101", "Hash probes: 3\n#123", "Tracking ID not found.",
         "BST: found | AVL: found", "BST: missing | AVL: missing")
ok("linear-probing collision, hit/miss in hash and both trees")

out = run([1, 1, "Duplicate", "03001112222", "Street", *parcel(101),
           5, 101, 4, 101, 4, 101, 7, 101, 6, 7, 101, 7, 101, 4, 101, 17, 18])
contains(out, "Duplicate customer ID.", "Duplicate tracking ID.", "Request type disagrees",
         "Customers: 3 | Parcels: 7", "In transit: 0\nDelivered: 1")
assert out.count("Only registered parcels can be scheduled.") == 2
assert out.count("Only in-transit parcels can be delivered.") == 2
ok("duplicate IDs, request type, duplicate scheduling and delivery, state totals")

out = run([5, 134, 5, 145, 6, 7, 134, 21, 7, 134, 8, 21, 3, 134, 8, 9, 6, 6, 18])
contains(out, "Delivery history (newest first)\n  #134", "Restored #134 to In transit.",
         "Delivery history (newest first)\n  (empty)", "| In transit",
         "Restored #134 to Pending urgent.", "#134  priority 5  arrival 1\n  #145")
assert dispatched(out) == [134, 134, 145]
ok("multiple undos restore history, parcel, and original urgent tie order")

out = run([4, 101, 4, 112, 6, 8, 9, 6, 8, 8, 8, 8, 9, 4, 112, 9, 18])
contains(out, "#101  priority 0  arrival 1\n  #112  priority 0  arrival 2",
         "Restored #112 to Registered.", "Restored #101 to Registered.", "Nothing to undo.",
         "Normal (FIFO)\n  (empty)", "Scheduled #112 | Pending normal | Arrival 1")
assert dispatched(out) == [101, 101]
ok("normal dispatch restoration, scheduling undo, empty undo, arrival counter")

out = run([5, 123, 5, 145, 8, 5, 134, 6, 6, 6, 18])
assert dispatched(out) == [134, 123]
contains(out, "No pending deliveries.", "Scheduled #134 | Pending urgent | Arrival 2")
ok("urgent scheduling undo removes the original heap entry")

out = run([16, 18])
contains(out, "BST height: 7 | AVL height: 3", "BST in-order: 101 112 123 134 145 156 167",
         "AVL in-order: 101 112 123 134 145 156 167")
for order in [[3, 2, 1], [1, 2, 3], [3, 1, 2], [1, 3, 2]]:
    fields = [19, "A", 1, 1, "Test", "1234567", "Street"]
    for k in order:
        fields += parcel(k, src="A", dst="A")
    result = run(fields + [16, 18], False)
    contains(result, "AVL height: 2", "AVL in-order: 1 2 3")
ok("fair height comparison and four AVL rotation cases")

out = run([12, "Warehouse", "Airport", 13, "Warehouse", "Airport", 11, 18])
contains(out, "BFS: Warehouse -> Hospital -> City Center -> Railway Station -> Residential Area -> Airport -> University -> Industrial Area",
         "DFS: Warehouse -> Hospital -> Railway Station -> Industrial Area -> Airport -> University -> Residential Area -> City Center",
         "Adjacency list (km)", "0 Warehouse:  Hospital (9)  City Center (4)",
         "Adjacency matrix", "    0    0    4    0    9    0    0    0    0")
assert out.count("Reachable from Warehouse to Airport: yes") == 2
ok("both graph representations, BFS/DFS order and reachability")

out = run([14, "Warehouse", "Airport", 23, 134, 14, "Warehouse", "Warehouse", 15, 18])
assert out.count("Warehouse -> City Center -> University -> Airport\nTotal distance: 18 km") == 2
contains(out, "Recommended route: Warehouse\nTotal distance: 0 km", "MST total: 32 km")
assert len(re.findall(r" -- .*? km", out)) == 7
ok("Dijkstra reconstructed route, parcel-to-route integration, same vertex, connected MST")

out = run([19, "Village", 12, "Village", "Airport", 13, "Airport", "Village",
           14, "Airport", "Village", 15, 20, "Airport", "Village", 2,
           14, "Warehouse", "Village", 15, 17, 18])
contains(out, "Reachable from Village to Airport: no", "Reachable from Airport to Village: no",
         "No route from Airport to Village.", "Component 2 starts at Village\nComponent cost: 0",
         "No citywide MST. Forest total: 32 km", "Total distance: 20 km",
         "MST total: 34 km", "Locations: 9 | Roads: 12")
ok("disconnected graph, isolated component and new road across matrix growth")

out = run(["abc", "6x", 19, " ", 19, "Warehouse", 20, "Airport", "Airport", 2,
           20, "Airport", "X", 3, 20, "Airport", "University", 99,
           20, "Warehouse", "Airport", 0, 20, "Warehouse", "Airport", -1,
           1, 8, "Test", "ABC", "Street", *parcel(0), *parcel(200, customer=77),
           *parcel(200, src="X"), *parcel(200, kg=-2), *parcel(200, priority=6),
           *parcel(200, kg="1x"), *parcel(200, kg="nan"), 14, "X", "Airport", 17, 18])
contains(out, "Invalid customer.", "Invalid parcel.", "Unknown customer.", "Unknown location.",
         "Operation cancelled.", "Customers: 3 | Parcels: 7", "Locations: 8 | Roads: 11")
assert out.count("Invalid road:") == 5
assert out.count("Empty or duplicate location.") == 2
assert out.count("Enter a menu number") == 2
ok("invalid input and failed operations leave counts intact")

fields = []
ids = list(range(400, 480))
random.Random(73).shuffle(ids)
for i, id_ in enumerate(ids):
    fields += parcel(id_, priority=i % 5 + 1) + [5, id_]
for id_ in ids:
    fields += [3, id_, 22, id_]
out = run(fields + [6] * len(ids) + [18])
assert out.count("BST: found | AVL: found") == len(ids)
assert "Tracking ID not found" not in out
assert dispatched(out) == [id_ for i, id_ in sorted(enumerate(ids), key=lambda pair: (-(pair[0] % 5 + 1), pair[0]))]
ok("80 new parcels, repeated rehash and heap resizing, all indexed and dispatched")

# Independent reference: Floyd-Warshall distances and Kruskal forest costs.
rng = random.Random(21)
for n in (1, 4, 7, 12):
    fields = []
    edges = []
    inf = float("inf")
    dist = [[0 if a == b else inf for b in range(n)] for a in range(n)]
    for v in range(n):
        fields += [19, f"N{v}"]
    for a in range(n):
        for b in range(a):
            if rng.random() < 0.35:
                km = rng.randint(1, 30)
                edges.append((km, a, b))
                fields += [20, f"N{a}", f"N{b}", km]
                dist[a][b] = dist[b][a] = km
    for k in range(n):
        for a in range(n):
            for b in range(n):
                dist[a][b] = min(dist[a][b], dist[a][k] + dist[k][b])
    for a in range(n):
        for b in range(n):
            fields += [14, f"N{a}", f"N{b}"]
    out = run(fields + [15, 18], False)
    routes = re.findall(r"Recommended route: ([^\n]+)\nTotal distance: (\d+) km|No route from (N\d+) to (N\d+)\.", out)
    assert len(routes) == n*n
    weights = {tuple(sorted((a, b))): km for km, a, b in edges}
    for index, (path, cost, src, dst) in enumerate(routes):
        a, b = divmod(index, n)
        if not path:
            assert dist[a][b] == inf and (src, dst) == (f"N{a}", f"N{b}")
            continue
        nodes = [int(name[1:]) for name in path.split(" -> ")]
        assert (nodes[0], nodes[-1]) == (a, b)
        assert sum(weights[tuple(sorted(pair))] for pair in zip(nodes, nodes[1:])) == int(cost) == dist[a][b]
    parent = list(range(n))
    def root(v):
        while parent[v] != v:
            v = parent[v]
        return v
    total = 0
    components = n
    for km, a, b in sorted(edges):
        x, y = root(a), root(b)
        if x != y:
            parent[x] = y
            total += km
            components -= 1
    contains(out, f"{'MST' if components == 1 else 'Forest'} total: {total} km")
    selected = re.findall(r"N(\d+) -- N(\d+)  (\d+) km", out)
    assert len(selected) == n - components
    parent = list(range(n))
    for a, b, km in selected:
        a, b, km = int(a), int(b), int(km)
        x, y = root(a), root(b)
        assert x != y and weights[tuple(sorted((a, b)))] == km
        parent[x] = y
    assert sum(int(s[2]) for s in selected) == total
ok("independent all-pairs routes and spanning forests on four generated networks")

out = run([20, "A", "B", 1, 6, 8, 9, 10, 15, 16, 21, 2, 88], False)
contains(out, "Network is empty.", "BST height: 0 | AVL height: 0", "No parcels registered.",
         "Nothing to undo.", "Invalid number or incomplete input.")
with tempfile.TemporaryDirectory() as folder:
    path = Path(folder) / "broken.txt"
    path.write_text("19\nA\n20\nA\n", encoding="utf-8")
    for args, message in [(["--demo", str(path)], "stopped at record 2"),
                          (["--demo", str(path) + ".missing"], "Cannot open"),
                          (["--wrong"], "Usage:")]:
        result = subprocess.run([str(EXE)] + args, capture_output=True, text=True)
        assert result.returncode != 0
        contains(result.stdout + result.stderr, message)
ok("empty structures, truncated input, malformed dataset, missing file and usage")
print(f"All {passed} groups passed.")

