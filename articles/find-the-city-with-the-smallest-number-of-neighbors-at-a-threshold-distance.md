## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Weighted Graph Representation** - Storing undirected weighted graphs using adjacency lists or adjacency matrices
- **Dijkstra's Algorithm** - Computing single-source shortest paths in graphs with non-negative edge weights using a min-heap
- **Floyd-Warshall Algorithm** - Computing all-pairs shortest paths via dynamic programming over intermediate vertices

---

## 1. Dijkstra's Algorithm

### Intuition

All road weights are positive, so we can find the shortest distance from any starting city `src` to all other cities using Dijkstra's algorithm. Because we only care about cities reachable within `distanceThreshold`, we can prune any transition whose cumulative distance already exceeds `distanceThreshold`.

Running Dijkstra's algorithm once from each of the `n` cities gives us every city's reachable neighbor count. Iterating through cities from `0` to `n - 1` and updating the answer whenever `count <= bestCount` naturally breaks ties in favor of the greatest city label.

### Algorithm

1. Build an undirected adjacency list `adj` from `edges`.
2. Initialize `bestCount = n` and `bestCity = -1`.
3. For each city `src` from `0` to `n - 1`:
   - Initialize `dist` of length `n` with `distanceThreshold + 1`, set `dist[src] = 0`, and push `(0, src)` into a min-heap.
   - While the min-heap is not empty:
     - Pop `(d, u)`. If `d > dist[u]`, skip it.
     - For each neighbor `(v, w)` of `u`, if `d + w < dist[v]` (which also ensures `d + w <= distanceThreshold`), set `dist[v] = d + w` and push `(d + w, v)`.
   - Count how many cities `v != src` satisfy `dist[v] <= distanceThreshold`.
   - If `count <= bestCount`, update `bestCount = count` and `bestCity = src`.
4. Return `bestCity`.

::tabs-start

```python
class Solution:
    def findTheCity(self, n: int, edges: List[List[int]], distanceThreshold: int) -> int:
        adj = [[] for _ in range(n)]
        for u, v, w in edges:
            adj[u].append((v, w))
            adj[v].append((u, w))

        best_count = n
        best_city = -1

        for src in range(n):
            dist = [distanceThreshold + 1] * n
            dist[src] = 0
            heap = [(0, src)]

            while heap:
                d, u = heapq.heappop(heap)
                if d > dist[u]:
                    continue
                for v, w in adj[u]:
                    nd = d + w
                    if nd < dist[v]:
                        dist[v] = nd
                        heapq.heappush(heap, (nd, v))

            count = sum(1 for v in range(n) if v != src and dist[v] <= distanceThreshold)
            if count <= best_count:
                best_count = count
                best_city = src

        return best_city
```

```java
class Solution {
    public int findTheCity(int n, int[][] edges, int distanceThreshold) {
        List<int[]>[] adj = new ArrayList[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
        }
        for (int[] e : edges) {
            adj[e[0]].add(new int[]{e[1], e[2]});
            adj[e[1]].add(new int[]{e[0], e[2]});
        }

        int bestCount = n, bestCity = -1;
        int[] dist = new int[n];

        for (int src = 0; src < n; src++) {
            Arrays.fill(dist, distanceThreshold + 1);
            dist[src] = 0;
            PriorityQueue<int[]> minHeap = new PriorityQueue<>(Comparator.comparingInt(a -> a[0]));
            minHeap.offer(new int[]{0, src});

            while (!minHeap.isEmpty()) {
                int[] cur = minHeap.poll();
                int d = cur[0], u = cur[1];
                if (d > dist[u]) continue;
                for (int[] nei : adj[u]) {
                    int v = nei[0], nd = d + nei[1];
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        minHeap.offer(new int[]{nd, v});
                    }
                }
            }

            int count = 0;
            for (int v = 0; v < n; v++) {
                if (v != src && dist[v] <= distanceThreshold) {
                    count++;
                }
            }
            if (count <= bestCount) {
                bestCount = count;
                bestCity = src;
            }
        }

        return bestCity;
    }
}
```

```cpp
class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& e : edges) {
            adj[e[0]].emplace_back(e[1], e[2]);
            adj[e[1]].emplace_back(e[0], e[2]);
        }

        int bestCount = n, bestCity = -1;

        for (int src = 0; src < n; src++) {
            vector<int> dist(n, distanceThreshold + 1);
            dist[src] = 0;
            priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> minHeap;
            minHeap.emplace(0, src);

            while (!minHeap.empty()) {
                auto [d, u] = minHeap.top();
                minHeap.pop();
                if (d > dist[u]) continue;
                for (auto [v, w] : adj[u]) {
                    int nd = d + w;
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        minHeap.emplace(nd, v);
                    }
                }
            }

            int count = 0;
            for (int v = 0; v < n; v++) {
                if (v != src && dist[v] <= distanceThreshold) {
                    count++;
                }
            }
            if (count <= bestCount) {
                bestCount = count;
                bestCity = src;
            }
        }

        return bestCity;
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
     * @param {number[][]} edges
     * @param {number} distanceThreshold
     * @return {number}
     */
    findTheCity(n, edges, distanceThreshold) {
        const adj = Array.from({ length: n }, () => []);
        for (const [u, v, w] of edges) {
            adj[u].push([v, w]);
            adj[v].push([u, w]);
        }

        let bestCount = n;
        let bestCity = -1;

        for (let src = 0; src < n; src++) {
            const dist = Array(n).fill(distanceThreshold + 1);
            dist[src] = 0;
            const minHeap = new MinPriorityQueue((entry) => entry[0]);
            minHeap.enqueue([0, src]);

            while (!minHeap.isEmpty()) {
                const [d, u] = minHeap.dequeue();
                if (d > dist[u]) continue;
                for (const [v, w] of adj[u]) {
                    const nd = d + w;
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        minHeap.enqueue([nd, v]);
                    }
                }
            }

            let count = 0;
            for (let v = 0; v < n; v++) {
                if (v !== src && dist[v] <= distanceThreshold) {
                    count++;
                }
            }
            if (count <= bestCount) {
                bestCount = count;
                bestCity = src;
            }
        }

        return bestCity;
    }
}
```

```csharp
public class Solution {
    public int FindTheCity(int n, int[][] edges, int distanceThreshold) {
        var adj = new List<(int, int)>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<(int, int)>();
        }
        foreach (var e in edges) {
            adj[e[0]].Add((e[1], e[2]));
            adj[e[1]].Add((e[0], e[2]));
        }

        int bestCount = n, bestCity = -1;
        int[] dist = new int[n];

        for (int src = 0; src < n; src++) {
            Array.Fill(dist, distanceThreshold + 1);
            dist[src] = 0;
            var pq = new PriorityQueue<int, int>();
            pq.Enqueue(src, 0);

            while (pq.TryDequeue(out int u, out int d)) {
                if (d > dist[u]) continue;
                foreach (var (v, w) in adj[u]) {
                    int nd = d + w;
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        pq.Enqueue(v, nd);
                    }
                }
            }

            int count = 0;
            for (int v = 0; v < n; v++) {
                if (v != src && dist[v] <= distanceThreshold) {
                    count++;
                }
            }
            if (count <= bestCount) {
                bestCount = count;
                bestCity = src;
            }
        }

        return bestCity;
    }
}
```

```go
type cityPair struct {
	dist, node int
}

type cityHeap []cityPair

func (h cityHeap) Len() int            { return len(h) }
func (h cityHeap) Less(i, j int) bool  { return h[i].dist < h[j].dist }
func (h cityHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *cityHeap) Push(x interface{}) { *h = append(*h, x.(cityPair)) }
func (h *cityHeap) Pop() interface{} {
	old := *h
	n := len(old)
	x := old[n-1]
	*h = old[:n-1]
	return x
}

func findTheCity(n int, edges [][]int, distanceThreshold int) int {
	adj := make([][][2]int, n)
	for _, e := range edges {
		adj[e[0]] = append(adj[e[0]], [2]int{e[1], e[2]})
		adj[e[1]] = append(adj[e[1]], [2]int{e[0], e[2]})
	}

	bestCount, bestCity := n, -1
	dist := make([]int, n)

	for src := 0; src < n; src++ {
		for i := 0; i < n; i++ {
			dist[i] = distanceThreshold + 1
		}
		dist[src] = 0
		pq := &cityHeap{{0, src}}
		heap.Init(pq)

		for pq.Len() > 0 {
			cur := heap.Pop(pq).(cityPair)
			if cur.dist > dist[cur.node] {
				continue
			}
			for _, nei := range adj[cur.node] {
				v, nd := nei[0], cur.dist+nei[1]
				if nd < dist[v] {
					dist[v] = nd
					heap.Push(pq, cityPair{nd, v})
				}
			}
		}

		count := 0
		for v := 0; v < n; v++ {
			if v != src && dist[v] <= distanceThreshold {
				count++
			}
		}
		if count <= bestCount {
			bestCount = count
			bestCity = src
		}
	}

	return bestCity
}
```

```kotlin
class Solution {
    fun findTheCity(n: Int, edges: Array<IntArray>, distanceThreshold: Int): Int {
        val adj = Array(n) { ArrayList<IntArray>() }
        for (e in edges) {
            adj[e[0]].add(intArrayOf(e[1], e[2]))
            adj[e[1]].add(intArrayOf(e[0], e[2]))
        }

        var bestCount = n
        var bestCity = -1
        val dist = IntArray(n)

        for (src in 0 until n) {
            dist.fill(distanceThreshold + 1)
            dist[src] = 0
            val minHeap = PriorityQueue<IntArray>(compareBy { it[0] })
            minHeap.offer(intArrayOf(0, src))

            while (minHeap.isNotEmpty()) {
                val (d, u) = minHeap.poll()
                if (d > dist[u]) continue
                for ((v, w) in adj[u]) {
                    val nd = d + w
                    if (nd < dist[v]) {
                        dist[v] = nd
                        minHeap.offer(intArrayOf(nd, v))
                    }
                }
            }

            var count = 0
            for (v in 0 until n) {
                if (v != src && dist[v] <= distanceThreshold) {
                    count++
                }
            }
            if (count <= bestCount) {
                bestCount = count
                bestCity = src
            }
        }

        return bestCity
    }
}
```

```swift
struct CityState: Comparable {
    let dist: Int
    let node: Int

    static func < (lhs: CityState, rhs: CityState) -> Bool {
        return lhs.dist < rhs.dist
    }
}

class Solution {
    func findTheCity(_ n: Int, _ edges: [[Int]], _ distanceThreshold: Int) -> Int {
        var adj = Array(repeating: [(Int, Int)](), count: n)
        for e in edges {
            adj[e[0]].append((e[1], e[2]))
            adj[e[1]].append((e[0], e[2]))
        }

        var bestCount = n
        var bestCity = -1

        for src in 0..<n {
            var dist = Array(repeating: distanceThreshold + 1, count: n)
            dist[src] = 0
            var minHeap = Heap<CityState>()
            minHeap.insert(CityState(dist: 0, node: src))

            while !minHeap.isEmpty {
                let cur = minHeap.removeMin()
                if cur.dist > dist[cur.node] { continue }
                for (v, w) in adj[cur.node] {
                    let nd = cur.dist + w
                    if nd < dist[v] {
                        dist[v] = nd
                        minHeap.insert(CityState(dist: nd, node: v))
                    }
                }
            }

            var count = 0
            for v in 0..<n {
                if v != src && dist[v] <= distanceThreshold {
                    count += 1
                }
            }
            if count <= bestCount {
                bestCount = count
                bestCity = src
            }
        }

        return bestCity
    }
}
```

```rust
impl Solution {
    pub fn find_the_city(n: i32, edges: Vec<Vec<i32>>, distanceThreshold: i32) -> i32 {
        let n = n as usize;
        let mut adj = vec![Vec::new(); n];
        for e in &edges {
            let (u, v, w) = (e[0] as usize, e[1] as usize, e[2]);
            adj[u].push((v, w));
            adj[v].push((u, w));
        }

        let mut best_count = n + 1;
        let mut best_city = -1;

        for src in 0..n {
            let mut dist = vec![distanceThreshold + 1; n];
            dist[src] = 0;
            let mut heap = BinaryHeap::new();
            heap.push(Reverse((0, src)));

            while let Some(Reverse((d, u))) = heap.pop() {
                if d > dist[u] {
                    continue;
                }
                for &(v, w) in &adj[u] {
                    let nd = d + w;
                    if nd < dist[v] {
                        dist[v] = nd;
                        heap.push(Reverse((nd, v)));
                    }
                }
            }

            let count = (0..n)
                .filter(|&v| v != src && dist[v] <= distanceThreshold)
                .count();
            if count <= best_count {
                best_count = count;
                best_city = src as i32;
            }
        }

        best_city
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @param {number} distanceThreshold
     * @return {number}
     */
    findTheCity(
        n: number,
        edges: number[][],
        distanceThreshold: number,
    ): number {
        const adj: [number, number][][] = Array.from({ length: n }, () => []);
        for (const [u, v, w] of edges) {
            adj[u].push([v, w]);
            adj[v].push([u, w]);
        }

        let bestCount = n;
        let bestCity = -1;

        for (let src = 0; src < n; src++) {
            const dist: number[] = Array(n).fill(distanceThreshold + 1);
            dist[src] = 0;
            const minHeap = new MinPriorityQueue((entry: number[]) => entry[0]);
            minHeap.enqueue([0, src]);

            while (!minHeap.isEmpty()) {
                const [d, u]: number[] = minHeap.dequeue();
                if (d > dist[u]) continue;
                for (const [v, w] of adj[u]) {
                    const nd = d + w;
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        minHeap.enqueue([nd, v]);
                    }
                }
            }

            let count = 0;
            for (let v = 0; v < n; v++) {
                if (v !== src && dist[v] <= distanceThreshold) {
                    count++;
                }
            }
            if (count <= bestCount) {
                bestCount = count;
                bestCity = src;
            }
        }

        return bestCity;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(V \cdot (V + E) \log V)$
- Space complexity: $O(V + E)$

> Where $V$ is the number of cities (`n`) and $E$ is the number of roads (`edges.length`).

---

## 2. Floyd-Warshall Algorithm

### Intuition

Since `n <= 100`, an $O(V^3)$ all-pairs shortest path computation takes at most $10^6$ simple operations and outperforms repeated heap-based Dijkstra on dense graphs. The Floyd-Warshall algorithm gradually relaxes all pairs `(i, j)` by considering each city `k` from `0` to `n - 1` as a potential intermediate waypoint.

After all `n` iterations, `dist[i][j]` holds the exact shortest distance between every pair of cities `i` and `j`. We then count reachable neighbors for each city directly from its row in `dist` and return the city with the smallest count (breaking ties by largest index).

### Algorithm

1. Initialize an `n x n` matrix `dist` with a large sentinel value `INF = 10^9`, and set `dist[i][i] = 0` for all `i`.
2. For each edge `[u, v, w]` in `edges`, set `dist[u][v] = w` and `dist[v][u] = w`.
3. For `k` from `0` to `n - 1`, for `i` from `0` to `n - 1`, for `j` from `0` to `n - 1`:
   - Update `dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])`.
4. Initialize `bestCount = n` and `bestCity = -1`. For each city `i` from `0` to `n - 1`:
   - Count all `j != i` with `dist[i][j] <= distanceThreshold`.
   - If `count <= bestCount`, set `bestCount = count` and `bestCity = i`.
5. Return `bestCity`.

::tabs-start

```python
class Solution:
    def findTheCity(self, n: int, edges: List[List[int]], distanceThreshold: int) -> int:
        inf = 10**9
        dist = [[inf] * n for _ in range(n)]
        for i in range(n):
            dist[i][i] = 0
        for u, v, w in edges:
            dist[u][v] = dist[v][u] = w

        for k in range(n):
            for i in range(n):
                for j in range(n):
                    if dist[i][k] + dist[k][j] < dist[i][j]:
                        dist[i][j] = dist[i][k] + dist[k][j]

        best_count = n
        best_city = -1
        for i in range(n):
            count = sum(1 for j in range(n) if j != i and dist[i][j] <= distanceThreshold)
            if count <= best_count:
                best_count = count
                best_city = i

        return best_city
```

```java
class Solution {
    public int findTheCity(int n, int[][] edges, int distanceThreshold) {
        int inf = 1_000_000_000;
        int[][] dist = new int[n][n];
        for (int i = 0; i < n; i++) {
            Arrays.fill(dist[i], inf);
            dist[i][i] = 0;
        }
        for (int[] e : edges) {
            dist[e[0]][e[1]] = e[2];
            dist[e[1]][e[0]] = e[2];
        }

        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }

        int bestCount = n, bestCity = -1;
        for (int i = 0; i < n; i++) {
            int count = 0;
            for (int j = 0; j < n; j++) {
                if (j != i && dist[i][j] <= distanceThreshold) {
                    count++;
                }
            }
            if (count <= bestCount) {
                bestCount = count;
                bestCity = i;
            }
        }

        return bestCity;
    }
}
```

```cpp
class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        const int INF = 1e9;
        vector<vector<int>> dist(n, vector<int>(n, INF));
        for (int i = 0; i < n; i++) {
            dist[i][i] = 0;
        }
        for (const auto& e : edges) {
            dist[e[0]][e[1]] = e[2];
            dist[e[1]][e[0]] = e[2];
        }

        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }

        int bestCount = n, bestCity = -1;
        for (int i = 0; i < n; i++) {
            int count = 0;
            for (int j = 0; j < n; j++) {
                if (j != i && dist[i][j] <= distanceThreshold) {
                    count++;
                }
            }
            if (count <= bestCount) {
                bestCount = count;
                bestCity = i;
            }
        }

        return bestCity;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @param {number} distanceThreshold
     * @return {number}
     */
    findTheCity(n, edges, distanceThreshold) {
        const INF = 1e9;
        const dist = Array.from({ length: n }, () => Array(n).fill(INF));
        for (let i = 0; i < n; i++) {
            dist[i][i] = 0;
        }
        for (const [u, v, w] of edges) {
            dist[u][v] = w;
            dist[v][u] = w;
        }

        for (let k = 0; k < n; k++) {
            for (let i = 0; i < n; i++) {
                for (let j = 0; j < n; j++) {
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }

        let bestCount = n;
        let bestCity = -1;
        for (let i = 0; i < n; i++) {
            let count = 0;
            for (let j = 0; j < n; j++) {
                if (j !== i && dist[i][j] <= distanceThreshold) {
                    count++;
                }
            }
            if (count <= bestCount) {
                bestCount = count;
                bestCity = i;
            }
        }

        return bestCity;
    }
}
```

```csharp
public class Solution {
    public int FindTheCity(int n, int[][] edges, int distanceThreshold) {
        const int INF = 1_000_000_000;
        int[,] dist = new int[n, n];
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                dist[i, j] = i == j ? 0 : INF;
            }
        }
        foreach (var e in edges) {
            dist[e[0], e[1]] = e[2];
            dist[e[1], e[0]] = e[2];
        }

        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (dist[i, k] + dist[k, j] < dist[i, j]) {
                        dist[i, j] = dist[i, k] + dist[k, j];
                    }
                }
            }
        }

        int bestCount = n, bestCity = -1;
        for (int i = 0; i < n; i++) {
            int count = 0;
            for (int j = 0; j < n; j++) {
                if (j != i && dist[i, j] <= distanceThreshold) {
                    count++;
                }
            }
            if (count <= bestCount) {
                bestCount = count;
                bestCity = i;
            }
        }

        return bestCity;
    }
}
```

```go
func findTheCity(n int, edges [][]int, distanceThreshold int) int {
	const inf = 1_000_000_000
	dist := make([][]int, n)
	for i := 0; i < n; i++ {
		dist[i] = make([]int, n)
		for j := 0; j < n; j++ {
			if i != j {
				dist[i][j] = inf
			}
		}
	}
	for _, e := range edges {
		dist[e[0]][e[1]] = e[2]
		dist[e[1]][e[0]] = e[2]
	}

	for k := 0; k < n; k++ {
		for i := 0; i < n; i++ {
			for j := 0; j < n; j++ {
				if dist[i][k]+dist[k][j] < dist[i][j] {
					dist[i][j] = dist[i][k] + dist[k][j]
				}
			}
		}
	}

	bestCount, bestCity := n, -1
	for i := 0; i < n; i++ {
		count := 0
		for j := 0; j < n; j++ {
			if j != i && dist[i][j] <= distanceThreshold {
				count++
			}
		}
		if count <= bestCount {
			bestCount = count
			bestCity = i
		}
	}

	return bestCity
}
```

```kotlin
class Solution {
    fun findTheCity(n: Int, edges: Array<IntArray>, distanceThreshold: Int): Int {
        val inf = 1_000_000_000
        val dist = Array(n) { i -> IntArray(n) { j -> if (i == j) 0 else inf } }
        for (e in edges) {
            dist[e[0]][e[1]] = e[2]
            dist[e[1]][e[0]] = e[2]
        }

        for (k in 0 until n) {
            for (i in 0 until n) {
                for (j in 0 until n) {
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j]
                    }
                }
            }
        }

        var bestCount = n
        var bestCity = -1
        for (i in 0 until n) {
            var count = 0
            for (j in 0 until n) {
                if (j != i && dist[i][j] <= distanceThreshold) {
                    count++
                }
            }
            if (count <= bestCount) {
                bestCount = count
                bestCity = i
            }
        }

        return bestCity
    }
}
```

```swift
class Solution {
    func findTheCity(_ n: Int, _ edges: [[Int]], _ distanceThreshold: Int) -> Int {
        let inf = 1_000_000_000
        var dist = (0..<n).map { i in (0..<n).map { j in i == j ? 0 : inf } }
        for e in edges {
            dist[e[0]][e[1]] = e[2]
            dist[e[1]][e[0]] = e[2]
        }

        for k in 0..<n {
            for i in 0..<n {
                for j in 0..<n {
                    if dist[i][k] + dist[k][j] < dist[i][j] {
                        dist[i][j] = dist[i][k] + dist[k][j]
                    }
                }
            }
        }

        var bestCount = n
        var bestCity = -1
        for i in 0..<n {
            var count = 0
            for j in 0..<n {
                if j != i && dist[i][j] <= distanceThreshold {
                    count += 1
                }
            }
            if count <= bestCount {
                bestCount = count
                bestCity = i
            }
        }

        return bestCity
    }
}
```

```rust
impl Solution {
    pub fn find_the_city(n: i32, edges: Vec<Vec<i32>>, distanceThreshold: i32) -> i32 {
        let n = n as usize;
        let inf = 1_000_000_000;
        let mut dist = vec![vec![inf; n]; n];
        for i in 0..n {
            dist[i][i] = 0;
        }
        for e in &edges {
            let (u, v, w) = (e[0] as usize, e[1] as usize, e[2]);
            dist[u][v] = w;
            dist[v][u] = w;
        }

        for k in 0..n {
            for i in 0..n {
                for j in 0..n {
                    if dist[i][k] + dist[k][j] < dist[i][j] {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }

        let mut best_count = n + 1;
        let mut best_city = -1;
        for i in 0..n {
            let count = (0..n)
                .filter(|&j| j != i && dist[i][j] <= distanceThreshold)
                .count();
            if count <= best_count {
                best_count = count;
                best_city = i as i32;
            }
        }

        best_city
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @param {number} distanceThreshold
     * @return {number}
     */
    findTheCity(
        n: number,
        edges: number[][],
        distanceThreshold: number,
    ): number {
        const INF = 1e9;
        const dist: number[][] = Array.from({ length: n }, () =>
            Array(n).fill(INF),
        );
        for (let i = 0; i < n; i++) {
            dist[i][i] = 0;
        }
        for (const [u, v, w] of edges) {
            dist[u][v] = w;
            dist[v][u] = w;
        }

        for (let k = 0; k < n; k++) {
            for (let i = 0; i < n; i++) {
                for (let j = 0; j < n; j++) {
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }

        let bestCount = n;
        let bestCity = -1;
        for (let i = 0; i < n; i++) {
            let count = 0;
            for (let j = 0; j < n; j++) {
                if (j !== i && dist[i][j] <= distanceThreshold) {
                    count++;
                }
            }
            if (count <= bestCount) {
                bestCount = count;
                bestCity = i;
            }
        }

        return bestCity;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(V^3)$
- Space complexity: $O(V^2)$

> Where $V$ is the number of cities (`n`).

---

## Common Pitfalls

### Wrong Loop Order in Floyd-Warshall

The intermediate vertex `k` must be the outermost loop, with `i` and `j` inside it. Placing `i` or `j` outside `k` fails to propagate multi-hop shortest paths that pass through earlier vertices and produces wrong distances.

### Integer Overflow with `INT_MAX`

Initializing unreachable pairs to `Integer.MAX_VALUE` or `INT_MAX` causes signed 32-bit overflow when evaluating `dist[i][k] + dist[k][j]`. Use a safe sentinel like `10^9` (since any simple path has length at most `100 * 10000 = 10^6`) so adding two sentinels stays within 32-bit limits.

### Breaking Ties with `<` Instead of `<=`

When several cities reach the same smallest number of neighbors, the problem asks for the city with the greatest label. Using a strict `<` comparison while iterating from `0` to `n - 1` keeps the smallest label instead; always use `<=` (or iterate downward from `n - 1` to `0` with `<`).
