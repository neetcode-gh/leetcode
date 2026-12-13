## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Tree Diameter & Center** - Understanding that a tree's longest path has length $d$ and its center minimizes maximum distance to $\lceil d / 2 \rceil$
- **Breadth-First Search (BFS)** - Computing distances in unweighted trees without recursion
- **Dynamic Programming on Trees** - Combining subtree heights bottom-up to find the longest path
- **Topological Sort (Kahn's Algorithm)** - Iteratively peeling degree-1 leaves to locate tree centers

---

## 1. Two-Pass BFS

### Intuition

When we connect a node $u$ in tree 1 to a node $v$ in tree 2 with a new edge, every simple path in the merged tree either:
- stays entirely inside tree 1 (longest length $d_1$),
- stays entirely inside tree 2 (longest length $d_2$), or
- crosses the new edge (longest length $\text{ecc}(u) + 1 + \text{ecc}(v)$, where $\text{ecc}(x)$ is the maximum distance from $x$ to any node in its own tree).

To minimize the merged diameter, we should connect a **center** of tree 1 to a **center** of tree 2, since a center achieves the minimum possible eccentricity $\lceil d / 2 \rceil = \lfloor (d + 1) / 2 \rfloor$. Therefore, the answer depends only on the two diameters $d_1$ and $d_2$:

$\max\left(d_1,\ d_2,\ \left\lfloor \frac{d_1 + 1}{2} \right\rfloor + \left\lfloor \frac{d_2 + 1}{2} \right\rfloor + 1\right)$

A classic theorem states that the diameter of any tree can be found in two BFS passes: a first BFS from an arbitrary node `0` finds a farthest endpoint `u` of some diameter, and a second BFS from `u` finds the distance to the opposite endpoint, which equals the diameter.

### Algorithm

1. Write a helper `getDiameter(edges)` for a tree with `n = edges.length + 1` nodes:
   - If `n == 1`, return `0`.
   - Build the undirected adjacency list `adj`.
   - Define `bfs(start)` that returns `(farthestNode, maxDist)` by tracking visited distances with a FIFO queue.
   - Run `u, _ = bfs(0)`, then `_, diameter = bfs(u)`, and return `diameter`.
2. Compute `d1 = getDiameter(edges1)` and `d2 = getDiameter(edges2)`.
3. Return `max(d1, d2, (d1 + 1) // 2 + (d2 + 1) // 2 + 1)`.

::tabs-start

```python
class Solution:
    def minimumDiameterAfterMerge(self, edges1: List[List[int]], edges2: List[List[int]]) -> int:
        def getDiameter(edges: List[List[int]]) -> int:
            n = len(edges) + 1
            if n == 1:
                return 0
            adj = [[] for _ in range(n)]
            for u, v in edges:
                adj[u].append(v)
                adj[v].append(u)

            def bfs(start: int) -> tuple[int, int]:
                dist = [-1] * n
                dist[start] = 0
                queue = deque([start])
                farthest = start
                while queue:
                    u = queue.popleft()
                    farthest = u
                    for v in adj[u]:
                        if dist[v] == -1:
                            dist[v] = dist[u] + 1
                            queue.append(v)
                return farthest, dist[farthest]

            end, _ = bfs(0)
            _, diameter = bfs(end)
            return diameter

        d1 = getDiameter(edges1)
        d2 = getDiameter(edges2)
        return max(d1, d2, (d1 + 1) // 2 + (d2 + 1) // 2 + 1)
```

```java
public class Solution {
    public int minimumDiameterAfterMerge(int[][] edges1, int[][] edges2) {
        int d1 = getDiameter(edges1);
        int d2 = getDiameter(edges2);
        return Math.max(Math.max(d1, d2), (d1 + 1) / 2 + (d2 + 1) / 2 + 1);
    }

    private int getDiameter(int[][] edges) {
        int n = edges.length + 1;
        if (n == 1) {
            return 0;
        }
        List<Integer>[] adj = new ArrayList[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
        }
        for (int[] e : edges) {
            adj[e[0]].add(e[1]);
            adj[e[1]].add(e[0]);
        }

        int[] first = bfs(0, adj, n);
        int[] second = bfs(first[0], adj, n);
        return second[1];
    }

    private int[] bfs(int start, List<Integer>[] adj, int n) {
        int[] dist = new int[n];
        Arrays.fill(dist, -1);
        dist[start] = 0;
        Deque<Integer> queue = new ArrayDeque<>();
        queue.offer(start);
        int farthest = start;

        while (!queue.isEmpty()) {
            int u = queue.poll();
            farthest = u;
            for (int v : adj[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    queue.offer(v);
                }
            }
        }

        return new int[]{farthest, dist[farthest]};
    }
}
```

```cpp
class Solution {
public:
    int minimumDiameterAfterMerge(vector<vector<int>>& edges1, vector<vector<int>>& edges2) {
        int d1 = getDiameter(edges1);
        int d2 = getDiameter(edges2);
        return max({d1, d2, (d1 + 1) / 2 + (d2 + 1) / 2 + 1});
    }

private:
    pair<int, int> bfs(int start, const vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> dist(n, -1);
        dist[start] = 0;
        queue<int> q;
        q.push(start);
        int farthest = start;

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            farthest = u;
            for (int v : adj[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    q.push(v);
                }
            }
        }

        return {farthest, dist[farthest]};
    }

    int getDiameter(const vector<vector<int>>& edges) {
        int n = edges.size() + 1;
        if (n == 1) {
            return 0;
        }
        vector<vector<int>> adj(n);
        for (const auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        auto [end, _] = bfs(0, adj);
        auto [__, diameter] = bfs(end, adj);
        return diameter;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} edges1
     * @param {number[][]} edges2
     * @returns {number}
     */
    minimumDiameterAfterMerge(edges1, edges2) {
        const getDiameter = (edges) => {
            const n = edges.length + 1;
            if (n === 1) return 0;
            const adj = Array.from({ length: n }, () => []);
            for (const [u, v] of edges) {
                adj[u].push(v);
                adj[v].push(u);
            }

            const bfs = (start) => {
                const dist = Array(n).fill(-1);
                dist[start] = 0;
                const queue = [start];
                let head = 0;
                let farthest = start;

                while (head < queue.length) {
                    const u = queue[head++];
                    farthest = u;
                    for (const v of adj[u]) {
                        if (dist[v] === -1) {
                            dist[v] = dist[u] + 1;
                            queue.push(v);
                        }
                    }
                }
                return [farthest, dist[farthest]];
            };

            const [end] = bfs(0);
            const [, diameter] = bfs(end);
            return diameter;
        };

        const d1 = getDiameter(edges1);
        const d2 = getDiameter(edges2);
        return Math.max(d1, d2, Math.floor((d1 + 1) / 2) + Math.floor((d2 + 1) / 2) + 1);
    }
}
```

```csharp
public class Solution {
    public int MinimumDiameterAfterMerge(int[][] edges1, int[][] edges2) {
        int d1 = GetDiameter(edges1);
        int d2 = GetDiameter(edges2);
        return Math.Max(Math.Max(d1, d2), (d1 + 1) / 2 + (d2 + 1) / 2 + 1);
    }

    private int GetDiameter(int[][] edges) {
        int n = edges.Length + 1;
        if (n == 1) {
            return 0;
        }
        var adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }
        foreach (var e in edges) {
            adj[e[0]].Add(e[1]);
            adj[e[1]].Add(e[0]);
        }

        var (end, _) = Bfs(0, adj, n);
        var (_, diameter) = Bfs(end, adj, n);
        return diameter;
    }

    private (int, int) Bfs(int start, List<int>[] adj, int n) {
        int[] dist = new int[n];
        Array.Fill(dist, -1);
        dist[start] = 0;
        var queue = new Queue<int>();
        queue.Enqueue(start);
        int farthest = start;

        while (queue.Count > 0) {
            int u = queue.Dequeue();
            farthest = u;
            foreach (int v in adj[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    queue.Enqueue(v);
                }
            }
        }

        return (farthest, dist[farthest]);
    }
}
```

```go
func minimumDiameterAfterMerge(edges1 [][]int, edges2 [][]int) int {
    getDiameter := func(edges [][]int) int {
        n := len(edges) + 1
        if n == 1 {
            return 0
        }
        adj := make([][]int, n)
        for _, e := range edges {
            adj[e[0]] = append(adj[e[0]], e[1])
            adj[e[1]] = append(adj[e[1]], e[0])
        }

        bfs := func(start int) (int, int) {
            dist := make([]int, n)
            for i := range dist {
                dist[i] = -1
            }
            dist[start] = 0
            queue := []int{start}
            farthest := start
            for head := 0; head < len(queue); head++ {
                u := queue[head]
                farthest = u
                for _, v := range adj[u] {
                    if dist[v] == -1 {
                        dist[v] = dist[u] + 1
                        queue = append(queue, v)
                    }
                }
            }
            return farthest, dist[farthest]
        }

        end, _ := bfs(0)
        _, diameter := bfs(end)
        return diameter
    }

    d1 := getDiameter(edges1)
    d2 := getDiameter(edges2)
    merged := (d1+1)/2 + (d2+1)/2 + 1
    ans := d1
    if d2 > ans {
        ans = d2
    }
    if merged > ans {
        ans = merged
    }
    return ans
}
```

```kotlin
class Solution {
    fun minimumDiameterAfterMerge(edges1: Array<IntArray>, edges2: Array<IntArray>): Int {
        fun getDiameter(edges: Array<IntArray>): Int {
            val n = edges.size + 1
            if (n == 1) return 0
            val adj = Array(n) { mutableListOf<Int>() }
            for (e in edges) {
                adj[e[0]].add(e[1])
                adj[e[1]].add(e[0])
            }

            fun bfs(start: Int): Pair<Int, Int> {
                val dist = IntArray(n) { -1 }
                dist[start] = 0
                val queue = java.util.ArrayDeque<Int>()
                queue.add(start)
                var farthest = start
                while (queue.isNotEmpty()) {
                    val u = queue.poll()
                    farthest = u
                    for (v in adj[u]) {
                        if (dist[v] == -1) {
                            dist[v] = dist[u] + 1
                            queue.add(v)
                        }
                    }
                }
                return Pair(farthest, dist[farthest])
            }

            val (end, _) = bfs(0)
            val (_, diameter) = bfs(end)
            return diameter
        }

        val d1 = getDiameter(edges1)
        val d2 = getDiameter(edges2)
        return maxOf(d1, d2, (d1 + 1) / 2 + (d2 + 1) / 2 + 1)
    }
}
```

```swift
class Solution {
    func minimumDiameterAfterMerge(_ edges1: [[Int]], _ edges2: [[Int]]) -> Int {
        func getDiameter(_ edges: [[Int]]) -> Int {
            let n = edges.count + 1
            if n == 1 { return 0 }
            var adj = Array(repeating: [Int](), count: n)
            for e in edges {
                adj[e[0]].append(e[1])
                adj[e[1]].append(e[0])
            }

            func bfs(_ start: Int) -> (Int, Int) {
                var dist = Array(repeating: -1, count: n)
                dist[start] = 0
                var queue = [start]
                var head = 0
                var farthest = start
                while head < queue.count {
                    let u = queue[head]
                    head += 1
                    farthest = u
                    for v in adj[u] {
                        if dist[v] == -1 {
                            dist[v] = dist[u] + 1
                            queue.append(v)
                        }
                    }
                }
                return (farthest, dist[farthest])
            }

            let (end, _) = bfs(0)
            let (_, diameter) = bfs(end)
            return diameter
        }

        let d1 = getDiameter(edges1)
        let d2 = getDiameter(edges2)
        return max(d1, d2, (d1 + 1) / 2 + (d2 + 1) / 2 + 1)
    }
}
```

```rust
impl Solution {
    pub fn minimum_diameter_after_merge(edges1: Vec<Vec<i32>>, edges2: Vec<Vec<i32>>) -> i32 {
        fn bfs(start: usize, adj: &[Vec<usize>]) -> (usize, i32) {
            let n = adj.len();
            let mut dist = vec![-1i32; n];
            dist[start] = 0;
            let mut queue = std::collections::VecDeque::new();
            queue.push_back(start);
            let mut farthest = start;
            while let Some(u) = queue.pop_front() {
                farthest = u;
                for &v in &adj[u] {
                    if dist[v] == -1 {
                        dist[v] = dist[u] + 1;
                        queue.push_back(v);
                    }
                }
            }
            (farthest, dist[farthest])
        }

        fn get_diameter(edges: &[Vec<i32>]) -> i32 {
            let n = edges.len() + 1;
            if n == 1 {
                return 0;
            }
            let mut adj = vec![vec![]; n];
            for e in edges {
                let (u, v) = (e[0] as usize, e[1] as usize);
                adj[u].push(v);
                adj[v].push(u);
            }
            let (end, _) = bfs(0, &adj);
            let (_, diameter) = bfs(end, &adj);
            diameter
        }

        let d1 = get_diameter(&edges1);
        let d2 = get_diameter(&edges2);
        d1.max(d2).max((d1 + 1) / 2 + (d2 + 1) / 2 + 1)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} edges1
     * @param {number[][]} edges2
     * @returns {number}
     */
    minimumDiameterAfterMerge(edges1: number[][], edges2: number[][]): number {
        const getDiameter = (edges: number[][]): number => {
            const n = edges.length + 1;
            if (n === 1) return 0;
            const adj: number[][] = Array.from({ length: n }, () => []);
            for (const [u, v] of edges) {
                adj[u].push(v);
                adj[v].push(u);
            }

            const bfs = (start: number): [number, number] => {
                const dist: number[] = Array(n).fill(-1);
                dist[start] = 0;
                const queue: number[] = [start];
                let head = 0;
                let farthest = start;

                while (head < queue.length) {
                    const u = queue[head++];
                    farthest = u;
                    for (const v of adj[u]) {
                        if (dist[v] === -1) {
                            dist[v] = dist[u] + 1;
                            queue.push(v);
                        }
                    }
                }
                return [farthest, dist[farthest]];
            };

            const [end] = bfs(0);
            const [, diameter] = bfs(end);
            return diameter;
        };

        const d1 = getDiameter(edges1);
        const d2 = getDiameter(edges2);
        return Math.max(
            d1,
            d2,
            Math.floor((d1 + 1) / 2) + Math.floor((d2 + 1) / 2) + 1,
        );
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(n + m)$

> Where $n = \text{edges1.length} + 1$ and $m = \text{edges2.length} + 1$ are the numbers of nodes in the two trees. Each tree is traversed twice with BFS.

---

## 2. Bottom-Up Tree DP (Iterative)

### Intuition

We can also compute each tree's diameter in a single bottom-up DP pass. Root the tree at node `0`. For every parent node `p`, any longest path whose highest node is `p` combines the deepest branch `maxDepth[p]` seen so far from earlier children with the branch `maxDepth[u] + 1` coming from the next child `u`.

Because a tree can have up to $10^5$ nodes in a straight path, recursive DFS risks a stack overflow. Instead, we run one BFS from node `0` to record the traversal `order` and each node's `parent`, then iterate `order` in reverse so every child is processed strictly before its parent.

### Algorithm

1. Write `getDiameter(edges)` for `n = edges.length + 1` nodes:
   - If `n == 1`, return `0`.
   - Build the adjacency list `adj`.
   - Run BFS from `0` to build `order` (nodes in increasing depth order) and `parent` (with `parent[0] = -1`).
   - Initialize `maxDepth` of size `n` with `0` and `diameter = 0`.
   - Iterate `u` in `order` from back to front (skipping node `0`):
     - Let `p = parent[u]` and `branch = maxDepth[u] + 1`.
     - Update `diameter = max(diameter, maxDepth[p] + branch)`.
     - Update `maxDepth[p] = max(maxDepth[p], branch)`.
   - Return `diameter`.
2. Compute `d1 = getDiameter(edges1)` and `d2 = getDiameter(edges2)`.
3. Return `max(d1, d2, (d1 + 1) // 2 + (d2 + 1) // 2 + 1)`.

::tabs-start

```python
class Solution:
    def minimumDiameterAfterMerge(self, edges1: List[List[int]], edges2: List[List[int]]) -> int:
        def getDiameter(edges: List[List[int]]) -> int:
            n = len(edges) + 1
            if n == 1:
                return 0
            adj = [[] for _ in range(n)]
            for u, v in edges:
                adj[u].append(v)
                adj[v].append(u)

            parent = [-1] * n
            visited = [False] * n
            visited[0] = True
            order = [0]
            for u in order:
                for v in adj[u]:
                    if not visited[v]:
                        visited[v] = True
                        parent[v] = u
                        order.append(v)

            maxDepth = [0] * n
            diameter = 0
            for u in reversed(order):
                p = parent[u]
                if p != -1:
                    branch = maxDepth[u] + 1
                    diameter = max(diameter, maxDepth[p] + branch)
                    maxDepth[p] = max(maxDepth[p], branch)
            return diameter

        d1 = getDiameter(edges1)
        d2 = getDiameter(edges2)
        return max(d1, d2, (d1 + 1) // 2 + (d2 + 1) // 2 + 1)
```

```java
public class Solution {
    public int minimumDiameterAfterMerge(int[][] edges1, int[][] edges2) {
        int d1 = getDiameter(edges1);
        int d2 = getDiameter(edges2);
        return Math.max(Math.max(d1, d2), (d1 + 1) / 2 + (d2 + 1) / 2 + 1);
    }

    private int getDiameter(int[][] edges) {
        int n = edges.length + 1;
        if (n == 1) {
            return 0;
        }
        List<Integer>[] adj = new ArrayList[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
        }
        for (int[] e : edges) {
            adj[e[0]].add(e[1]);
            adj[e[1]].add(e[0]);
        }

        int[] parent = new int[n];
        Arrays.fill(parent, -1);
        boolean[] visited = new boolean[n];
        int[] order = new int[n];
        int size = 0;
        visited[0] = true;
        order[size++] = 0;

        for (int i = 0; i < size; i++) {
            int u = order[i];
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    parent[v] = u;
                    order[size++] = v;
                }
            }
        }

        int[] maxDepth = new int[n];
        int diameter = 0;
        for (int i = n - 1; i > 0; i--) {
            int u = order[i];
            int p = parent[u];
            int branch = maxDepth[u] + 1;
            diameter = Math.max(diameter, maxDepth[p] + branch);
            maxDepth[p] = Math.max(maxDepth[p], branch);
        }

        return diameter;
    }
}
```

```cpp
class Solution {
public:
    int minimumDiameterAfterMerge(vector<vector<int>>& edges1, vector<vector<int>>& edges2) {
        int d1 = getDiameter(edges1);
        int d2 = getDiameter(edges2);
        return max({d1, d2, (d1 + 1) / 2 + (d2 + 1) / 2 + 1});
    }

private:
    int getDiameter(const vector<vector<int>>& edges) {
        int n = edges.size() + 1;
        if (n == 1) {
            return 0;
        }
        vector<vector<int>> adj(n);
        for (const auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        vector<int> parent(n, -1);
        vector<bool> visited(n, false);
        vector<int> order;
        order.reserve(n);
        visited[0] = true;
        order.push_back(0);

        for (int i = 0; i < n; i++) {
            int u = order[i];
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    parent[v] = u;
                    order.push_back(v);
                }
            }
        }

        vector<int> maxDepth(n, 0);
        int diameter = 0;
        for (int i = n - 1; i > 0; i--) {
            int u = order[i];
            int p = parent[u];
            int branch = maxDepth[u] + 1;
            diameter = max(diameter, maxDepth[p] + branch);
            maxDepth[p] = max(maxDepth[p], branch);
        }

        return diameter;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} edges1
     * @param {number[][]} edges2
     * @returns {number}
     */
    minimumDiameterAfterMerge(edges1, edges2) {
        const getDiameter = (edges) => {
            const n = edges.length + 1;
            if (n === 1) return 0;
            const adj = Array.from({ length: n }, () => []);
            for (const [u, v] of edges) {
                adj[u].push(v);
                adj[v].push(u);
            }

            const parent = Array(n).fill(-1);
            const visited = Array(n).fill(false);
            const order = [0];
            visited[0] = true;

            for (let i = 0; i < order.length; i++) {
                const u = order[i];
                for (const v of adj[u]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        parent[v] = u;
                        order.push(v);
                    }
                }
            }

            const maxDepth = Array(n).fill(0);
            let diameter = 0;
            for (let i = n - 1; i > 0; i--) {
                const u = order[i];
                const p = parent[u];
                const branch = maxDepth[u] + 1;
                diameter = Math.max(diameter, maxDepth[p] + branch);
                maxDepth[p] = Math.max(maxDepth[p], branch);
            }

            return diameter;
        };

        const d1 = getDiameter(edges1);
        const d2 = getDiameter(edges2);
        return Math.max(d1, d2, Math.floor((d1 + 1) / 2) + Math.floor((d2 + 1) / 2) + 1);
    }
}
```

```csharp
public class Solution {
    public int MinimumDiameterAfterMerge(int[][] edges1, int[][] edges2) {
        int d1 = GetDiameter(edges1);
        int d2 = GetDiameter(edges2);
        return Math.Max(Math.Max(d1, d2), (d1 + 1) / 2 + (d2 + 1) / 2 + 1);
    }

    private int GetDiameter(int[][] edges) {
        int n = edges.Length + 1;
        if (n == 1) {
            return 0;
        }
        var adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }
        foreach (var e in edges) {
            adj[e[0]].Add(e[1]);
            adj[e[1]].Add(e[0]);
        }

        int[] parent = new int[n];
        Array.Fill(parent, -1);
        bool[] visited = new bool[n];
        int[] order = new int[n];
        int size = 0;
        visited[0] = true;
        order[size++] = 0;

        for (int i = 0; i < size; i++) {
            int u = order[i];
            foreach (int v in adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    parent[v] = u;
                    order[size++] = v;
                }
            }
        }

        int[] maxDepth = new int[n];
        int diameter = 0;
        for (int i = n - 1; i > 0; i--) {
            int u = order[i];
            int p = parent[u];
            int branch = maxDepth[u] + 1;
            diameter = Math.Max(diameter, maxDepth[p] + branch);
            maxDepth[p] = Math.Max(maxDepth[p], branch);
        }

        return diameter;
    }
}
```

```go
func minimumDiameterAfterMerge(edges1 [][]int, edges2 [][]int) int {
    getDiameter := func(edges [][]int) int {
        n := len(edges) + 1
        if n == 1 {
            return 0
        }
        adj := make([][]int, n)
        for _, e := range edges {
            adj[e[0]] = append(adj[e[0]], e[1])
            adj[e[1]] = append(adj[e[1]], e[0])
        }

        parent := make([]int, n)
        for i := range parent {
            parent[i] = -1
        }
        visited := make([]bool, n)
        visited[0] = true
        order := make([]int, 0, n)
        order = append(order, 0)

        for i := 0; i < len(order); i++ {
            u := order[i]
            for _, v := range adj[u] {
                if !visited[v] {
                    visited[v] = true
                    parent[v] = u
                    order = append(order, v)
                }
            }
        }

        maxDepth := make([]int, n)
        diameter := 0
        for i := n - 1; i > 0; i-- {
            u := order[i]
            p := parent[u]
            branch := maxDepth[u] + 1
            if maxDepth[p]+branch > diameter {
                diameter = maxDepth[p] + branch
            }
            if branch > maxDepth[p] {
                maxDepth[p] = branch
            }
        }

        return diameter
    }

    d1 := getDiameter(edges1)
    d2 := getDiameter(edges2)
    merged := (d1+1)/2 + (d2+1)/2 + 1
    ans := d1
    if d2 > ans {
        ans = d2
    }
    if merged > ans {
        ans = merged
    }
    return ans
}
```

```kotlin
class Solution {
    fun minimumDiameterAfterMerge(edges1: Array<IntArray>, edges2: Array<IntArray>): Int {
        fun getDiameter(edges: Array<IntArray>): Int {
            val n = edges.size + 1
            if (n == 1) return 0
            val adj = Array(n) { mutableListOf<Int>() }
            for (e in edges) {
                adj[e[0]].add(e[1])
                adj[e[1]].add(e[0])
            }

            val parent = IntArray(n) { -1 }
            val visited = BooleanArray(n)
            val order = IntArray(n)
            var size = 0
            visited[0] = true
            order[size++] = 0

            var i = 0
            while (i < size) {
                val u = order[i++]
                for (v in adj[u]) {
                    if (!visited[v]) {
                        visited[v] = true
                        parent[v] = u
                        order[size++] = v
                    }
                }
            }

            val maxDepth = IntArray(n)
            var diameter = 0
            for (idx in n - 1 downTo 1) {
                val u = order[idx]
                val p = parent[u]
                val branch = maxDepth[u] + 1
                diameter = maxOf(diameter, maxDepth[p] + branch)
                maxDepth[p] = maxOf(maxDepth[p], branch)
            }

            return diameter
        }

        val d1 = getDiameter(edges1)
        val d2 = getDiameter(edges2)
        return maxOf(d1, d2, (d1 + 1) / 2 + (d2 + 1) / 2 + 1)
    }
}
```

```swift
class Solution {
    func minimumDiameterAfterMerge(_ edges1: [[Int]], _ edges2: [[Int]]) -> Int {
        func getDiameter(_ edges: [[Int]]) -> Int {
            let n = edges.count + 1
            if n == 1 { return 0 }
            var adj = Array(repeating: [Int](), count: n)
            for e in edges {
                adj[e[0]].append(e[1])
                adj[e[1]].append(e[0])
            }

            var parent = Array(repeating: -1, count: n)
            var visited = Array(repeating: false, count: n)
            var order = [0]
            order.reserveCapacity(n)
            visited[0] = true

            var idx = 0
            while idx < order.count {
                let u = order[idx]
                idx += 1
                for v in adj[u] {
                    if !visited[v] {
                        visited[v] = true
                        parent[v] = u
                        order.append(v)
                    }
                }
            }

            var maxDepth = Array(repeating: 0, count: n)
            var diameter = 0
            for i in stride(from: n - 1, through: 1, by: -1) {
                let u = order[i]
                let p = parent[u]
                let branch = maxDepth[u] + 1
                diameter = max(diameter, maxDepth[p] + branch)
                maxDepth[p] = max(maxDepth[p], branch)
            }

            return diameter
        }

        let d1 = getDiameter(edges1)
        let d2 = getDiameter(edges2)
        return max(d1, d2, (d1 + 1) / 2 + (d2 + 1) / 2 + 1)
    }
}
```

```rust
impl Solution {
    pub fn minimum_diameter_after_merge(edges1: Vec<Vec<i32>>, edges2: Vec<Vec<i32>>) -> i32 {
        fn get_diameter(edges: &[Vec<i32>]) -> i32 {
            let n = edges.len() + 1;
            if n == 1 {
                return 0;
            }
            let mut adj = vec![vec![]; n];
            for e in edges {
                let (u, v) = (e[0] as usize, e[1] as usize);
                adj[u].push(v);
                adj[v].push(u);
            }

            let mut parent = vec![usize::MAX; n];
            let mut visited = vec![false; n];
            let mut order = Vec::with_capacity(n);
            visited[0] = true;
            order.push(0);

            for i in 0..n {
                let u = order[i];
                for &v in &adj[u] {
                    if !visited[v] {
                        visited[v] = true;
                        parent[v] = u;
                        order.push(v);
                    }
                }
            }

            let mut max_depth = vec![0i32; n];
            let mut diameter = 0i32;
            for i in (1..n).rev() {
                let u = order[i];
                let p = parent[u];
                let branch = max_depth[u] + 1;
                diameter = diameter.max(max_depth[p] + branch);
                max_depth[p] = max_depth[p].max(branch);
            }

            diameter
        }

        let d1 = get_diameter(&edges1);
        let d2 = get_diameter(&edges2);
        d1.max(d2).max((d1 + 1) / 2 + (d2 + 1) / 2 + 1)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} edges1
     * @param {number[][]} edges2
     * @returns {number}
     */
    minimumDiameterAfterMerge(edges1: number[][], edges2: number[][]): number {
        const getDiameter = (edges: number[][]): number => {
            const n = edges.length + 1;
            if (n === 1) return 0;
            const adj: number[][] = Array.from({ length: n }, () => []);
            for (const [u, v] of edges) {
                adj[u].push(v);
                adj[v].push(u);
            }

            const parent: number[] = Array(n).fill(-1);
            const visited: boolean[] = Array(n).fill(false);
            const order: number[] = [0];
            visited[0] = true;

            for (let i = 0; i < order.length; i++) {
                const u = order[i];
                for (const v of adj[u]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        parent[v] = u;
                        order.push(v);
                    }
                }
            }

            const maxDepth: number[] = Array(n).fill(0);
            let diameter = 0;
            for (let i = n - 1; i > 0; i--) {
                const u = order[i];
                const p = parent[u];
                const branch = maxDepth[u] + 1;
                diameter = Math.max(diameter, maxDepth[p] + branch);
                maxDepth[p] = Math.max(maxDepth[p], branch);
            }

            return diameter;
        };

        const d1 = getDiameter(edges1);
        const d2 = getDiameter(edges2);
        return Math.max(
            d1,
            d2,
            Math.floor((d1 + 1) / 2) + Math.floor((d2 + 1) / 2) + 1,
        );
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(n + m)$

> Where $n = \text{edges1.length} + 1$ and $m = \text{edges2.length} + 1$ are the numbers of nodes in the two trees. Each node is visited once in BFS and once in the reverse DP sweep.

---

## 3. Topological Sort (Leaf Trimming)

### Intuition

Every tree has either `1` center (even diameter) or `2` adjacent centers (odd diameter). If we repeatedly peel all current leaf nodes (nodes with degree `1`) simultaneously like layers of an onion, each peeled layer shrinks the diameter by `2` (one edge from each end of every longest path).

Once at most `2` nodes remain:
- If `1` node remains, the diameter is `2 * layers`.
- If `2` nodes remain, one edge connects those two centers, so the diameter is `2 * layers + 1`.

This computes the diameter directly while naturally revealing the center(s) of each tree in a single topological pass.

### Algorithm

1. Write `getDiameter(edges)` for `n = edges.length + 1` nodes:
   - If `n == 1`, return `0`.
   - Build the adjacency list `adj` and `degree` array.
   - Enqueue all initial leaf nodes where `degree[i] == 1`.
   - Set `remaining = n` and `layers = 0`.
   - While `remaining > 2`:
     - Let `leafCount` be the number of leaves in the current layer; subtract `leafCount` from `remaining` and increment `layers`.
     - Pop each leaf `u` in this layer and decrement `degree[v]` for each neighbor `v`; if `degree[v] == 1`, enqueue `v`.
   - Return `2 * layers + 1` if `remaining == 2`, else `2 * layers`.
2. Compute `d1 = getDiameter(edges1)` and `d2 = getDiameter(edges2)`.
3. Return `max(d1, d2, (d1 + 1) // 2 + (d2 + 1) // 2 + 1)`.

::tabs-start

```python
class Solution:
    def minimumDiameterAfterMerge(self, edges1: List[List[int]], edges2: List[List[int]]) -> int:
        def getDiameter(edges: List[List[int]]) -> int:
            n = len(edges) + 1
            if n == 1:
                return 0
            adj = [[] for _ in range(n)]
            degree = [0] * n
            for u, v in edges:
                adj[u].append(v)
                adj[v].append(u)
                degree[u] += 1
                degree[v] += 1

            leaves = deque(i for i in range(n) if degree[i] == 1)
            remaining = n
            layers = 0

            while remaining > 2:
                leafCount = len(leaves)
                remaining -= leafCount
                layers += 1
                for _ in range(leafCount):
                    u = leaves.popleft()
                    for v in adj[u]:
                        degree[v] -= 1
                        if degree[v] == 1:
                            leaves.append(v)

            return 2 * layers + (1 if remaining == 2 else 0)

        d1 = getDiameter(edges1)
        d2 = getDiameter(edges2)
        return max(d1, d2, (d1 + 1) // 2 + (d2 + 1) // 2 + 1)
```

```java
public class Solution {
    public int minimumDiameterAfterMerge(int[][] edges1, int[][] edges2) {
        int d1 = getDiameter(edges1);
        int d2 = getDiameter(edges2);
        return Math.max(Math.max(d1, d2), (d1 + 1) / 2 + (d2 + 1) / 2 + 1);
    }

    private int getDiameter(int[][] edges) {
        int n = edges.length + 1;
        if (n == 1) {
            return 0;
        }
        List<Integer>[] adj = new ArrayList[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
        }
        int[] degree = new int[n];
        for (int[] e : edges) {
            adj[e[0]].add(e[1]);
            adj[e[1]].add(e[0]);
            degree[e[0]]++;
            degree[e[1]]++;
        }

        Deque<Integer> leaves = new ArrayDeque<>();
        for (int i = 0; i < n; i++) {
            if (degree[i] == 1) {
                leaves.offer(i);
            }
        }

        int remaining = n, layers = 0;
        while (remaining > 2) {
            int leafCount = leaves.size();
            remaining -= leafCount;
            layers++;
            for (int i = 0; i < leafCount; i++) {
                int u = leaves.poll();
                for (int v : adj[u]) {
                    if (--degree[v] == 1) {
                        leaves.offer(v);
                    }
                }
            }
        }

        return 2 * layers + (remaining == 2 ? 1 : 0);
    }
}
```

```cpp
class Solution {
public:
    int minimumDiameterAfterMerge(vector<vector<int>>& edges1, vector<vector<int>>& edges2) {
        int d1 = getDiameter(edges1);
        int d2 = getDiameter(edges2);
        return max({d1, d2, (d1 + 1) / 2 + (d2 + 1) / 2 + 1});
    }

private:
    int getDiameter(const vector<vector<int>>& edges) {
        int n = edges.size() + 1;
        if (n == 1) {
            return 0;
        }
        vector<vector<int>> adj(n);
        vector<int> degree(n, 0);
        for (const auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
            degree[e[0]]++;
            degree[e[1]]++;
        }

        queue<int> leaves;
        for (int i = 0; i < n; i++) {
            if (degree[i] == 1) {
                leaves.push(i);
            }
        }

        int remaining = n, layers = 0;
        while (remaining > 2) {
            int leafCount = leaves.size();
            remaining -= leafCount;
            layers++;
            for (int i = 0; i < leafCount; i++) {
                int u = leaves.front();
                leaves.pop();
                for (int v : adj[u]) {
                    if (--degree[v] == 1) {
                        leaves.push(v);
                    }
                }
            }
        }

        return 2 * layers + (remaining == 2 ? 1 : 0);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} edges1
     * @param {number[][]} edges2
     * @returns {number}
     */
    minimumDiameterAfterMerge(edges1, edges2) {
        const getDiameter = (edges) => {
            const n = edges.length + 1;
            if (n === 1) return 0;
            const adj = Array.from({ length: n }, () => []);
            const degree = Array(n).fill(0);
            for (const [u, v] of edges) {
                adj[u].push(v);
                adj[v].push(u);
                degree[u]++;
                degree[v]++;
            }

            const leaves = [];
            for (let i = 0; i < n; i++) {
                if (degree[i] === 1) leaves.push(i);
            }

            let head = 0;
            let remaining = n;
            let layers = 0;

            while (remaining > 2) {
                const leafCount = leaves.length - head;
                remaining -= leafCount;
                layers++;
                for (let i = 0; i < leafCount; i++) {
                    const u = leaves[head++];
                    for (const v of adj[u]) {
                        if (--degree[v] === 1) {
                            leaves.push(v);
                        }
                    }
                }
            }

            return 2 * layers + (remaining === 2 ? 1 : 0);
        };

        const d1 = getDiameter(edges1);
        const d2 = getDiameter(edges2);
        return Math.max(d1, d2, Math.floor((d1 + 1) / 2) + Math.floor((d2 + 1) / 2) + 1);
    }
}
```

```csharp
public class Solution {
    public int MinimumDiameterAfterMerge(int[][] edges1, int[][] edges2) {
        int d1 = GetDiameter(edges1);
        int d2 = GetDiameter(edges2);
        return Math.Max(Math.Max(d1, d2), (d1 + 1) / 2 + (d2 + 1) / 2 + 1);
    }

    private int GetDiameter(int[][] edges) {
        int n = edges.Length + 1;
        if (n == 1) {
            return 0;
        }
        var adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }
        int[] degree = new int[n];
        foreach (var e in edges) {
            adj[e[0]].Add(e[1]);
            adj[e[1]].Add(e[0]);
            degree[e[0]]++;
            degree[e[1]]++;
        }

        var leaves = new Queue<int>();
        for (int i = 0; i < n; i++) {
            if (degree[i] == 1) {
                leaves.Enqueue(i);
            }
        }

        int remaining = n, layers = 0;
        while (remaining > 2) {
            int leafCount = leaves.Count;
            remaining -= leafCount;
            layers++;
            for (int i = 0; i < leafCount; i++) {
                int u = leaves.Dequeue();
                foreach (int v in adj[u]) {
                    if (--degree[v] == 1) {
                        leaves.Enqueue(v);
                    }
                }
            }
        }

        return 2 * layers + (remaining == 2 ? 1 : 0);
    }
}
```

```go
func minimumDiameterAfterMerge(edges1 [][]int, edges2 [][]int) int {
    getDiameter := func(edges [][]int) int {
        n := len(edges) + 1
        if n == 1 {
            return 0
        }
        adj := make([][]int, n)
        degree := make([]int, n)
        for _, e := range edges {
            adj[e[0]] = append(adj[e[0]], e[1])
            adj[e[1]] = append(adj[e[1]], e[0])
            degree[e[0]]++
            degree[e[1]]++
        }

        leaves := make([]int, 0, n)
        for i := 0; i < n; i++ {
            if degree[i] == 1 {
                leaves = append(leaves, i)
            }
        }

        head, remaining, layers := 0, n, 0
        for remaining > 2 {
            leafCount := len(leaves) - head
            remaining -= leafCount
            layers++
            for i := 0; i < leafCount; i++ {
                u := leaves[head]
                head++
                for _, v := range adj[u] {
                    degree[v]--
                    if degree[v] == 1 {
                        leaves = append(leaves, v)
                    }
                }
            }
        }

        if remaining == 2 {
            return 2*layers + 1
        }
        return 2 * layers
    }

    d1 := getDiameter(edges1)
    d2 := getDiameter(edges2)
    merged := (d1+1)/2 + (d2+1)/2 + 1
    ans := d1
    if d2 > ans {
        ans = d2
    }
    if merged > ans {
        ans = merged
    }
    return ans
}
```

```kotlin
class Solution {
    fun minimumDiameterAfterMerge(edges1: Array<IntArray>, edges2: Array<IntArray>): Int {
        fun getDiameter(edges: Array<IntArray>): Int {
            val n = edges.size + 1
            if (n == 1) return 0
            val adj = Array(n) { mutableListOf<Int>() }
            val degree = IntArray(n)
            for (e in edges) {
                adj[e[0]].add(e[1])
                adj[e[1]].add(e[0])
                degree[e[0]]++
                degree[e[1]]++
            }

            val leaves = java.util.ArrayDeque<Int>()
            for (i in 0 until n) {
                if (degree[i] == 1) leaves.add(i)
            }

            var remaining = n
            var layers = 0
            while (remaining > 2) {
                val leafCount = leaves.size
                remaining -= leafCount
                layers++
                repeat(leafCount) {
                    val u = leaves.poll()
                    for (v in adj[u]) {
                        if (--degree[v] == 1) {
                            leaves.add(v)
                        }
                    }
                }
            }

            return 2 * layers + if (remaining == 2) 1 else 0
        }

        val d1 = getDiameter(edges1)
        val d2 = getDiameter(edges2)
        return maxOf(d1, d2, (d1 + 1) / 2 + (d2 + 1) / 2 + 1)
    }
}
```

```swift
class Solution {
    func minimumDiameterAfterMerge(_ edges1: [[Int]], _ edges2: [[Int]]) -> Int {
        func getDiameter(_ edges: [[Int]]) -> Int {
            let n = edges.count + 1
            if n == 1 { return 0 }
            var adj = Array(repeating: [Int](), count: n)
            var degree = Array(repeating: 0, count: n)
            for e in edges {
                adj[e[0]].append(e[1])
                adj[e[1]].append(e[0])
                degree[e[0]] += 1
                degree[e[1]] += 1
            }

            var leaves = [Int]()
            for i in 0..<n {
                if degree[i] == 1 {
                    leaves.append(i)
                }
            }

            var head = 0
            var remaining = n
            var layers = 0
            while remaining > 2 {
                let leafCount = leaves.count - head
                remaining -= leafCount
                layers += 1
                for _ in 0..<leafCount {
                    let u = leaves[head]
                    head += 1
                    for v in adj[u] {
                        degree[v] -= 1
                        if degree[v] == 1 {
                            leaves.append(v)
                        }
                    }
                }
            }

            return 2 * layers + (remaining == 2 ? 1 : 0)
        }

        let d1 = getDiameter(edges1)
        let d2 = getDiameter(edges2)
        return max(d1, d2, (d1 + 1) / 2 + (d2 + 1) / 2 + 1)
    }
}
```

```rust
impl Solution {
    pub fn minimum_diameter_after_merge(edges1: Vec<Vec<i32>>, edges2: Vec<Vec<i32>>) -> i32 {
        fn get_diameter(edges: &[Vec<i32>]) -> i32 {
            let n = edges.len() + 1;
            if n == 1 {
                return 0;
            }
            let mut adj = vec![vec![]; n];
            let mut degree = vec![0i32; n];
            for e in edges {
                let (u, v) = (e[0] as usize, e[1] as usize);
                adj[u].push(v);
                adj[v].push(u);
                degree[u] += 1;
                degree[v] += 1;
            }

            let mut leaves = std::collections::VecDeque::new();
            for i in 0..n {
                if degree[i] == 1 {
                    leaves.push_back(i);
                }
            }

            let mut remaining = n;
            let mut layers = 0i32;
            while remaining > 2 {
                let leaf_count = leaves.len();
                remaining -= leaf_count;
                layers += 1;
                for _ in 0..leaf_count {
                    let u = leaves.pop_front().unwrap();
                    for &v in &adj[u] {
                        degree[v] -= 1;
                        if degree[v] == 1 {
                            leaves.push_back(v);
                        }
                    }
                }
            }

            2 * layers + if remaining == 2 { 1 } else { 0 }
        }

        let d1 = get_diameter(&edges1);
        let d2 = get_diameter(&edges2);
        d1.max(d2).max((d1 + 1) / 2 + (d2 + 1) / 2 + 1)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} edges1
     * @param {number[][]} edges2
     * @returns {number}
     */
    minimumDiameterAfterMerge(edges1: number[][], edges2: number[][]): number {
        const getDiameter = (edges: number[][]): number => {
            const n = edges.length + 1;
            if (n === 1) return 0;
            const adj: number[][] = Array.from({ length: n }, () => []);
            const degree: number[] = Array(n).fill(0);
            for (const [u, v] of edges) {
                adj[u].push(v);
                adj[v].push(u);
                degree[u]++;
                degree[v]++;
            }

            const leaves: number[] = [];
            for (let i = 0; i < n; i++) {
                if (degree[i] === 1) leaves.push(i);
            }

            let head = 0;
            let remaining = n;
            let layers = 0;

            while (remaining > 2) {
                const leafCount = leaves.length - head;
                remaining -= leafCount;
                layers++;
                for (let i = 0; i < leafCount; i++) {
                    const u = leaves[head++];
                    for (const v of adj[u]) {
                        if (--degree[v] === 1) {
                            leaves.push(v);
                        }
                    }
                }
            }

            return 2 * layers + (remaining === 2 ? 1 : 0);
        };

        const d1 = getDiameter(edges1);
        const d2 = getDiameter(edges2);
        return Math.max(
            d1,
            d2,
            Math.floor((d1 + 1) / 2) + Math.floor((d2 + 1) / 2) + 1,
        );
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(n + m)$

> Where $n = \text{edges1.length} + 1$ and $m = \text{edges2.length} + 1$ are the numbers of nodes in the two trees. Every node and edge is processed once during leaf trimming.

---

## Common Pitfalls

### Forgetting That an Existing Diameter Can Dominate

The merged diameter is not simply $\lceil d_1 / 2 \rceil + \lceil d_2 / 2 \rceil + 1$. When one tree is much larger than the other (for example, a path of length `4` merged with a single node of diameter `0`), the cross-tree path has length `2 + 0 + 1 = 3`, which is smaller than the original diameter `4`. Always take `max(d1, d2, ceil(d1 / 2) + ceil(d2 / 2) + 1)`.

### Using Floor Division Instead of Ceiling Division for Tree Radius

A tree with an odd diameter such as `3` has radius `2`, not `1`, because connecting to either center leaves a branch of length `2` on the far side. Always compute the radius as `(d + 1) / 2` (integer division) rather than `d / 2`.

### Stack Overflow from Recursive DFS on Deep Trees

With up to $10^5$ nodes, a degenerate path tree has depth $10^5$, which overflows the default call stack in languages like Python, Java, Kotlin, and JavaScript. Prefer iterative BFS, iterative bottom-up DP, or leaf trimming to stay safe on worst-case inputs.
