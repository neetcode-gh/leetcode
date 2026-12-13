## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Graph Representation** - Building weighted undirected adjacency lists
- **Dijkstra's Algorithm** - Computing shortest paths in graphs with non-negative edge weights using a min-heap (priority queue)
- **State-Space Graphs** - Extending shortest-path nodes to pairs `(city, discountsUsed)` to track resource constraints

---

## 1. Dijkstra's Algorithm (2D State Space)

### Intuition

Because every toll is non-negative, any shortest path from city `0` to city `n - 1` can be chosen to be a simple path with at most `n - 1` edges, so we never need more than `d = min(discounts, n - 1)` coupons.

We can model the problem as a shortest-path search over states `(city, used)`, where `used` is the number of discounts spent so far (`0 <= used <= d`). From a state `(u, used)` and an adjacent road `(u, v, toll)`, we have up to two transitions:

- Pay full toll: move to `(v, used)` with added cost `toll`.
- Spend one coupon (if `used < d`): move to `(v, used + 1)` with added cost `floor(toll / 2)`.

Running Dijkstra's algorithm on this expanded state graph pops states in non-decreasing order of total cost, so the first time city `n - 1` is popped from the min-heap gives the exact minimum toll.

### Algorithm

1. Cap `d = min(discounts, n - 1)` and build a weighted undirected adjacency list `graph` from `highways`.
2. Initialize a 2D array `dist[n][d + 1]` with infinity and set `dist[0][0] = 0`.
3. Push `(0, 0, 0)` (representing `(cost, city, used)`) into a min-heap ordered by `cost`.
4. While the min-heap is not empty:
   - Pop `(cost, u, used)`.
   - If `cost > dist[u][used]`, skip this stale entry.
   - If `u == n - 1`, return `cost`.
   - For each neighbor `(v, toll)` of `u`:
     - If `cost + toll < dist[v][used]`, update `dist[v][used]` and push `(cost + toll, v, used)`.
     - If `used < d` and `cost + floor(toll / 2) < dist[v][used + 1]`, update `dist[v][used + 1]` and push `(cost + floor(toll / 2), v, used + 1)`.
5. If the heap empties without reaching `n - 1`, return `-1`.

::tabs-start

```python
class Solution:
    def minimumCost(self, n: int, highways: List[List[int]], discounts: int) -> int:
        d = min(discounts, n - 1)
        graph = [[] for _ in range(n)]
        for a, b, toll in highways:
            graph[a].append((b, toll))
            graph[b].append((a, toll))

        INF = 10**18
        dist = [[INF] * (d + 1) for _ in range(n)]
        dist[0][0] = 0
        heap = [(0, 0, 0)]

        while heap:
            cost, u, used = heapq.heappop(heap)
            if cost > dist[u][used]:
                continue
            if u == n - 1:
                return cost

            for v, toll in graph[u]:
                if cost + toll < dist[v][used]:
                    dist[v][used] = cost + toll
                    heapq.heappush(heap, (cost + toll, v, used))
                if used < d and cost + toll // 2 < dist[v][used + 1]:
                    dist[v][used + 1] = cost + toll // 2
                    heapq.heappush(heap, (cost + toll // 2, v, used + 1))

        return -1
```

```java
class Solution {
    public int minimumCost(int n, int[][] highways, int discounts) {
        int d = Math.min(discounts, n - 1);
        List<int[]>[] graph = new ArrayList[n];
        for (int i = 0; i < n; i++) {
            graph[i] = new ArrayList<>();
        }
        for (int[] h : highways) {
            graph[h[0]].add(new int[] { h[1], h[2] });
            graph[h[1]].add(new int[] { h[0], h[2] });
        }

        int[][] dist = new int[n][d + 1];
        for (int[] row : dist) {
            Arrays.fill(row, Integer.MAX_VALUE);
        }
        dist[0][0] = 0;

        PriorityQueue<int[]> heap = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0]));
        heap.offer(new int[] { 0, 0, 0 });

        while (!heap.isEmpty()) {
            int[] curr = heap.poll();
            int cost = curr[0], u = curr[1], used = curr[2];
            if (cost > dist[u][used]) {
                continue;
            }
            if (u == n - 1) {
                return cost;
            }

            for (int[] edge : graph[u]) {
                int v = edge[0], toll = edge[1];
                if (cost + toll < dist[v][used]) {
                    dist[v][used] = cost + toll;
                    heap.offer(new int[] { dist[v][used], v, used });
                }
                if (used < d && cost + toll / 2 < dist[v][used + 1]) {
                    dist[v][used + 1] = cost + toll / 2;
                    heap.offer(new int[] { dist[v][used + 1], v, used + 1 });
                }
            }
        }

        return -1;
    }
}
```

```cpp
class Solution {
public:
    int minimumCost(int n, vector<vector<int>>& highways, int discounts) {
        int d = min(discounts, n - 1);
        vector<vector<pair<int, int>>> graph(n);
        for (const auto& h : highways) {
            graph[h[0]].push_back({h[1], h[2]});
            graph[h[1]].push_back({h[0], h[2]});
        }

        vector<vector<int>> dist(n, vector<int>(d + 1, INT_MAX));
        dist[0][0] = 0;

        using State = tuple<int, int, int>;
        priority_queue<State, vector<State>, greater<State>> heap;
        heap.push({0, 0, 0});

        while (!heap.empty()) {
            auto [cost, u, used] = heap.top();
            heap.pop();
            if (cost > dist[u][used]) {
                continue;
            }
            if (u == n - 1) {
                return cost;
            }

            for (const auto& [v, toll] : graph[u]) {
                if (cost + toll < dist[v][used]) {
                    dist[v][used] = cost + toll;
                    heap.push({dist[v][used], v, used});
                }
                if (used < d && cost + toll / 2 < dist[v][used + 1]) {
                    dist[v][used + 1] = cost + toll / 2;
                    heap.push({dist[v][used + 1], v, used + 1});
                }
            }
        }

        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} highways
     * @param {number} discounts
     * @return {number}
     */
    minimumCost(n, highways, discounts) {
        const d = Math.min(discounts, n - 1);
        const graph = Array.from({ length: n }, () => []);
        for (const [a, b, toll] of highways) {
            graph[a].push([b, toll]);
            graph[b].push([a, toll]);
        }

        const dist = Array.from({ length: n }, () =>
            new Array(d + 1).fill(Infinity),
        );
        dist[0][0] = 0;

        const heap = [];
        const push = (item) => {
            let i = heap.length;
            heap.push(item);
            while (i > 0) {
                const p = (i - 1) >> 1;
                if (heap[p][0] <= item[0]) break;
                heap[i] = heap[p];
                i = p;
            }
            heap[i] = item;
        };
        const pop = () => {
            const root = heap[0];
            const last = heap.pop();
            if (heap.length > 0) {
                let i = 0;
                while (2 * i + 1 < heap.length) {
                    let j = 2 * i + 1;
                    if (j + 1 < heap.length && heap[j + 1][0] < heap[j][0]) {
                        j++;
                    }
                    if (heap[j][0] >= last[0]) break;
                    heap[i] = heap[j];
                    i = j;
                }
                heap[i] = last;
            }
            return root;
        };

        push([0, 0, 0]);
        while (heap.length > 0) {
            const [cost, u, used] = pop();
            if (cost > dist[u][used]) {
                continue;
            }
            if (u === n - 1) {
                return cost;
            }

            for (const [v, toll] of graph[u]) {
                if (cost + toll < dist[v][used]) {
                    dist[v][used] = cost + toll;
                    push([dist[v][used], v, used]);
                }
                if (used < d) {
                    const nextCost = cost + (toll >> 1);
                    if (nextCost < dist[v][used + 1]) {
                        dist[v][used + 1] = nextCost;
                        push([nextCost, v, used + 1]);
                    }
                }
            }
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int MinimumCost(int n, int[][] highways, int discounts) {
        int d = Math.Min(discounts, n - 1);
        var graph = new List<int[]>[n];
        for (int i = 0; i < n; i++) {
            graph[i] = new List<int[]>();
        }
        foreach (var h in highways) {
            graph[h[0]].Add(new int[] { h[1], h[2] });
            graph[h[1]].Add(new int[] { h[0], h[2] });
        }

        int[,] dist = new int[n, d + 1];
        for (int i = 0; i < n; i++) {
            for (int k = 0; k <= d; k++) {
                dist[i, k] = int.MaxValue;
            }
        }
        dist[0, 0] = 0;

        var heap = new PriorityQueue<(int cost, int u, int used), int>();
        heap.Enqueue((0, 0, 0), 0);

        while (heap.Count > 0) {
            var (cost, u, used) = heap.Dequeue();
            if (cost > dist[u, used]) {
                continue;
            }
            if (u == n - 1) {
                return cost;
            }

            foreach (var edge in graph[u]) {
                int v = edge[0], toll = edge[1];
                if (cost + toll < dist[v, used]) {
                    dist[v, used] = cost + toll;
                    heap.Enqueue((dist[v, used], v, used), dist[v, used]);
                }
                if (used < d && cost + toll / 2 < dist[v, used + 1]) {
                    dist[v, used + 1] = cost + toll / 2;
                    heap.Enqueue((dist[v, used + 1], v, used + 1), dist[v, used + 1]);
                }
            }
        }

        return -1;
    }
}
```

```go
type stateHeap [][3]int

func (h stateHeap) Len() int           { return len(h) }
func (h stateHeap) Less(i, j int) bool { return h[i][0] < h[j][0] }
func (h stateHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *stateHeap) Push(x interface{}) {
    *h = append(*h, x.([3]int))
}
func (h *stateHeap) Pop() interface{} {
    old := *h
    x := old[len(old)-1]
    *h = old[:len(old)-1]
    return x
}

func minimumCost(n int, highways [][]int, discounts int) int {
    d := discounts
    if d > n-1 {
        d = n - 1
    }

    graph := make([][][2]int, n)
    for _, h := range highways {
        graph[h[0]] = append(graph[h[0]], [2]int{h[1], h[2]})
        graph[h[1]] = append(graph[h[1]], [2]int{h[0], h[2]})
    }

    const inf = math.MaxInt32
    dist := make([][]int, n)
    for i := range dist {
        dist[i] = make([]int, d+1)
        for k := range dist[i] {
            dist[i][k] = inf
        }
    }
    dist[0][0] = 0

    h := &stateHeap{{0, 0, 0}}
    heap.Init(h)

    for h.Len() > 0 {
        curr := heap.Pop(h).([3]int)
        cost, u, used := curr[0], curr[1], curr[2]
        if cost > dist[u][used] {
            continue
        }
        if u == n-1 {
            return cost
        }

        for _, edge := range graph[u] {
            v, toll := edge[0], edge[1]
            if cost+toll < dist[v][used] {
                dist[v][used] = cost + toll
                heap.Push(h, [3]int{dist[v][used], v, used})
            }
            if used < d && cost+toll/2 < dist[v][used+1] {
                dist[v][used+1] = cost + toll/2
                heap.Push(h, [3]int{dist[v][used+1], v, used + 1})
            }
        }
    }

    return -1
}
```

```kotlin
class Solution {
    fun minimumCost(n: Int, highways: Array<IntArray>, discounts: Int): Int {
        val d = minOf(discounts, n - 1)
        val graph = Array(n) { mutableListOf<IntArray>() }
        for (h in highways) {
            graph[h[0]].add(intArrayOf(h[1], h[2]))
            graph[h[1]].add(intArrayOf(h[0], h[2]))
        }

        val dist = Array(n) { IntArray(d + 1) { Int.MAX_VALUE } }
        dist[0][0] = 0

        val heap = PriorityQueue<IntArray>(compareBy { it[0] })
        heap.offer(intArrayOf(0, 0, 0))

        while (heap.isNotEmpty()) {
            val (cost, u, used) = heap.poll()
            if (cost > dist[u][used]) {
                continue
            }
            if (u == n - 1) {
                return cost
            }

            for (edge in graph[u]) {
                val v = edge[0]
                val toll = edge[1]
                if (cost + toll < dist[v][used]) {
                    dist[v][used] = cost + toll
                    heap.offer(intArrayOf(dist[v][used], v, used))
                }
                if (used < d && cost + toll / 2 < dist[v][used + 1]) {
                    dist[v][used + 1] = cost + toll / 2
                    heap.offer(intArrayOf(dist[v][used + 1], v, used + 1))
                }
            }
        }

        return -1
    }
}
```

```swift
class Solution {
    func minimumCost(_ n: Int, _ highways: [[Int]], _ discounts: Int) -> Int {
        let d = min(discounts, n - 1)
        var graph = Array(repeating: [(Int, Int)](), count: n)
        for h in highways {
            graph[h[0]].append((h[1], h[2]))
            graph[h[1]].append((h[0], h[2]))
        }

        var dist = Array(repeating: Array(repeating: Int.max, count: d + 1), count: n)
        dist[0][0] = 0

        var heap = [(Int, Int, Int)]()
        func push(_ item: (Int, Int, Int)) {
            var i = heap.count
            heap.append(item)
            while i > 0 {
                let p = (i - 1) / 2
                if heap[p].0 <= item.0 { break }
                heap[i] = heap[p]
                i = p
            }
            heap[i] = item
        }
        func pop() -> (Int, Int, Int) {
            let root = heap[0]
            let last = heap.removeLast()
            if !heap.isEmpty {
                var i = 0
                while 2 * i + 1 < heap.count {
                    var j = 2 * i + 1
                    if j + 1 < heap.count && heap[j + 1].0 < heap[j].0 {
                        j += 1
                    }
                    if heap[j].0 >= last.0 { break }
                    heap[i] = heap[j]
                    i = j
                }
                heap[i] = last
            }
            return root
        }

        push((0, 0, 0))
        while !heap.isEmpty {
            let (cost, u, used) = pop()
            if cost > dist[u][used] {
                continue
            }
            if u == n - 1 {
                return cost
            }

            for (v, toll) in graph[u] {
                if cost + toll < dist[v][used] {
                    dist[v][used] = cost + toll
                    push((dist[v][used], v, used))
                }
                if used < d && cost + toll / 2 < dist[v][used + 1] {
                    dist[v][used + 1] = cost + toll / 2
                    push((dist[v][used + 1], v, used + 1))
                }
            }
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn minimum_cost(n: i32, highways: Vec<Vec<i32>>, discounts: i32) -> i32 {
        let n = n as usize;
        let d = (discounts as usize).min(n - 1);
        let mut graph = vec![vec![]; n];
        for h in highways {
            let (a, b, toll) = (h[0] as usize, h[1] as usize, h[2]);
            graph[a].push((b, toll));
            graph[b].push((a, toll));
        }

        let mut dist = vec![vec![i32::MAX; d + 1]; n];
        dist[0][0] = 0;

        let mut heap = BinaryHeap::new();
        heap.push(Reverse((0, 0usize, 0usize)));

        while let Some(Reverse((cost, u, used))) = heap.pop() {
            if cost > dist[u][used] {
                continue;
            }
            if u == n - 1 {
                return cost;
            }

            for &(v, toll) in &graph[u] {
                if cost + toll < dist[v][used] {
                    dist[v][used] = cost + toll;
                    heap.push(Reverse((dist[v][used], v, used)));
                }
                if used < d && cost + toll / 2 < dist[v][used + 1] {
                    dist[v][used + 1] = cost + toll / 2;
                    heap.push(Reverse((dist[v][used + 1], v, used + 1)));
                }
            }
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} highways
     * @param {number} discounts
     * @return {number}
     */
    minimumCost(n: number, highways: number[][], discounts: number): number {
        const d = Math.min(discounts, n - 1);
        const graph: [number, number][][] = Array.from({ length: n }, () => []);
        for (const [a, b, toll] of highways) {
            graph[a].push([b, toll]);
            graph[b].push([a, toll]);
        }

        const dist: number[][] = Array.from({ length: n }, () =>
            new Array(d + 1).fill(Infinity),
        );
        dist[0][0] = 0;

        const heap: [number, number, number][] = [];
        const push = (item: [number, number, number]): void => {
            let i = heap.length;
            heap.push(item);
            while (i > 0) {
                const p = (i - 1) >> 1;
                if (heap[p][0] <= item[0]) break;
                heap[i] = heap[p];
                i = p;
            }
            heap[i] = item;
        };
        const pop = (): [number, number, number] => {
            const root = heap[0];
            const last = heap.pop()!;
            if (heap.length > 0) {
                let i = 0;
                while (2 * i + 1 < heap.length) {
                    let j = 2 * i + 1;
                    if (j + 1 < heap.length && heap[j + 1][0] < heap[j][0]) {
                        j++;
                    }
                    if (heap[j][0] >= last[0]) break;
                    heap[i] = heap[j];
                    i = j;
                }
                heap[i] = last;
            }
            return root;
        };

        push([0, 0, 0]);
        while (heap.length > 0) {
            const [cost, u, used] = pop();
            if (cost > dist[u][used]) {
                continue;
            }
            if (u === n - 1) {
                return cost;
            }

            for (const [v, toll] of graph[u]) {
                if (cost + toll < dist[v][used]) {
                    dist[v][used] = cost + toll;
                    push([dist[v][used], v, used]);
                }
                if (used < d) {
                    const nextCost = cost + (toll >> 1);
                    if (nextCost < dist[v][used + 1]) {
                        dist[v][used + 1] = nextCost;
                        push([nextCost, v, used + 1]);
                    }
                }
            }
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(E \cdot d \log(n \cdot d))$
- Space complexity: $O(n \cdot d + E)$

> Where $n$ is the number of cities, $E$ is the number of highways, and $d = \min(\text{discounts}, n - 1)$.

---

## 2. Dijkstra's Algorithm (Discount-Count Pruning)

### Intuition

Because Dijkstra's algorithm always pops states in non-decreasing order of `cost`, suppose we have already popped city `u` using `minUsed[u]` discounts at some cost `c1`. If we later pop city `u` again at cost `c2 >= c1` with `used >= minUsed[u]` discounts, that second path is strictly worse on both cost and remaining coupons, so exploring it can never yield a better answer.

A later arrival at `u` is only useful if it spent **strictly fewer** discounts (`used < minUsed[u]`), preserving coupons for downstream roads. Tracking only a 1D array `minUsed[n]` initialized to `d + 1` eliminates the entire 2D `dist` table and prunes dominated states before they are pushed or expanded.

### Algorithm

1. Cap `d = min(discounts, n - 1)` and build the weighted adjacency list `graph`.
2. Initialize `minUsed` of length `n` with `d + 1`, and push `(0, 0, 0)` into a min-heap ordered by `cost`.
3. While the heap is not empty:
   - Pop `(cost, u, used)`.
   - If `used >= minUsed[u]`, skip this dominated state.
   - Set `minUsed[u] = used`. If `u == n - 1`, return `cost`.
   - For each neighbor `(v, toll)` of `u`:
     - If `used < minUsed[v]`, push `(cost + toll, v, used)`.
     - If `used + 1 < minUsed[v]`, push `(cost + floor(toll / 2), v, used + 1)`.
4. Return `-1` if `n - 1` is never reached.

::tabs-start

```python
class Solution:
    def minimumCost(self, n: int, highways: List[List[int]], discounts: int) -> int:
        d = min(discounts, n - 1)
        graph = [[] for _ in range(n)]
        for a, b, toll in highways:
            graph[a].append((b, toll))
            graph[b].append((a, toll))

        min_used = [d + 1] * n
        heap = [(0, 0, 0)]

        while heap:
            cost, u, used = heapq.heappop(heap)
            if used >= min_used[u]:
                continue
            min_used[u] = used
            if u == n - 1:
                return cost

            for v, toll in graph[u]:
                if used < min_used[v]:
                    heapq.heappush(heap, (cost + toll, v, used))
                if used + 1 < min_used[v]:
                    heapq.heappush(heap, (cost + toll // 2, v, used + 1))

        return -1
```

```java
class Solution {
    public int minimumCost(int n, int[][] highways, int discounts) {
        int d = Math.min(discounts, n - 1);
        List<int[]>[] graph = new ArrayList[n];
        for (int i = 0; i < n; i++) {
            graph[i] = new ArrayList<>();
        }
        for (int[] h : highways) {
            graph[h[0]].add(new int[] { h[1], h[2] });
            graph[h[1]].add(new int[] { h[0], h[2] });
        }

        int[] minUsed = new int[n];
        Arrays.fill(minUsed, d + 1);

        PriorityQueue<int[]> heap = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0]));
        heap.offer(new int[] { 0, 0, 0 });

        while (!heap.isEmpty()) {
            int[] curr = heap.poll();
            int cost = curr[0], u = curr[1], used = curr[2];
            if (used >= minUsed[u]) {
                continue;
            }
            minUsed[u] = used;
            if (u == n - 1) {
                return cost;
            }

            for (int[] edge : graph[u]) {
                int v = edge[0], toll = edge[1];
                if (used < minUsed[v]) {
                    heap.offer(new int[] { cost + toll, v, used });
                }
                if (used + 1 < minUsed[v]) {
                    heap.offer(new int[] { cost + toll / 2, v, used + 1 });
                }
            }
        }

        return -1;
    }
}
```

```cpp
class Solution {
public:
    int minimumCost(int n, vector<vector<int>>& highways, int discounts) {
        int d = min(discounts, n - 1);
        vector<vector<pair<int, int>>> graph(n);
        for (const auto& h : highways) {
            graph[h[0]].push_back({h[1], h[2]});
            graph[h[1]].push_back({h[0], h[2]});
        }

        vector<int> minUsed(n, d + 1);
        using State = tuple<int, int, int>;
        priority_queue<State, vector<State>, greater<State>> heap;
        heap.push({0, 0, 0});

        while (!heap.empty()) {
            auto [cost, u, used] = heap.top();
            heap.pop();
            if (used >= minUsed[u]) {
                continue;
            }
            minUsed[u] = used;
            if (u == n - 1) {
                return cost;
            }

            for (const auto& [v, toll] : graph[u]) {
                if (used < minUsed[v]) {
                    heap.push({cost + toll, v, used});
                }
                if (used + 1 < minUsed[v]) {
                    heap.push({cost + toll / 2, v, used + 1});
                }
            }
        }

        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} highways
     * @param {number} discounts
     * @return {number}
     */
    minimumCost(n, highways, discounts) {
        const d = Math.min(discounts, n - 1);
        const graph = Array.from({ length: n }, () => []);
        for (const [a, b, toll] of highways) {
            graph[a].push([b, toll]);
            graph[b].push([a, toll]);
        }

        const minUsed = new Array(n).fill(d + 1);
        const heap = [];
        const push = (item) => {
            let i = heap.length;
            heap.push(item);
            while (i > 0) {
                const p = (i - 1) >> 1;
                if (heap[p][0] <= item[0]) break;
                heap[i] = heap[p];
                i = p;
            }
            heap[i] = item;
        };
        const pop = () => {
            const root = heap[0];
            const last = heap.pop();
            if (heap.length > 0) {
                let i = 0;
                while (2 * i + 1 < heap.length) {
                    let j = 2 * i + 1;
                    if (j + 1 < heap.length && heap[j + 1][0] < heap[j][0]) {
                        j++;
                    }
                    if (heap[j][0] >= last[0]) break;
                    heap[i] = heap[j];
                    i = j;
                }
                heap[i] = last;
            }
            return root;
        };

        push([0, 0, 0]);
        while (heap.length > 0) {
            const [cost, u, used] = pop();
            if (used >= minUsed[u]) {
                continue;
            }
            minUsed[u] = used;
            if (u === n - 1) {
                return cost;
            }

            for (const [v, toll] of graph[u]) {
                if (used < minUsed[v]) {
                    push([cost + toll, v, used]);
                }
                if (used + 1 < minUsed[v]) {
                    push([cost + (toll >> 1), v, used + 1]);
                }
            }
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int MinimumCost(int n, int[][] highways, int discounts) {
        int d = Math.Min(discounts, n - 1);
        var graph = new List<int[]>[n];
        for (int i = 0; i < n; i++) {
            graph[i] = new List<int[]>();
        }
        foreach (var h in highways) {
            graph[h[0]].Add(new int[] { h[1], h[2] });
            graph[h[1]].Add(new int[] { h[0], h[2] });
        }

        int[] minUsed = new int[n];
        Array.Fill(minUsed, d + 1);

        var heap = new PriorityQueue<(int cost, int u, int used), int>();
        heap.Enqueue((0, 0, 0), 0);

        while (heap.Count > 0) {
            var (cost, u, used) = heap.Dequeue();
            if (used >= minUsed[u]) {
                continue;
            }
            minUsed[u] = used;
            if (u == n - 1) {
                return cost;
            }

            foreach (var edge in graph[u]) {
                int v = edge[0], toll = edge[1];
                if (used < minUsed[v]) {
                    heap.Enqueue((cost + toll, v, used), cost + toll);
                }
                if (used + 1 < minUsed[v]) {
                    heap.Enqueue((cost + toll / 2, v, used + 1), cost + toll / 2);
                }
            }
        }

        return -1;
    }
}
```

```go
type prunedHeap [][3]int

func (h prunedHeap) Len() int           { return len(h) }
func (h prunedHeap) Less(i, j int) bool { return h[i][0] < h[j][0] }
func (h prunedHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *prunedHeap) Push(x interface{}) {
    *h = append(*h, x.([3]int))
}
func (h *prunedHeap) Pop() interface{} {
    old := *h
    x := old[len(old)-1]
    *h = old[:len(old)-1]
    return x
}

func minimumCost(n int, highways [][]int, discounts int) int {
    d := discounts
    if d > n-1 {
        d = n - 1
    }

    graph := make([][][2]int, n)
    for _, h := range highways {
        graph[h[0]] = append(graph[h[0]], [2]int{h[1], h[2]})
        graph[h[1]] = append(graph[h[1]], [2]int{h[0], h[2]})
    }

    minUsed := make([]int, n)
    for i := range minUsed {
        minUsed[i] = d + 1
    }

    h := &prunedHeap{{0, 0, 0}}
    heap.Init(h)

    for h.Len() > 0 {
        curr := heap.Pop(h).([3]int)
        cost, u, used := curr[0], curr[1], curr[2]
        if used >= minUsed[u] {
            continue
        }
        minUsed[u] = used
        if u == n-1 {
            return cost
        }

        for _, edge := range graph[u] {
            v, toll := edge[0], edge[1]
            if used < minUsed[v] {
                heap.Push(h, [3]int{cost + toll, v, used})
            }
            if used+1 < minUsed[v] {
                heap.Push(h, [3]int{cost + toll/2, v, used + 1})
            }
        }
    }

    return -1
}
```

```kotlin
class Solution {
    fun minimumCost(n: Int, highways: Array<IntArray>, discounts: Int): Int {
        val d = minOf(discounts, n - 1)
        val graph = Array(n) { mutableListOf<IntArray>() }
        for (h in highways) {
            graph[h[0]].add(intArrayOf(h[1], h[2]))
            graph[h[1]].add(intArrayOf(h[0], h[2]))
        }

        val minUsed = IntArray(n) { d + 1 }
        val heap = PriorityQueue<IntArray>(compareBy { it[0] })
        heap.offer(intArrayOf(0, 0, 0))

        while (heap.isNotEmpty()) {
            val (cost, u, used) = heap.poll()
            if (used >= minUsed[u]) {
                continue
            }
            minUsed[u] = used
            if (u == n - 1) {
                return cost
            }

            for (edge in graph[u]) {
                val v = edge[0]
                val toll = edge[1]
                if (used < minUsed[v]) {
                    heap.offer(intArrayOf(cost + toll, v, used))
                }
                if (used + 1 < minUsed[v]) {
                    heap.offer(intArrayOf(cost + toll / 2, v, used + 1))
                }
            }
        }

        return -1
    }
}
```

```swift
class Solution {
    func minimumCost(_ n: Int, _ highways: [[Int]], _ discounts: Int) -> Int {
        let d = min(discounts, n - 1)
        var graph = Array(repeating: [(Int, Int)](), count: n)
        for h in highways {
            graph[h[0]].append((h[1], h[2]))
            graph[h[1]].append((h[0], h[2]))
        }

        var minUsed = Array(repeating: d + 1, count: n)
        var heap = [(Int, Int, Int)]()
        func push(_ item: (Int, Int, Int)) {
            var i = heap.count
            heap.append(item)
            while i > 0 {
                let p = (i - 1) / 2
                if heap[p].0 <= item.0 { break }
                heap[i] = heap[p]
                i = p
            }
            heap[i] = item
        }
        func pop() -> (Int, Int, Int) {
            let root = heap[0]
            let last = heap.removeLast()
            if !heap.isEmpty {
                var i = 0
                while 2 * i + 1 < heap.count {
                    var j = 2 * i + 1
                    if j + 1 < heap.count && heap[j + 1].0 < heap[j].0 {
                        j += 1
                    }
                    if heap[j].0 >= last.0 { break }
                    heap[i] = heap[j]
                    i = j
                }
                heap[i] = last
            }
            return root
        }

        push((0, 0, 0))
        while !heap.isEmpty {
            let (cost, u, used) = pop()
            if used >= minUsed[u] {
                continue
            }
            minUsed[u] = used
            if u == n - 1 {
                return cost
            }

            for (v, toll) in graph[u] {
                if used < minUsed[v] {
                    push((cost + toll, v, used))
                }
                if used + 1 < minUsed[v] {
                    push((cost + toll / 2, v, used + 1))
                }
            }
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn minimum_cost(n: i32, highways: Vec<Vec<i32>>, discounts: i32) -> i32 {
        let n = n as usize;
        let d = (discounts as usize).min(n - 1);
        let mut graph = vec![vec![]; n];
        for h in highways {
            let (a, b, toll) = (h[0] as usize, h[1] as usize, h[2]);
            graph[a].push((b, toll));
            graph[b].push((a, toll));
        }

        let mut min_used = vec![d + 1; n];
        let mut heap = BinaryHeap::new();
        heap.push(Reverse((0, 0usize, 0usize)));

        while let Some(Reverse((cost, u, used))) = heap.pop() {
            if used >= min_used[u] {
                continue;
            }
            min_used[u] = used;
            if u == n - 1 {
                return cost;
            }

            for &(v, toll) in &graph[u] {
                if used < min_used[v] {
                    heap.push(Reverse((cost + toll, v, used)));
                }
                if used + 1 < min_used[v] {
                    heap.push(Reverse((cost + toll / 2, v, used + 1)));
                }
            }
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} highways
     * @param {number} discounts
     * @return {number}
     */
    minimumCost(n: number, highways: number[][], discounts: number): number {
        const d = Math.min(discounts, n - 1);
        const graph: [number, number][][] = Array.from({ length: n }, () => []);
        for (const [a, b, toll] of highways) {
            graph[a].push([b, toll]);
            graph[b].push([a, toll]);
        }

        const minUsed: number[] = new Array(n).fill(d + 1);
        const heap: [number, number, number][] = [];
        const push = (item: [number, number, number]): void => {
            let i = heap.length;
            heap.push(item);
            while (i > 0) {
                const p = (i - 1) >> 1;
                if (heap[p][0] <= item[0]) break;
                heap[i] = heap[p];
                i = p;
            }
            heap[i] = item;
        };
        const pop = (): [number, number, number] => {
            const root = heap[0];
            const last = heap.pop()!;
            if (heap.length > 0) {
                let i = 0;
                while (2 * i + 1 < heap.length) {
                    let j = 2 * i + 1;
                    if (j + 1 < heap.length && heap[j + 1][0] < heap[j][0]) {
                        j++;
                    }
                    if (heap[j][0] >= last[0]) break;
                    heap[i] = heap[j];
                    i = j;
                }
                heap[i] = last;
            }
            return root;
        };

        push([0, 0, 0]);
        while (heap.length > 0) {
            const [cost, u, used] = pop();
            if (used >= minUsed[u]) {
                continue;
            }
            minUsed[u] = used;
            if (u === n - 1) {
                return cost;
            }

            for (const [v, toll] of graph[u]) {
                if (used < minUsed[v]) {
                    push([cost + toll, v, used]);
                }
                if (used + 1 < minUsed[v]) {
                    push([cost + (toll >> 1), v, used + 1]);
                }
            }
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(E \cdot d \log(E \cdot d))$
- Space complexity: $O(n + E \cdot d)$

> Where $n$ is the number of cities, $E$ is the number of highways, and $d = \min(\text{discounts}, n - 1)$. Each node is expanded at most $d + 1$ times, so at most $O(E \cdot d)$ entries are ever pushed to the heap.

---

## 3. Layer-by-Layer Dijkstra (Space-Optimized DP)

### Intuition

Instead of holding all `d + 1` discount layers in the priority queue at once, we can compute shortest distances one discount layer at a time. Let `dist[u]` be the minimum cost to reach city `u` using at most `k` discounts.

For `k = 0`, we run standard Dijkstra on the original roads from city `0`. To advance from layer `k - 1` to layer `k`, any path using a `k`-th discount takes one discounted highway `(a, b, floor(toll / 2))` from layer `k - 1` followed by zero or more undiscounted roads in layer `k`. We first relax every highway once with its halved toll to seed `nextDist`, then run multi-source Dijkstra with full-toll roads from all improved nodes. If no city improves in a layer, we stop early.

This keeps memory strictly $O(n + E)$ regardless of how large `discounts` is.

### Algorithm

1. Cap `d = min(discounts, n - 1)` and build the adjacency list `graph`.
2. Initialize `dist` of size `n` with infinity, set `dist[0] = 0`, and run standard Dijkstra to compute layer `0`.
3. Repeat `d` times:
   - Copy `dist` into `nextDist`.
   - For each highway `[a, b, toll]`, let `half = floor(toll / 2)`:
     - If `dist[a]` is finite and `dist[a] + half < nextDist[b]`, update `nextDist[b]`.
     - If `dist[b]` is finite and `dist[b] + half < nextDist[a]`, update `nextDist[a]`.
   - Push every city `u` where `nextDist[u] < dist[u]` into a min-heap. If the heap is empty, break early.
   - Run multi-source Dijkstra over undiscounted edges to finish relaxing `nextDist`.
   - Set `dist = nextDist`.
4. Return `-1` if `dist[n - 1]` is still infinity, otherwise return `dist[n - 1]`.

::tabs-start

```python
class Solution:
    def minimumCost(self, n: int, highways: List[List[int]], discounts: int) -> int:
        d = min(discounts, n - 1)
        graph = [[] for _ in range(n)]
        for a, b, toll in highways:
            graph[a].append((b, toll))
            graph[b].append((a, toll))

        INF = 10**18
        dist = [INF] * n
        dist[0] = 0

        def relax_layer(cur_dist: List[int], heap: List[tuple]) -> None:
            while heap:
                cost, u = heapq.heappop(heap)
                if cost > cur_dist[u]:
                    continue
                for v, toll in graph[u]:
                    if cost + toll < cur_dist[v]:
                        cur_dist[v] = cost + toll
                        heapq.heappush(heap, (cur_dist[v], v))

        relax_layer(dist, [(0, 0)])

        for _ in range(d):
            next_dist = dist[:]
            for a, b, toll in highways:
                half = toll // 2
                if dist[a] != INF and dist[a] + half < next_dist[b]:
                    next_dist[b] = dist[a] + half
                if dist[b] != INF and dist[b] + half < next_dist[a]:
                    next_dist[a] = dist[b] + half

            heap = []
            for u in range(n):
                if next_dist[u] < dist[u]:
                    heapq.heappush(heap, (next_dist[u], u))
            if not heap:
                break

            relax_layer(next_dist, heap)
            dist = next_dist

        return -1 if dist[n - 1] == INF else dist[n - 1]
```

```java
class Solution {
    private void relaxLayer(List<int[]>[] graph, int[] curDist, PriorityQueue<int[]> heap) {
        while (!heap.isEmpty()) {
            int[] curr = heap.poll();
            int cost = curr[0], u = curr[1];
            if (cost > curDist[u]) {
                continue;
            }
            for (int[] edge : graph[u]) {
                int v = edge[0], toll = edge[1];
                if (cost + toll < curDist[v]) {
                    curDist[v] = cost + toll;
                    heap.offer(new int[] { curDist[v], v });
                }
            }
        }
    }

    public int minimumCost(int n, int[][] highways, int discounts) {
        int d = Math.min(discounts, n - 1);
        List<int[]>[] graph = new ArrayList[n];
        for (int i = 0; i < n; i++) {
            graph[i] = new ArrayList<>();
        }
        for (int[] h : highways) {
            graph[h[0]].add(new int[] { h[1], h[2] });
            graph[h[1]].add(new int[] { h[0], h[2] });
        }

        int[] dist = new int[n];
        Arrays.fill(dist, Integer.MAX_VALUE);
        dist[0] = 0;

        PriorityQueue<int[]> heap = new PriorityQueue<>((a, b) -> Integer.compare(a[0], b[0]));
        heap.offer(new int[] { 0, 0 });
        relaxLayer(graph, dist, heap);

        for (int k = 0; k < d; k++) {
            int[] nextDist = dist.clone();
            for (int[] h : highways) {
                int a = h[0], b = h[1], half = h[2] / 2;
                if (dist[a] != Integer.MAX_VALUE && dist[a] + half < nextDist[b]) {
                    nextDist[b] = dist[a] + half;
                }
                if (dist[b] != Integer.MAX_VALUE && dist[b] + half < nextDist[a]) {
                    nextDist[a] = dist[b] + half;
                }
            }

            for (int u = 0; u < n; u++) {
                if (nextDist[u] < dist[u]) {
                    heap.offer(new int[] { nextDist[u], u });
                }
            }
            if (heap.isEmpty()) {
                break;
            }

            relaxLayer(graph, nextDist, heap);
            dist = nextDist;
        }

        return dist[n - 1] == Integer.MAX_VALUE ? -1 : dist[n - 1];
    }
}
```

```cpp
class Solution {
    void relaxLayer(const vector<vector<pair<int, int>>>& graph,
                    vector<int>& curDist,
                    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>>& heap) {
        while (!heap.empty()) {
            auto [cost, u] = heap.top();
            heap.pop();
            if (cost > curDist[u]) {
                continue;
            }
            for (const auto& [v, toll] : graph[u]) {
                if (cost + toll < curDist[v]) {
                    curDist[v] = cost + toll;
                    heap.push({curDist[v], v});
                }
            }
        }
    }

public:
    int minimumCost(int n, vector<vector<int>>& highways, int discounts) {
        int d = min(discounts, n - 1);
        vector<vector<pair<int, int>>> graph(n);
        for (const auto& h : highways) {
            graph[h[0]].push_back({h[1], h[2]});
            graph[h[1]].push_back({h[0], h[2]});
        }

        vector<int> dist(n, INT_MAX);
        dist[0] = 0;

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> heap;
        heap.push({0, 0});
        relaxLayer(graph, dist, heap);

        for (int k = 0; k < d; k++) {
            vector<int> nextDist = dist;
            for (const auto& h : highways) {
                int a = h[0], b = h[1], half = h[2] / 2;
                if (dist[a] != INT_MAX && dist[a] + half < nextDist[b]) {
                    nextDist[b] = dist[a] + half;
                }
                if (dist[b] != INT_MAX && dist[b] + half < nextDist[a]) {
                    nextDist[a] = dist[b] + half;
                }
            }

            for (int u = 0; u < n; u++) {
                if (nextDist[u] < dist[u]) {
                    heap.push({nextDist[u], u});
                }
            }
            if (heap.empty()) {
                break;
            }

            relaxLayer(graph, nextDist, heap);
            dist = move(nextDist);
        }

        return dist[n - 1] == INT_MAX ? -1 : dist[n - 1];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} highways
     * @param {number} discounts
     * @return {number}
     */
    minimumCost(n, highways, discounts) {
        const d = Math.min(discounts, n - 1);
        const graph = Array.from({ length: n }, () => []);
        for (const [a, b, toll] of highways) {
            graph[a].push([b, toll]);
            graph[b].push([a, toll]);
        }

        const heap = [];
        const push = (item) => {
            let i = heap.length;
            heap.push(item);
            while (i > 0) {
                const p = (i - 1) >> 1;
                if (heap[p][0] <= item[0]) break;
                heap[i] = heap[p];
                i = p;
            }
            heap[i] = item;
        };
        const pop = () => {
            const root = heap[0];
            const last = heap.pop();
            if (heap.length > 0) {
                let i = 0;
                while (2 * i + 1 < heap.length) {
                    let j = 2 * i + 1;
                    if (j + 1 < heap.length && heap[j + 1][0] < heap[j][0]) {
                        j++;
                    }
                    if (heap[j][0] >= last[0]) break;
                    heap[i] = heap[j];
                    i = j;
                }
                heap[i] = last;
            }
            return root;
        };

        const relaxLayer = (curDist) => {
            while (heap.length > 0) {
                const [cost, u] = pop();
                if (cost > curDist[u]) {
                    continue;
                }
                for (const [v, toll] of graph[u]) {
                    if (cost + toll < curDist[v]) {
                        curDist[v] = cost + toll;
                        push([curDist[v], v]);
                    }
                }
            }
        };

        let dist = new Array(n).fill(Infinity);
        dist[0] = 0;
        push([0, 0]);
        relaxLayer(dist);

        for (let k = 0; k < d; k++) {
            const nextDist = dist.slice();
            for (const [a, b, toll] of highways) {
                const half = toll >> 1;
                if (dist[a] + half < nextDist[b]) {
                    nextDist[b] = dist[a] + half;
                }
                if (dist[b] + half < nextDist[a]) {
                    nextDist[a] = dist[b] + half;
                }
            }

            for (let u = 0; u < n; u++) {
                if (nextDist[u] < dist[u]) {
                    push([nextDist[u], u]);
                }
            }
            if (heap.length === 0) {
                break;
            }

            relaxLayer(nextDist);
            dist = nextDist;
        }

        return dist[n - 1] === Infinity ? -1 : dist[n - 1];
    }
}
```

```csharp
public class Solution {
    private void RelaxLayer(List<int[]>[] graph, int[] curDist, PriorityQueue<(int cost, int u), int> heap) {
        while (heap.Count > 0) {
            var (cost, u) = heap.Dequeue();
            if (cost > curDist[u]) {
                continue;
            }
            foreach (var edge in graph[u]) {
                int v = edge[0], toll = edge[1];
                if (cost + toll < curDist[v]) {
                    curDist[v] = cost + toll;
                    heap.Enqueue((curDist[v], v), curDist[v]);
                }
            }
        }
    }

    public int MinimumCost(int n, int[][] highways, int discounts) {
        int d = Math.Min(discounts, n - 1);
        var graph = new List<int[]>[n];
        for (int i = 0; i < n; i++) {
            graph[i] = new List<int[]>();
        }
        foreach (var h in highways) {
            graph[h[0]].Add(new int[] { h[1], h[2] });
            graph[h[1]].Add(new int[] { h[0], h[2] });
        }

        int[] dist = new int[n];
        Array.Fill(dist, int.MaxValue);
        dist[0] = 0;

        var heap = new PriorityQueue<(int cost, int u), int>();
        heap.Enqueue((0, 0), 0);
        RelaxLayer(graph, dist, heap);

        for (int k = 0; k < d; k++) {
            int[] nextDist = (int[])dist.Clone();
            foreach (var h in highways) {
                int a = h[0], b = h[1], half = h[2] / 2;
                if (dist[a] != int.MaxValue && dist[a] + half < nextDist[b]) {
                    nextDist[b] = dist[a] + half;
                }
                if (dist[b] != int.MaxValue && dist[b] + half < nextDist[a]) {
                    nextDist[a] = dist[b] + half;
                }
            }

            for (int u = 0; u < n; u++) {
                if (nextDist[u] < dist[u]) {
                    heap.Enqueue((nextDist[u], u), nextDist[u]);
                }
            }
            if (heap.Count == 0) {
                break;
            }

            RelaxLayer(graph, nextDist, heap);
            dist = nextDist;
        }

        return dist[n - 1] == int.MaxValue ? -1 : dist[n - 1];
    }
}
```

```go
type pairHeap [][2]int

func (h pairHeap) Len() int           { return len(h) }
func (h pairHeap) Less(i, j int) bool { return h[i][0] < h[j][0] }
func (h pairHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *pairHeap) Push(x interface{}) {
    *h = append(*h, x.([2]int))
}
func (h *pairHeap) Pop() interface{} {
    old := *h
    x := old[len(old)-1]
    *h = old[:len(old)-1]
    return x
}

func minimumCost(n int, highways [][]int, discounts int) int {
    d := discounts
    if d > n-1 {
        d = n - 1
    }

    graph := make([][][2]int, n)
    for _, h := range highways {
        graph[h[0]] = append(graph[h[0]], [2]int{h[1], h[2]})
        graph[h[1]] = append(graph[h[1]], [2]int{h[0], h[2]})
    }

    h := &pairHeap{}
    relaxLayer := func(curDist []int) {
        for h.Len() > 0 {
            curr := heap.Pop(h).([2]int)
            cost, u := curr[0], curr[1]
            if cost > curDist[u] {
                continue
            }
            for _, edge := range graph[u] {
                v, toll := edge[0], edge[1]
                if cost+toll < curDist[v] {
                    curDist[v] = cost + toll
                    heap.Push(h, [2]int{curDist[v], v})
                }
            }
        }
    }

    const inf = math.MaxInt32
    dist := make([]int, n)
    for i := range dist {
        dist[i] = inf
    }
    dist[0] = 0
    heap.Push(h, [2]int{0, 0})
    relaxLayer(dist)

    for k := 0; k < d; k++ {
        nextDist := make([]int, n)
        copy(nextDist, dist)
        for _, edge := range highways {
            a, b, half := edge[0], edge[1], edge[2]/2
            if dist[a] != inf && dist[a]+half < nextDist[b] {
                nextDist[b] = dist[a] + half
            }
            if dist[b] != inf && dist[b]+half < nextDist[a] {
                nextDist[a] = dist[b] + half
            }
        }

        for u := 0; u < n; u++ {
            if nextDist[u] < dist[u] {
                heap.Push(h, [2]int{nextDist[u], u})
            }
        }
        if h.Len() == 0 {
            break
        }

        relaxLayer(nextDist)
        dist = nextDist
    }

    if dist[n-1] == inf {
        return -1
    }
    return dist[n-1]
}
```

```kotlin
class Solution {
    fun minimumCost(n: Int, highways: Array<IntArray>, discounts: Int): Int {
        val d = minOf(discounts, n - 1)
        val graph = Array(n) { mutableListOf<IntArray>() }
        for (h in highways) {
            graph[h[0]].add(intArrayOf(h[1], h[2]))
            graph[h[1]].add(intArrayOf(h[0], h[2]))
        }

        val heap = PriorityQueue<IntArray>(compareBy { it[0] })
        fun relaxLayer(curDist: IntArray) {
            while (heap.isNotEmpty()) {
                val (cost, u) = heap.poll()
                if (cost > curDist[u]) {
                    continue
                }
                for (edge in graph[u]) {
                    val v = edge[0]
                    val toll = edge[1]
                    if (cost + toll < curDist[v]) {
                        curDist[v] = cost + toll
                        heap.offer(intArrayOf(curDist[v], v))
                    }
                }
            }
        }

        var dist = IntArray(n) { Int.MAX_VALUE }
        dist[0] = 0
        heap.offer(intArrayOf(0, 0))
        relaxLayer(dist)

        for (k in 0 until d) {
            val nextDist = dist.copyOf()
            for (h in highways) {
                val a = h[0]
                val b = h[1]
                val half = h[2] / 2
                if (dist[a] != Int.MAX_VALUE && dist[a] + half < nextDist[b]) {
                    nextDist[b] = dist[a] + half
                }
                if (dist[b] != Int.MAX_VALUE && dist[b] + half < nextDist[a]) {
                    nextDist[a] = dist[b] + half
                }
            }

            for (u in 0 until n) {
                if (nextDist[u] < dist[u]) {
                    heap.offer(intArrayOf(nextDist[u], u))
                }
            }
            if (heap.isEmpty()) {
                break
            }

            relaxLayer(nextDist)
            dist = nextDist
        }

        return if (dist[n - 1] == Int.MAX_VALUE) -1 else dist[n - 1]
    }
}
```

```swift
class Solution {
    func minimumCost(_ n: Int, _ highways: [[Int]], _ discounts: Int) -> Int {
        let d = min(discounts, n - 1)
        var graph = Array(repeating: [(Int, Int)](), count: n)
        for h in highways {
            graph[h[0]].append((h[1], h[2]))
            graph[h[1]].append((h[0], h[2]))
        }

        var heap = [(Int, Int)]()
        func push(_ item: (Int, Int)) {
            var i = heap.count
            heap.append(item)
            while i > 0 {
                let p = (i - 1) / 2
                if heap[p].0 <= item.0 { break }
                heap[i] = heap[p]
                i = p
            }
            heap[i] = item
        }
        func pop() -> (Int, Int) {
            let root = heap[0]
            let last = heap.removeLast()
            if !heap.isEmpty {
                var i = 0
                while 2 * i + 1 < heap.count {
                    var j = 2 * i + 1
                    if j + 1 < heap.count && heap[j + 1].0 < heap[j].0 {
                        j += 1
                    }
                    if heap[j].0 >= last.0 { break }
                    heap[i] = heap[j]
                    i = j
                }
                heap[i] = last
            }
            return root
        }

        func relaxLayer(_ curDist: inout [Int]) {
            while !heap.isEmpty {
                let (cost, u) = pop()
                if cost > curDist[u] {
                    continue
                }
                for (v, toll) in graph[u] {
                    if cost + toll < curDist[v] {
                        curDist[v] = cost + toll
                        push((curDist[v], v))
                    }
                }
            }
        }

        var dist = Array(repeating: Int.max, count: n)
        dist[0] = 0
        push((0, 0))
        relaxLayer(&dist)

        for _ in 0..<d {
            var nextDist = dist
            for h in highways {
                let a = h[0], b = h[1], half = h[2] / 2
                if dist[a] != Int.max && dist[a] + half < nextDist[b] {
                    nextDist[b] = dist[a] + half
                }
                if dist[b] != Int.max && dist[b] + half < nextDist[a] {
                    nextDist[a] = dist[b] + half
                }
            }

            for u in 0..<n {
                if nextDist[u] < dist[u] {
                    push((nextDist[u], u))
                }
            }
            if heap.isEmpty {
                break
            }

            relaxLayer(&nextDist)
            dist = nextDist
        }

        return dist[n - 1] == Int.max ? -1 : dist[n - 1]
    }
}
```

```rust
impl Solution {
    pub fn minimum_cost(n: i32, highways: Vec<Vec<i32>>, discounts: i32) -> i32 {
        let n = n as usize;
        let d = (discounts as usize).min(n - 1);
        let mut graph = vec![vec![]; n];
        for h in &highways {
            let (a, b, toll) = (h[0] as usize, h[1] as usize, h[2]);
            graph[a].push((b, toll));
            graph[b].push((a, toll));
        }

        fn relax_layer(
            graph: &[Vec<(usize, i32)>],
            cur_dist: &mut [i32],
            heap: &mut BinaryHeap<Reverse<(i32, usize)>>,
        ) {
            while let Some(Reverse((cost, u))) = heap.pop() {
                if cost > cur_dist[u] {
                    continue;
                }
                for &(v, toll) in &graph[u] {
                    if cost + toll < cur_dist[v] {
                        cur_dist[v] = cost + toll;
                        heap.push(Reverse((cur_dist[v], v)));
                    }
                }
            }
        }

        let mut dist = vec![i32::MAX; n];
        dist[0] = 0;
        let mut heap = BinaryHeap::new();
        heap.push(Reverse((0, 0)));
        relax_layer(&graph, &mut dist, &mut heap);

        for _ in 0..d {
            let mut next_dist = dist.clone();
            for h in &highways {
                let (a, b, half) = (h[0] as usize, h[1] as usize, h[2] / 2);
                if dist[a] != i32::MAX && dist[a] + half < next_dist[b] {
                    next_dist[b] = dist[a] + half;
                }
                if dist[b] != i32::MAX && dist[b] + half < next_dist[a] {
                    next_dist[a] = dist[b] + half;
                }
            }

            for u in 0..n {
                if next_dist[u] < dist[u] {
                    heap.push(Reverse((next_dist[u], u)));
                }
            }
            if heap.is_empty() {
                break;
            }

            relax_layer(&graph, &mut next_dist, &mut heap);
            dist = next_dist;
        }

        if dist[n - 1] == i32::MAX {
            -1
        } else {
            dist[n - 1]
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} highways
     * @param {number} discounts
     * @return {number}
     */
    minimumCost(n: number, highways: number[][], discounts: number): number {
        const d = Math.min(discounts, n - 1);
        const graph: [number, number][][] = Array.from({ length: n }, () => []);
        for (const [a, b, toll] of highways) {
            graph[a].push([b, toll]);
            graph[b].push([a, toll]);
        }

        const heap: [number, number][] = [];
        const push = (item: [number, number]): void => {
            let i = heap.length;
            heap.push(item);
            while (i > 0) {
                const p = (i - 1) >> 1;
                if (heap[p][0] <= item[0]) break;
                heap[i] = heap[p];
                i = p;
            }
            heap[i] = item;
        };
        const pop = (): [number, number] => {
            const root = heap[0];
            const last = heap.pop()!;
            if (heap.length > 0) {
                let i = 0;
                while (2 * i + 1 < heap.length) {
                    let j = 2 * i + 1;
                    if (j + 1 < heap.length && heap[j + 1][0] < heap[j][0]) {
                        j++;
                    }
                    if (heap[j][0] >= last[0]) break;
                    heap[i] = heap[j];
                    i = j;
                }
                heap[i] = last;
            }
            return root;
        };

        const relaxLayer = (curDist: number[]): void => {
            while (heap.length > 0) {
                const [cost, u] = pop();
                if (cost > curDist[u]) {
                    continue;
                }
                for (const [v, toll] of graph[u]) {
                    if (cost + toll < curDist[v]) {
                        curDist[v] = cost + toll;
                        push([curDist[v], v]);
                    }
                }
            }
        };

        let dist: number[] = new Array(n).fill(Infinity);
        dist[0] = 0;
        push([0, 0]);
        relaxLayer(dist);

        for (let k = 0; k < d; k++) {
            const nextDist = dist.slice();
            for (const [a, b, toll] of highways) {
                const half = toll >> 1;
                if (dist[a] + half < nextDist[b]) {
                    nextDist[b] = dist[a] + half;
                }
                if (dist[b] + half < nextDist[a]) {
                    nextDist[a] = dist[b] + half;
                }
            }

            for (let u = 0; u < n; u++) {
                if (nextDist[u] < dist[u]) {
                    push([nextDist[u], u]);
                }
            }
            if (heap.length === 0) {
                break;
            }

            relaxLayer(nextDist);
            dist = nextDist;
        }

        return dist[n - 1] === Infinity ? -1 : dist[n - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(d \cdot (n + E) \log n)$
- Space complexity: $O(n + E)$

> Where $n$ is the number of cities, $E$ is the number of highways, and $d = \min(\text{discounts}, n - 1)$.

---

## Common Pitfalls

### Applying Discounts Only Along the Shortest Undiscounted Path

Finding the shortest path without discounts and then applying coupons to its most expensive edges is greedy and fails when a slightly longer route contains a few high-toll roads whose halved sum is cheaper overall. Discount decisions must be integrated directly into the shortest-path state space.

### Marking Cities as Visited Without Considering Remaining Discounts

Using a simple boolean `visited[city]` array stops Dijkstra from revisiting a city with a higher cost but fewer discounts used. That second path might still be optimal if the saved coupons yield a larger reduction on later roads; track `(city, used)` or `minUsed[city]` instead.

### Not Capping `discounts` at `n - 1`

When `discounts` is large (up to `500`) and `n` is small (for example `n = 2`), allocating a table of width `discounts + 1` wastes memory and iterations. Because every optimal simple path uses at most `n - 1` edges, capping `d = min(discounts, n - 1)` is always safe.
