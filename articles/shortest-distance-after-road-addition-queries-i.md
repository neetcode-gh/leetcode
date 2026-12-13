## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Graph Representation** - Storing directed graphs using adjacency lists
- **Breadth First Search (BFS)** - Computing shortest paths in unweighted graphs
- **DAG Shortest Paths & Dynamic Programming** - Relaxing distances in topological order when all edges point forward

---

## 1. Breadth First Search

### Intuition

Every road has the same cost of `1`, so finding the minimum number of roads from city `0` to city `n - 1` is an unweighted shortest-path problem. After adding each query's directed edge `u -> v` to the adjacency list, we can run a fresh BFS starting from city `0`. The first time BFS reaches city `n - 1`, we have found the shortest path length for the updated graph.

### Algorithm

1. Initialize an adjacency list `adj` of size `n` where each city `i` (`0 <= i < n - 1`) has an edge to `i + 1`.
2. For each query `[u, v]`:
   - Append `v` to `adj[u]`.
   - Run a BFS from city `0` using a `dist` array initialized to `-1` with `dist[0] = 0`.
   - When `n - 1` is dequeued (or discovered), stop early and record `dist[n - 1]`.
3. Return the list of recorded shortest distances.

::tabs-start

```python
class Solution:
    def shortestDistanceAfterQueries(self, n: int, queries: List[List[int]]) -> List[int]:
        adj = [[i + 1] if i + 1 < n else [] for i in range(n)]
        res = []

        for u, v in queries:
            adj[u].append(v)
            dist = [-1] * n
            dist[0] = 0
            queue = [0]
            head = 0

            while head < len(queue):
                cur = queue[head]
                head += 1
                if cur == n - 1:
                    break
                for nxt in adj[cur]:
                    if dist[nxt] == -1:
                        dist[nxt] = dist[cur] + 1
                        queue.append(nxt)

            res.append(dist[n - 1])

        return res
```

```java
class Solution {
    public int[] shortestDistanceAfterQueries(int n, int[][] queries) {
        List<Integer>[] adj = new ArrayList[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
            if (i + 1 < n) {
                adj[i].add(i + 1);
            }
        }

        int[] res = new int[queries.length];
        for (int k = 0; k < queries.length; k++) {
            adj[queries[k][0]].add(queries[k][1]);
            int[] dist = new int[n];
            Arrays.fill(dist, -1);
            dist[0] = 0;

            Queue<Integer> queue = new ArrayDeque<>();
            queue.offer(0);
            while (!queue.isEmpty()) {
                int cur = queue.poll();
                if (cur == n - 1) {
                    break;
                }
                for (int nxt : adj[cur]) {
                    if (dist[nxt] == -1) {
                        dist[nxt] = dist[cur] + 1;
                        queue.offer(nxt);
                    }
                }
            }
            res[k] = dist[n - 1];
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> shortestDistanceAfterQueries(int n, vector<vector<int>>& queries) {
        vector<vector<int>> adj(n);
        for (int i = 0; i + 1 < n; i++) {
            adj[i].push_back(i + 1);
        }

        vector<int> res;
        res.reserve(queries.size());
        for (const auto& q : queries) {
            adj[q[0]].push_back(q[1]);
            vector<int> dist(n, -1);
            dist[0] = 0;

            queue<int> que;
            que.push(0);
            while (!que.empty()) {
                int cur = que.front();
                que.pop();
                if (cur == n - 1) {
                    break;
                }
                for (int nxt : adj[cur]) {
                    if (dist[nxt] == -1) {
                        dist[nxt] = dist[cur] + 1;
                        que.push(nxt);
                    }
                }
            }
            res.push_back(dist[n - 1]);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} queries
     * @return {number[]}
     */
    shortestDistanceAfterQueries(n, queries) {
        const adj = Array.from({ length: n }, (_, i) =>
            i + 1 < n ? [i + 1] : [],
        );
        const res = [];

        for (const [u, v] of queries) {
            adj[u].push(v);
            const dist = new Array(n).fill(-1);
            dist[0] = 0;
            const queue = [0];

            for (let head = 0; head < queue.length; head++) {
                const cur = queue[head];
                if (cur === n - 1) {
                    break;
                }
                for (const nxt of adj[cur]) {
                    if (dist[nxt] === -1) {
                        dist[nxt] = dist[cur] + 1;
                        queue.push(nxt);
                    }
                }
            }
            res.push(dist[n - 1]);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] ShortestDistanceAfterQueries(int n, int[][] queries) {
        var adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
            if (i + 1 < n) {
                adj[i].Add(i + 1);
            }
        }

        int[] res = new int[queries.Length];
        for (int k = 0; k < queries.Length; k++) {
            adj[queries[k][0]].Add(queries[k][1]);
            int[] dist = new int[n];
            Array.Fill(dist, -1);
            dist[0] = 0;

            var queue = new Queue<int>();
            queue.Enqueue(0);
            while (queue.Count > 0) {
                int cur = queue.Dequeue();
                if (cur == n - 1) {
                    break;
                }
                foreach (int nxt in adj[cur]) {
                    if (dist[nxt] == -1) {
                        dist[nxt] = dist[cur] + 1;
                        queue.Enqueue(nxt);
                    }
                }
            }
            res[k] = dist[n - 1];
        }

        return res;
    }
}
```

```go
func shortestDistanceAfterQueries(n int, queries [][]int) []int {
	adj := make([][]int, n)
	for i := 0; i+1 < n; i++ {
		adj[i] = []int{i + 1}
	}

	res := make([]int, len(queries))
	for k, q := range queries {
		adj[q[0]] = append(adj[q[0]], q[1])
		dist := make([]int, n)
		for i := range dist {
			dist[i] = -1
		}
		dist[0] = 0

		queue := []int{0}
		for head := 0; head < len(queue); head++ {
			cur := queue[head]
			if cur == n-1 {
				break
			}
			for _, nxt := range adj[cur] {
				if dist[nxt] == -1 {
					dist[nxt] = dist[cur] + 1
					queue = append(queue, nxt)
				}
			}
		}
		res[k] = dist[n-1]
	}

	return res
}
```

```kotlin
class Solution {
    fun shortestDistanceAfterQueries(n: Int, queries: Array<IntArray>): IntArray {
        val adj = Array(n) { mutableListOf<Int>() }
        for (i in 0 until n - 1) {
            adj[i].add(i + 1)
        }

        val res = IntArray(queries.size)
        for (k in queries.indices) {
            adj[queries[k][0]].add(queries[k][1])
            val dist = IntArray(n) { -1 }
            dist[0] = 0

            val queue = ArrayDeque<Int>()
            queue.addLast(0)
            while (queue.isNotEmpty()) {
                val cur = queue.removeFirst()
                if (cur == n - 1) break
                for (nxt in adj[cur]) {
                    if (dist[nxt] == -1) {
                        dist[nxt] = dist[cur] + 1
                        queue.addLast(nxt)
                    }
                }
            }
            res[k] = dist[n - 1]
        }

        return res
    }
}
```

```swift
class Solution {
    func shortestDistanceAfterQueries(_ n: Int, _ queries: [[Int]]) -> [Int] {
        var adj = (0..<n).map { $0 + 1 < n ? [$0 + 1] : [] }
        var res = [Int]()
        res.reserveCapacity(queries.count)

        for q in queries {
            adj[q[0]].append(q[1])
            var dist = Array(repeating: -1, count: n)
            dist[0] = 0
            var queue = [0]
            var head = 0

            while head < queue.count {
                let cur = queue[head]
                head += 1
                if cur == n - 1 {
                    break
                }
                for nxt in adj[cur] where dist[nxt] == -1 {
                    dist[nxt] = dist[cur] + 1
                    queue.append(nxt)
                }
            }
            res.append(dist[n - 1])
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn shortest_distance_after_queries(n: i32, queries: Vec<Vec<i32>>) -> Vec<i32> {
        let n = n as usize;
        let mut adj = vec![Vec::new(); n];
        for i in 0..n - 1 {
            adj[i].push(i + 1);
        }

        let mut res = Vec::with_capacity(queries.len());
        for q in queries {
            adj[q[0] as usize].push(q[1] as usize);
            let mut dist = vec![-1; n];
            dist[0] = 0;
            let mut queue = vec![0usize];
            let mut head = 0;

            while head < queue.len() {
                let cur = queue[head];
                head += 1;
                if cur == n - 1 {
                    break;
                }
                for &nxt in &adj[cur] {
                    if dist[nxt] == -1 {
                        dist[nxt] = dist[cur] + 1;
                        queue.push(nxt);
                    }
                }
            }
            res.push(dist[n - 1]);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} queries
     * @return {number[]}
     */
    shortestDistanceAfterQueries(n: number, queries: number[][]): number[] {
        const adj: number[][] = Array.from({ length: n }, (_, i) =>
            i + 1 < n ? [i + 1] : [],
        );
        const res: number[] = [];

        for (const [u, v] of queries) {
            adj[u].push(v);
            const dist: number[] = new Array(n).fill(-1);
            dist[0] = 0;
            const queue: number[] = [0];

            for (let head = 0; head < queue.length; head++) {
                const cur = queue[head];
                if (cur === n - 1) {
                    break;
                }
                for (const nxt of adj[cur]) {
                    if (dist[nxt] === -1) {
                        dist[nxt] = dist[cur] + 1;
                        queue.push(nxt);
                    }
                }
            }
            res.push(dist[n - 1]);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(q \cdot (n + q))$
- Space complexity: $O(n + q)$

> Where $n$ is the number of cities and $q$ is the number of queries. After adding up to $q$ roads, the graph has at most $n - 1 + q$ edges, and each BFS traverses at most all vertices and edges once.

---

## 2. Dynamic Programming (DAG Relaxation)

### Intuition

Every road in the graph goes strictly forward ($u < v$), which means the graph is always a Directed Acyclic Graph (DAG) whose topological order is simply $0, 1, \dots, n - 1$. Maintain `dp[i]` as the shortest distance from city `0` to city `i`, initially `dp[i] = i`. When a new road `u -> v` is added, no city before `v` can have its shortest distance changed. Only if `dp[u] + 1 < dp[v]` does city `v` improve, and we can propagate that improvement forward from `v` to `n - 1` by relaxing outgoing edges in index order without needing any queue.

### Algorithm

1. Initialize `adj` with edges `i -> i + 1` for `0 <= i < n - 1`, and initialize `dp[i] = i` for all `0 <= i < n`.
2. For each query `[u, v]`:
   - Append `v` to `adj[u]`.
   - If `dp[u] + 1 < dp[v]`:
     - Set `dp[v] = dp[u] + 1`.
     - For `i` from `v` to `n - 2`:
       - For each `nxt` in `adj[i]`, set `dp[nxt] = min(dp[nxt], dp[i] + 1)`.
   - Record `dp[n - 1]`.
3. Return the recorded distances.

::tabs-start

```python
class Solution:
    def shortestDistanceAfterQueries(self, n: int, queries: List[List[int]]) -> List[int]:
        adj = [[i + 1] if i + 1 < n else [] for i in range(n)]
        dp = list(range(n))
        res = []

        for u, v in queries:
            adj[u].append(v)
            if dp[u] + 1 < dp[v]:
                dp[v] = dp[u] + 1
                for i in range(v, n - 1):
                    for nxt in adj[i]:
                        if dp[i] + 1 < dp[nxt]:
                            dp[nxt] = dp[i] + 1
            res.append(dp[n - 1])

        return res
```

```java
class Solution {
    public int[] shortestDistanceAfterQueries(int n, int[][] queries) {
        List<Integer>[] adj = new ArrayList[n];
        int[] dp = new int[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
            if (i + 1 < n) {
                adj[i].add(i + 1);
            }
            dp[i] = i;
        }

        int[] res = new int[queries.length];
        for (int k = 0; k < queries.length; k++) {
            int u = queries[k][0];
            int v = queries[k][1];
            adj[u].add(v);
            if (dp[u] + 1 < dp[v]) {
                dp[v] = dp[u] + 1;
                for (int i = v; i < n - 1; i++) {
                    for (int nxt : adj[i]) {
                        if (dp[i] + 1 < dp[nxt]) {
                            dp[nxt] = dp[i] + 1;
                        }
                    }
                }
            }
            res[k] = dp[n - 1];
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> shortestDistanceAfterQueries(int n, vector<vector<int>>& queries) {
        vector<vector<int>> adj(n);
        vector<int> dp(n);
        for (int i = 0; i < n; i++) {
            if (i + 1 < n) {
                adj[i].push_back(i + 1);
            }
            dp[i] = i;
        }

        vector<int> res;
        res.reserve(queries.size());
        for (const auto& q : queries) {
            int u = q[0], v = q[1];
            adj[u].push_back(v);
            if (dp[u] + 1 < dp[v]) {
                dp[v] = dp[u] + 1;
                for (int i = v; i < n - 1; i++) {
                    for (int nxt : adj[i]) {
                        if (dp[i] + 1 < dp[nxt]) {
                            dp[nxt] = dp[i] + 1;
                        }
                    }
                }
            }
            res.push_back(dp[n - 1]);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} queries
     * @return {number[]}
     */
    shortestDistanceAfterQueries(n, queries) {
        const adj = Array.from({ length: n }, (_, i) =>
            i + 1 < n ? [i + 1] : [],
        );
        const dp = Array.from({ length: n }, (_, i) => i);
        const res = [];

        for (const [u, v] of queries) {
            adj[u].push(v);
            if (dp[u] + 1 < dp[v]) {
                dp[v] = dp[u] + 1;
                for (let i = v; i < n - 1; i++) {
                    for (const nxt of adj[i]) {
                        if (dp[i] + 1 < dp[nxt]) {
                            dp[nxt] = dp[i] + 1;
                        }
                    }
                }
            }
            res.push(dp[n - 1]);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] ShortestDistanceAfterQueries(int n, int[][] queries) {
        var adj = new List<int>[n];
        int[] dp = new int[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
            if (i + 1 < n) {
                adj[i].Add(i + 1);
            }
            dp[i] = i;
        }

        int[] res = new int[queries.Length];
        for (int k = 0; k < queries.Length; k++) {
            int u = queries[k][0];
            int v = queries[k][1];
            adj[u].Add(v);
            if (dp[u] + 1 < dp[v]) {
                dp[v] = dp[u] + 1;
                for (int i = v; i < n - 1; i++) {
                    foreach (int nxt in adj[i]) {
                        if (dp[i] + 1 < dp[nxt]) {
                            dp[nxt] = dp[i] + 1;
                        }
                    }
                }
            }
            res[k] = dp[n - 1];
        }

        return res;
    }
}
```

```go
func shortestDistanceAfterQueries(n int, queries [][]int) []int {
	adj := make([][]int, n)
	dp := make([]int, n)
	for i := 0; i < n; i++ {
		if i+1 < n {
			adj[i] = []int{i + 1}
		}
		dp[i] = i
	}

	res := make([]int, len(queries))
	for k, q := range queries {
		u, v := q[0], q[1]
		adj[u] = append(adj[u], v)
		if dp[u]+1 < dp[v] {
			dp[v] = dp[u] + 1
			for i := v; i < n-1; i++ {
				for _, nxt := range adj[i] {
					if dp[i]+1 < dp[nxt] {
						dp[nxt] = dp[i] + 1
					}
				}
			}
		}
		res[k] = dp[n-1]
	}

	return res
}
```

```kotlin
class Solution {
    fun shortestDistanceAfterQueries(n: Int, queries: Array<IntArray>): IntArray {
        val adj = Array(n) { mutableListOf<Int>() }
        val dp = IntArray(n) { it }
        for (i in 0 until n - 1) {
            adj[i].add(i + 1)
        }

        val res = IntArray(queries.size)
        for (k in queries.indices) {
            val u = queries[k][0]
            val v = queries[k][1]
            adj[u].add(v)
            if (dp[u] + 1 < dp[v]) {
                dp[v] = dp[u] + 1
                for (i in v until n - 1) {
                    for (nxt in adj[i]) {
                        if (dp[i] + 1 < dp[nxt]) {
                            dp[nxt] = dp[i] + 1
                        }
                    }
                }
            }
            res[k] = dp[n - 1]
        }

        return res
    }
}
```

```swift
class Solution {
    func shortestDistanceAfterQueries(_ n: Int, _ queries: [[Int]]) -> [Int] {
        var adj = (0..<n).map { $0 + 1 < n ? [$0 + 1] : [] }
        var dp = Array(0..<n)
        var res = [Int]()
        res.reserveCapacity(queries.count)

        for q in queries {
            let u = q[0], v = q[1]
            adj[u].append(v)
            if dp[u] + 1 < dp[v] {
                dp[v] = dp[u] + 1
                for i in v..<(n - 1) {
                    for nxt in adj[i] {
                        if dp[i] + 1 < dp[nxt] {
                            dp[nxt] = dp[i] + 1
                        }
                    }
                }
            }
            res.append(dp[n - 1])
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn shortest_distance_after_queries(n: i32, queries: Vec<Vec<i32>>) -> Vec<i32> {
        let n = n as usize;
        let mut adj = vec![Vec::new(); n];
        let mut dp: Vec<i32> = (0..n as i32).collect();
        for i in 0..n - 1 {
            adj[i].push(i + 1);
        }

        let mut res = Vec::with_capacity(queries.len());
        for q in queries {
            let u = q[0] as usize;
            let v = q[1] as usize;
            adj[u].push(v);
            if dp[u] + 1 < dp[v] {
                dp[v] = dp[u] + 1;
                for i in v..n - 1 {
                    for &nxt in &adj[i] {
                        if dp[i] + 1 < dp[nxt] {
                            dp[nxt] = dp[i] + 1;
                        }
                    }
                }
            }
            res.push(dp[n - 1]);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} queries
     * @return {number[]}
     */
    shortestDistanceAfterQueries(n: number, queries: number[][]): number[] {
        const adj: number[][] = Array.from({ length: n }, (_, i) =>
            i + 1 < n ? [i + 1] : [],
        );
        const dp: number[] = Array.from({ length: n }, (_, i) => i);
        const res: number[] = [];

        for (const [u, v] of queries) {
            adj[u].push(v);
            if (dp[u] + 1 < dp[v]) {
                dp[v] = dp[u] + 1;
                for (let i = v; i < n - 1; i++) {
                    for (const nxt of adj[i]) {
                        if (dp[i] + 1 < dp[nxt]) {
                            dp[nxt] = dp[i] + 1;
                        }
                    }
                }
            }
            res.push(dp[n - 1]);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(q \cdot (n + q))$
- Space complexity: $O(n + q)$

> Where $n$ is the number of cities and $q$ is the number of queries. Although queries that do not improve `dp[v]` finish in $O(1)$ time, a sweep from `v` to `n - 1` can still inspect $O(n + q)$ edges in the worst case.

---

## 3. Incremental BFS (Distance Caching)

### Intuition

Even when a new road `u -> v` improves `dist[v]`, most cities after `v` may already have shorter distances via earlier shortcuts and do not need their outgoing edges relaxed. Instead of sweeping every city from `v` to `n - 1`, we can run a BFS starting only at `v` and enqueue a neighbor `nxt` **only if** `dist[cur] + 1 < dist[nxt]`. Because `dist[x]` starts at `x < n` and strictly decreases every time `x` is enqueued, each city can be processed at most $n$ times across **all** queries combined.

### Algorithm

1. Initialize `adj` with edges `i -> i + 1` for `0 <= i < n - 1`, and initialize `dist[i] = i` for `0 <= i < n`.
2. For each query `[u, v]`:
   - Append `v` to `adj[u]`.
   - If `dist[u] + 1 < dist[v]`:
     - Update `dist[v] = dist[u] + 1` and push `v` into a BFS queue.
     - While the queue is not empty, pop `cur` and for every `nxt` in `adj[cur]`:
       - If `dist[cur] + 1 < dist[nxt]`, set `dist[nxt] = dist[cur] + 1` and enqueue `nxt`.
   - Record `dist[n - 1]`.
3. Return the recorded distances.

::tabs-start

```python
class Solution:
    def shortestDistanceAfterQueries(self, n: int, queries: List[List[int]]) -> List[int]:
        adj = [[i + 1] if i + 1 < n else [] for i in range(n)]
        dist = list(range(n))
        res = []

        for u, v in queries:
            adj[u].append(v)
            if dist[u] + 1 < dist[v]:
                dist[v] = dist[u] + 1
                queue = [v]
                head = 0
                while head < len(queue):
                    cur = queue[head]
                    head += 1
                    for nxt in adj[cur]:
                        if dist[cur] + 1 < dist[nxt]:
                            dist[nxt] = dist[cur] + 1
                            queue.append(nxt)
            res.append(dist[n - 1])

        return res
```

```java
class Solution {
    public int[] shortestDistanceAfterQueries(int n, int[][] queries) {
        List<Integer>[] adj = new ArrayList[n];
        int[] dist = new int[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
            if (i + 1 < n) {
                adj[i].add(i + 1);
            }
            dist[i] = i;
        }

        int[] res = new int[queries.length];
        Queue<Integer> queue = new ArrayDeque<>();

        for (int k = 0; k < queries.length; k++) {
            int u = queries[k][0];
            int v = queries[k][1];
            adj[u].add(v);
            if (dist[u] + 1 < dist[v]) {
                dist[v] = dist[u] + 1;
                queue.offer(v);
                while (!queue.isEmpty()) {
                    int cur = queue.poll();
                    for (int nxt : adj[cur]) {
                        if (dist[cur] + 1 < dist[nxt]) {
                            dist[nxt] = dist[cur] + 1;
                            queue.offer(nxt);
                        }
                    }
                }
            }
            res[k] = dist[n - 1];
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> shortestDistanceAfterQueries(int n, vector<vector<int>>& queries) {
        vector<vector<int>> adj(n);
        vector<int> dist(n);
        for (int i = 0; i < n; i++) {
            if (i + 1 < n) {
                adj[i].push_back(i + 1);
            }
            dist[i] = i;
        }

        vector<int> res;
        res.reserve(queries.size());
        queue<int> que;

        for (const auto& q : queries) {
            int u = q[0], v = q[1];
            adj[u].push_back(v);
            if (dist[u] + 1 < dist[v]) {
                dist[v] = dist[u] + 1;
                que.push(v);
                while (!que.empty()) {
                    int cur = que.front();
                    que.pop();
                    for (int nxt : adj[cur]) {
                        if (dist[cur] + 1 < dist[nxt]) {
                            dist[nxt] = dist[cur] + 1;
                            que.push(nxt);
                        }
                    }
                }
            }
            res.push_back(dist[n - 1]);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} queries
     * @return {number[]}
     */
    shortestDistanceAfterQueries(n, queries) {
        const adj = Array.from({ length: n }, (_, i) =>
            i + 1 < n ? [i + 1] : [],
        );
        const dist = Array.from({ length: n }, (_, i) => i);
        const res = [];

        for (const [u, v] of queries) {
            adj[u].push(v);
            if (dist[u] + 1 < dist[v]) {
                dist[v] = dist[u] + 1;
                const queue = [v];
                for (let head = 0; head < queue.length; head++) {
                    const cur = queue[head];
                    for (const nxt of adj[cur]) {
                        if (dist[cur] + 1 < dist[nxt]) {
                            dist[nxt] = dist[cur] + 1;
                            queue.push(nxt);
                        }
                    }
                }
            }
            res.push(dist[n - 1]);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] ShortestDistanceAfterQueries(int n, int[][] queries) {
        var adj = new List<int>[n];
        int[] dist = new int[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
            if (i + 1 < n) {
                adj[i].Add(i + 1);
            }
            dist[i] = i;
        }

        int[] res = new int[queries.Length];
        var queue = new Queue<int>();

        for (int k = 0; k < queries.Length; k++) {
            int u = queries[k][0];
            int v = queries[k][1];
            adj[u].Add(v);
            if (dist[u] + 1 < dist[v]) {
                dist[v] = dist[u] + 1;
                queue.Enqueue(v);
                while (queue.Count > 0) {
                    int cur = queue.Dequeue();
                    foreach (int nxt in adj[cur]) {
                        if (dist[cur] + 1 < dist[nxt]) {
                            dist[nxt] = dist[cur] + 1;
                            queue.Enqueue(nxt);
                        }
                    }
                }
            }
            res[k] = dist[n - 1];
        }

        return res;
    }
}
```

```go
func shortestDistanceAfterQueries(n int, queries [][]int) []int {
	adj := make([][]int, n)
	dist := make([]int, n)
	for i := 0; i < n; i++ {
		if i+1 < n {
			adj[i] = []int{i + 1}
		}
		dist[i] = i
	}

	res := make([]int, len(queries))
	for k, q := range queries {
		u, v := q[0], q[1]
		adj[u] = append(adj[u], v)
		if dist[u]+1 < dist[v] {
			dist[v] = dist[u] + 1
			queue := []int{v}
			for head := 0; head < len(queue); head++ {
				cur := queue[head]
				for _, nxt := range adj[cur] {
					if dist[cur]+1 < dist[nxt] {
						dist[nxt] = dist[cur] + 1
						queue = append(queue, nxt)
					}
				}
			}
		}
		res[k] = dist[n-1]
	}

	return res
}
```

```kotlin
class Solution {
    fun shortestDistanceAfterQueries(n: Int, queries: Array<IntArray>): IntArray {
        val adj = Array(n) { mutableListOf<Int>() }
        val dist = IntArray(n) { it }
        for (i in 0 until n - 1) {
            adj[i].add(i + 1)
        }

        val res = IntArray(queries.size)
        val queue = ArrayDeque<Int>()

        for (k in queries.indices) {
            val u = queries[k][0]
            val v = queries[k][1]
            adj[u].add(v)
            if (dist[u] + 1 < dist[v]) {
                dist[v] = dist[u] + 1
                queue.addLast(v)
                while (queue.isNotEmpty()) {
                    val cur = queue.removeFirst()
                    for (nxt in adj[cur]) {
                        if (dist[cur] + 1 < dist[nxt]) {
                            dist[nxt] = dist[cur] + 1
                            queue.addLast(nxt)
                        }
                    }
                }
            }
            res[k] = dist[n - 1]
        }

        return res
    }
}
```

```swift
class Solution {
    func shortestDistanceAfterQueries(_ n: Int, _ queries: [[Int]]) -> [Int] {
        var adj = (0..<n).map { $0 + 1 < n ? [$0 + 1] : [] }
        var dist = Array(0..<n)
        var res = [Int]()
        res.reserveCapacity(queries.count)

        for q in queries {
            let u = q[0], v = q[1]
            adj[u].append(v)
            if dist[u] + 1 < dist[v] {
                dist[v] = dist[u] + 1
                var queue = [v]
                var head = 0
                while head < queue.count {
                    let cur = queue[head]
                    head += 1
                    for nxt in adj[cur] where dist[cur] + 1 < dist[nxt] {
                        dist[nxt] = dist[cur] + 1
                        queue.append(nxt)
                    }
                }
            }
            res.append(dist[n - 1])
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn shortest_distance_after_queries(n: i32, queries: Vec<Vec<i32>>) -> Vec<i32> {
        let n = n as usize;
        let mut adj = vec![Vec::new(); n];
        let mut dist: Vec<i32> = (0..n as i32).collect();
        for i in 0..n - 1 {
            adj[i].push(i + 1);
        }

        let mut res = Vec::with_capacity(queries.len());
        for q in queries {
            let u = q[0] as usize;
            let v = q[1] as usize;
            adj[u].push(v);
            if dist[u] + 1 < dist[v] {
                dist[v] = dist[u] + 1;
                let mut queue = vec![v];
                let mut head = 0;
                while head < queue.len() {
                    let cur = queue[head];
                    head += 1;
                    for &nxt in &adj[cur] {
                        if dist[cur] + 1 < dist[nxt] {
                            dist[nxt] = dist[cur] + 1;
                            queue.push(nxt);
                        }
                    }
                }
            }
            res.push(dist[n - 1]);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} queries
     * @return {number[]}
     */
    shortestDistanceAfterQueries(n: number, queries: number[][]): number[] {
        const adj: number[][] = Array.from({ length: n }, (_, i) =>
            i + 1 < n ? [i + 1] : [],
        );
        const dist: number[] = Array.from({ length: n }, (_, i) => i);
        const res: number[] = [];

        for (const [u, v] of queries) {
            adj[u].push(v);
            if (dist[u] + 1 < dist[v]) {
                dist[v] = dist[u] + 1;
                const queue: number[] = [v];
                for (let head = 0; head < queue.length; head++) {
                    const cur = queue[head];
                    for (const nxt of adj[cur]) {
                        if (dist[cur] + 1 < dist[nxt]) {
                            dist[nxt] = dist[cur] + 1;
                            queue.push(nxt);
                        }
                    }
                }
            }
            res.push(dist[n - 1]);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(q + \min(n, q) \cdot (n + q))$
- Space complexity: $O(n + q)$

> Where $n$ is the number of cities and $q$ is the number of queries. In a single BFS, each city is enqueued at most once ($O(n + q)$ per query), and across all queries combined, each city's distance can decrease at most $n$ times (bounding total edge relaxations by $O(n \cdot (n + q))$).

---

## Common Pitfalls

### Skipping Graph Updates When an Edge Does Not Immediately Help

In the DP and incremental BFS approaches, a newly added road `u -> v` might not improve `dist[v]` right away (when `dist[u] + 1 >= dist[v]`), yet it can still become part of a shorter path once a later query reduces `dist[u]`. Always append `v` to `adj[u]` before checking whether `dist[u] + 1 < dist[v]`.

### Treating Roads as Bidirectional

Every road in this problem is one-way from `u` to `v` (`u < v`). Adding reverse edges `v -> u` breaks both the problem rules and the DAG property, producing shorter paths that are not legally traversable.

### Stopping Incremental BFS Too Early

Unlike a fresh BFS from city `0` where the first time you dequeue `n - 1` is guaranteed to be optimal, in incremental BFS you should not break early when reaching `n - 1` unless you also update the remaining improved nodes in the queue—leaving stale `dist` values at intermediate cities can corrupt future queries.
