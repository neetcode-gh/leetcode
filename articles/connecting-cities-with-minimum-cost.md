## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Minimum Spanning Tree (MST)** - Connecting all vertices of an undirected weighted graph with the smallest total edge weight
- **Priority Queue / Min-Heap** - Repeatedly extracting the lowest-cost frontier edge in Prim's algorithm
- **Union-Find (Disjoint Set Union)** - Tracking connected components and preventing cycles in Kruskal's algorithm

---

## 1. Prim's Algorithm (Min-Heap)

### Intuition

We want to connect all `n` cities into a single connected component with the minimum total cost, which is the classic Minimum Spanning Tree (MST) problem. Prim's algorithm grows the MST one city at a time starting from an arbitrary city (such as city `1`). At every step, it greedily picks the cheapest edge that connects an already-visited city to an unvisited city using a min-heap. If all `n` cities are visited, the accumulated edge weights give the minimum cost; otherwise, the graph is disconnected and we return `-1`.

### Algorithm

1. Build an undirected adjacency list from `connections`, storing `(neighbor, cost)` pairs for each city `1` through `n`.
2. Initialize a `visited` array of size `n + 1`, a min-heap starting with `(0, 1)` (cost `0` to start at city `1`), `totalCost = 0`, and `visitedCount = 0`.
3. While the heap is non-empty and `visitedCount < n`:
   - Pop the entry `(cost, u)` with the smallest `cost`.
   - If `u` is already visited, skip it.
   - Mark `u` as visited, add `cost` to `totalCost`, and increment `visitedCount`.
   - For every neighbor `(v, w)` of `u`, if `v` is not visited, push `(w, v)` into the min-heap.
4. Return `totalCost` if `visitedCount == n`, otherwise return `-1`.

::tabs-start

```python
import heapq


class Solution:
    def minimumCost(self, n: int, connections: List[List[int]]) -> int:
        adj = [[] for _ in range(n + 1)]
        for u, v, cost in connections:
            adj[u].append((v, cost))
            adj[v].append((u, cost))

        visited = [False] * (n + 1)
        min_heap = [(0, 1)]
        total_cost = 0
        visited_count = 0

        while min_heap and visited_count < n:
            cost, u = heapq.heappop(min_heap)
            if visited[u]:
                continue
            visited[u] = True
            total_cost += cost
            visited_count += 1
            for v, w in adj[u]:
                if not visited[v]:
                    heapq.heappush(min_heap, (w, v))

        return total_cost if visited_count == n else -1
```

```java
class Solution {
    public int minimumCost(int n, int[][] connections) {
        List<int[]>[] adj = new ArrayList[n + 1];
        for (int i = 1; i <= n; i++) {
            adj[i] = new ArrayList<>();
        }
        for (int[] conn : connections) {
            adj[conn[0]].add(new int[] { conn[1], conn[2] });
            adj[conn[1]].add(new int[] { conn[0], conn[2] });
        }

        boolean[] visited = new boolean[n + 1];
        PriorityQueue<int[]> minHeap = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0]));
        minHeap.offer(new int[] { 0, 1 });
        int totalCost = 0;
        int visitedCount = 0;

        while (!minHeap.isEmpty() && visitedCount < n) {
            int[] curr = minHeap.poll();
            int cost = curr[0], u = curr[1];
            if (visited[u]) continue;
            visited[u] = true;
            totalCost += cost;
            visitedCount++;

            for (int[] edge : adj[u]) {
                if (!visited[edge[0]]) {
                    minHeap.offer(new int[] { edge[1], edge[0] });
                }
            }
        }

        return visitedCount == n ? totalCost : -1;
    }
}
```

```cpp
class Solution {
public:
    int minimumCost(int n, vector<vector<int>>& connections) {
        vector<vector<pair<int, int>>> adj(n + 1);
        for (const auto& conn : connections) {
            adj[conn[0]].push_back({conn[1], conn[2]});
            adj[conn[1]].push_back({conn[0], conn[2]});
        }

        vector<bool> visited(n + 1, false);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
        minHeap.push({0, 1});
        int totalCost = 0;
        int visitedCount = 0;

        while (!minHeap.empty() && visitedCount < n) {
            auto [cost, u] = minHeap.top();
            minHeap.pop();
            if (visited[u]) continue;
            visited[u] = true;
            totalCost += cost;
            visitedCount++;

            for (const auto& [v, w] : adj[u]) {
                if (!visited[v]) {
                    minHeap.push({w, v});
                }
            }
        }

        return visitedCount == n ? totalCost : -1;
    }
};
```

```javascript
class MinHeap {
    constructor() {
        this.heap = [];
    }

    push(item) {
        this.heap.push(item);
        let i = this.heap.length - 1;
        while (i > 0) {
            const p = (i - 1) >> 1;
            if (this.heap[p][0] <= this.heap[i][0]) break;
            [this.heap[p], this.heap[i]] = [this.heap[i], this.heap[p]];
            i = p;
        }
    }

    pop() {
        const top = this.heap[0];
        const last = this.heap.pop();
        if (this.heap.length > 0) {
            this.heap[0] = last;
            let i = 0;
            const len = this.heap.length;
            while (true) {
                let smallest = i;
                const l = 2 * i + 1;
                const r = 2 * i + 2;
                if (l < len && this.heap[l][0] < this.heap[smallest][0]) smallest = l;
                if (r < len && this.heap[r][0] < this.heap[smallest][0]) smallest = r;
                if (smallest === i) break;
                [this.heap[i], this.heap[smallest]] = [this.heap[smallest], this.heap[i]];
                i = smallest;
            }
        }
        return top;
    }

    get size() {
        return this.heap.length;
    }
}

class Solution {
    /**
     * @param {number} n
     * @param {number[][]} connections
     * @return {number}
     */
    minimumCost(n, connections) {
        const adj = Array.from({ length: n + 1 }, () => []);
        for (const [u, v, cost] of connections) {
            adj[u].push([v, cost]);
            adj[v].push([u, cost]);
        }

        const visited = new Uint8Array(n + 1);
        const minHeap = new MinHeap();
        minHeap.push([0, 1]);
        let totalCost = 0;
        let visitedCount = 0;

        while (minHeap.size > 0 && visitedCount < n) {
            const [cost, u] = minHeap.pop();
            if (visited[u]) continue;
            visited[u] = 1;
            totalCost += cost;
            visitedCount++;

            for (const [v, w] of adj[u]) {
                if (!visited[v]) {
                    minHeap.push([w, v]);
                }
            }
        }

        return visitedCount === n ? totalCost : -1;
    }
}
```

```csharp
public class Solution {
    public int MinimumCost(int n, int[][] connections) {
        List<(int node, int cost)>[] adj = new List<(int, int)>[n + 1];
        for (int i = 1; i <= n; i++) {
            adj[i] = new List<(int, int)>();
        }
        foreach (int[] conn in connections) {
            adj[conn[0]].Add((conn[1], conn[2]));
            adj[conn[1]].Add((conn[0], conn[2]));
        }

        bool[] visited = new bool[n + 1];
        var minHeap = new PriorityQueue<int, int>();
        minHeap.Enqueue(1, 0);
        int totalCost = 0;
        int visitedCount = 0;

        while (minHeap.TryDequeue(out int u, out int cost) && visitedCount < n) {
            if (visited[u]) continue;
            visited[u] = true;
            totalCost += cost;
            visitedCount++;

            foreach (var (v, w) in adj[u]) {
                if (!visited[v]) {
                    minHeap.Enqueue(v, w);
                }
            }
        }

        return visitedCount == n ? totalCost : -1;
    }
}
```

```go
type cityHeap [][2]int

func (h *cityHeap) push(item [2]int) {
    *h = append(*h, item)
    i := len(*h) - 1
    for i > 0 {
        p := (i - 1) / 2
        if (*h)[p][0] <= (*h)[i][0] {
            break
        }
        (*h)[p], (*h)[i] = (*h)[i], (*h)[p]
        i = p
    }
}

func (h *cityHeap) pop() [2]int {
    top := (*h)[0]
    last := (*h)[len(*h)-1]
    *h = (*h)[:len(*h)-1]
    if len(*h) > 0 {
        (*h)[0] = last
        i, n := 0, len(*h)
        for {
            smallest := i
            l, r := 2*i+1, 2*i+2
            if l < n && (*h)[l][0] < (*h)[smallest][0] {
                smallest = l
            }
            if r < n && (*h)[r][0] < (*h)[smallest][0] {
                smallest = r
            }
            if smallest == i {
                break
            }
            (*h)[i], (*h)[smallest] = (*h)[smallest], (*h)[i]
            i = smallest
        }
    }
    return top
}

func minimumCost(n int, connections [][]int) int {
    adj := make([][][2]int, n+1)
    for _, conn := range connections {
        u, v, cost := conn[0], conn[1], conn[2]
        adj[u] = append(adj[u], [2]int{v, cost})
        adj[v] = append(adj[v], [2]int{u, cost})
    }

    visited := make([]bool, n+1)
    minHeap := &cityHeap{}
    minHeap.push([2]int{0, 1})
    totalCost := 0
    visitedCount := 0

    for len(*minHeap) > 0 && visitedCount < n {
        curr := minHeap.pop()
        cost, u := curr[0], curr[1]
        if visited[u] {
            continue
        }
        visited[u] = true
        totalCost += cost
        visitedCount++

        for _, edge := range adj[u] {
            if !visited[edge[0]] {
                minHeap.push([2]int{edge[1], edge[0]})
            }
        }
    }

    if visitedCount == n {
        return totalCost
    }
    return -1
}
```

```kotlin
class Solution {
    fun minimumCost(n: Int, connections: Array<IntArray>): Int {
        val adj = Array(n + 1) { ArrayList<IntArray>() }
        for (conn in connections) {
            adj[conn[0]].add(intArrayOf(conn[1], conn[2]))
            adj[conn[1]].add(intArrayOf(conn[0], conn[2]))
        }

        val visited = BooleanArray(n + 1)
        val minHeap = java.util.PriorityQueue<IntArray>(compareBy { it[0] })
        minHeap.offer(intArrayOf(0, 1))
        var totalCost = 0
        var visitedCount = 0

        while (minHeap.isNotEmpty() && visitedCount < n) {
            val curr = minHeap.poll()
            val cost = curr[0]
            val u = curr[1]
            if (visited[u]) continue
            visited[u] = true
            totalCost += cost
            visitedCount++

            for (edge in adj[u]) {
                if (!visited[edge[0]]) {
                    minHeap.offer(intArrayOf(edge[1], edge[0]))
                }
            }
        }

        return if (visitedCount == n) totalCost else -1
    }
}
```

```swift
class Solution {
    private struct MinHeap {
        private var heap: [(Int, Int)] = []

        var isEmpty: Bool { heap.isEmpty }

        mutating func push(_ item: (Int, Int)) {
            heap.append(item)
            var i = heap.count - 1
            while i > 0 {
                let p = (i - 1) / 2
                if heap[p].0 <= heap[i].0 { break }
                heap.swapAt(p, i)
                i = p
            }
        }

        mutating func pop() -> (Int, Int) {
            let top = heap[0]
            let last = heap.removeLast()
            if !heap.isEmpty {
                heap[0] = last
                var i = 0
                let count = heap.count
                while true {
                    var smallest = i
                    let l = 2 * i + 1
                    let r = 2 * i + 2
                    if l < count && heap[l].0 < heap[smallest].0 { smallest = l }
                    if r < count && heap[r].0 < heap[smallest].0 { smallest = r }
                    if smallest == i { break }
                    heap.swapAt(i, smallest)
                    i = smallest
                }
            }
            return top
        }
    }

    func minimumCost(_ n: Int, _ connections: [[Int]]) -> Int {
        var adj = Array(repeating: [(Int, Int)](), count: n + 1)
        for conn in connections {
            adj[conn[0]].append((conn[1], conn[2]))
            adj[conn[1]].append((conn[0], conn[2]))
        }

        var visited = Array(repeating: false, count: n + 1)
        var minHeap = MinHeap()
        minHeap.push((0, 1))
        var totalCost = 0
        var visitedCount = 0

        while !minHeap.isEmpty && visitedCount < n {
            let (cost, u) = minHeap.pop()
            if visited[u] { continue }
            visited[u] = true
            totalCost += cost
            visitedCount += 1

            for (v, w) in adj[u] {
                if !visited[v] {
                    minHeap.push((w, v))
                }
            }
        }

        return visitedCount == n ? totalCost : -1
    }
}
```

```rust
impl Solution {
    pub fn minimum_cost(n: i32, connections: Vec<Vec<i32>>) -> i32 {
        let n = n as usize;
        let mut adj = vec![vec![]; n + 1];
        for conn in connections {
            let u = conn[0] as usize;
            let v = conn[1] as usize;
            let cost = conn[2];
            adj[u].push((v, cost));
            adj[v].push((u, cost));
        }

        let mut visited = vec![false; n + 1];
        let mut min_heap = BinaryHeap::new();
        min_heap.push(std::cmp::Reverse((0, 1usize)));
        let mut total_cost = 0;
        let mut visited_count = 0;

        while let Some(std::cmp::Reverse((cost, u))) = min_heap.pop() {
            if visited_count == n {
                break;
            }
            if visited[u] {
                continue;
            }
            visited[u] = true;
            total_cost += cost;
            visited_count += 1;

            for &(v, w) in &adj[u] {
                if !visited[v] {
                    min_heap.push(std::cmp::Reverse((w, v)));
                }
            }
        }

        if visited_count == n { total_cost } else { -1 }
    }
}
```

```typescript
class MinHeap {
    private heap: [number, number][] = [];

    push(item: [number, number]): void {
        this.heap.push(item);
        let i = this.heap.length - 1;
        while (i > 0) {
            const p = (i - 1) >> 1;
            if (this.heap[p][0] <= this.heap[i][0]) break;
            [this.heap[p], this.heap[i]] = [this.heap[i], this.heap[p]];
            i = p;
        }
    }

    pop(): [number, number] {
        const top = this.heap[0];
        const last = this.heap.pop()!;
        if (this.heap.length > 0) {
            this.heap[0] = last;
            let i = 0;
            const len = this.heap.length;
            while (true) {
                let smallest = i;
                const l = 2 * i + 1;
                const r = 2 * i + 2;
                if (l < len && this.heap[l][0] < this.heap[smallest][0]) smallest = l;
                if (r < len && this.heap[r][0] < this.heap[smallest][0]) smallest = r;
                if (smallest === i) break;
                [this.heap[i], this.heap[smallest]] = [this.heap[smallest], this.heap[i]];
                i = smallest;
            }
        }
        return top;
    }

    get size(): number {
        return this.heap.length;
    }
}

class Solution {
    /**
     * @param {number} n
     * @param {number[][]} connections
     * @return {number}
     */
    minimumCost(n: number, connections: number[][]): number {
        const adj: [number, number][][] = Array.from({ length: n + 1 }, () => []);
        for (const [u, v, cost] of connections) {
            adj[u].push([v, cost]);
            adj[v].push([u, cost]);
        }

        const visited = new Uint8Array(n + 1);
        const minHeap = new MinHeap();
        minHeap.push([0, 1]);
        let totalCost = 0;
        let visitedCount = 0;

        while (minHeap.size > 0 && visitedCount < n) {
            const [cost, u] = minHeap.pop();
            if (visited[u]) continue;
            visited[u] = 1;
            totalCost += cost;
            visitedCount++;

            for (const [v, w] of adj[u]) {
                if (!visited[v]) {
                    minHeap.push([w, v]);
                }
            }
        }

        return visitedCount === n ? totalCost : -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + m) \log m)$
- Space complexity: $O(n + m)$

> Where $n$ is the number of cities and $m$ is the number of connections.

---

## 2. Kruskal's Algorithm (Union-Find)

### Intuition

Instead of growing a single tree from a starting city, Kruskal's algorithm considers all offered connections in increasing order of cost. For each connection, if its two cities belong to different connected components, adding that edge reduces the number of components by one without creating a cycle. Using a Disjoint Set Union (Union-Find) data structure with path compression and union by size lets us check and merge components in nearly constant amortized time. Since a spanning tree on `n` vertices requires exactly `n - 1` edges, we can stop as soon as we have accepted `n - 1` edges.

### Algorithm

1. If `n == 1`, return `0`.
2. Copy or extract all connections and sort them in ascending order of `cost`.
3. Initialize a Disjoint Set Union (DSU) structure for cities `1` through `n`, along with `totalCost = 0` and `edgesUsed = 0`.
4. Iterate through the sorted connections `(u, v, cost)`:
   - Attempt to union `u` and `v`.
   - If they were in separate components, add `cost` to `totalCost` and increment `edgesUsed`.
   - If `edgesUsed == n - 1`, stop early and return `totalCost`.
5. If the loop finishes with fewer than `n - 1` edges used, return `-1`.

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

    def union(self, u: int, v: int) -> bool:
        pu, pv = self.find(u), self.find(v)
        if pu == pv:
            return False
        if self.size[pu] < self.size[pv]:
            pu, pv = pv, pu
        self.parent[pv] = pu
        self.size[pu] += self.size[pv]
        return True


class Solution:
    def minimumCost(self, n: int, connections: List[List[int]]) -> int:
        if n == 1:
            return 0

        edges = sorted(connections, key=lambda x: x[2])
        dsu = DSU(n)
        total_cost = 0
        edges_used = 0

        for u, v, cost in edges:
            if dsu.union(u, v):
                total_cost += cost
                edges_used += 1
                if edges_used == n - 1:
                    return total_cost

        return -1
```

```java
class Solution {
    private static class DSU {
        int[] parent;
        int[] size;

        DSU(int n) {
            parent = new int[n + 1];
            size = new int[n + 1];
            for (int i = 0; i <= n; i++) {
                parent[i] = i;
                size[i] = 1;
            }
        }

        int find(int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        }

        boolean union(int u, int v) {
            int pu = find(u), pv = find(v);
            if (pu == pv) return false;
            if (size[pu] < size[pv]) {
                int tmp = pu;
                pu = pv;
                pv = tmp;
            }
            parent[pv] = pu;
            size[pu] += size[pv];
            return true;
        }
    }

    public int minimumCost(int n, int[][] connections) {
        if (n == 1) return 0;

        int[][] edges = connections.clone();
        Arrays.sort(edges, (a, b) -> Integer.compare(a[2], b[2]));

        DSU dsu = new DSU(n);
        int totalCost = 0;
        int edgesUsed = 0;

        for (int[] edge : edges) {
            if (dsu.union(edge[0], edge[1])) {
                totalCost += edge[2];
                edgesUsed++;
                if (edgesUsed == n - 1) {
                    return totalCost;
                }
            }
        }

        return -1;
    }
}
```

```cpp
class Solution {
    struct DSU {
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

        bool unite(int u, int v) {
            int pu = find(u), pv = find(v);
            if (pu == pv) return false;
            if (size[pu] < size[pv]) swap(pu, pv);
            parent[pv] = pu;
            size[pu] += size[pv];
            return true;
        }
    };

public:
    int minimumCost(int n, vector<vector<int>>& connections) {
        if (n == 1) return 0;

        vector<array<int, 3>> edges;
        edges.reserve(connections.size());
        for (const auto& c : connections) {
            edges.push_back({c[2], c[0], c[1]});
        }
        sort(edges.begin(), edges.end());

        DSU dsu(n);
        int totalCost = 0;
        int edgesUsed = 0;

        for (const auto& [cost, u, v] : edges) {
            if (dsu.unite(u, v)) {
                totalCost += cost;
                edgesUsed++;
                if (edgesUsed == n - 1) {
                    return totalCost;
                }
            }
        }

        return -1;
    }
};
```

```javascript
class DSU {
    constructor(n) {
        this.parent = Array.from({ length: n + 1 }, (_, i) => i);
        this.size = Array(n + 1).fill(1);
    }

    find(x) {
        while (this.parent[x] !== x) {
            this.parent[x] = this.parent[this.parent[x]];
            x = this.parent[x];
        }
        return x;
    }

    union(u, v) {
        let pu = this.find(u);
        let pv = this.find(v);
        if (pu === pv) return false;
        if (this.size[pu] < this.size[pv]) [pu, pv] = [pv, pu];
        this.parent[pv] = pu;
        this.size[pu] += this.size[pv];
        return true;
    }
}

class Solution {
    /**
     * @param {number} n
     * @param {number[][]} connections
     * @return {number}
     */
    minimumCost(n, connections) {
        if (n === 1) return 0;

        const edges = [...connections].sort((a, b) => a[2] - b[2]);
        const dsu = new DSU(n);
        let totalCost = 0;
        let edgesUsed = 0;

        for (const [u, v, cost] of edges) {
            if (dsu.union(u, v)) {
                totalCost += cost;
                edgesUsed++;
                if (edgesUsed === n - 1) {
                    return totalCost;
                }
            }
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    private class DSU {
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

        public bool Union(int u, int v) {
            int pu = Find(u), pv = Find(v);
            if (pu == pv) return false;
            if (size[pu] < size[pv]) {
                int tmp = pu;
                pu = pv;
                pv = tmp;
            }
            parent[pv] = pu;
            size[pu] += size[pv];
            return true;
        }
    }

    public int MinimumCost(int n, int[][] connections) {
        if (n == 1) return 0;

        int[][] edges = (int[][])connections.Clone();
        Array.Sort(edges, (a, b) => a[2].CompareTo(b[2]));

        var dsu = new DSU(n);
        int totalCost = 0;
        int edgesUsed = 0;

        foreach (int[] edge in edges) {
            if (dsu.Union(edge[0], edge[1])) {
                totalCost += edge[2];
                edgesUsed++;
                if (edgesUsed == n - 1) {
                    return totalCost;
                }
            }
        }

        return -1;
    }
}
```

```go
type DSU struct {
    parent []int
    size   []int
}

func newDSU(n int) *DSU {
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

func (d *DSU) union(u, v int) bool {
    pu, pv := d.find(u), d.find(v)
    if pu == pv {
        return false
    }
    if d.size[pu] < d.size[pv] {
        pu, pv = pv, pu
    }
    d.parent[pv] = pu
    d.size[pu] += d.size[pv]
    return true
}

func minimumCost(n int, connections [][]int) int {
    if n == 1 {
        return 0
    }

    edges := make([][3]int, len(connections))
    for i, c := range connections {
        edges[i] = [3]int{c[2], c[0], c[1]}
    }
    sort.Slice(edges, func(i, j int) bool {
        return edges[i][0] < edges[j][0]
    })

    dsu := newDSU(n)
    totalCost := 0
    edgesUsed := 0

    for _, edge := range edges {
        if dsu.union(edge[1], edge[2]) {
            totalCost += edge[0]
            edgesUsed++
            if edgesUsed == n-1 {
                return totalCost
            }
        }
    }

    return -1
}
```

```kotlin
class Solution {
    private class DSU(n: Int) {
        val parent = IntArray(n + 1) { it }
        val size = IntArray(n + 1) { 1 }

        fun find(x: Int): Int {
            var cur = x
            while (parent[cur] != cur) {
                parent[cur] = parent[parent[cur]]
                cur = parent[cur]
            }
            return cur
        }

        fun union(u: Int, v: Int): Boolean {
            var pu = find(u)
            var pv = find(v)
            if (pu == pv) return false
            if (size[pu] < size[pv]) {
                val tmp = pu
                pu = pv
                pv = tmp
            }
            parent[pv] = pu
            size[pu] += size[pv]
            return true
        }
    }

    fun minimumCost(n: Int, connections: Array<IntArray>): Int {
        if (n == 1) return 0

        val edges = connections.sortedBy { it[2] }
        val dsu = DSU(n)
        var totalCost = 0
        var edgesUsed = 0

        for (edge in edges) {
            if (dsu.union(edge[0], edge[1])) {
                totalCost += edge[2]
                edgesUsed++
                if (edgesUsed == n - 1) {
                    return totalCost
                }
            }
        }

        return -1
    }
}
```

```swift
class Solution {
    private class DSU {
        var parent: [Int]
        var size: [Int]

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

        func union(_ u: Int, _ v: Int) -> Bool {
            var pu = find(u)
            var pv = find(v)
            if pu == pv { return false }
            if size[pu] < size[pv] {
                swap(&pu, &pv)
            }
            parent[pv] = pu
            size[pu] += size[pv]
            return true
        }
    }

    func minimumCost(_ n: Int, _ connections: [[Int]]) -> Int {
        if n == 1 { return 0 }

        let edges = connections.sorted { $0[2] < $1[2] }
        let dsu = DSU(n)
        var totalCost = 0
        var edgesUsed = 0

        for edge in edges {
            if dsu.union(edge[0], edge[1]) {
                totalCost += edge[2]
                edgesUsed += 1
                if edgesUsed == n - 1 {
                    return totalCost
                }
            }
        }

        return -1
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

    fn union(&mut self, u: usize, v: usize) -> bool {
        let mut pu = self.find(u);
        let mut pv = self.find(v);
        if pu == pv {
            return false;
        }
        if self.size[pu] < self.size[pv] {
            std::mem::swap(&mut pu, &mut pv);
        }
        self.parent[pv] = pu;
        self.size[pu] += self.size[pv];
        true
    }
}

impl Solution {
    pub fn minimum_cost(n: i32, connections: Vec<Vec<i32>>) -> i32 {
        let n = n as usize;
        if n == 1 {
            return 0;
        }

        let mut edges: Vec<(i32, usize, usize)> = connections
            .into_iter()
            .map(|c| (c[2], c[0] as usize, c[1] as usize))
            .collect();
        edges.sort_unstable_by_key(|e| e.0);

        let mut dsu = DSU::new(n);
        let mut total_cost = 0;
        let mut edges_used = 0;

        for (cost, u, v) in edges {
            if dsu.union(u, v) {
                total_cost += cost;
                edges_used += 1;
                if edges_used == n - 1 {
                    return total_cost;
                }
            }
        }

        -1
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

    find(x: number): number {
        while (this.parent[x] !== x) {
            this.parent[x] = this.parent[this.parent[x]];
            x = this.parent[x];
        }
        return x;
    }

    union(u: number, v: number): boolean {
        let pu = this.find(u);
        let pv = this.find(v);
        if (pu === pv) return false;
        if (this.size[pu] < this.size[pv]) [pu, pv] = [pv, pu];
        this.parent[pv] = pu;
        this.size[pu] += this.size[pv];
        return true;
    }
}

class Solution {
    /**
     * @param {number} n
     * @param {number[][]} connections
     * @return {number}
     */
    minimumCost(n: number, connections: number[][]): number {
        if (n === 1) return 0;

        const edges = [...connections].sort((a, b) => a[2] - b[2]);
        const dsu = new DSU(n);
        let totalCost = 0;
        let edgesUsed = 0;

        for (const [u, v, cost] of edges) {
            if (dsu.union(u, v)) {
                totalCost += cost;
                edgesUsed++;
                if (edgesUsed === n - 1) {
                    return totalCost;
                }
            }
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \log m + n)$
- Space complexity: $O(n + m)$

> Where $n$ is the number of cities and $m$ is the number of connections. The Union-Find operations run in $O(m \cdot \alpha(n))$ time, where $\alpha$ is the inverse Ackermann function, which is dominated by sorting the $m$ edges.

---

## Common Pitfalls

### Forgetting to Verify Full Connectivity

Both Prim's and Kruskal's will happily build a minimum spanning forest if the cities are split into multiple disconnected components. Always confirm that `visitedCount == n` (Prim's) or `edgesUsed == n - 1` (Kruskal's) before returning the accumulated cost, and return `-1` otherwise.

### Mixing Up 1-Indexed City IDs

Cities are numbered from `1` to `n` rather than `0` to `n - 1`. Allocating arrays of length `n` without subtracting `1` from city IDs causes out-of-bounds errors, while allocating length `n + 1` makes the indexing direct and less error-prone.

### Overwriting Parallel Edges

Multiple connections with different costs can exist between the same pair of cities. If you store the graph in a map keyed by `(u, v)`, make sure to keep the minimum cost rather than overwriting, or simply store all edges in an adjacency list so Prim's min-heap naturally selects the cheapest one first.
