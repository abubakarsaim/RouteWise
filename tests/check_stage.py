"""Check one integration milestone from docs/Git-roadmap.md using Python 3 and g++."""
import os
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
STAGE = int(sys.argv[1])
if STAGE < 1 or STAGE > 14:
    raise SystemExit("Choose a stage from 1 through 14.")
COMPILER = os.environ.get("CXX", "g++")
FLAGS = ["-std=c++11", "-Wall", "-Wextra", "-Wpedantic"]
sources = []
headers = []
body = ""

if STAGE == 1:
    assert (ROOT / ".gitignore").is_file()
    body = "assert(sizeof(int) >= 2);"
elif STAGE == 2:
    sources = ["Records"]
    body = """
    RecordStore records;
    Customer* c = records.addCustomer(1, "Ali", "03001234567", "Street");
    assert(records.findCustomer(1) == c);
    Parcel* p = records.addParcel(101, c, 0, 1, 1.5, 0);
    assert(records.firstParcel() == p && p->customer == c);
    """
elif STAGE == 3:
    sources = ["RoadNetwork"]
    body = """
    RoadNetwork net;
    assert(net.addLocation("A") && net.addLocation("B"));
    assert(net.addRoad(0, 1, 4) && !net.addRoad(1, 0, 7));
    net.display(output);
    assert(output.str().find("B (4)") != std::string::npos);
    assert(net.roadCount() == 1);
    """
elif STAGE == 4:
    sources = ["Records", "ParcelHash"]
    body = """
    RecordStore records;
    auto* c = records.addCustomer(1, "Ali", "1234567", "Street");
    ParcelHash table;
    assert(table.insert(records.addParcel(101, c, 0, 1, 1, 0)));
    auto* second = records.addParcel(112, c, 0, 1, 2, 1);
    assert(table.insert(second));
    int probes;
    assert(table.find(112, probes) == second && probes == 2);
    """
elif STAGE == 5:
    sources = ["Records", "ParcelTrees"]
    body = """
    RecordStore records;
    ParcelTree bst(false), avl(true);
    for (int id = 1; id <= 7; ++id) {
        auto* p = records.addParcel(id, nullptr, 0, 1, 1, 0);
        bst.insert(p);
        avl.insert(p);
    }
    assert(bst.height() == 7 && avl.height() == 3);
    assert(bst.find(4) == avl.find(4) && bst.find(4));
    """
elif STAGE == 6:
    sources = ["Records", "PendingRequests"]
    body = """
    RecordStore records;
    auto* a = records.addParcel(1, nullptr, 0, 1, 1, 5);
    auto* b = records.addParcel(2, nullptr, 0, 1, 1, 5);
    UrgentHeap h;
    h.push({b, 2}); h.push({a, 1});
    Request next;
    assert(h.pop(next) && next.parcel == a);
    NormalQueue q;
    q.enqueue({a, 2}); q.enqueue({b, 3});
    assert(q.pop(next) && next.parcel == a);
    """
elif STAGE in (7, 9):
    sources = ["RoadNetwork", "NetworkTraversal" if STAGE == 7 else "NetworkPlanning"]
    headers = ["RoadNetwork"]
    body = """
    RoadNetwork net;
    net.addLocation("A"); net.addLocation("B"); net.addLocation("C");
    net.addRoad(0, 1, 4); net.addRoad(1, 2, 2);
    """
    if STAGE == 7:
        body += """
        assert(net.traverse(0, 2, false, output));
        assert(net.traverse(2, 0, true, output));
        assert(output.str().find("DFS: C -> B -> A") != std::string::npos);
        """
    else:
        body += """
        net.shortestRoute(0, 2, output);
        net.minimumNetwork(output);
        assert(output.str().find("A -> B -> C") != std::string::npos);
        assert(output.str().find("MST total: 6 km") != std::string::npos);
        """
elif STAGE == 8:
    sources = ["Records", "DeliveryLog"]
    body = """
    RecordStore records;
    auto* c = records.addCustomer(1, "Ali", "1234567", "Street");
    auto* p = records.addParcel(1, c, 0, 1, 1, 1);
    DeliveryLog log;
    log.recordDelivery(p);
    log.push({Action::Deliver, {p, 0}, Status::InTransit});
    Change change;
    assert(log.pop(change) && change.request.parcel == p);
    log.removeLatestDelivery();
    log.printHistory(output);
    assert(output.str().find("(empty)") != std::string::npos);
    """
elif STAGE == 10:
    sources = ["Records", "ParcelTrees", "ParcelHash", "PendingRequests", "DeliveryLog",
               "RoadNetwork", "NetworkTraversal", "NetworkPlanning", "RouteWise"]
    headers = ["RouteWise"]
    body = """
    RouteWise app;
    app.network().addLocation("A");
    app.registerCustomer(1, "Ali", "1234567", "Street", output);
    app.registerParcel(1, 1, "A", "A", 1, 0, output);
    app.schedule(1, false, output); app.dispatch(output); app.deliver(1, output);
    app.undo(output); app.undo(output); app.pending(output);
    assert(output.str().find("Restored #1 to Pending normal.") != std::string::npos);
    assert(output.str().find("#1  priority 0  arrival 1") != std::string::npos);
    """

with tempfile.TemporaryDirectory() as tmp:
    tmp = Path(tmp)
    binary = tmp / ("check.exe" if os.name == "nt" else "check")
    if STAGE <= 10:
        headers = headers or sources
        test = tmp / "check.cpp"
        code = ["#include <cassert>", "#include <sstream>"]
        code += [f'#include "{name}.h"' for name in headers]
        code += ["int main() {", "std::ostringstream output;", body, "}"]
        test.write_text("\n".join(code), encoding="utf-8")
        units = [test] + [ROOT / "src" / (s + ".cpp") for s in sources]
        subprocess.run([COMPILER, *FLAGS, "-I", ROOT / "src", *units, "-o", binary], check=True)
        subprocess.run([binary], check=True)
    else:
        units = [ROOT / "main.cpp", *sorted((ROOT / "src").glob("*.cpp"))]
        subprocess.run([COMPILER, *FLAGS, *units, "-o", binary], check=True)
        args = [binary] + (["--demo"] if STAGE >= 12 else [])
        output = subprocess.run(args, input="16\n18\n", cwd=ROOT, capture_output=True,
                                text=True, check=True).stdout
        expected = "BST height: 7 | AVL height: 3" if STAGE >= 12 else "BST height: 0 | AVL height: 0"
        assert expected in output
        if STAGE >= 13:
            subprocess.run([sys.executable, ROOT / "tests/verify.py", binary], check=True)
            for name in ("01-registration", "02-priority-dispatch", "03-tracking", "04-shortest-route"):
                assert (ROOT / "screenshots" / (name + ".png")).read_bytes().startswith(b"\x89PNG\r\n\x1a\n")
        if STAGE == 14:
            for name in ("README.md", "docs/Demo.md", "docs/Viva.md", "docs/Audit.md", "docs/Git-roadmap.md"):
                assert (ROOT / name).stat().st_size > 100
print(f"Stage {STAGE} passed.")

