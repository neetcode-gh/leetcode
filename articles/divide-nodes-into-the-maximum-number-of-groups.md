## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bipartite Graphs & 2-Coloring** - Detecting odd-length cycles using BFS or DFS graph coloring
- **Breadth-First Search (BFS)** - Computing shortest-path layers from any starting vertex
- **Connected Components & Union-Find (DSU)** - Grouping disconnected subgraphs so each component can be optimized independently

---

## 1. Bipartite Coloring + BFS per Component

### Intuition

Every edge `(u, v)` requires `|group[u] - group[v]| == 1`, meaning adjacent nodes must always have opposite parity (one odd group, one even group). Therefore, a valid grouping exists **if and only if** the graph is **bipartite** (contains no odd-length cycle).

Because disconnected components share no edges, their group ranges can be placed back-to-back without conflict, so the total answer is the sum of the maximum number of groups achievable in each connected component independently.

Within a single connected bipartite component $C$:
- If we place a chosen node `s` in group `1`, every node `v` can be at most `1 + dist(s, v)` because each edge changes the group index by at most `1`.
- Conversely, assigning `group[v] = 1 + dist(s, v)` (the BFS layers starting from `s`) is always valid: BFS guarantees `|dist(s, u) - dist(s, v)| <= 1` for every edge `(u, v)`, and bipartiteness rules out `dist(s, u) == dist(s, v)`, forcing `|group[u] - group[v]| == 1`.

Thus, the maximum number of groups for component $C$ is simply the largest BFS layer count over all starting nodes $s \in C$.

### Algorithm

1. Build an undirected adjacency list `adj` for nodes `1` through `n`.
2. Initialize a `color` array of size `n + 1` with `0` (`0` = unvisited, `1` and `-1` = the two colors).
3. For each unvisited node `i` from `1` to `n`:
   - Run BFS from `i` to collect all nodes in its connected component `comp` while 2-coloring it.
   - If any edge connects two nodes of the same color, immediately return `-1`.
   - For every node `start` in `comp`, run BFS from `start` to count the number of BFS layers (`maxDist + 1`) and track the maximum `compMax`.
   - Add `compMax` to `totalGroups`.
4. Return `totalGroups`.

::tabs-start

```python
class Solution:
    def magnificentSets(self, n: int, edges: List[List[int]]) -> int:
        adj = [[] for _ in range(n + 1)]
        for u, v in edges:
            adj[u].append(v)
            adj[v].append(u)

        color = [0] * (n + 1)

        def bfsDepth(start: int) -> int:
            dist = [-1] * (n + 1)
            dist[start] = 1
            queue = deque([start])
            maxLayer = 1
            while queue:
                u = queue.popleft()
                for v in adj[u]:
                    if dist[v] == -1:
                        dist[v] = dist[u] + 1
                        maxLayer = max(maxLayer, dist[v])
                        queue.append(v)
            return maxLayer

        totalGroups = 0
        for i in range(1, n + 1):
            if color[i] != 0:
                continue
            comp = [i]
            color[i] = 1
            queue = deque([i])
            while queue:
                u = queue.popleft()
                for v in adj[u]:
                    if color[v] == 0:
                        color[v] = -color[u]
                        comp.append(v)
                        queue.append(v)
                    elif color[v] == color[u]:
                        return -1

            compMax = 0
            for node in comp:
                compMax = max(compMax, bfsDepth(node))
            totalGroups += compMax

        return totalGroups
```

```java
public class Solution {
    public int magnificentSets(int n, int[][] edges) {
        List<Integer>[] adj = new ArrayList[n + 1];
        for (int i = 1; i <= n; i++) {
            adj[i] = new ArrayList<>();
        }
        for (int[] e : edges) {
            adj[e[0]].add(e[1]);
            adj[e[1]].add(e[0]);
        }

        int[] color = new int[n + 1];
        int totalGroups = 0;

        for (int i = 1; i <= n; i++) {
            if (color[i] != 0) {
                continue;
            }
            List<Integer> comp = new ArrayList<>();
            Deque<Integer> queue = new ArrayDeque<>();
            color[i] = 1;
            comp.add(i);
            queue.offer(i);

            while (!queue.isEmpty()) {
                int u = queue.poll();
                for (int v : adj[u]) {
                    if (color[v] == 0) {
                        color[v] = -color[u];
                        comp.add(v);
                        queue.offer(v);
                    } else if (color[v] == color[u]) {
                        return -1;
                    }
                }
            }

            int compMax = 0;
            for (int node : comp) {
                compMax = Math.max(compMax, bfsDepth(node, n, adj));
            }
            totalGroups += compMax;
        }

        return totalGroups;
    }

    private int bfsDepth(int start, int n, List<Integer>[] adj) {
        int[] dist = new int[n + 1];
        dist[start] = 1;
        Deque<Integer> queue = new ArrayDeque<>();
        queue.offer(start);
        int maxLayer = 1;

        while (!queue.isEmpty()) {
            int u = queue.poll();
            for (int v : adj[u]) {
                if (dist[v] == 0) {
                    dist[v] = dist[u] + 1;
                    maxLayer = Math.max(maxLayer, dist[v]);
                    queue.offer(v);
                }
            }
        }

        return maxLayer;
    }
}
```

```cpp
class Solution {
public:
    int magnificentSets(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n + 1);
        for (const auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        vector<int> color(n + 1, 0);
        int totalGroups = 0;

        for (int i = 1; i <= n; i++) {
            if (color[i] != 0) {
                continue;
            }
            vector<int> comp = {i};
            queue<int> q;
            color[i] = 1;
            q.push(i);

            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (int v : adj[u]) {
                    if (color[v] == 0) {
                        color[v] = -color[u];
                        comp.push_back(v);
                        q.push(v);
                    } else if (color[v] == color[u]) {
                        return -1;
                    }
                }
            }

            int compMax = 0;
            for (int node : comp) {
                compMax = max(compMax, bfsDepth(node, n, adj));
            }
            totalGroups += compMax;
        }

        return totalGroups;
    }

private:
    int bfsDepth(int start, int n, const vector<vector<int>>& adj) {
        vector<int> dist(n + 1, 0);
        dist[start] = 1;
        queue<int> q;
        q.push(start);
        int maxLayer = 1;

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (dist[v] == 0) {
                    dist[v] = dist[u] + 1;
                    maxLayer = max(maxLayer, dist[v]);
                    q.push(v);
                }
            }
        }

        return maxLayer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @returns {number}
     */
    magnificentSets(n, edges) {
        const adj = Array.from({ length: n + 1 }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const bfsDepth = (start) => {
            const dist = Array(n + 1).fill(0);
            dist[start] = 1;
            const queue = [start];
            let head = 0;
            let maxLayer = 1;

            while (head < queue.length) {
                const u = queue[head++];
                for (const v of adj[u]) {
                    if (dist[v] === 0) {
                        dist[v] = dist[u] + 1;
                        if (dist[v] > maxLayer) maxLayer = dist[v];
                        queue.push(v);
                    }
                }
            }
            return maxLayer;
        };

        const color = Array(n + 1).fill(0);
        let totalGroups = 0;

        for (let i = 1; i <= n; i++) {
            if (color[i] !== 0) continue;
            const comp = [i];
            color[i] = 1;
            let head = 0;
            while (head < comp.length) {
                const u = comp[head++];
                for (const v of adj[u]) {
                    if (color[v] === 0) {
                        color[v] = -color[u];
                        comp.push(v);
                    } else if (color[v] === color[u]) {
                        return -1;
                    }
                }
            }

            let compMax = 0;
            for (const node of comp) {
                compMax = Math.max(compMax, bfsDepth(node));
            }
            totalGroups += compMax;
        }

        return totalGroups;
    }
}
```

```csharp
public class Solution {
    public int MagnificentSets(int n, int[][] edges) {
        var adj = new List<int>[n + 1];
        for (int i = 1; i <= n; i++) {
            adj[i] = new List<int>();
        }
        foreach (var e in edges) {
            adj[e[0]].Add(e[1]);
            adj[e[1]].Add(e[0]);
        }

        int[] color = new int[n + 1];
        int totalGroups = 0;

        for (int i = 1; i <= n; i++) {
            if (color[i] != 0) {
                continue;
            }
            var comp = new List<int> { i };
            var queue = new Queue<int>();
            color[i] = 1;
            queue.Enqueue(i);

            while (queue.Count > 0) {
                int u = queue.Dequeue();
                foreach (int v in adj[u]) {
                    if (color[v] == 0) {
                        color[v] = -color[u];
                        comp.Add(v);
                        queue.Enqueue(v);
                    } else if (color[v] == color[u]) {
                        return -1;
                    }
                }
            }

            int compMax = 0;
            foreach (int node in comp) {
                compMax = Math.Max(compMax, BfsDepth(node, n, adj));
            }
            totalGroups += compMax;
        }

        return totalGroups;
    }

    private int BfsDepth(int start, int n, List<int>[] adj) {
        int[] dist = new int[n + 1];
        dist[start] = 1;
        var queue = new Queue<int>();
        queue.Enqueue(start);
        int maxLayer = 1;

        while (queue.Count > 0) {
            int u = queue.Dequeue();
            foreach (int v in adj[u]) {
                if (dist[v] == 0) {
                    dist[v] = dist[u] + 1;
                    if (dist[v] > maxLayer) maxLayer = dist[v];
                    queue.Enqueue(v);
                }
            }
        }

        return maxLayer;
    }
}
```

```go
func magnificentSets(n int, edges [][]int) int {
    adj := make([][]int, n+1)
    for _, e := range edges {
        adj[e[0]] = append(adj[e[0]], e[1])
        adj[e[1]] = append(adj[e[1]], e[0])
    }

    bfsDepth := func(start int) int {
        dist := make([]int, n+1)
        dist[start] = 1
        queue := []int{start}
        maxLayer := 1
        for head := 0; head < len(queue); head++ {
            u := queue[head]
            for _, v := range adj[u] {
                if dist[v] == 0 {
                    dist[v] = dist[u] + 1
                    if dist[v] > maxLayer {
                        maxLayer = dist[v]
                    }
                    queue = append(queue, v)
                }
            }
        }
        return maxLayer
    }

    color := make([]int, n+1)
    totalGroups := 0

    for i := 1; i <= n; i++ {
        if color[i] != 0 {
            continue
        }
        comp := []int{i}
        color[i] = 1
        for head := 0; head < len(comp); head++ {
            u := comp[head]
            for _, v := range adj[u] {
                if color[v] == 0 {
                    color[v] = -color[u]
                    comp = append(comp, v)
                } else if color[v] == color[u] {
                    return -1
                }
            }
        }

        compMax := 0
        for _, node := range comp {
            depth := bfsDepth(node)
            if depth > compMax {
                compMax = depth
            }
        }
        totalGroups += compMax
    }

    return totalGroups
}
```

```kotlin
class Solution {
    fun magnificentSets(n: Int, edges: Array<IntArray>): Int {
        val adj = Array(n + 1) { mutableListOf<Int>() }
        for (e in edges) {
            adj[e[0]].add(e[1])
            adj[e[1]].add(e[0])
        }

        fun bfsDepth(start: Int): Int {
            val dist = IntArray(n + 1)
            dist[start] = 1
            val queue = java.util.ArrayDeque<Int>()
            queue.add(start)
            var maxLayer = 1
            while (queue.isNotEmpty()) {
                val u = queue.poll()
                for (v in adj[u]) {
                    if (dist[v] == 0) {
                        dist[v] = dist[u] + 1
                        if (dist[v] > maxLayer) maxLayer = dist[v]
                        queue.add(v)
                    }
                }
            }
            return maxLayer
        }

        val color = IntArray(n + 1)
        var totalGroups = 0

        for (i in 1..n) {
            if (color[i] != 0) continue
            val comp = mutableListOf(i)
            color[i] = 1
            var head = 0
            while (head < comp.size) {
                val u = comp[head++]
                for (v in adj[u]) {
                    if (color[v] == 0) {
                        color[v] = -color[u]
                        comp.add(v)
                    } else if (color[v] == color[u]) {
                        return -1
                    }
                }
            }

            var compMax = 0
            for (node in comp) {
                compMax = maxOf(compMax, bfsDepth(node))
            }
            totalGroups += compMax
        }

        return totalGroups
    }
}
```

```swift
class Solution {
    func magnificentSets(_ n: Int, _ edges: [[Int]]) -> Int {
        var adj = Array(repeating: [Int](), count: n + 1)
        for e in edges {
            adj[e[0]].append(e[1])
            adj[e[1]].append(e[0])
        }

        func bfsDepth(_ start: Int) -> Int {
            var dist = Array(repeating: 0, count: n + 1)
            dist[start] = 1
            var queue = [start]
            var head = 0
            var maxLayer = 1
            while head < queue.count {
                let u = queue[head]
                head += 1
                for v in adj[u] {
                    if dist[v] == 0 {
                        dist[v] = dist[u] + 1
                        maxLayer = max(maxLayer, dist[v])
                        queue.append(v)
                    }
                }
            }
            return maxLayer
        }

        var color = Array(repeating: 0, count: n + 1)
        var totalGroups = 0

        for i in 1...n {
            if color[i] != 0 { continue }
            var comp = [i]
            color[i] = 1
            var head = 0
            while head < comp.count {
                let u = comp[head]
                head += 1
                for v in adj[u] {
                    if color[v] == 0 {
                        color[v] = -color[u]
                        comp.append(v)
                    } else if color[v] == color[u] {
                        return -1
                    }
                }
            }

            var compMax = 0
            for node in comp {
                compMax = max(compMax, bfsDepth(node))
            }
            totalGroups += compMax
        }

        return totalGroups
    }
}
```

```rust
impl Solution {
    pub fn magnificent_sets(n: i32, edges: Vec<Vec<i32>>) -> i32 {
        let n = n as usize;
        let mut adj = vec![vec![]; n + 1];
        for e in edges {
            let (u, v) = (e[0] as usize, e[1] as usize);
            adj[u].push(v);
            adj[v].push(u);
        }

        fn bfs_depth(start: usize, n: usize, adj: &[Vec<usize>]) -> i32 {
            let mut dist = vec![0i32; n + 1];
            dist[start] = 1;
            let mut queue = std::collections::VecDeque::new();
            queue.push_back(start);
            let mut max_layer = 1;
            while let Some(u) = queue.pop_front() {
                for &v in &adj[u] {
                    if dist[v] == 0 {
                        dist[v] = dist[u] + 1;
                        max_layer = max_layer.max(dist[v]);
                        queue.push_back(v);
                    }
                }
            }
            max_layer
        }

        let mut color = vec![0i32; n + 1];
        let mut total_groups = 0;

        for i in 1..=n {
            if color[i] != 0 {
                continue;
            }
            let mut comp = vec![i];
            color[i] = 1;
            let mut head = 0;
            while head < comp.len() {
                let u = comp[head];
                head += 1;
                for &v in &adj[u] {
                    if color[v] == 0 {
                        color[v] = -color[u];
                        comp.push(v);
                    } else if color[v] == color[u] {
                        return -1;
                    }
                }
            }

            let mut comp_max = 0;
            for &node in &comp {
                comp_max = comp_max.max(bfs_depth(node, n, &adj));
            }
            total_groups += comp_max;
        }

        total_groups
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @returns {number}
     */
    magnificentSets(n: number, edges: number[][]): number {
        const adj: number[][] = Array.from({ length: n + 1 }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const bfsDepth = (start: number): number => {
            const dist: number[] = Array(n + 1).fill(0);
            dist[start] = 1;
            const queue: number[] = [start];
            let head = 0;
            let maxLayer = 1;

            while (head < queue.length) {
                const u = queue[head++];
                for (const v of adj[u]) {
                    if (dist[v] === 0) {
                        dist[v] = dist[u] + 1;
                        if (dist[v] > maxLayer) maxLayer = dist[v];
                        queue.push(v);
                    }
                }
            }
            return maxLayer;
        };

        const color: number[] = Array(n + 1).fill(0);
        let totalGroups = 0;

        for (let i = 1; i <= n; i++) {
            if (color[i] !== 0) continue;
            const comp: number[] = [i];
            color[i] = 1;
            let head = 0;
            while (head < comp.length) {
                const u = comp[head++];
                for (const v of adj[u]) {
                    if (color[v] === 0) {
                        color[v] = -color[u];
                        comp.push(v);
                    } else if (color[v] === color[u]) {
                        return -1;
                    }
                }
            }

            let compMax = 0;
            for (const node of comp) {
                compMax = Math.max(compMax, bfsDepth(node));
            }
            totalGroups += compMax;
        }

        return totalGroups;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot (n + m))$
- Space complexity: $O(n + m)$

> Where $n$ is the number of nodes and $m$ is the number of edges. Bipartite coloring takes $O(n + m)$ time (returning early on odd cycles), and running BFS from each node takes $O(n + m)$ per node.

---

## 2. Union-Find + BFS

### Intuition

Instead of running a separate coloring traversal to discover components first, we can use **Union-Find (Disjoint Set Union)** to identify connected components while reading the edges. Then we run BFS from every node `start` in `1..n` and check bipartiteness directly during BFS: in an unweighted BFS tree, every edge connects vertices whose distances differ by at most `1`, so an odd cycle exists if and only if some edge connects two vertices in the **same BFS layer** (`dist[v] == dist[u]`).

Each node's BFS layer count updates `best[find(start)]` for its component's Union-Find root, and summing `best` over all roots produces the answer.

### Algorithm

1. Initialize an adjacency list `adj` and a Union-Find structure `parent[i] = i` for `i` in `1..n`.
2. For each edge `(u, v)`, add both directions to `adj` and union `u` and `v`.
3. Initialize `best` of size `n + 1` with `0`.
4. For each `start` from `1` to `n`:
   - Run BFS from `start` with `dist[start] = 1` and `maxLayer = 1`.
   - For each popped node `u` and neighbor `v`:
     - If `dist[v] == 0`, set `dist[v] = dist[u] + 1`, update `maxLayer`, and enqueue `v`.
     - Else if `dist[v] == dist[u]`, return `-1` (adjacent nodes in the same layer form an odd cycle).
   - Let `root = find(start)` and set `best[root] = max(best[root], maxLayer)`.
5. Return the sum of all entries in `best`.

::tabs-start

```python
class Solution:
    def magnificentSets(self, n: int, edges: List[List[int]]) -> int:
        adj = [[] for _ in range(n + 1)]
        parent = list(range(n + 1))

        def find(x: int) -> int:
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        for u, v in edges:
            adj[u].append(v)
            adj[v].append(u)
            ru, rv = find(u), find(v)
            if ru != rv:
                parent[ru] = rv

        best = [0] * (n + 1)
        for start in range(1, n + 1):
            dist = [0] * (n + 1)
            dist[start] = 1
            queue = deque([start])
            maxLayer = 1

            while queue:
                u = queue.popleft()
                for v in adj[u]:
                    if dist[v] == 0:
                        dist[v] = dist[u] + 1
                        maxLayer = max(maxLayer, dist[v])
                        queue.append(v)
                    elif dist[v] == dist[u]:
                        return -1

            root = find(start)
            best[root] = max(best[root], maxLayer)

        return sum(best)
```

```java
public class Solution {
    public int magnificentSets(int n, int[][] edges) {
        List<Integer>[] adj = new ArrayList[n + 1];
        int[] parent = new int[n + 1];
        for (int i = 1; i <= n; i++) {
            adj[i] = new ArrayList<>();
            parent[i] = i;
        }

        for (int[] e : edges) {
            adj[e[0]].add(e[1]);
            adj[e[1]].add(e[0]);
            int ru = find(parent, e[0]);
            int rv = find(parent, e[1]);
            if (ru != rv) {
                parent[ru] = rv;
            }
        }

        int[] best = new int[n + 1];
        for (int start = 1; start <= n; start++) {
            int[] dist = new int[n + 1];
            dist[start] = 1;
            Deque<Integer> queue = new ArrayDeque<>();
            queue.offer(start);
            int maxLayer = 1;

            while (!queue.isEmpty()) {
                int u = queue.poll();
                for (int v : adj[u]) {
                    if (dist[v] == 0) {
                        dist[v] = dist[u] + 1;
                        maxLayer = Math.max(maxLayer, dist[v]);
                        queue.offer(v);
                    } else if (dist[v] == dist[u]) {
                        return -1;
                    }
                }
            }

            int root = find(parent, start);
            best[root] = Math.max(best[root], maxLayer);
        }

        int total = 0;
        for (int val : best) {
            total += val;
        }
        return total;
    }

    private int find(int[] parent, int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }
}
```

```cpp
class Solution {
public:
    int magnificentSets(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n + 1);
        vector<int> parent(n + 1);
        iota(parent.begin(), parent.end(), 0);

        for (const auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
            int ru = find(parent, e[0]);
            int rv = find(parent, e[1]);
            if (ru != rv) {
                parent[ru] = rv;
            }
        }

        vector<int> best(n + 1, 0);
        for (int start = 1; start <= n; start++) {
            vector<int> dist(n + 1, 0);
            dist[start] = 1;
            queue<int> q;
            q.push(start);
            int maxLayer = 1;

            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (int v : adj[u]) {
                    if (dist[v] == 0) {
                        dist[v] = dist[u] + 1;
                        maxLayer = max(maxLayer, dist[v]);
                        q.push(v);
                    } else if (dist[v] == dist[u]) {
                        return -1;
                    }
                }
            }

            int root = find(parent, start);
            best[root] = max(best[root], maxLayer);
        }

        return accumulate(best.begin(), best.end(), 0);
    }

private:
    int find(vector<int>& parent, int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @returns {number}
     */
    magnificentSets(n, edges) {
        const adj = Array.from({ length: n + 1 }, () => []);
        const parent = Array.from({ length: n + 1 }, (_, i) => i);

        const find = (x) => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
            const ru = find(u);
            const rv = find(v);
            if (ru !== rv) {
                parent[ru] = rv;
            }
        }

        const best = Array(n + 1).fill(0);
        for (let start = 1; start <= n; start++) {
            const dist = Array(n + 1).fill(0);
            dist[start] = 1;
            const queue = [start];
            let head = 0;
            let maxLayer = 1;

            while (head < queue.length) {
                const u = queue[head++];
                for (const v of adj[u]) {
                    if (dist[v] === 0) {
                        dist[v] = dist[u] + 1;
                        if (dist[v] > maxLayer) maxLayer = dist[v];
                        queue.push(v);
                    } else if (dist[v] === dist[u]) {
                        return -1;
                    }
                }
            }

            const root = find(start);
            if (maxLayer > best[root]) {
                best[root] = maxLayer;
            }
        }

        return best.reduce((sum, val) => sum + val, 0);
    }
}
```

```csharp
public class Solution {
    public int MagnificentSets(int n, int[][] edges) {
        var adj = new List<int>[n + 1];
        int[] parent = new int[n + 1];
        for (int i = 1; i <= n; i++) {
            adj[i] = new List<int>();
            parent[i] = i;
        }

        foreach (var e in edges) {
            adj[e[0]].Add(e[1]);
            adj[e[1]].Add(e[0]);
            int ru = Find(parent, e[0]);
            int rv = Find(parent, e[1]);
            if (ru != rv) {
                parent[ru] = rv;
            }
        }

        int[] best = new int[n + 1];
        for (int start = 1; start <= n; start++) {
            int[] dist = new int[n + 1];
            dist[start] = 1;
            var queue = new Queue<int>();
            queue.Enqueue(start);
            int maxLayer = 1;

            while (queue.Count > 0) {
                int u = queue.Dequeue();
                foreach (int v in adj[u]) {
                    if (dist[v] == 0) {
                        dist[v] = dist[u] + 1;
                        if (dist[v] > maxLayer) maxLayer = dist[v];
                        queue.Enqueue(v);
                    } else if (dist[v] == dist[u]) {
                        return -1;
                    }
                }
            }

            int root = Find(parent, start);
            best[root] = Math.Max(best[root], maxLayer);
        }

        int total = 0;
        foreach (int val in best) {
            total += val;
        }
        return total;
    }

    private int Find(int[] parent, int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }
}
```

```go
func magnificentSets(n int, edges [][]int) int {
    adj := make([][]int, n+1)
    parent := make([]int, n+1)
    for i := 1; i <= n; i++ {
        parent[i] = i
    }

    find := func(x int) int {
        for parent[x] != x {
            parent[x] = parent[parent[x]]
            x = parent[x]
        }
        return x
    }

    for _, e := range edges {
        adj[e[0]] = append(adj[e[0]], e[1])
        adj[e[1]] = append(adj[e[1]], e[0])
        ru, rv := find(e[0]), find(e[1])
        if ru != rv {
            parent[ru] = rv
        }
    }

    best := make([]int, n+1)
    for start := 1; start <= n; start++ {
        dist := make([]int, n+1)
        dist[start] = 1
        queue := []int{start}
        maxLayer := 1

        for head := 0; head < len(queue); head++ {
            u := queue[head]
            for _, v := range adj[u] {
                if dist[v] == 0 {
                    dist[v] = dist[u] + 1
                    if dist[v] > maxLayer {
                        maxLayer = dist[v]
                    }
                    queue = append(queue, v)
                } else if dist[v] == dist[u] {
                    return -1
                }
            }
        }

        root := find(start)
        if maxLayer > best[root] {
            best[root] = maxLayer
        }
    }

    total := 0
    for _, val := range best {
        total += val
    }
    return total
}
```

```kotlin
class Solution {
    fun magnificentSets(n: Int, edges: Array<IntArray>): Int {
        val adj = Array(n + 1) { mutableListOf<Int>() }
        val parent = IntArray(n + 1) { it }

        fun find(x: Int): Int {
            var cur = x
            while (parent[cur] != cur) {
                parent[cur] = parent[parent[cur]]
                cur = parent[cur]
            }
            return cur
        }

        for (e in edges) {
            adj[e[0]].add(e[1])
            adj[e[1]].add(e[0])
            val ru = find(e[0])
            val rv = find(e[1])
            if (ru != rv) {
                parent[ru] = rv
            }
        }

        val best = IntArray(n + 1)
        for (start in 1..n) {
            val dist = IntArray(n + 1)
            dist[start] = 1
            val queue = java.util.ArrayDeque<Int>()
            queue.add(start)
            var maxLayer = 1

            while (queue.isNotEmpty()) {
                val u = queue.poll()
                for (v in adj[u]) {
                    if (dist[v] == 0) {
                        dist[v] = dist[u] + 1
                        if (dist[v] > maxLayer) maxLayer = dist[v]
                        queue.add(v)
                    } else if (dist[v] == dist[u]) {
                        return -1
                    }
                }
            }

            val root = find(start)
            best[root] = maxOf(best[root], maxLayer)
        }

        return best.sum()
    }
}
```

```swift
class Solution {
    func magnificentSets(_ n: Int, _ edges: [[Int]]) -> Int {
        var adj = Array(repeating: [Int](), count: n + 1)
        var parent = Array(0...n)

        func find(_ x: Int) -> Int {
            var cur = x
            while parent[cur] != cur {
                parent[cur] = parent[parent[cur]]
                cur = parent[cur]
            }
            return cur
        }

        for e in edges {
            adj[e[0]].append(e[1])
            adj[e[1]].append(e[0])
            let ru = find(e[0])
            let rv = find(e[1])
            if ru != rv {
                parent[ru] = rv
            }
        }

        var best = Array(repeating: 0, count: n + 1)
        for start in 1...n {
            var dist = Array(repeating: 0, count: n + 1)
            dist[start] = 1
            var queue = [start]
            var head = 0
            var maxLayer = 1

            while head < queue.count {
                let u = queue[head]
                head += 1
                for v in adj[u] {
                    if dist[v] == 0 {
                        dist[v] = dist[u] + 1
                        maxLayer = max(maxLayer, dist[v])
                        queue.append(v)
                    } else if dist[v] == dist[u] {
                        return -1
                    }
                }
            }

            let root = find(start)
            best[root] = max(best[root], maxLayer)
        }

        return best.reduce(0, +)
    }
}
```

```rust
impl Solution {
    pub fn magnificent_sets(n: i32, edges: Vec<Vec<i32>>) -> i32 {
        let n = n as usize;
        let mut adj = vec![vec![]; n + 1];
        let mut parent: Vec<usize> = (0..=n).collect();

        fn find(parent: &mut [usize], mut x: usize) -> usize {
            while parent[x] != x {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            x
        }

        for e in edges {
            let (u, v) = (e[0] as usize, e[1] as usize);
            adj[u].push(v);
            adj[v].push(u);
            let ru = find(&mut parent, u);
            let rv = find(&mut parent, v);
            if ru != rv {
                parent[ru] = rv;
            }
        }

        let mut best = vec![0i32; n + 1];
        for start in 1..=n {
            let mut dist = vec![0i32; n + 1];
            dist[start] = 1;
            let mut queue = std::collections::VecDeque::new();
            queue.push_back(start);
            let mut max_layer = 1;

            while let Some(u) = queue.pop_front() {
                for &v in &adj[u] {
                    if dist[v] == 0 {
                        dist[v] = dist[u] + 1;
                        max_layer = max_layer.max(dist[v]);
                        queue.push_back(v);
                    } else if dist[v] == dist[u] {
                        return -1;
                    }
                }
            }

            let root = find(&mut parent, start);
            best[root] = best[root].max(max_layer);
        }

        best.iter().sum()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @returns {number}
     */
    magnificentSets(n: number, edges: number[][]): number {
        const adj: number[][] = Array.from({ length: n + 1 }, () => []);
        const parent: number[] = Array.from({ length: n + 1 }, (_, i) => i);

        const find = (x: number): number => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
            const ru = find(u);
            const rv = find(v);
            if (ru !== rv) {
                parent[ru] = rv;
            }
        }

        const best: number[] = Array(n + 1).fill(0);
        for (let start = 1; start <= n; start++) {
            const dist: number[] = Array(n + 1).fill(0);
            dist[start] = 1;
            const queue: number[] = [start];
            let head = 0;
            let maxLayer = 1;

            while (head < queue.length) {
                const u = queue[head++];
                for (const v of adj[u]) {
                    if (dist[v] === 0) {
                        dist[v] = dist[u] + 1;
                        if (dist[v] > maxLayer) maxLayer = dist[v];
                        queue.push(v);
                    } else if (dist[v] === dist[u]) {
                        return -1;
                    }
                }
            }

            const root = find(start);
            if (maxLayer > best[root]) {
                best[root] = maxLayer;
            }
        }

        return best.reduce((sum, val) => sum + val, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot (n + m))$
- Space complexity: $O(n + m)$

> Where $n$ is the number of nodes and $m$ is the number of edges. Union-Find takes $O(m \cdot \alpha(n))$ time, and BFS is run once from each of the $n$ nodes.

---

## Common Pitfalls

### Using Two-Pass BFS to Find Component Diameter

The two-pass BFS trick works on **trees**, not on general bipartite graphs with cycles. For example, in a graph with an even cycle attached to paths, a single arbitrary BFS may fail to land on a true diameter endpoint. Because $n \le 500$, you must run BFS from every node in the component to guarantee finding the true maximum number of groups.

### Forgetting Isolated Nodes

Nodes that do not appear in `edges` still form single-node connected components, and each isolated node contributes `1` additional group to the total. Always loop from `1` to `n` rather than iterating only over nodes present in `edges`.

### Skipping the Odd-Cycle Check on Disconnected Components

Even if one component is bipartite and yields a valid grouping, an odd cycle in **any other** component makes the entire graph impossible and requires returning `-1`. Never stop early after processing just the first component.
