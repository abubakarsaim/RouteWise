# Live demonstration

Start from the project root with the executable and `--demo`. Each number in the **Menu** column is one menu choice. Enter each requested field on its own line. Use menu 0 if you need the choices again.

| Step | Menu and input | What to show |
|---|---|---|
| 1 | 17, then 10 | Three customers, seven registered parcels, eight locations and eleven roads. The customer and both endpoints are visible for each parcel. |
| 2 | 3 → 123 | Three hash probes. IDs 101, 112 and 123 share home slot 2 when capacity is 11. The third probe reaches 123. |
| 3 | 4 → 101, 4 → 112, 5 → 123, 5 → 134, 5 → 145, then 9 | Normal order 101, 112. Urgent order 134, 145, 123. The two priority-5 requests keep their arrival order. |
| 4 | 6, then 7 → 134, then 21 | Parcel 134 moves into transit, then becomes delivered. History lists it once. |
| 5 | 8, 21, 8, 9 | The first undo removes the delivery from history. The second restores 134 with its original arrival number 4, ahead of 145. |
| 6 | 6 five times | Actual dispatch order is 134, 145, 123, 101, 112. This also demonstrates normal FIFO. |
| 7 | 16, then 22 → 145 | Same seven ascending IDs in both traversals. Heights are 7 for BST and 3 for AVL. Both find the shared record showing its current status. |
| 8 | 11, then 12 and 13, each from Warehouse to Airport | Show the two graph representations and compare traversal orders. Both report reachable. Neighbours are scanned in reverse road-entry order because each edge is inserted at the head. |
| 9 | 23 → 134, then 15 | The selected parcel supplies Warehouse and Airport. Dijkstra gives 4 + 6 + 8 = 18 km. Prim selects seven roads totalling 32 km. |
| 10 | 19 → New Depot, then 14 from Warehouse to New Depot, then 15 | An isolated location is unreachable. The minimum forest has two components, with zero cost for New Depot. |
| 11 | 20 → Airport → New Depot → 2, then 14 from Warehouse to New Depot | A new road changes the shortest distance to 20 km. Menu 15 now reports a citywide MST of 34 km. |
| 12 | 1 → 4 → Sara Malik → 03051112222 → Canal Road. Then 2 → 200 → 4 → Warehouse → New Depot → 2.5 → 3 | An entirely new customer and parcel can be registered. Use 3 → 200 to track the record, then 5 → 200 to schedule it. |

## Reproducible dataset

`data/demo.txt` uses numeric menu choices and one field per line. A setup record begins with 19 (location), 20 (road), 1 (customer) or 2 (parcel). Field order matches the live prompts. Blank lines and lines starting with `#` are allowed between records. The file is read only at startup. Invalid setup data identifies the failing record and exits. A clean run always starts with empty queues and history.

## Screenshot checklist

Five PNGs in `screenshots/` show a separate live run. They were captured from the compiled executable's interactive pseudoterminal stream using an ANSI terminal renderer. They can be reproduced on either teammate's computer with a fresh `--demo` session.

1. **Registration** — use 2 to add ID 216, customer 1, Warehouse to Airport, 3.25 kg, priority 0. Capture the prompts and the printed registered record.
2. **Priority dispatch** — schedule normal 101, then urgent 123, 134 and 145 in that order. Choose 9, 6, 6. Capture equal priorities and the two dispatch results.
3. **Tracking** — choose 3 for 145, then 3 for 216. Capture the probe counts, IDs, and current statuses. The extra registration grew the table, so these probe counts can differ from the seven-parcel walkthrough.
4. **Route optimization** — choose 23 for 134, then 14 from Warehouse to Airport. Capture the actual vertices and 18 km total.
5. **MST and heights** — choose 15 then 16. Capture the selected roads, 32 km total and both tree heights. The screenshot run has eight parcels, so the heights are 8 and 4.

Both teammates should repeat the walkthrough before the evaluation. If using your own terminal images, capture the final repository build and keep their paths consistent with the README.

