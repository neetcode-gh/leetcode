## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Minimum Spanning Tree (MST)** - Connecting all vertices in a weighted graph with minimum total edge weight
- **Priority Queue / Min-Heap** - Efficiently extracting the cheapest frontier edge in Prim's algorithm
- **Union-Find (Disjoint Set Union)** - Tracking connected components and avoiding cycles in Kruskal's algorithm

---

## 1. Prim's Algorithm (Min-Heap)

### Intuition

A house can receive water either by building a well directly at that house or by connecting through pipes to another house that has a well. The key modeling trick is to introduce a **virtual water source node `0`**.

For each house `i` (`1 <= i <= n`), building a well at house `i` for cost `wells[i - 1]` is equivalent to adding an edge between virtual node `0` and house `i` with weight `wells[i - 1]`. Every pipe `[a, b, cost]` becomes an undirected edge between `a` and `b` with weight `cost`. Now, supplying water to every house at minimum total cost is identical to finding a **Minimum Spanning Tree (MST)** over all `n + 1` nodes (`0..n`).

With **Prim's algorithm**, we start at virtual node `0` and greedily expand the MST by always popping the cheapest edge from a min-heap that connects the current tree to an unvisited house.

### Algorithm

1. Build an adjacency list `adj` for nodes `0` through `n`:
   - For each house `i` from `1` to `n`, add `(wells[i - 1], i)` to `adj[0]`.
   - For each pipe `[a, b, cost]`, add `(cost, b)` to `adj[a]` and `(cost, a)` to `adj[b]`.
2. Initialize a `visited` array of size `n + 1`, `visitedCount = 0`, `totalCost = 0`, and a min-heap containing `(0, 0)`.
3. While `visitedCount <= n`:
   - Pop `(cost, node)` with the smallest `cost` from the min-heap.
   - If `visited[node]` is already true, skip it.
   - Mark `visited[node] = true`, increment `visitedCount`, and add `cost` to `totalCost`.
   - Push `(neiCost, nei)` for every unvisited neighbor of `node`.
4. Return `totalCost`.

::tabs-start

```python
class Solution:
    def minCostToSupplyWater(self, n: int, wells: List[int], pipes: List[List[int]]) -> int:
        adj = [[] for _ in range(n + 1)]
        for i, cost in enumerate(wells):
            adj[0].append((cost, i + 1))
        for a, b, cost in pipes:
            adj[a].append((cost, b))
            adj[b].append((cost, a))

        visited = [False] * (n + 1)
        min_heap = [(0, 0)]
        visited_count = 0
        total_cost = 0

        while visited_count <= n:
            cost, node = heapq.heappop(min_heap)
            if visited[node]:
                continue
            visited[node] = True
            visited_count += 1
            total_cost += cost
            for nei_cost, nei in adj[node]:
                if not visited[nei]:
                    heapq.heappush(min_heap, (nei_cost, nei))

        return total_cost
```

```java
class Solution {
    public int minCostToSupplyWater(int n, int[] wells, int[][] pipes) {
        List<int[]>[] adj = new ArrayList[n + 1];
        for (int i = 0; i <= n; i++) {
            adj[i] = new ArrayList<>();
        }
        for (int i = 0; i < n; i++) {
            adj[0].add(new int[]{wells[i], i + 1});
        }
        for (int[] p : pipes) {
            adj[p[0]].add(new int[]{p[2], p[1]});
            adj[p[1]].add(new int[]{p[2], p[0]});
        }

        boolean[] visited = new boolean[n + 1];
        PriorityQueue<int[]> minHeap = new PriorityQueue<>(Comparator.comparingInt(a -> a[0]));
        minHeap.offer(new int[]{0, 0});

        int visitedCount = 0;
        int totalCost = 0;

        while (visitedCount <= n) {
            int[] curr = minHeap.poll();
            int cost = curr[0], node = curr[1];
            if (visited[node]) {
                continue;
            }
            visited[node] = true;
            visitedCount++;
            totalCost += cost;

            for (int[] edge : adj[node]) {
                if (!visited[edge[1]]) {
                    minHeap.offer(edge);
                }
            }
        }

        return totalCost;
    }
}
```

```cpp
class Solution {
public:
    int minCostToSupplyWater(int n, vector<int>& wells, vector<vector<int>>& pipes) {
        vector<vector<pair<int, int>>> adj(n + 1);
        for (int i = 0; i < n; i++) {
            adj[0].push_back({wells[i], i + 1});
        }
        for (const auto& p : pipes) {
            adj[p[0]].push_back({p[2], p[1]});
            adj[p[1]].push_back({p[2], p[0]});
        }

        vector<bool> visited(n + 1, false);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
        minHeap.push({0, 0});

        int visitedCount = 0;
        int totalCost = 0;

        while (visitedCount <= n) {
            auto [cost, node] = minHeap.top();
            minHeap.pop();
            if (visited[node]) {
                continue;
            }
            visited[node] = true;
            visitedCount++;
            totalCost += cost;

            for (const auto& [neiCost, nei] : adj[node]) {
                if (!visited[nei]) {
                    minHeap.push({neiCost, nei});
                }
            }
        }

        return totalCost;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[]} wells
     * @param {number[][]} pipes
     * @return {number}
     */
    minCostToSupplyWater(n, wells, pipes) {
        const adj = Array.from({ length: n + 1 }, () => []);
        for (let i = 0; i < n; i++) {
            adj[0].push([wells[i], i + 1]);
        }
        for (const [a, b, cost] of pipes) {
            adj[a].push([cost, b]);
            adj[b].push([cost, a]);
        }

        const visited = new Uint8Array(n + 1);
        const minHeap = new MinPriorityQueue((entry) => entry[0]);
        minHeap.push([0, 0]);

        let visitedCount = 0;
        let totalCost = 0;

        while (visitedCount <= n) {
            const [cost, node] = minHeap.pop();
            if (visited[node]) {
                continue;
            }
            visited[node] = 1;
            visitedCount++;
            totalCost += cost;

            for (const [neiCost, nei] of adj[node]) {
                if (!visited[nei]) {
                    minHeap.push([neiCost, nei]);
                }
            }
        }

        return totalCost;
    }
}
```

```csharp
public class Solution {
    public int MinCostToSupplyWater(int n, int[] wells, int[][] pipes) {
        var adj = new List<(int cost, int node)>[n + 1];
        for (int i = 0; i <= n; i++) {
            adj[i] = new List<(int, int)>();
        }
        for (int i = 0; i < n; i++) {
            adj[0].Add((wells[i], i + 1));
        }
        foreach (var p in pipes) {
            adj[p[0]].Add((p[2], p[1]));
            adj[p[1]].Add((p[2], p[0]));
        }

        bool[] visited = new bool[n + 1];
        var minHeap = new PriorityQueue<int, int>();
        minHeap.Enqueue(0, 0);

        int visitedCount = 0;
        int totalCost = 0;

        while (visitedCount <= n && minHeap.TryDequeue(out int node, out int cost)) {
            if (visited[node]) {
                continue;
            }
            visited[node] = true;
            visitedCount++;
            totalCost += cost;

            foreach (var (neiCost, nei) in adj[node]) {
                if (!visited[nei]) {
                    minHeap.Enqueue(nei, neiCost);
                }
            }
        }

        return totalCost;
    }
}
```

```go
type WaterMinHeap [][2]int

func (h WaterMinHeap) Len() int            { return len(h) }
func (h WaterMinHeap) Less(i, j int) bool  { return h[i][0] < h[j][0] }
func (h WaterMinHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *WaterMinHeap) Push(x interface{}) { *h = append(*h, x.([2]int)) }
func (h *WaterMinHeap) Pop() interface{} {
    old := *h
    n := len(old)
    item := old[n-1]
    *h = old[:n-1]
    return item
}

func minCostToSupplyWater(n int, wells []int, pipes [][]int) int {
    adj := make([][][2]int, n+1)
    for i, cost := range wells {
        adj[0] = append(adj[0], [2]int{cost, i + 1})
    }
    for _, p := range pipes {
        adj[p[0]] = append(adj[p[0]], [2]int{p[2], p[1]})
        adj[p[1]] = append(adj[p[1]], [2]int{p[2], p[0]})
    }

    visited := make([]bool, n+1)
    minHeap := &WaterMinHeap{{0, 0}}
    heap.Init(minHeap)

    visitedCount := 0
    totalCost := 0

    for visitedCount <= n {
        curr := heap.Pop(minHeap).([2]int)
        cost, node := curr[0], curr[1]
        if visited[node] {
            continue
        }
        visited[node] = true
        visitedCount++
        totalCost += cost

        for _, edge := range adj[node] {
            if !visited[edge[1]] {
                heap.Push(minHeap, edge)
            }
        }
    }

    return totalCost
}
```

```kotlin
class Solution {
    fun minCostToSupplyWater(n: Int, wells: IntArray, pipes: Array<IntArray>): Int {
        val adj = Array(n + 1) { mutableListOf<Pair<Int, Int>>() }
        for (i in 0 until n) {
            adj[0].add(wells[i] to (i + 1))
        }
        for (p in pipes) {
            adj[p[0]].add(p[2] to p[1])
            adj[p[1]].add(p[2] to p[0])
        }

        val visited = BooleanArray(n + 1)
        val minHeap = PriorityQueue<Pair<Int, Int>>(compareBy { it.first })
        minHeap.add(0 to 0)

        var visitedCount = 0
        var totalCost = 0

        while (visitedCount <= n) {
            val (cost, node) = minHeap.poll()
            if (visited[node]) {
                continue
            }
            visited[node] = true
            visitedCount++
            totalCost += cost

            for (edge in adj[node]) {
                if (!visited[edge.second]) {
                    minHeap.add(edge)
                }
            }
        }

        return totalCost
    }
}
```

```swift
class Solution {
    private struct WaterEdge: Comparable {
        let cost: Int
        let node: Int

        static func < (lhs: WaterEdge, rhs: WaterEdge) -> Bool {
            return lhs.cost < rhs.cost
        }
    }

    func minCostToSupplyWater(_ n: Int, _ wells: [Int], _ pipes: [[Int]]) -> Int {
        var adj = Array(repeating: [(Int, Int)](), count: n + 1)
        for i in 0..<n {
            adj[0].append((wells[i], i + 1))
        }
        for p in pipes {
            adj[p[0]].append((p[2], p[1]))
            adj[p[1]].append((p[2], p[0]))
        }

        var visited = Array(repeating: false, count: n + 1)
        var minHeap = Heap<WaterEdge>()
        minHeap.insert(WaterEdge(cost: 0, node: 0))

        var visitedCount = 0
        var totalCost = 0

        while visitedCount <= n {
            guard let curr = minHeap.popMin() else { break }
            if visited[curr.node] {
                continue
            }
            visited[curr.node] = true
            visitedCount += 1
            totalCost += curr.cost

            for (neiCost, nei) in adj[curr.node] {
                if !visited[nei] {
                    minHeap.insert(WaterEdge(cost: neiCost, node: nei))
                }
            }
        }

        return totalCost
    }
}
```

```rust
use std::cmp::Reverse;
use std::collections::BinaryHeap;

impl Solution {
    pub fn min_cost_to_supply_water(n: i32, wells: Vec<i32>, pipes: Vec<Vec<i32>>) -> i32 {
        let n = n as usize;
        let mut adj = vec![Vec::new(); n + 1];
        for (i, &cost) in wells.iter().enumerate() {
            adj[0].push((cost, i + 1));
        }
        for p in pipes {
            let (a, b, cost) = (p[0] as usize, p[1] as usize, p[2]);
            adj[a].push((cost, b));
            adj[b].push((cost, a));
        }

        let mut visited = vec![false; n + 1];
        let mut min_heap = BinaryHeap::new();
        min_heap.push(Reverse((0, 0)));

        let mut visited_count = 0;
        let mut total_cost = 0;

        while visited_count <= n {
            let Reverse((cost, node)) = min_heap.pop().unwrap();
            if visited[node] {
                continue;
            }
            visited[node] = true;
            visited_count += 1;
            total_cost += cost;

            for &(nei_cost, nei) in &adj[node] {
                if !visited[nei] {
                    min_heap.push(Reverse((nei_cost, nei)));
                }
            }
        }

        total_cost
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[]} wells
     * @param {number[][]} pipes
     * @return {number}
     */
    minCostToSupplyWater(n: number, wells: number[], pipes: number[][]): number {
        const adj: [number, number][][] = Array.from({ length: n + 1 }, () => []);
        for (let i = 0; i < n; i++) {
            adj[0].push([wells[i], i + 1]);
        }
        for (const [a, b, cost] of pipes) {
            adj[a].push([cost, b]);
            adj[b].push([cost, a]);
        }

        const visited = new Uint8Array(n + 1);
        const minHeap = new MinPriorityQueue((entry: [number, number]) => entry[0]);
        minHeap.push([0, 0]);

        let visitedCount = 0;
        let totalCost = 0;

        while (visitedCount <= n) {
            const [cost, node]: [number, number] = minHeap.pop();
            if (visited[node]) {
                continue;
            }
            visited[node] = 1;
            visitedCount++;
            totalCost += cost;

            for (const [neiCost, nei] of adj[node]) {
                if (!visited[nei]) {
                    minHeap.push([neiCost, nei]);
                }
            }
        }

        return totalCost;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + m) \log(n + m))$
- Space complexity: $O(n + m)$

> Where $n$ is the number of houses and $m$ is the number of pipes.

---

## 2. Kruskal's Algorithm (Union-Find)

### Intuition

Using the same virtual water source node `0`, we can solve the MST problem with **Kruskal's algorithm** instead of building an adjacency list.

We place all `n` well edges `(wells[i - 1], 0, i)` and all `m` pipe edges `(cost, a, b)` into a single edge list and sort them by ascending cost. Processing edges from cheapest to most expensive with a **Disjoint Set Union (Union-Find)** structure greedily connects houses to either a well or an already-watered group without forming redundant cycles. Once `n` edges have been added, all `n + 1` nodes form a single spanning tree and we can stop early.

### Algorithm

1. Create a list `edges` containing `(wells[i], 0, i + 1)` for `0 <= i < n`, plus `(cost, a, b)` for each `[a, b, cost]` in `pipes`.
2. Sort `edges` in ascending order of cost.
3. Initialize a Disjoint Set Union (DSU) with `n + 1` nodes (`0..n`), using path compression and union by size.
4. Set `totalCost = 0` and `edgesUsed = 0`. For each `(cost, a, b)` in `edges`:
   - If `dsu.union(a, b)` succeeds (the endpoints were in different components):
     - Add `cost` to `totalCost` and increment `edgesUsed`.
     - If `edgesUsed == n`, break early.
5. Return `totalCost`.

::tabs-start

```python
class DSU:
    def __init__(self, n: int):
        self.parent = list(range(n + 1))
        self.size = [1] * (n + 1)

    def find(self, x: int) -> int:
        while self.parent[x] != x:
            self.parent[x] = self.parent[self.parent[x]]
            x = self.parent[x]
        return x

    def union(self, a: int, b: int) -> bool:
        ra, rb = self.find(a), self.find(b)
        if ra == rb:
            return False
        if self.size[ra] < self.size[rb]:
            ra, rb = rb, ra
        self.parent[rb] = ra
        self.size[ra] += self.size[rb]
        return True


class Solution:
    def minCostToSupplyWater(self, n: int, wells: List[int], pipes: List[List[int]]) -> int:
        edges = [(cost, 0, i + 1) for i, cost in enumerate(wells)]
        for a, b, cost in pipes:
            edges.append((cost, a, b))
        edges.sort()

        dsu = DSU(n)
        total_cost = 0
        edges_used = 0

        for cost, a, b in edges:
            if dsu.union(a, b):
                total_cost += cost
                edges_used += 1
                if edges_used == n:
                    break

        return total_cost
```

```java
class DSU {
    private int[] parent;
    private int[] size;

    public DSU(int n) {
        parent = new int[n + 1];
        size = new int[n + 1];
        for (int i = 0; i <= n; i++) {
            parent[i] = i;
            size[i] = 1;
        }
    }

    public int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    public boolean union(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) {
            return false;
        }
        if (size[ra] < size[rb]) {
            int tmp = ra;
            ra = rb;
            rb = tmp;
        }
        parent[rb] = ra;
        size[ra] += size[rb];
        return true;
    }
}

class Solution {
    public int minCostToSupplyWater(int n, int[] wells, int[][] pipes) {
        List<int[]> edges = new ArrayList<>(n + pipes.length);
        for (int i = 0; i < n; i++) {
            edges.add(new int[]{wells[i], 0, i + 1});
        }
        for (int[] p : pipes) {
            edges.add(new int[]{p[2], p[0], p[1]});
        }
        edges.sort((a, b) -> Integer.compare(a[0], b[0]));

        DSU dsu = new DSU(n);
        int totalCost = 0;
        int edgesUsed = 0;

        for (int[] e : edges) {
            if (dsu.union(e[1], e[2])) {
                totalCost += e[0];
                edgesUsed++;
                if (edgesUsed == n) {
                    break;
                }
            }
        }

        return totalCost;
    }
}
```

```cpp
class DSU {
public:
    vector<int> parent, size;

    DSU(int n) : parent(n + 1), size(n + 1, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    bool unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) {
            return false;
        }
        if (size[ra] < size[rb]) {
            swap(ra, rb);
        }
        parent[rb] = ra;
        size[ra] += size[rb];
        return true;
    }
};

class Solution {
public:
    int minCostToSupplyWater(int n, vector<int>& wells, vector<vector<int>>& pipes) {
        vector<array<int, 3>> edges;
        edges.reserve(n + pipes.size());
        for (int i = 0; i < n; i++) {
            edges.push_back({wells[i], 0, i + 1});
        }
        for (const auto& p : pipes) {
            edges.push_back({p[2], p[0], p[1]});
        }
        sort(edges.begin(), edges.end());

        DSU dsu(n);
        int totalCost = 0;
        int edgesUsed = 0;

        for (const auto& [cost, a, b] : edges) {
            if (dsu.unite(a, b)) {
                totalCost += cost;
                edgesUsed++;
                if (edgesUsed == n) {
                    break;
                }
            }
        }

        return totalCost;
    }
};
```

```javascript
class DSU {
    /**
     * @param {number} n
     */
    constructor(n) {
        this.parent = Array.from({ length: n + 1 }, (_, i) => i);
        this.size = Array(n + 1).fill(1);
    }

    /**
     * @param {number} x
     * @return {number}
     */
    find(x) {
        while (this.parent[x] !== x) {
            this.parent[x] = this.parent[this.parent[x]];
            x = this.parent[x];
        }
        return x;
    }

    /**
     * @param {number} a
     * @param {number} b
     * @return {boolean}
     */
    union(a, b) {
        let ra = this.find(a);
        let rb = this.find(b);
        if (ra === rb) {
            return false;
        }
        if (this.size[ra] < this.size[rb]) {
            [ra, rb] = [rb, ra];
        }
        this.parent[rb] = ra;
        this.size[ra] += this.size[rb];
        return true;
    }
}

class Solution {
    /**
     * @param {number} n
     * @param {number[]} wells
     * @param {number[][]} pipes
     * @return {number}
     */
    minCostToSupplyWater(n, wells, pipes) {
        const edges = [];
        for (let i = 0; i < n; i++) {
            edges.push([wells[i], 0, i + 1]);
        }
        for (const [a, b, cost] of pipes) {
            edges.push([cost, a, b]);
        }
        edges.sort((a, b) => a[0] - b[0]);

        const dsu = new DSU(n);
        let totalCost = 0;
        let edgesUsed = 0;

        for (const [cost, a, b] of edges) {
            if (dsu.union(a, b)) {
                totalCost += cost;
                edgesUsed++;
                if (edgesUsed === n) {
                    break;
                }
            }
        }

        return totalCost;
    }
}
```

```csharp
public class DSU {
    private readonly int[] parent;
    private readonly int[] size;

    public DSU(int n) {
        parent = new int[n + 1];
        size = new int[n + 1];
        for (int i = 0; i <= n; i++) {
            parent[i] = i;
            size[i] = 1;
        }
    }

    public int Find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    public bool Union(int a, int b) {
        int ra = Find(a), rb = Find(b);
        if (ra == rb) {
            return false;
        }
        if (size[ra] < size[rb]) {
            (ra, rb) = (rb, ra);
        }
        parent[rb] = ra;
        size[ra] += size[rb];
        return true;
    }
}

public class Solution {
    public int MinCostToSupplyWater(int n, int[] wells, int[][] pipes) {
        var edges = new List<(int cost, int a, int b)>(n + pipes.Length);
        for (int i = 0; i < n; i++) {
            edges.Add((wells[i], 0, i + 1));
        }
        foreach (var p in pipes) {
            edges.Add((p[2], p[0], p[1]));
        }
        edges.Sort((x, y) => x.cost.CompareTo(y.cost));

        var dsu = new DSU(n);
        int totalCost = 0;
        int edgesUsed = 0;

        foreach (var (cost, a, b) in edges) {
            if (dsu.Union(a, b)) {
                totalCost += cost;
                edgesUsed++;
                if (edgesUsed == n) {
                    break;
                }
            }
        }

        return totalCost;
    }
}
```

```go
type DSU struct {
    parent []int
    size   []int
}

func NewDSU(n int) *DSU {
    parent := make([]int, n+1)
    size := make([]int, n+1)
    for i := 0; i <= n; i++ {
        parent[i] = i
        size[i] = 1
    }
    return &DSU{parent: parent, size: size}
}

func (d *DSU) find(x int) int {
    for d.parent[x] != x {
        d.parent[x] = d.parent[d.parent[x]]
        x = d.parent[x]
    }
    return x
}

func (d *DSU) union(a, b int) bool {
    ra, rb := d.find(a), d.find(b)
    if ra == rb {
        return false
    }
    if d.size[ra] < d.size[rb] {
        ra, rb = rb, ra
    }
    d.parent[rb] = ra
    d.size[ra] += d.size[rb]
    return true
}

func minCostToSupplyWater(n int, wells []int, pipes [][]int) int {
    edges := make([][3]int, 0, n+len(pipes))
    for i, cost := range wells {
        edges = append(edges, [3]int{cost, 0, i + 1})
    }
    for _, p := range pipes {
        edges = append(edges, [3]int{p[2], p[0], p[1]})
    }
    sort.Slice(edges, func(i, j int) bool {
        return edges[i][0] < edges[j][0]
    })

    dsu := NewDSU(n)
    totalCost := 0
    edgesUsed := 0

    for _, e := range edges {
        if dsu.union(e[1], e[2]) {
            totalCost += e[0]
            edgesUsed++
            if edgesUsed == n {
                break
            }
        }
    }

    return totalCost
}
```

```kotlin
class DSU(n: Int) {
    private val parent = IntArray(n + 1) { it }
    private val size = IntArray(n + 1) { 1 }

    fun find(x: Int): Int {
        var cur = x
        while (parent[cur] != cur) {
            parent[cur] = parent[parent[cur]]
            cur = parent[cur]
        }
        return cur
    }

    fun union(a: Int, b: Int): Boolean {
        var ra = find(a)
        var rb = find(b)
        if (ra == rb) {
            return false
        }
        if (size[ra] < size[rb]) {
            val tmp = ra
            ra = rb
            rb = tmp
        }
        parent[rb] = ra
        size[ra] += size[rb]
        return true
    }
}

class Solution {
    fun minCostToSupplyWater(n: Int, wells: IntArray, pipes: Array<IntArray>): Int {
        val edges = ArrayList<IntArray>(n + pipes.size)
        for (i in 0 until n) {
            edges.add(intArrayOf(wells[i], 0, i + 1))
        }
        for (p in pipes) {
            edges.add(intArrayOf(p[2], p[0], p[1]))
        }
        edges.sortBy { it[0] }

        val dsu = DSU(n)
        var totalCost = 0
        var edgesUsed = 0

        for (e in edges) {
            if (dsu.union(e[1], e[2])) {
                totalCost += e[0]
                edgesUsed++
                if (edgesUsed == n) {
                    break
                }
            }
        }

        return totalCost
    }
}
```

```swift
class DSU {
    private var parent: [Int]
    private var size: [Int]

    init(_ n: Int) {
        parent = Array(0...n)
        size = Array(repeating: 1, count: n + 1)
    }

    func find(_ x: Int) -> Int {
        var cur = x
        while parent[cur] != cur {
            parent[cur] = parent[parent[cur]]
            cur = parent[cur]
        }
        return cur
    }

    func union(_ a: Int, _ b: Int) -> Bool {
        var ra = find(a)
        var rb = find(b)
        if ra == rb {
            return false
        }
        if size[ra] < size[rb] {
            swap(&ra, &rb)
        }
        parent[rb] = ra
        size[ra] += size[rb]
        return true
    }
}

class Solution {
    func minCostToSupplyWater(_ n: Int, _ wells: [Int], _ pipes: [[Int]]) -> Int {
        var edges = [(Int, Int, Int)]()
        edges.reserveCapacity(n + pipes.count)
        for i in 0..<n {
            edges.append((wells[i], 0, i + 1))
        }
        for p in pipes {
            edges.append((p[2], p[0], p[1]))
        }
        edges.sort { $0.0 < $1.0 }

        let dsu = DSU(n)
        var totalCost = 0
        var edgesUsed = 0

        for (cost, a, b) in edges {
            if dsu.union(a, b) {
                totalCost += cost
                edgesUsed += 1
                if edgesUsed == n {
                    break
                }
            }
        }

        return totalCost
    }
}
```

```rust
struct DSU {
    parent: Vec<usize>,
    size: Vec<usize>,
}

impl DSU {
    fn new(n: usize) -> Self {
        Self {
            parent: (0..=n).collect(),
            size: vec![1; n + 1],
        }
    }

    fn find(&mut self, mut x: usize) -> usize {
        while self.parent[x] != x {
            self.parent[x] = self.parent[self.parent[x]];
            x = self.parent[x];
        }
        x
    }

    fn union(&mut self, a: usize, b: usize) -> bool {
        let mut ra = self.find(a);
        let mut rb = self.find(b);
        if ra == rb {
            return false;
        }
        if self.size[ra] < self.size[rb] {
            std::mem::swap(&mut ra, &mut rb);
        }
        self.parent[rb] = ra;
        self.size[ra] += self.size[rb];
        true
    }
}

impl Solution {
    pub fn min_cost_to_supply_water(n: i32, wells: Vec<i32>, pipes: Vec<Vec<i32>>) -> i32 {
        let n = n as usize;
        let mut edges = Vec::with_capacity(n + pipes.len());
        for (i, &cost) in wells.iter().enumerate() {
            edges.push((cost, 0, i + 1));
        }
        for p in pipes {
            edges.push((p[2], p[0] as usize, p[1] as usize));
        }
        edges.sort_unstable();

        let mut dsu = DSU::new(n);
        let mut total_cost = 0;
        let mut edges_used = 0;

        for (cost, a, b) in edges {
            if dsu.union(a, b) {
                total_cost += cost;
                edges_used += 1;
                if edges_used == n {
                    break;
                }
            }
        }

        total_cost
    }
}
```

```typescript
class DSU {
    private parent: number[];
    private size: number[];

    constructor(n: number) {
        this.parent = Array.from({ length: n + 1 }, (_, i) => i);
        this.size = Array(n + 1).fill(1);
    }

    /**
     * @param {number} x
     * @return {number}
     */
    find(x: number): number {
        while (this.parent[x] !== x) {
            this.parent[x] = this.parent[this.parent[x]];
            x = this.parent[x];
        }
        return x;
    }

    /**
     * @param {number} a
     * @param {number} b
     * @return {boolean}
     */
    union(a: number, b: number): boolean {
        let ra = this.find(a);
        let rb = this.find(b);
        if (ra === rb) {
            return false;
        }
        if (this.size[ra] < this.size[rb]) {
            [ra, rb] = [rb, ra];
        }
        this.parent[rb] = ra;
        this.size[ra] += this.size[rb];
        return true;
    }
}

class Solution {
    /**
     * @param {number} n
     * @param {number[]} wells
     * @param {number[][]} pipes
     * @return {number}
     */
    minCostToSupplyWater(n: number, wells: number[], pipes: number[][]): number {
        const edges: [number, number, number][] = [];
        for (let i = 0; i < n; i++) {
            edges.push([wells[i], 0, i + 1]);
        }
        for (const [a, b, cost] of pipes) {
            edges.push([cost, a, b]);
        }
        edges.sort((a, b) => a[0] - b[0]);

        const dsu = new DSU(n);
        let totalCost = 0;
        let edgesUsed = 0;

        for (const [cost, a, b] of edges) {
            if (dsu.union(a, b)) {
                totalCost += cost;
                edgesUsed++;
                if (edgesUsed === n) {
                    break;
                }
            }
        }

        return totalCost;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + m) \log(n + m))$
- Space complexity: $O(n + m)$

> Where $n$ is the number of houses and $m$ is the number of pipes.

---

## Common Pitfalls

### Assuming Only One Well Should Be Built

Building a single cheapest well and connecting all houses with pipes fails when pipes are expensive or when the pipe graph is disconnected. Using a virtual node `0` naturally allows the MST to select multiple wells whenever building another well is cheaper than laying a pipe.

### Off-by-One Indexing Between Houses and `wells`

Houses are 1-indexed (`1..n`) in `pipes`, while `wells` is 0-indexed (`wells[i - 1]` is the well cost for house `i`). Connecting virtual node `0` to house `i` instead of `i + 1` (or forgetting to allocate `n + 1` entries in `adj`/`parent`) causes mismatched costs or out-of-bounds access.

### Not Handling Parallel Pipes Between the Same Pair

The problem allows multiple pipes with different costs between the same pair of houses. Both Prim's algorithm (with a visited check on pop) and Kruskal's algorithm (with Union-Find cycle checks) handle parallel edges automatically without needing a deduplication pass.
