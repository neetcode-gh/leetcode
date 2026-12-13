## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Dijkstra's Algorithm** - Finding single-source shortest paths in graphs with positive edge weights
- **Dynamic Programming on Shortest-Path DAGs** - Accumulating path counts along edges that preserve shortest distances
- **Modular Arithmetic & 64-Bit Integers** - Preventing overflow when summing large travel times and taking counts modulo $10^9 + 7$

---

## 1. Dijkstra's Algorithm (Min-Heap)

### Intuition

Because all road travel times are strictly positive, any shortest path from intersection `0` to intersection `v` must arrive from some neighbor `u` with `dist[u] < dist[v]` and `dist[u] + weight(u, v) == dist[v]`. When Dijkstra's algorithm pops nodes in increasing order of shortest distance, every node `u` is finalized with its complete shortest-path count `ways[u]` before any node `v` strictly farther from `0` is finalized.

This lets us maintain both `dist[v]` (the shortest travel time to `v`) and `ways[v]` (the number of shortest routes to `v` modulo $10^9 + 7$) in a single pass. Whenever we discover a strictly shorter path to `v`, we replace `ways[v]` with `ways[u]`; whenever we match the existing shortest time `dist[v]`, we add `ways[u]` into `ways[v]`.

### Algorithm

1. Build an undirected adjacency list `adj` from `roads`.
2. Initialize `dist` of length `n` with `INF = 10^18` (64-bit) and `ways` of length `n` with `0`. Set `dist[0] = 0` and `ways[0] = 1`.
3. Push `(0, 0)` into a min-heap ordered by distance.
4. While the min-heap is not empty:
   - Pop `(d, u)`. If `d > dist[u]`, skip this stale entry.
   - For each neighbor `(v, w)` of `u`:
     - Let `nd = d + w`.
     - If `nd < dist[v]`, set `dist[v] = nd`, `ways[v] = ways[u]`, and push `(nd, v)` onto the heap.
     - Else if `nd == dist[v]`, update `ways[v] = (ways[v] + ways[u]) % MOD`.
5. Return `ways[n - 1]`.

::tabs-start

```python
class Solution:
    def countPaths(self, n: int, roads: List[List[int]]) -> int:
        MOD = 10**9 + 7
        adj = [[] for _ in range(n)]
        for u, v, w in roads:
            adj[u].append((v, w))
            adj[v].append((u, w))

        dist = [10**18] * n
        ways = [0] * n
        dist[0] = 0
        ways[0] = 1

        heap = [(0, 0)]
        while heap:
            d, u = heapq.heappop(heap)
            if d > dist[u]:
                continue
            for v, w in adj[u]:
                nd = d + w
                if nd < dist[v]:
                    dist[v] = nd
                    ways[v] = ways[u]
                    heapq.heappush(heap, (nd, v))
                elif nd == dist[v]:
                    ways[v] = (ways[v] + ways[u]) % MOD

        return ways[n - 1]
```

```java
class Solution {
    public int countPaths(int n, int[][] roads) {
        final int MOD = 1_000_000_007;
        List<int[]>[] adj = new ArrayList[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
        }
        for (int[] r : roads) {
            adj[r[0]].add(new int[]{r[1], r[2]});
            adj[r[1]].add(new int[]{r[0], r[2]});
        }

        long[] dist = new long[n];
        Arrays.fill(dist, Long.MAX_VALUE);
        int[] ways = new int[n];
        dist[0] = 0;
        ways[0] = 1;

        PriorityQueue<long[]> minHeap = new PriorityQueue<>((a, b) -> Long.compare(a[0], b[0]));
        minHeap.offer(new long[]{0, 0});

        while (!minHeap.isEmpty()) {
            long[] cur = minHeap.poll();
            long d = cur[0];
            int u = (int) cur[1];
            if (d > dist[u]) continue;

            for (int[] nei : adj[u]) {
                int v = nei[0];
                long nd = d + nei[1];
                if (nd < dist[v]) {
                    dist[v] = nd;
                    ways[v] = ways[u];
                    minHeap.offer(new long[]{nd, v});
                } else if (nd == dist[v]) {
                    ways[v] = (ways[v] + ways[u]) % MOD;
                }
            }
        }

        return ways[n - 1];
    }
}
```

```cpp
class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        const int MOD = 1e9 + 7;
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& r : roads) {
            adj[r[0]].emplace_back(r[1], r[2]);
            adj[r[1]].emplace_back(r[0], r[2]);
        }

        vector<long long> dist(n, LLONG_MAX);
        vector<int> ways(n, 0);
        dist[0] = 0;
        ways[0] = 1;

        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> minHeap;
        minHeap.emplace(0, 0);

        while (!minHeap.empty()) {
            auto [d, u] = minHeap.top();
            minHeap.pop();
            if (d > dist[u]) continue;

            for (auto [v, w] : adj[u]) {
                long long nd = d + w;
                if (nd < dist[v]) {
                    dist[v] = nd;
                    ways[v] = ways[u];
                    minHeap.emplace(nd, v);
                } else if (nd == dist[v]) {
                    ways[v] = (ways[v] + ways[u]) % MOD;
                }
            }
        }

        return ways[n - 1];
    }
};
```

```javascript
/**
 * const { MinPriorityQueue } = require('@datastructures-js/priority-queue');
 */

class Solution {
    /**
     * @param {number} n
     * @param {number[][]} roads
     * @return {number}
     */
    countPaths(n, roads) {
        const MOD = 1_000_000_007;
        const adj = Array.from({ length: n }, () => []);
        for (const [u, v, w] of roads) {
            adj[u].push([v, w]);
            adj[v].push([u, w]);
        }

        const dist = Array(n).fill(Infinity);
        const ways = Array(n).fill(0);
        dist[0] = 0;
        ways[0] = 1;

        const minHeap = new MinPriorityQueue((entry) => entry[0]);
        minHeap.enqueue([0, 0]);

        while (!minHeap.isEmpty()) {
            const [d, u] = minHeap.dequeue();
            if (d > dist[u]) continue;

            for (const [v, w] of adj[u]) {
                const nd = d + w;
                if (nd < dist[v]) {
                    dist[v] = nd;
                    ways[v] = ways[u];
                    minHeap.enqueue([nd, v]);
                } else if (nd === dist[v]) {
                    ways[v] = (ways[v] + ways[u]) % MOD;
                }
            }
        }

        return ways[n - 1];
    }
}
```

```csharp
public class Solution {
    public int CountPaths(int n, int[][] roads) {
        const int MOD = 1_000_000_007;
        var adj = new List<(int, int)>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<(int, int)>();
        }
        foreach (var r in roads) {
            adj[r[0]].Add((r[1], r[2]));
            adj[r[1]].Add((r[0], r[2]));
        }

        long[] dist = new long[n];
        Array.Fill(dist, long.MaxValue);
        int[] ways = new int[n];
        dist[0] = 0;
        ways[0] = 1;

        var pq = new PriorityQueue<int, long>();
        pq.Enqueue(0, 0);

        while (pq.TryDequeue(out int u, out long d)) {
            if (d > dist[u]) continue;

            foreach (var (v, w) in adj[u]) {
                long nd = d + w;
                if (nd < dist[v]) {
                    dist[v] = nd;
                    ways[v] = ways[u];
                    pq.Enqueue(v, nd);
                } else if (nd == dist[v]) {
                    ways[v] = (ways[v] + ways[u]) % MOD;
                }
            }
        }

        return ways[n - 1];
    }
}
```

```go
type pathState struct {
	dist int64
	node int
}

type pathHeap []pathState

func (h pathHeap) Len() int            { return len(h) }
func (h pathHeap) Less(i, j int) bool  { return h[i].dist < h[j].dist }
func (h pathHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *pathHeap) Push(x interface{}) { *h = append(*h, x.(pathState)) }
func (h *pathHeap) Pop() interface{} {
	old := *h
	n := len(old)
	x := old[n-1]
	*h = old[:n-1]
	return x
}

func countPaths(n int, roads [][]int) int {
	const mod = 1_000_000_007
	const inf int64 = 1_000_000_000_000_000_000

	adj := make([][][2]int, n)
	for _, r := range roads {
		adj[r[0]] = append(adj[r[0]], [2]int{r[1], r[2]})
		adj[r[1]] = append(adj[r[1]], [2]int{r[0], r[2]})
	}

	dist := make([]int64, n)
	for i := range dist {
		dist[i] = inf
	}
	ways := make([]int, n)
	dist[0] = 0
	ways[0] = 1

	pq := &pathHeap{{0, 0}}
	heap.Init(pq)

	for pq.Len() > 0 {
		cur := heap.Pop(pq).(pathState)
		if cur.dist > dist[cur.node] {
			continue
		}
		for _, nei := range adj[cur.node] {
			v, nd := nei[0], cur.dist+int64(nei[1])
			if nd < dist[v] {
				dist[v] = nd
				ways[v] = ways[cur.node]
				heap.Push(pq, pathState{nd, v})
			} else if nd == dist[v] {
				ways[v] = (ways[v] + ways[cur.node]) % mod
			}
		}
	}

	return ways[n-1]
}
```

```kotlin
class Solution {
    fun countPaths(n: Int, roads: Array<IntArray>): Int {
        val mod = 1_000_000_007
        val adj = Array(n) { ArrayList<IntArray>() }
        for (r in roads) {
            adj[r[0]].add(intArrayOf(r[1], r[2]))
            adj[r[1]].add(intArrayOf(r[0], r[2]))
        }

        val dist = LongArray(n) { Long.MAX_VALUE }
        val ways = IntArray(n)
        dist[0] = 0L
        ways[0] = 1

        val minHeap = PriorityQueue<LongArray>(compareBy { it[0] })
        minHeap.offer(longArrayOf(0L, 0L))

        while (minHeap.isNotEmpty()) {
            val cur = minHeap.poll()
            val d = cur[0]
            val u = cur[1].toInt()
            if (d > dist[u]) continue

            for (nei in adj[u]) {
                val v = nei[0]
                val nd = d + nei[1]
                if (nd < dist[v]) {
                    dist[v] = nd
                    ways[v] = ways[u]
                    minHeap.offer(longArrayOf(nd, v.toLong()))
                } else if (nd == dist[v]) {
                    ways[v] = (ways[v] + ways[u]) % mod
                }
            }
        }

        return ways[n - 1]
    }
}
```

```swift
struct PathState: Comparable {
    let dist: Int64
    let node: Int

    static func < (lhs: PathState, rhs: PathState) -> Bool {
        return lhs.dist < rhs.dist
    }
}

class Solution {
    func countPaths(_ n: Int, _ roads: [[Int]]) -> Int {
        let mod = 1_000_000_007
        var adj = Array(repeating: [(Int, Int64)](), count: n)
        for r in roads {
            adj[r[0]].append((r[1], Int64(r[2])))
            adj[r[1]].append((r[0], Int64(r[2])))
        }

        var dist = Array(repeating: Int64.max, count: n)
        var ways = Array(repeating: 0, count: n)
        dist[0] = 0
        ways[0] = 1

        var minHeap = Heap<PathState>()
        minHeap.insert(PathState(dist: 0, node: 0))

        while !minHeap.isEmpty {
            let cur = minHeap.removeMin()
            if cur.dist > dist[cur.node] { continue }

            for (v, w) in adj[cur.node] {
                let nd = cur.dist + w
                if nd < dist[v] {
                    dist[v] = nd
                    ways[v] = ways[cur.node]
                    minHeap.insert(PathState(dist: nd, node: v))
                } else if nd == dist[v] {
                    ways[v] = (ways[v] + ways[cur.node]) % mod
                }
            }
        }

        return ways[n - 1]
    }
}
```

```rust
impl Solution {
    pub fn count_paths(n: i32, roads: Vec<Vec<i32>>) -> i32 {
        const MOD: i32 = 1_000_000_007;
        let n = n as usize;
        let mut adj = vec![Vec::new(); n];
        for r in &roads {
            let (u, v, w) = (r[0] as usize, r[1] as usize, r[2] as i64);
            adj[u].push((v, w));
            adj[v].push((u, w));
        }

        let mut dist = vec![i64::MAX; n];
        let mut ways = vec![0i32; n];
        dist[0] = 0;
        ways[0] = 1;

        let mut heap = BinaryHeap::new();
        heap.push(Reverse((0i64, 0usize)));

        while let Some(Reverse((d, u))) = heap.pop() {
            if d > dist[u] {
                continue;
            }
            for &(v, w) in &adj[u] {
                let nd = d + w;
                if nd < dist[v] {
                    dist[v] = nd;
                    ways[v] = ways[u];
                    heap.push(Reverse((nd, v)));
                } else if nd == dist[v] {
                    ways[v] = (ways[v] + ways[u]) % MOD;
                }
            }
        }

        ways[n - 1]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} roads
     * @return {number}
     */
    countPaths(n: number, roads: number[][]): number {
        const MOD = 1_000_000_007;
        const adj: [number, number][][] = Array.from({ length: n }, () => []);
        for (const [u, v, w] of roads) {
            adj[u].push([v, w]);
            adj[v].push([u, w]);
        }

        const dist: number[] = Array(n).fill(Infinity);
        const ways: number[] = Array(n).fill(0);
        dist[0] = 0;
        ways[0] = 1;

        const minHeap = new MinPriorityQueue((entry: number[]) => entry[0]);
        minHeap.enqueue([0, 0]);

        while (!minHeap.isEmpty()) {
            const [d, u]: number[] = minHeap.dequeue();
            if (d > dist[u]) continue;

            for (const [v, w] of adj[u]) {
                const nd = d + w;
                if (nd < dist[v]) {
                    dist[v] = nd;
                    ways[v] = ways[u];
                    minHeap.enqueue([nd, v]);
                } else if (nd === dist[v]) {
                    ways[v] = (ways[v] + ways[u]) % MOD;
                }
            }
        }

        return ways[n - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((V + E) \log V)$
- Space complexity: $O(V + E)$

> Where $V$ is the number of intersections (`n`) and $E$ is the number of roads (`roads.length`).

---

## 2. Dijkstra's Algorithm (Dense Graph)

### Intuition

With `n <= 200` and up to `n * (n - 1) / 2` edges, the graph can be dense ($E = \Theta(V^2)$). In a dense graph, heap-based Dijkstra runs in $O(V^2 \log V)$ time because each edge relaxation can push onto the priority queue.

By storing the graph in an adjacency matrix and linearly scanning all `n` nodes on each iteration to select the unvisited intersection with the smallest `dist`, we eliminate the priority queue entirely and achieve $O(V^2)$ worst-case time with minimal constant factors.

### Algorithm

1. Build an `n x n` adjacency matrix `graph` initialized to `0`, and for each `[u, v, w]` in `roads`, set `graph[u][v] = graph[v][u] = w`.
2. Initialize `dist` of length `n` with `INF = 10^18`, `ways` with `0`, and `used` with `false`. Set `dist[0] = 0` and `ways[0] = 1`.
3. Repeat `n` times:
   - Find the unused node `u` with the minimum `dist[u]`, and mark `used[u] = true`.
   - For every node `v` from `0` to `n - 1` where `graph[u][v] > 0`:
     - Compute `nd = dist[u] + graph[u][v]`.
     - If `nd < dist[v]`, set `dist[v] = nd` and `ways[v] = ways[u]`.
     - Else if `nd == dist[v]`, update `ways[v] = (ways[v] + ways[u]) % MOD`.
4. Return `ways[n - 1]`.

::tabs-start

```python
class Solution:
    def countPaths(self, n: int, roads: List[List[int]]) -> int:
        MOD = 10**9 + 7
        graph = [[0] * n for _ in range(n)]
        for u, v, w in roads:
            graph[u][v] = graph[v][u] = w

        dist = [10**18] * n
        ways = [0] * n
        used = [False] * n
        dist[0] = 0
        ways[0] = 1

        for _ in range(n):
            u = -1
            for v in range(n):
                if not used[v] and (u == -1 or dist[v] < dist[u]):
                    u = v
            used[u] = True
            for v in range(n):
                w = graph[u][v]
                if w == 0:
                    continue
                nd = dist[u] + w
                if nd < dist[v]:
                    dist[v] = nd
                    ways[v] = ways[u]
                elif nd == dist[v]:
                    ways[v] = (ways[v] + ways[u]) % MOD

        return ways[n - 1]
```

```java
class Solution {
    public int countPaths(int n, int[][] roads) {
        final int MOD = 1_000_000_007;
        int[][] graph = new int[n][n];
        for (int[] r : roads) {
            graph[r[0]][r[1]] = r[2];
            graph[r[1]][r[0]] = r[2];
        }

        long[] dist = new long[n];
        Arrays.fill(dist, 1_000_000_000_000_000_000L);
        int[] ways = new int[n];
        boolean[] used = new boolean[n];
        dist[0] = 0;
        ways[0] = 1;

        for (int iter = 0; iter < n; iter++) {
            int u = -1;
            for (int v = 0; v < n; v++) {
                if (!used[v] && (u == -1 || dist[v] < dist[u])) {
                    u = v;
                }
            }
            used[u] = true;
            for (int v = 0; v < n; v++) {
                if (graph[u][v] > 0) {
                    long nd = dist[u] + graph[u][v];
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        ways[v] = ways[u];
                    } else if (nd == dist[v]) {
                        ways[v] = (ways[v] + ways[u]) % MOD;
                    }
                }
            }
        }

        return ways[n - 1];
    }
}
```

```cpp
class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        const int MOD = 1e9 + 7;
        vector<vector<int>> graph(n, vector<int>(n, 0));
        for (const auto& r : roads) {
            graph[r[0]][r[1]] = r[2];
            graph[r[1]][r[0]] = r[2];
        }

        vector<long long> dist(n, 1e18);
        vector<int> ways(n, 0);
        vector<bool> used(n, false);
        dist[0] = 0;
        ways[0] = 1;

        for (int iter = 0; iter < n; iter++) {
            int u = -1;
            for (int v = 0; v < n; v++) {
                if (!used[v] && (u == -1 || dist[v] < dist[u])) {
                    u = v;
                }
            }
            used[u] = true;
            for (int v = 0; v < n; v++) {
                if (graph[u][v] > 0) {
                    long long nd = dist[u] + graph[u][v];
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        ways[v] = ways[u];
                    } else if (nd == dist[v]) {
                        ways[v] = (ways[v] + ways[u]) % MOD;
                    }
                }
            }
        }

        return ways[n - 1];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} roads
     * @return {number}
     */
    countPaths(n, roads) {
        const MOD = 1_000_000_007;
        const graph = Array.from({ length: n }, () => Array(n).fill(0));
        for (const [u, v, w] of roads) {
            graph[u][v] = w;
            graph[v][u] = w;
        }

        const dist = Array(n).fill(Infinity);
        const ways = Array(n).fill(0);
        const used = Array(n).fill(false);
        dist[0] = 0;
        ways[0] = 1;

        for (let iter = 0; iter < n; iter++) {
            let u = -1;
            for (let v = 0; v < n; v++) {
                if (!used[v] && (u === -1 || dist[v] < dist[u])) {
                    u = v;
                }
            }
            used[u] = true;
            for (let v = 0; v < n; v++) {
                if (graph[u][v] > 0) {
                    const nd = dist[u] + graph[u][v];
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        ways[v] = ways[u];
                    } else if (nd === dist[v]) {
                        ways[v] = (ways[v] + ways[u]) % MOD;
                    }
                }
            }
        }

        return ways[n - 1];
    }
}
```

```csharp
public class Solution {
    public int CountPaths(int n, int[][] roads) {
        const int MOD = 1_000_000_007;
        int[,] graph = new int[n, n];
        foreach (var r in roads) {
            graph[r[0], r[1]] = r[2];
            graph[r[1], r[0]] = r[2];
        }

        long[] dist = new long[n];
        Array.Fill(dist, 1_000_000_000_000_000_000L);
        int[] ways = new int[n];
        bool[] used = new bool[n];
        dist[0] = 0;
        ways[0] = 1;

        for (int iter = 0; iter < n; iter++) {
            int u = -1;
            for (int v = 0; v < n; v++) {
                if (!used[v] && (u == -1 || dist[v] < dist[u])) {
                    u = v;
                }
            }
            used[u] = true;
            for (int v = 0; v < n; v++) {
                if (graph[u, v] > 0) {
                    long nd = dist[u] + graph[u, v];
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        ways[v] = ways[u];
                    } else if (nd == dist[v]) {
                        ways[v] = (ways[v] + ways[u]) % MOD;
                    }
                }
            }
        }

        return ways[n - 1];
    }
}
```

```go
func countPaths(n int, roads [][]int) int {
	const mod = 1_000_000_007
	const inf int64 = 1_000_000_000_000_000_000

	graph := make([][]int, n)
	for i := range graph {
		graph[i] = make([]int, n)
	}
	for _, r := range roads {
		graph[r[0]][r[1]] = r[2]
		graph[r[1]][r[0]] = r[2]
	}

	dist := make([]int64, n)
	for i := range dist {
		dist[i] = inf
	}
	ways := make([]int, n)
	used := make([]bool, n)
	dist[0] = 0
	ways[0] = 1

	for iter := 0; iter < n; iter++ {
		u := -1
		for v := 0; v < n; v++ {
			if !used[v] && (u == -1 || dist[v] < dist[u]) {
				u = v
			}
		}
		used[u] = true
		for v := 0; v < n; v++ {
			if graph[u][v] > 0 {
				nd := dist[u] + int64(graph[u][v])
				if nd < dist[v] {
					dist[v] = nd
					ways[v] = ways[u]
				} else if nd == dist[v] {
					ways[v] = (ways[v] + ways[u]) % mod
				}
			}
		}
	}

	return ways[n-1]
}
```

```kotlin
class Solution {
    fun countPaths(n: Int, roads: Array<IntArray>): Int {
        val mod = 1_000_000_007
        val graph = Array(n) { IntArray(n) }
        for (r in roads) {
            graph[r[0]][r[1]] = r[2]
            graph[r[1]][r[0]] = r[2]
        }

        val dist = LongArray(n) { 1_000_000_000_000_000_000L }
        val ways = IntArray(n)
        val used = BooleanArray(n)
        dist[0] = 0L
        ways[0] = 1

        repeat(n) {
            var u = -1
            for (v in 0 until n) {
                if (!used[v] && (u == -1 || dist[v] < dist[u])) {
                    u = v
                }
            }
            used[u] = true
            for (v in 0 until n) {
                if (graph[u][v] > 0) {
                    val nd = dist[u] + graph[u][v]
                    if (nd < dist[v]) {
                        dist[v] = nd
                        ways[v] = ways[u]
                    } else if (nd == dist[v]) {
                        ways[v] = (ways[v] + ways[u]) % mod
                    }
                }
            }
        }

        return ways[n - 1]
    }
}
```

```swift
class Solution {
    func countPaths(_ n: Int, _ roads: [[Int]]) -> Int {
        let mod = 1_000_000_007
        var graph = Array(repeating: Array(repeating: 0, count: n), count: n)
        for r in roads {
            graph[r[0]][r[1]] = r[2]
            graph[r[1]][r[0]] = r[2]
        }

        var dist = Array(repeating: Int64(1_000_000_000_000_000_000), count: n)
        var ways = Array(repeating: 0, count: n)
        var used = Array(repeating: false, count: n)
        dist[0] = 0
        ways[0] = 1

        for _ in 0..<n {
            var u = -1
            for v in 0..<n where !used[v] {
                if u == -1 || dist[v] < dist[u] {
                    u = v
                }
            }
            used[u] = true
            for v in 0..<n where graph[u][v] > 0 {
                let nd = dist[u] + Int64(graph[u][v])
                if nd < dist[v] {
                    dist[v] = nd
                    ways[v] = ways[u]
                } else if nd == dist[v] {
                    ways[v] = (ways[v] + ways[u]) % mod
                }
            }
        }

        return ways[n - 1]
    }
}
```

```rust
impl Solution {
    pub fn count_paths(n: i32, roads: Vec<Vec<i32>>) -> i32 {
        const MOD: i32 = 1_000_000_007;
        let n = n as usize;
        let mut graph = vec![vec![0i64; n]; n];
        for r in &roads {
            let (u, v, w) = (r[0] as usize, r[1] as usize, r[2] as i64);
            graph[u][v] = w;
            graph[v][u] = w;
        }

        let mut dist = vec![1_000_000_000_000_000_000i64; n];
        let mut ways = vec![0i32; n];
        let mut used = vec![false; n];
        dist[0] = 0;
        ways[0] = 1;

        for _ in 0..n {
            let mut u = usize::MAX;
            for v in 0..n {
                if !used[v] && (u == usize::MAX || dist[v] < dist[u]) {
                    u = v;
                }
            }
            used[u] = true;
            for v in 0..n {
                if graph[u][v] > 0 {
                    let nd = dist[u] + graph[u][v];
                    if nd < dist[v] {
                        dist[v] = nd;
                        ways[v] = ways[u];
                    } else if nd == dist[v] {
                        ways[v] = (ways[v] + ways[u]) % MOD;
                    }
                }
            }
        }

        ways[n - 1]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} roads
     * @return {number}
     */
    countPaths(n: number, roads: number[][]): number {
        const MOD = 1_000_000_007;
        const graph: number[][] = Array.from({ length: n }, () =>
            Array(n).fill(0),
        );
        for (const [u, v, w] of roads) {
            graph[u][v] = w;
            graph[v][u] = w;
        }

        const dist: number[] = Array(n).fill(Infinity);
        const ways: number[] = Array(n).fill(0);
        const used: boolean[] = Array(n).fill(false);
        dist[0] = 0;
        ways[0] = 1;

        for (let iter = 0; iter < n; iter++) {
            let u = -1;
            for (let v = 0; v < n; v++) {
                if (!used[v] && (u === -1 || dist[v] < dist[u])) {
                    u = v;
                }
            }
            used[u] = true;
            for (let v = 0; v < n; v++) {
                if (graph[u][v] > 0) {
                    const nd = dist[u] + graph[u][v];
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        ways[v] = ways[u];
                    } else if (nd === dist[v]) {
                        ways[v] = (ways[v] + ways[u]) % MOD;
                    }
                }
            }
        }

        return ways[n - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(V^2)$
- Space complexity: $O(V^2)$

> Where $V$ is the number of intersections (`n`).

---

## Common Pitfalls

### Overflowing 32-Bit Signed Integers for Travel Time

Each road can take up to $10^9$ minutes, so a shortest path across `199` roads can reach nearly $2 \times 10^{11}$, which overflows 32-bit `int`. Always store distances and priority queue keys in 64-bit integers (`long`, `long long`, `int64`, `i64`), and compare 64-bit keys using `Long.compare` rather than casting differences to `int`.

### Re-Pushing Nodes on Equal Distance Ties

When `d + w == dist[v]`, you should only add `ways[u]` into `ways[v]` and must NOT push `(nd, v)` onto the min-heap again. Pushing duplicate entries on ties causes `v` to be expanded multiple times with the same distance and double-counts routes downstream.

### Missing Modulo or Stale Heap Entry Check

Forgetting to skip popped entries where `d > dist[u]` causes outdated paths to re-relax outgoing edges and inflate `ways[v]`. Likewise, always apply `% (10^9 + 7)` on every addition to `ways[v]` rather than only at the end.
