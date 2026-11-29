# RouteWise

RouteWise is a console-based C++ project for CL2001 Data Structures Lab. It manages customers, parcels, delivery requests and a city's road network. The project uses custom data structures to handle parcel tracking, delivery priority, undo operations and route planning.

## Features

- Register customers and parcels and search parcels by tracking ID.
- Process normal requests in FIFO order using a queue.
- Process urgent requests using a max-heap, with arrival order deciding ties.
- Keep delivery history in a linked list and undo status changes using a stack.
- Store parcel indexes in a BST and an AVL tree and compare their heights.
- Add locations and roads and display both graph representations.
- Use BFS and DFS to explore the network and check reachability.
- Use Dijkstra to find a shortest route and Prim to find a minimum spanning tree.
- Display pending deliveries, parcel records and system statistics.

The linked lists, queues, stacks, heap, hash table, trees and graph algorithms are implemented in the C++ source files. Basic standard-library facilities handle text, file input and output formatting.

## Build and run

Use a compiler that supports C++11 or later. Open the project folder containing `main.cpp` in VS Code, then open a terminal in that folder.

### Windows PowerShell with MinGW

```powershell
$units = (Get-ChildItem .\src\*.cpp).FullName
g++ -std=c++11 -Wall -Wextra -Wpedantic main.cpp $units -o routewise.exe
if ($LASTEXITCODE -eq 0) { .\routewise.exe --demo }
```

After compiling successfully, use this command to run the program again.

```powershell
.\routewise.exe --demo
```

### Linux, macOS or Git Bash with g++

```sh
g++ -std=c++11 -Wall -Wextra -Wpedantic main.cpp src/*.cpp -o routewise
./routewise --demo
```

The `--demo` option loads `data/demo.txt`. Running without it starts an empty system. To load another dataset, use `--demo path/to/file.txt`. Compile all the `.cpp` files together whenever the C++ code changes.

## Sample demonstration

The sample has three customers, seven parcels, eight locations and eleven roads.

1. Start with `--demo`.
2. Choose **3** and enter **123** to search through the hash table. In the fresh sample, this lookup takes three probes because several IDs share the same starting slot.
3. Choose **5** and enter **134** to schedule an urgent request. Choose **6** to dispatch it.
4. Choose **7** and enter **134** to mark it delivered. Choose **21** to view delivery history.
5. Choose **8** twice, then **9**. Parcel 134 is back in the urgent heap with its original arrival number.
6. Choose **16** to compare the trees. Both contain the same seven IDs. The BST height is **7** and the AVL height is **3**.
7. Choose **23** and enter **134**. The route is **Warehouse → City Center → University → Airport**, with a total distance of **18 km**.
8. Choose **15** to show the sample network's minimum spanning tree. Its seven selected roads total **32 km**.

The menu also accepts new customers, parcels, locations and roads. The longer walkthrough is in [Demo.md](docs/Demo.md).

## Delivery rules

Normal parcels have priority **0**. Urgent parcels have priorities **1–5**, where 5 is highest. Priority is set when registering a parcel. Urgent requests are dispatched first. Equal-priority urgent requests keep their scheduling order. Normal requests keep their FIFO order, so they can wait longer when urgent requests continue to arrive.

A parcel moves from **Registered** to **Pending normal** or **Pending urgent**, then to **In transit**, and finally to **Delivered**. A parcel can have one pending request. Delivery confirmation is allowed while it is in transit.

Undo reverses the latest successful scheduling, dispatch or delivery operation. It restores the parcel's status and updates the pending requests or delivery history. Undoing dispatch restores a normal request at the queue front or an urgent request with its original arrival number.

## Input and road network

Customer and tracking IDs must be positive and unique within their record type. Names and addresses can contain spaces. Phone numbers accept 7–15 digits with an optional leading `+`. Parcel weights must be positive and finite.

Locations must exist before they are used as parcel endpoints. Their names are case-sensitive. Roads are two-way connections with positive whole-kilometre distances. The program rejects duplicate roads and roads from a location to itself.

BFS and DFS show traversal order and whether the requested destination is reachable. Dijkstra prints the actual route and its distance, or reports that no route exists. If the network is disconnected, Prim shows a minimum spanning forest with a separate cost for each component. An isolated location has a component cost of zero.

## Files and data structures

| Files | Purpose |
|---|---|
| `main.cpp` | Starts the application and optionally loads sample data. |
| `src/Records.h`, `src/Records.cpp` | Define customers, parcels and statuses. Manage records in dynamically allocated linked lists. |
| `src/ParcelHash.h`, `src/ParcelHash.cpp` | Find parcels through a growing hash table with linear probing. |
| `src/ParcelTrees.h`, `src/ParcelTrees.cpp` | Implement BST and AVL insertion, search, traversal and heights. |
| `src/PendingRequests.h`, `src/PendingRequests.cpp` | Implement the normal queue and urgent max-heap. |
| `src/DeliveryLog.h`, `src/DeliveryLog.cpp` | Store linked delivery history and the undo stack. |
| `src/RoadNetwork.h`, `src/RoadNetwork.cpp` | Store locations, adjacency lists and a distance matrix. Add and display roads. |
| `src/NetworkTraversal.cpp` | Implement BFS with a queue and DFS with an explicit stack. |
| `src/NetworkPlanning.cpp` | Implement Dijkstra shortest paths and Prim network planning. |
| `src/RouteWise.h`, `src/RouteWise.cpp` | Connect the structures and enforce registration and delivery rules. |
| `src/Console.h`, `src/Console.cpp` | Read input, show the menu and call the required operations. |
| `data/demo.txt` | Store the sample customers, parcels, locations and roads. |
| `tests/` | Provide Python scripts for checking modules and the complete program. |

The record store creates and deletes each customer and parcel. Other structures hold pointers to these same parcels. This lets the queue, heap, hash table and both trees see the current parcel status. Their destructors release their own nodes or arrays. The record store is destroyed last, after the structures using its records.

## Class diagram

The diagram shows the main classes and how they share parcel records. The filled diamond marks ownership. The arrows to `Parcel` show where structures keep a reference to a parcel. `RouteWise` uses one `ParcelTree` object as the BST and another as the AVL tree.

```mermaid
classDiagram
    direction LR
    RouteWise *-- RecordStore
    RouteWise *-- ParcelHash
    RouteWise *-- "2" ParcelTree : BST and AVL
    RouteWise *-- NormalQueue
    RouteWise *-- UrgentHeap
    RouteWise *-- DeliveryLog
    RouteWise *-- RoadNetwork
    RecordStore *-- "0..*" Customer : owns
    RecordStore *-- "0..*" Parcel : owns
    Parcel --> "1" Customer : belongs to
    ParcelHash --> Parcel : indexes
    ParcelTree --> Parcel : indexes
    NormalQueue --> Parcel : via requests
    UrgentHeap --> Parcel : via requests
    DeliveryLog --> Parcel : history and undo
```

## Time complexities

Let **C** be the number of customers, **P** the number of parcels, **H** the tree height, **N** pending normal requests, **U** pending urgent requests, **D** delivered history entries, **V** locations and **E** roads.

| Operation | Time complexity |
|---|---|
| Customer search or registration with duplicate check | O(C) |
| Hash lookup | O(1) expected, O(P) worst case |
| Hash insertion | O(1) expected amortized. A resize with many collisions can take O(P²). |
| BST insertion or search | O(H), up to O(P) for a skewed tree |
| AVL insertion or search | O(log P) |
| Register a parcel in all indexes | O(C + V + H + log P) expected amortized, including hashing. A collision-heavy rehash can take longer. |
| Tree height or in-order traversal | O(1) for the stored height, O(P) for traversal |
| Normal enqueue or dispatch | O(1) |
| Urgent enqueue or dispatch | O(log U) amortized for enqueue, O(log U) for dispatch. An array expansion takes O(U). |
| Mark delivered, including hash lookup | O(1) expected, O(P) worst case |
| Undo normal or urgent scheduling | O(N) or O(U) to find and remove the request |
| Undo dispatch | O(1) for normal, O(log U) amortized for urgent |
| Undo delivery confirmation | O(1) |
| Display pending requests | O(N + U log U) |
| Display delivery history | O(D) |
| Add a location | O(V) for the name check, O(V²) when expanding the matrix |
| Add a road by location names | O(V) to find the endpoints, then O(1) to insert the road |
| BFS or DFS | O(V + E) |
| Dijkstra or Prim using the matrix | O(V²) |
| Display parcels or calculate statistics | O(P) for parcels, O(C + P) for statistics |
| Display the full network | O(V² + E) |

The matrix uses O(V²) space and the adjacency lists use O(V + E). BFS, DFS, Dijkstra and Prim each use O(V) extra space. Tree insertion and traversal use stack space up to the tree height. The pending display uses a temporary heap so it can show dispatch order while preserving the pending requests.

## Testing

The Python helpers need Python 3 and access to `g++`. They compile temporary C++ programs to check individual stages or exercise the full application.

For the final check on Windows, run this from the project folder.

```powershell
py -3 tests/check_stage.py 14
```

The expected output includes `All 15 groups passed.` and `Stage 14 passed.` The full test suite covers FIFO dispatch, urgent priorities and ties, hash collisions, duplicate entries, repeated undo, tree heights and rotations, BFS/DFS, shortest routes, spanning forests, invalid input and additional data.

To test an executable that has already been compiled, run the following command on Windows.

```powershell
py -3 tests/verify.py .\routewise.exe
```

On Linux or macOS, use `python3 tests/verify.py ./routewise`.

## Screenshots

- [Parcel registration](screenshots/01-registration.png)
- [Priority dispatch](screenshots/02-priority-dispatch.png)
- [Tracking lookup](screenshots/03-tracking.png)
- [Shortest delivery route](screenshots/04-shortest-route.png)
- [MST and tree heights](screenshots/05-tree-heights-and-mst.png)

The screenshots include an extra registered parcel, so their tree heights differ from the fresh seven-parcel sample. The walkthrough in `docs/Demo.md` gives the inputs used for those captures.

## Team members and contributions

| Team member | Roll number | Repository contributions |
|---|---|---|
| Abu Bakar Saim | 25F-3072 | Integrated customer and parcel records, hash lookup, the normal queue, urgent heap, delivery history and undo. Connected the modules and worked on testing, screenshots and the README. |
| Areej | 25F-3034 | Integrated the BST and AVL indexes, road network, BFS, DFS, Dijkstra and Prim. Added the console menu, sample dataset and demo walkthrough. |
