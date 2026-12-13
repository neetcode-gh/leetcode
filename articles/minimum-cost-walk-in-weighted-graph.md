## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bitwise AND Properties** - Knowing that bitwise AND is monotonically non-increasing (`a & b <= a`) and idempotent (`a & a == a`)
- **Connected Components (BFS / DFS)** - Partitioning an undirected graph into connected components
- **Disjoint Set Union (Union-Find)** - Merging components and maintaining per-component aggregate metadata

---

## 1. Breadth-First Search (Connected Components)

### Intuition

The bitwise AND of integers can never increase as more weights are included (`a & b <= a`), and traversing the same edge multiple times does not change the result (`w & w == w`). Because a walk is allowed to revisit vertices and edges freely, any walk between two vertices `start` and `end` in the same connected component can take detours to traverse **every** edge in that component and then continue to `end`.

Therefore, the minimum possible walk cost between any two connected vertices is simply the **bitwise AND of all edge weights in their connected component**. If `start` and `end` lie in different components, no walk exists and the answer is `-1`.

### Algorithm

1. Build an undirected adjacency list `adj` where each entry stores `(neighbor, weight)`.
2. Maintain an array `compId` of size `n` initialized to `-1`, and a list `compCost` storing the bitwise AND cost of each connected component.
3. For each vertex `i` from `0` to `n - 1`:
   - If `compId[i] != -1`, skip it.
   - Start a new component ID `cid` with `cost = -1` (all bits set to `1` in two's complement, which is the identity element for bitwise AND).
   - Run BFS from `i`, assigning `compId[u] = cid`. For every incident edge `(v, w)` of `u`, update `cost &= w` before checking whether `v` was already visited (so parallel edges and cycle edges are included), and enqueue `v` if `compId[v] == -1`.
   - Append `cost` to `compCost`.
4. For each query `[s, t]`, return `compCost[compId[s]]` if `compId[s] == compId[t]`, otherwise `-1`.

::tabs-start

```python
class Solution:
    def minimumCost(self, n: int, edges: List[List[int]], query: List[List[int]]) -> List[int]:
        adj = [[] for _ in range(n)]
        for u, v, w in edges:
            adj[u].append((v, w))
            adj[v].append((u, w))

        comp_id = [-1] * n
        comp_cost = []

        for i in range(n):
            if comp_id[i] != -1:
                continue
            cid = len(comp_cost)
            comp_id[i] = cid
            cost = -1
            queue = deque([i])

            while queue:
                u = queue.popleft()
                for v, w in adj[u]:
                    cost &= w
                    if comp_id[v] == -1:
                        comp_id[v] = cid
                        queue.append(v)

            comp_cost.append(cost)

        return [
            comp_cost[comp_id[s]] if comp_id[s] == comp_id[t] else -1
            for s, t in query
        ]
```

```java
class Solution {
    public int[] minimumCost(int n, int[][] edges, int[][] query) {
        List<List<int[]>> adj = new ArrayList<>(n);
        for (int i = 0; i < n; i++) {
            adj.add(new ArrayList<>());
        }
        for (int[] e : edges) {
            adj.get(e[0]).add(new int[]{e[1], e[2]});
            adj.get(e[1]).add(new int[]{e[0], e[2]});
        }

        int[] compId = new int[n];
        Arrays.fill(compId, -1);
        List<Integer> compCost = new ArrayList<>();

        for (int i = 0; i < n; i++) {
            if (compId[i] != -1) {
                continue;
            }
            int cid = compCost.size();
            compId[i] = cid;
            int cost = -1;
            Queue<Integer> queue = new ArrayDeque<>();
            queue.offer(i);

            while (!queue.isEmpty()) {
                int u = queue.poll();
                for (int[] edge : adj.get(u)) {
                    int v = edge[0], w = edge[1];
                    cost &= w;
                    if (compId[v] == -1) {
                        compId[v] = cid;
                        queue.offer(v);
                    }
                }
            }
            compCost.add(cost);
        }

        int[] res = new int[query.length];
        for (int i = 0; i < query.length; i++) {
            int s = query[i][0], t = query[i][1];
            res[i] = compId[s] == compId[t] ? compCost.get(compId[s]) : -1;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> minimumCost(int n, vector<vector<int>>& edges, vector<vector<int>>& query) {
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& e : edges) {
            adj[e[0]].push_back({e[1], e[2]});
            adj[e[1]].push_back({e[0], e[2]});
        }

        vector<int> compId(n, -1);
        vector<int> compCost;

        for (int i = 0; i < n; i++) {
            if (compId[i] != -1) {
                continue;
            }
            int cid = compCost.size();
            compId[i] = cid;
            int cost = -1;
            queue<int> q;
            q.push(i);

            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (auto [v, w] : adj[u]) {
                    cost &= w;
                    if (compId[v] == -1) {
                        compId[v] = cid;
                        q.push(v);
                    }
                }
            }
            compCost.push_back(cost);
        }

        vector<int> res;
        res.reserve(query.size());
        for (const auto& q : query) {
            int s = q[0], t = q[1];
            res.push_back(compId[s] == compId[t] ? compCost[compId[s]] : -1);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @param {number[][]} query
     * @return {number[]}
     */
    minimumCost(n, edges, query) {
        const adj = Array.from({ length: n }, () => []);
        for (const [u, v, w] of edges) {
            adj[u].push([v, w]);
            adj[v].push([u, w]);
        }

        const compId = new Array(n).fill(-1);
        const compCost = [];

        for (let i = 0; i < n; i++) {
            if (compId[i] !== -1) continue;
            const cid = compCost.length;
            compId[i] = cid;
            let cost = -1;
            const queue = [i];
            let head = 0;

            while (head < queue.length) {
                const u = queue[head++];
                for (const [v, w] of adj[u]) {
                    cost &= w;
                    if (compId[v] === -1) {
                        compId[v] = cid;
                        queue.push(v);
                    }
                }
            }
            compCost.push(cost);
        }

        return query.map(([s, t]) =>
            compId[s] === compId[t] ? compCost[compId[s]] : -1,
        );
    }
}
```

```csharp
public class Solution {
    public int[] MinimumCost(int n, int[][] edges, int[][] query) {
        List<(int v, int w)>[] adj = new List<(int, int)>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<(int, int)>();
        }
        foreach (int[] e in edges) {
            adj[e[0]].Add((e[1], e[2]));
            adj[e[1]].Add((e[0], e[2]));
        }

        int[] compId = new int[n];
        Array.Fill(compId, -1);
        List<int> compCost = new List<int>();

        for (int i = 0; i < n; i++) {
            if (compId[i] != -1) {
                continue;
            }
            int cid = compCost.Count;
            compId[i] = cid;
            int cost = -1;
            Queue<int> queue = new Queue<int>();
            queue.Enqueue(i);

            while (queue.Count > 0) {
                int u = queue.Dequeue();
                foreach (var (v, w) in adj[u]) {
                    cost &= w;
                    if (compId[v] == -1) {
                        compId[v] = cid;
                        queue.Enqueue(v);
                    }
                }
            }
            compCost.Add(cost);
        }

        int[] res = new int[query.Length];
        for (int i = 0; i < query.Length; i++) {
            int s = query[i][0], t = query[i][1];
            res[i] = compId[s] == compId[t] ? compCost[compId[s]] : -1;
        }
        return res;
    }
}
```

```go
func minimumCost(n int, edges [][]int, query [][]int) []int {
    type pair struct {
        v, w int
    }
    adj := make([][]pair, n)
    for _, e := range edges {
        adj[e[0]] = append(adj[e[0]], pair{e[1], e[2]})
        adj[e[1]] = append(adj[e[1]], pair{e[0], e[2]})
    }

    compId := make([]int, n)
    for i := range compId {
        compId[i] = -1
    }
    var compCost []int

    for i := 0; i < n; i++ {
        if compId[i] != -1 {
            continue
        }
        cid := len(compCost)
        compId[i] = cid
        cost := -1
        queue := []int{i}

        for head := 0; head < len(queue); head++ {
            u := queue[head]
            for _, edge := range adj[u] {
                cost &= edge.w
                if compId[edge.v] == -1 {
                    compId[edge.v] = cid
                    queue = append(queue, edge.v)
                }
            }
        }
        compCost = append(compCost, cost)
    }

    res := make([]int, len(query))
    for i, q := range query {
        s, t := q[0], q[1]
        if compId[s] == compId[t] {
            res[i] = compCost[compId[s]]
        } else {
            res[i] = -1
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun minimumCost(n: Int, edges: Array<IntArray>, query: Array<IntArray>): IntArray {
        val adj = Array(n) { ArrayList<IntArray>() }
        for (e in edges) {
            adj[e[0]].add(intArrayOf(e[1], e[2]))
            adj[e[1]].add(intArrayOf(e[0], e[2]))
        }

        val compId = IntArray(n) { -1 }
        val compCost = ArrayList<Int>()

        for (i in 0 until n) {
            if (compId[i] != -1) continue
            val cid = compCost.size
            compId[i] = cid
            var cost = -1
            val queue = ArrayDeque<Int>()
            queue.addLast(i)

            while (queue.isNotEmpty()) {
                val u = queue.removeFirst()
                for (edge in adj[u]) {
                    val v = edge[0]
                    val w = edge[1]
                    cost = cost and w
                    if (compId[v] == -1) {
                        compId[v] = cid
                        queue.addLast(v)
                    }
                }
            }
            compCost.add(cost)
        }

        return IntArray(query.size) { i ->
            val s = query[i][0]
            val t = query[i][1]
            if (compId[s] == compId[t]) compCost[compId[s]] else -1
        }
    }
}
```

```swift
class Solution {
    func minimumCost(_ n: Int, _ edges: [[Int]], _ query: [[Int]]) -> [Int] {
        var adj = Array(repeating: [(Int, Int)](), count: n)
        for e in edges {
            adj[e[0]].append((e[1], e[2]))
            adj[e[1]].append((e[0], e[2]))
        }

        var compId = Array(repeating: -1, count: n)
        var compCost = [Int]()

        for i in 0..<n {
            if compId[i] != -1 { continue }
            let cid = compCost.count
            compId[i] = cid
            var cost = -1
            var queue = [i]
            var head = 0

            while head < queue.count {
                let u = queue[head]
                head += 1
                for (v, w) in adj[u] {
                    cost &= w
                    if compId[v] == -1 {
                        compId[v] = cid
                        queue.append(v)
                    }
                }
            }
            compCost.append(cost)
        }

        return query.map { q in
            let s = q[0], t = q[1]
            return compId[s] == compId[t] ? compCost[compId[s]] : -1
        }
    }
}
```

```rust
impl Solution {
    pub fn minimum_cost(n: i32, edges: Vec<Vec<i32>>, query: Vec<Vec<i32>>) -> Vec<i32> {
        let n = n as usize;
        let mut adj = vec![vec![]; n];
        for e in &edges {
            let (u, v, w) = (e[0] as usize, e[1] as usize, e[2]);
            adj[u].push((v, w));
            adj[v].push((u, w));
        }

        let mut comp_id = vec![-1i32; n];
        let mut comp_cost = Vec::new();

        for i in 0..n {
            if comp_id[i] != -1 {
                continue;
            }
            let cid = comp_cost.len() as i32;
            comp_id[i] = cid;
            let mut cost = -1i32;
            let mut queue = std::collections::VecDeque::new();
            queue.push_back(i);

            while let Some(u) = queue.pop_front() {
                for &(v, w) in &adj[u] {
                    cost &= w;
                    if comp_id[v] == -1 {
                        comp_id[v] = cid;
                        queue.push_back(v);
                    }
                }
            }
            comp_cost.push(cost);
        }

        query
            .iter()
            .map(|q| {
                let (s, t) = (q[0] as usize, q[1] as usize);
                if comp_id[s] == comp_id[t] {
                    comp_cost[comp_id[s] as usize]
                } else {
                    -1
                }
            })
            .collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @param {number[][]} query
     * @return {number[]}
     */
    minimumCost(n: number, edges: number[][], query: number[][]): number[] {
        const adj: [number, number][][] = Array.from({ length: n }, () => []);
        for (const [u, v, w] of edges) {
            adj[u].push([v, w]);
            adj[v].push([u, w]);
        }

        const compId: number[] = new Array(n).fill(-1);
        const compCost: number[] = [];

        for (let i = 0; i < n; i++) {
            if (compId[i] !== -1) continue;
            const cid = compCost.length;
            compId[i] = cid;
            let cost = -1;
            const queue: number[] = [i];
            let head = 0;

            while (head < queue.length) {
                const u = queue[head++];
                for (const [v, w] of adj[u]) {
                    cost &= w;
                    if (compId[v] === -1) {
                        compId[v] = cid;
                        queue.push(v);
                    }
                }
            }
            compCost.push(cost);
        }

        return query.map(([s, t]) =>
            compId[s] === compId[t] ? compCost[compId[s]] : -1,
        );
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m + q)$
- Space complexity: $O(n + m)$

> Where $n$ is the number of vertices, $m$ is the number of edges, and $q$ is the number of queries (excluding the output array).

---

## 2. Disjoint Set Union (Union-Find)

### Intuition

Because we only care about connected components and the bitwise AND of all edges within each component, we do not need to build an adjacency list at all. A Disjoint Set Union (DSU) structure lets us process `edges` in a single pass while maintaining `compCost[root]` for every component root.

Whenever an edge `[u, v, w]` merges two components with roots `ra` and `rb`, the new component's cost is `compCost[ra] & compCost[rb] & w`. Even if `u` and `v` are already in the same component (`ra == rb`), we still apply `compCost[rb] &= w` so parallel edges and cycle edges are properly factored in.

### Algorithm

1. Initialize arrays `parent` (`parent[i] = i`), `size` (all `1`), and `compCost` (all `-1`, representing all 1-bits) of size `n`.
2. Implement iterative `find(x)` with path halving so deep chains never cause recursion stack overflow.
3. For each edge `[u, v, w]` in `edges`:
   - Find roots `ra = find(u)` and `rb = find(v)`.
   - If `ra != rb`, union by size (attaching the smaller tree under the larger root `rb`) and combine costs via `compCost[rb] &= compCost[ra]`.
   - Always update `compCost[rb] &= w` to include the current edge's weight.
4. For each query `[s, t]`, find `ra = find(s)` and `rb = find(t)`. Append `compCost[ra]` if `ra == rb`, else `-1`.

::tabs-start

```python
class Solution:
    def minimumCost(self, n: int, edges: List[List[int]], query: List[List[int]]) -> List[int]:
        parent = list(range(n))
        size = [1] * n
        comp_cost = [-1] * n

        def find(x: int) -> int:
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        for u, v, w in edges:
            ra, rb = find(u), find(v)
            if ra != rb:
                if size[ra] > size[rb]:
                    ra, rb = rb, ra
                parent[ra] = rb
                size[rb] += size[ra]
                comp_cost[rb] &= comp_cost[ra]
            comp_cost[rb] &= w

        res = []
        for s, t in query:
            ra, rb = find(s), find(t)
            res.append(comp_cost[ra] if ra == rb else -1)
        return res
```

```java
class Solution {
    private int find(int[] parent, int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    public int[] minimumCost(int n, int[][] edges, int[][] query) {
        int[] parent = new int[n];
        int[] size = new int[n];
        int[] compCost = new int[n];
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            size[i] = 1;
            compCost[i] = -1;
        }

        for (int[] e : edges) {
            int ra = find(parent, e[0]);
            int rb = find(parent, e[1]);
            if (ra != rb) {
                if (size[ra] > size[rb]) {
                    int tmp = ra;
                    ra = rb;
                    rb = tmp;
                }
                parent[ra] = rb;
                size[rb] += size[ra];
                compCost[rb] &= compCost[ra];
            }
            compCost[rb] &= e[2];
        }

        int[] res = new int[query.length];
        for (int i = 0; i < query.length; i++) {
            int ra = find(parent, query[i][0]);
            int rb = find(parent, query[i][1]);
            res[i] = ra == rb ? compCost[ra] : -1;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> minimumCost(int n, vector<vector<int>>& edges, vector<vector<int>>& query) {
        vector<int> parent(n), sz(n, 1), compCost(n, -1);
        iota(parent.begin(), parent.end(), 0);

        auto find = [&](int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        for (const auto& e : edges) {
            int ra = find(e[0]), rb = find(e[1]);
            if (ra != rb) {
                if (sz[ra] > sz[rb]) swap(ra, rb);
                parent[ra] = rb;
                sz[rb] += sz[ra];
                compCost[rb] &= compCost[ra];
            }
            compCost[rb] &= e[2];
        }

        vector<int> res;
        res.reserve(query.size());
        for (const auto& q : query) {
            int ra = find(q[0]), rb = find(q[1]);
            res.push_back(ra == rb ? compCost[ra] : -1);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @param {number[][]} query
     * @return {number[]}
     */
    minimumCost(n, edges, query) {
        const parent = Array.from({ length: n }, (_, i) => i);
        const size = new Array(n).fill(1);
        const compCost = new Array(n).fill(-1);

        const find = x => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        for (const [u, v, w] of edges) {
            let ra = find(u);
            let rb = find(v);
            if (ra !== rb) {
                if (size[ra] > size[rb]) [ra, rb] = [rb, ra];
                parent[ra] = rb;
                size[rb] += size[ra];
                compCost[rb] &= compCost[ra];
            }
            compCost[rb] &= w;
        }

        return query.map(([s, t]) => {
            const ra = find(s);
            const rb = find(t);
            return ra === rb ? compCost[ra] : -1;
        });
    }
}
```

```csharp
public class Solution {
    public int[] MinimumCost(int n, int[][] edges, int[][] query) {
        int[] parent = new int[n];
        int[] size = new int[n];
        int[] compCost = new int[n];
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            size[i] = 1;
            compCost[i] = -1;
        }

        int Find(int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        }

        foreach (int[] e in edges) {
            int ra = Find(e[0]), rb = Find(e[1]);
            if (ra != rb) {
                if (size[ra] > size[rb]) {
                    int tmp = ra;
                    ra = rb;
                    rb = tmp;
                }
                parent[ra] = rb;
                size[rb] += size[ra];
                compCost[rb] &= compCost[ra];
            }
            compCost[rb] &= e[2];
        }

        int[] res = new int[query.Length];
        for (int i = 0; i < query.Length; i++) {
            int ra = Find(query[i][0]), rb = Find(query[i][1]);
            res[i] = ra == rb ? compCost[ra] : -1;
        }
        return res;
    }
}
```

```go
func minimumCost(n int, edges [][]int, query [][]int) []int {
    parent := make([]int, n)
    size := make([]int, n)
    compCost := make([]int, n)
    for i := 0; i < n; i++ {
        parent[i] = i
        size[i] = 1
        compCost[i] = -1
    }

    find := func(x int) int {
        for parent[x] != x {
            parent[x] = parent[parent[x]]
            x = parent[x]
        }
        return x
    }

    for _, e := range edges {
        ra, rb := find(e[0]), find(e[1])
        if ra != rb {
            if size[ra] > size[rb] {
                ra, rb = rb, ra
            }
            parent[ra] = rb
            size[rb] += size[ra]
            compCost[rb] &= compCost[ra]
        }
        compCost[rb] &= e[2]
    }

    res := make([]int, len(query))
    for i, q := range query {
        ra, rb := find(q[0]), find(q[1])
        if ra == rb {
            res[i] = compCost[ra]
        } else {
            res[i] = -1
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun minimumCost(n: Int, edges: Array<IntArray>, query: Array<IntArray>): IntArray {
        val parent = IntArray(n) { it }
        val size = IntArray(n) { 1 }
        val compCost = IntArray(n) { -1 }

        fun find(node: Int): Int {
            var x = node
            while (parent[x] != x) {
                parent[x] = parent[parent[x]]
                x = parent[x]
            }
            return x
        }

        for (e in edges) {
            var ra = find(e[0])
            var rb = find(e[1])
            if (ra != rb) {
                if (size[ra] > size[rb]) {
                    val tmp = ra
                    ra = rb
                    rb = tmp
                }
                parent[ra] = rb
                size[rb] += size[ra]
                compCost[rb] = compCost[rb] and compCost[ra]
            }
            compCost[rb] = compCost[rb] and e[2]
        }

        return IntArray(query.size) { i ->
            val ra = find(query[i][0])
            val rb = find(query[i][1])
            if (ra == rb) compCost[ra] else -1
        }
    }
}
```

```swift
class Solution {
    func minimumCost(_ n: Int, _ edges: [[Int]], _ query: [[Int]]) -> [Int] {
        var parent = Array(0..<n)
        var size = Array(repeating: 1, count: n)
        var compCost = Array(repeating: -1, count: n)

        func find(_ node: Int) -> Int {
            var x = node
            while parent[x] != x {
                parent[x] = parent[parent[x]]
                x = parent[x]
            }
            return x
        }

        for e in edges {
            var ra = find(e[0])
            var rb = find(e[1])
            if ra != rb {
                if size[ra] > size[rb] { swap(&ra, &rb) }
                parent[ra] = rb
                size[rb] += size[ra]
                compCost[rb] &= compCost[ra]
            }
            compCost[rb] &= e[2]
        }

        return query.map { q in
            let ra = find(q[0])
            let rb = find(q[1])
            return ra == rb ? compCost[ra] : -1
        }
    }
}
```

```rust
impl Solution {
    pub fn minimum_cost(n: i32, edges: Vec<Vec<i32>>, query: Vec<Vec<i32>>) -> Vec<i32> {
        let n = n as usize;
        let mut parent: Vec<usize> = (0..n).collect();
        let mut size = vec![1usize; n];
        let mut comp_cost = vec![-1i32; n];

        fn find(parent: &mut [usize], mut x: usize) -> usize {
            while parent[x] != x {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            x
        }

        for e in &edges {
            let mut ra = find(&mut parent, e[0] as usize);
            let mut rb = find(&mut parent, e[1] as usize);
            if ra != rb {
                if size[ra] > size[rb] {
                    std::mem::swap(&mut ra, &mut rb);
                }
                parent[ra] = rb;
                size[rb] += size[ra];
                comp_cost[rb] &= comp_cost[ra];
            }
            comp_cost[rb] &= e[2];
        }

        query
            .iter()
            .map(|q| {
                let ra = find(&mut parent, q[0] as usize);
                let rb = find(&mut parent, q[1] as usize);
                if ra == rb {
                    comp_cost[ra]
                } else {
                    -1
                }
            })
            .collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @param {number[][]} query
     * @return {number[]}
     */
    minimumCost(n: number, edges: number[][], query: number[][]): number[] {
        const parent: number[] = Array.from({ length: n }, (_, i) => i);
        const size: number[] = new Array(n).fill(1);
        const compCost: number[] = new Array(n).fill(-1);

        const find = (x: number): number => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        for (const [u, v, w] of edges) {
            let ra = find(u);
            let rb = find(v);
            if (ra !== rb) {
                if (size[ra] > size[rb]) [ra, rb] = [rb, ra];
                parent[ra] = rb;
                size[rb] += size[ra];
                compCost[rb] &= compCost[ra];
            }
            compCost[rb] &= w;
        }

        return query.map(([s, t]) => {
            const ra = find(s);
            const rb = find(t);
            return ra === rb ? compCost[ra] : -1;
        });
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + m + q) \cdot \alpha(n))$
- Space complexity: $O(n)$

> Where $n$ is the number of vertices, $m$ is the number of edges, $q$ is the number of queries, and $\alpha$ is the inverse Ackermann function (excluding the output array).

---

## Common Pitfalls

### Skipping Edge Weights When Endpoints Are Already Connected

In both BFS and Union-Find, an edge whose endpoints are already visited or already in the same component (such as a parallel edge or a cycle edge) can still clear additional bits and lower the component's bitwise AND cost. Always apply `cost &= w` for **every** edge, even when `find(u) == find(v)` or when the neighbor was already visited.

### Initializing the Component Cost to `0` or `Integer.MAX_VALUE` Improperly

Initializing the component AND accumulator to `0` forces every bitwise AND result to remain `0`. Using `-1` (all bits set in two's complement) guarantees `-1 & w == w` for every non-negative weight `w` without depending on an arbitrary upper bound like `131071`.

### Treating the Problem as a Simple Shortest Path Search

Running Dijkstra's algorithm or restricting walks to simple paths fails because revisiting vertices and edges can strictly decrease the bitwise AND cost (for example, detouring across an extra edge and walking back). Recognizing that every edge in the connected component can be included reduces the problem from shortest paths to connected components.
