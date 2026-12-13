## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Trees & Adjacency Lists** - Representing an undirected tree with $n$ nodes and $n - 1$ edges
- **Breadth First Search (BFS)** - Finding shortest paths and rooting an undirected tree
- **Lowest Common Ancestor (LCA)** - Finding the deepest shared ancestor of two nodes in a rooted tree
- **Binary Lifting** - Precomputing $2^k$-th ancestors to answer LCA queries in $O(\log n)$ time

---

## 1. Path Finding + BFS

### Intuition

Because the graph is a tree, there is a unique simple path between `start` and `end`. If we first locate and mark every node lying on this path, we can then run a Breadth First Search starting from `node`. Since BFS explores vertices in non-decreasing order of distance, the very first marked node it visits is guaranteed to be the closest node on the path to `node`.

### Algorithm

1. Build an undirected adjacency list `graph` from `edges`.
2. For each query `[start, end, node]`:
   - Run BFS starting from `start`, recording each visited node's predecessor in `parent`, and stop once `end` is reached.
   - Trace backward from `end` to `start` using `parent` and mark each node on the path in a boolean array `onPath`.
   - Run BFS starting from `node` with a `visited` array; as soon as we pop a vertex `u` with `onPath[u] == true`, record `u` as the answer for this query.
3. Return the list of answers for all queries.

::tabs-start

```python
class Solution:
    def closestNode(self, n: int, edges: List[List[int]], query: List[List[int]]) -> List[int]:
        graph = [[] for _ in range(n)]
        for u, v in edges:
            graph[u].append(v)
            graph[v].append(u)

        res = []
        for start, end, node in query:
            parent = [-1] * n
            parent[start] = start
            q = deque([start])
            while q:
                u = q.popleft()
                if u == end:
                    break
                for v in graph[u]:
                    if parent[v] == -1:
                        parent[v] = u
                        q.append(v)

            on_path = [False] * n
            cur = end
            while True:
                on_path[cur] = True
                if cur == start:
                    break
                cur = parent[cur]

            visited = [False] * n
            visited[node] = True
            q = deque([node])
            while q:
                u = q.popleft()
                if on_path[u]:
                    res.append(u)
                    break
                for v in graph[u]:
                    if not visited[v]:
                        visited[v] = True
                        q.append(v)

        return res
```

```java
public class Solution {
    public int[] closestNode(int n, int[][] edges, int[][] query) {
        List<List<Integer>> graph = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            graph.add(new ArrayList<>());
        }
        for (int[] e : edges) {
            graph.get(e[0]).add(e[1]);
            graph.get(e[1]).add(e[0]);
        }

        int[] res = new int[query.length];
        int[] queue = new int[n];

        for (int qi = 0; qi < query.length; qi++) {
            int start = query[qi][0];
            int end = query[qi][1];
            int node = query[qi][2];

            int[] parent = new int[n];
            Arrays.fill(parent, -1);
            parent[start] = start;
            int head = 0, tail = 0;
            queue[tail++] = start;

            while (head < tail) {
                int u = queue[head++];
                if (u == end) {
                    break;
                }
                for (int v : graph.get(u)) {
                    if (parent[v] == -1) {
                        parent[v] = u;
                        queue[tail++] = v;
                    }
                }
            }

            boolean[] onPath = new boolean[n];
            int cur = end;
            while (true) {
                onPath[cur] = true;
                if (cur == start) {
                    break;
                }
                cur = parent[cur];
            }

            boolean[] visited = new boolean[n];
            visited[node] = true;
            head = 0;
            tail = 0;
            queue[tail++] = node;

            while (head < tail) {
                int u = queue[head++];
                if (onPath[u]) {
                    res[qi] = u;
                    break;
                }
                for (int v : graph.get(u)) {
                    if (!visited[v]) {
                        visited[v] = true;
                        queue[tail++] = v;
                    }
                }
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> closestNode(int n, vector<vector<int>>& edges, vector<vector<int>>& query) {
        vector<vector<int>> graph(n);
        for (const auto& e : edges) {
            graph[e[0]].push_back(e[1]);
            graph[e[1]].push_back(e[0]);
        }

        vector<int> res;
        res.reserve(query.size());

        for (const auto& q : query) {
            int start = q[0], end = q[1], node = q[2];

            vector<int> parent(n, -1);
            parent[start] = start;
            queue<int> bfs;
            bfs.push(start);

            while (!bfs.empty()) {
                int u = bfs.front();
                bfs.pop();
                if (u == end) {
                    break;
                }
                for (int v : graph[u]) {
                    if (parent[v] == -1) {
                        parent[v] = u;
                        bfs.push(v);
                    }
                }
            }

            vector<bool> onPath(n, false);
            int cur = end;
            while (true) {
                onPath[cur] = true;
                if (cur == start) {
                    break;
                }
                cur = parent[cur];
            }

            vector<bool> visited(n, false);
            visited[node] = true;
            queue<int> search;
            search.push(node);

            while (!search.empty()) {
                int u = search.front();
                search.pop();
                if (onPath[u]) {
                    res.push_back(u);
                    break;
                }
                for (int v : graph[u]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        search.push(v);
                    }
                }
            }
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
    closestNode(n, edges, query) {
        const graph = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            graph[u].push(v);
            graph[v].push(u);
        }

        const res = [];
        for (const [start, end, node] of query) {
            const parent = new Array(n).fill(-1);
            parent[start] = start;
            const q1 = [start];
            for (let head = 0; head < q1.length; head++) {
                const u = q1[head];
                if (u === end) break;
                for (const v of graph[u]) {
                    if (parent[v] === -1) {
                        parent[v] = u;
                        q1.push(v);
                    }
                }
            }

            const onPath = new Array(n).fill(false);
            let cur = end;
            while (true) {
                onPath[cur] = true;
                if (cur === start) break;
                cur = parent[cur];
            }

            const visited = new Array(n).fill(false);
            visited[node] = true;
            const q2 = [node];
            for (let head = 0; head < q2.length; head++) {
                const u = q2[head];
                if (onPath[u]) {
                    res.push(u);
                    break;
                }
                for (const v of graph[u]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        q2.push(v);
                    }
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] ClosestNode(int n, int[][] edges, int[][] query) {
        var graph = new List<int>[n];
        for (int i = 0; i < n; i++) {
            graph[i] = new List<int>();
        }
        foreach (var e in edges) {
            graph[e[0]].Add(e[1]);
            graph[e[1]].Add(e[0]);
        }

        int[] res = new int[query.Length];
        int[] queue = new int[n];

        for (int qi = 0; qi < query.Length; qi++) {
            int start = query[qi][0];
            int end = query[qi][1];
            int node = query[qi][2];

            int[] parent = new int[n];
            Array.Fill(parent, -1);
            parent[start] = start;
            int head = 0, tail = 0;
            queue[tail++] = start;

            while (head < tail) {
                int u = queue[head++];
                if (u == end) break;
                foreach (int v in graph[u]) {
                    if (parent[v] == -1) {
                        parent[v] = u;
                        queue[tail++] = v;
                    }
                }
            }

            bool[] onPath = new bool[n];
            int cur = end;
            while (true) {
                onPath[cur] = true;
                if (cur == start) break;
                cur = parent[cur];
            }

            bool[] visited = new bool[n];
            visited[node] = true;
            head = 0;
            tail = 0;
            queue[tail++] = node;

            while (head < tail) {
                int u = queue[head++];
                if (onPath[u]) {
                    res[qi] = u;
                    break;
                }
                foreach (int v in graph[u]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        queue[tail++] = v;
                    }
                }
            }
        }

        return res;
    }
}
```

```go
func closestNode(n int, edges [][]int, query [][]int) []int {
    graph := make([][]int, n)
    for _, e := range edges {
        graph[e[0]] = append(graph[e[0]], e[1])
        graph[e[1]] = append(graph[e[1]], e[0])
    }

    res := make([]int, len(query))
    for qi, q := range query {
        start, end, node := q[0], q[1], q[2]

        parent := make([]int, n)
        for i := range parent {
            parent[i] = -1
        }
        parent[start] = start
        bfs := []int{start}
        for head := 0; head < len(bfs); head++ {
            u := bfs[head]
            if u == end {
                break
            }
            for _, v := range graph[u] {
                if parent[v] == -1 {
                    parent[v] = u
                    bfs = append(bfs, v)
                }
            }
        }

        onPath := make([]bool, n)
        for cur := end; ; cur = parent[cur] {
            onPath[cur] = true
            if cur == start {
                break
            }
        }

        visited := make([]bool, n)
        visited[node] = true
        search := []int{node}
        for head := 0; head < len(search); head++ {
            u := search[head]
            if onPath[u] {
                res[qi] = u
                break
            }
            for _, v := range graph[u] {
                if !visited[v] {
                    visited[v] = true
                    search = append(search, v)
                }
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun closestNode(n: Int, edges: Array<IntArray>, query: Array<IntArray>): IntArray {
        val graph = Array(n) { ArrayList<Int>() }
        for (e in edges) {
            graph[e[0]].add(e[1])
            graph[e[1]].add(e[0])
        }

        val res = IntArray(query.size)
        val queue = IntArray(n)

        for (qi in query.indices) {
            val start = query[qi][0]
            val end = query[qi][1]
            val node = query[qi][2]

            val parent = IntArray(n) { -1 }
            parent[start] = start
            var head = 0
            var tail = 0
            queue[tail++] = start

            while (head < tail) {
                val u = queue[head++]
                if (u == end) break
                for (v in graph[u]) {
                    if (parent[v] == -1) {
                        parent[v] = u
                        queue[tail++] = v
                    }
                }
            }

            val onPath = BooleanArray(n)
            var cur = end
            while (true) {
                onPath[cur] = true
                if (cur == start) break
                cur = parent[cur]
            }

            val visited = BooleanArray(n)
            visited[node] = true
            head = 0
            tail = 0
            queue[tail++] = node

            while (head < tail) {
                val u = queue[head++]
                if (onPath[u]) {
                    res[qi] = u
                    break
                }
                for (v in graph[u]) {
                    if (!visited[v]) {
                        visited[v] = true
                        queue[tail++] = v
                    }
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func closestNode(_ n: Int, _ edges: [[Int]], _ query: [[Int]]) -> [Int] {
        var graph = Array(repeating: [Int](), count: n)
        for e in edges {
            graph[e[0]].append(e[1])
            graph[e[1]].append(e[0])
        }

        var res = [Int]()
        res.reserveCapacity(query.count)

        for q in query {
            let start = q[0], end = q[1], node = q[2]

            var parent = Array(repeating: -1, count: n)
            parent[start] = start
            var bfs = [start]
            var head = 0
            while head < bfs.count {
                let u = bfs[head]
                head += 1
                if u == end { break }
                for v in graph[u] where parent[v] == -1 {
                    parent[v] = u
                    bfs.append(v)
                }
            }

            var onPath = Array(repeating: false, count: n)
            var cur = end
            while true {
                onPath[cur] = true
                if cur == start { break }
                cur = parent[cur]
            }

            var visited = Array(repeating: false, count: n)
            visited[node] = true
            var search = [node]
            head = 0
            while head < search.count {
                let u = search[head]
                head += 1
                if onPath[u] {
                    res.append(u)
                    break
                }
                for v in graph[u] where !visited[v] {
                    visited[v] = true
                    search.append(v)
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn closest_node(n: i32, edges: Vec<Vec<i32>>, query: Vec<Vec<i32>>) -> Vec<i32> {
        let n = n as usize;
        let mut graph = vec![vec![]; n];
        for e in edges {
            let (u, v) = (e[0] as usize, e[1] as usize);
            graph[u].push(v);
            graph[v].push(u);
        }

        let mut res = Vec::with_capacity(query.len());
        for q in query {
            let (start, end, node) = (q[0] as usize, q[1] as usize, q[2] as usize);

            let mut parent = vec![n; n];
            parent[start] = start;
            let mut bfs = vec![start];
            let mut head = 0;
            while head < bfs.len() {
                let u = bfs[head];
                head += 1;
                if u == end {
                    break;
                }
                for &v in &graph[u] {
                    if parent[v] == n {
                        parent[v] = u;
                        bfs.push(v);
                    }
                }
            }

            let mut on_path = vec![false; n];
            let mut cur = end;
            loop {
                on_path[cur] = true;
                if cur == start {
                    break;
                }
                cur = parent[cur];
            }

            let mut visited = vec![false; n];
            visited[node] = true;
            let mut search = vec![node];
            head = 0;
            while head < search.len() {
                let u = search[head];
                head += 1;
                if on_path[u] {
                    res.push(u as i32);
                    break;
                }
                for &v in &graph[u] {
                    if !visited[v] {
                        visited[v] = true;
                        search.push(v);
                    }
                }
            }
        }

        res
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
    closestNode(n: number, edges: number[][], query: number[][]): number[] {
        const graph: number[][] = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            graph[u].push(v);
            graph[v].push(u);
        }

        const res: number[] = [];
        for (const [start, end, node] of query) {
            const parent: number[] = new Array(n).fill(-1);
            parent[start] = start;
            const q1: number[] = [start];
            for (let head = 0; head < q1.length; head++) {
                const u = q1[head];
                if (u === end) break;
                for (const v of graph[u]) {
                    if (parent[v] === -1) {
                        parent[v] = u;
                        q1.push(v);
                    }
                }
            }

            const onPath: boolean[] = new Array(n).fill(false);
            let cur = end;
            while (true) {
                onPath[cur] = true;
                if (cur === start) break;
                cur = parent[cur];
            }

            const visited: boolean[] = new Array(n).fill(false);
            visited[node] = true;
            const q2: number[] = [node];
            for (let head = 0; head < q2.length; head++) {
                const u = q2[head];
                if (onPath[u]) {
                    res.push(u);
                    break;
                }
                for (const v of graph[u]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        q2.push(v);
                    }
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(q \cdot n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree and $q$ is the number of queries. Each query performs at most two $O(n)$ BFS traversals.

---

## 2. Lowest Common Ancestor (Linear Lifting)

### Intuition

Root the tree arbitrarily at node `0` and precompute every node's `parent` and `depth`. In any rooted tree, given three nodes `(start, end, node)`, consider their three pairwise lowest common ancestors: `lca(start, end)`, `lca(start, node)`, and `lca(end, node)`. Two of these three are always equal (the LCA of all three nodes), and the **deepest** among the three is guaranteed to be the unique junction vertex on the path between `start` and `end` that lies closest to `node`.

### Algorithm

1. Build the undirected adjacency list `graph` from `edges`.
2. Run a single BFS from node `0` to populate `parent[u]` and `depth[u]` for every node `u` (with `parent[0] = 0` and `depth[0] = 0`).
3. Define `lca(a, b)`:
   - Move the deeper node up via `parent` until `depth[a] == depth[b]`.
   - Move both `a` and `b` up one step at a time until `a == b`, then return `a`.
4. For each query `[start, end, node]`, compute `a = lca(start, end)`, `b = lca(start, node)`, and `c = lca(end, node)`, and select the one with the largest `depth`.
5. Return all query results.

::tabs-start

```python
class Solution:
    def closestNode(self, n: int, edges: List[List[int]], query: List[List[int]]) -> List[int]:
        graph = [[] for _ in range(n)]
        for u, v in edges:
            graph[u].append(v)
            graph[v].append(u)

        parent = [-1] * n
        depth = [0] * n
        parent[0] = 0
        order = [0]
        for u in order:
            for v in graph[u]:
                if parent[v] == -1:
                    parent[v] = u
                    depth[v] = depth[u] + 1
                    order.append(v)

        def lca(a: int, b: int) -> int:
            while depth[a] > depth[b]:
                a = parent[a]
            while depth[b] > depth[a]:
                b = parent[b]
            while a != b:
                a = parent[a]
                b = parent[b]
            return a

        res = []
        for start, end, node in query:
            best = lca(start, end)
            cand1 = lca(start, node)
            cand2 = lca(end, node)
            if depth[cand1] > depth[best]:
                best = cand1
            if depth[cand2] > depth[best]:
                best = cand2
            res.append(best)

        return res
```

```java
public class Solution {
    public int[] closestNode(int n, int[][] edges, int[][] query) {
        List<List<Integer>> graph = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            graph.add(new ArrayList<>());
        }
        for (int[] e : edges) {
            graph.get(e[0]).add(e[1]);
            graph.get(e[1]).add(e[0]);
        }

        int[] parent = new int[n];
        int[] depth = new int[n];
        int[] order = new int[n];
        Arrays.fill(parent, -1);
        parent[0] = 0;
        int count = 1;

        for (int i = 0; i < count; i++) {
            int u = order[i];
            for (int v : graph.get(u)) {
                if (parent[v] == -1) {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    order[count++] = v;
                }
            }
        }

        int[] res = new int[query.length];
        for (int i = 0; i < query.length; i++) {
            int start = query[i][0], end = query[i][1], node = query[i][2];
            int best = lca(start, end, parent, depth);
            int cand1 = lca(start, node, parent, depth);
            int cand2 = lca(end, node, parent, depth);
            if (depth[cand1] > depth[best]) {
                best = cand1;
            }
            if (depth[cand2] > depth[best]) {
                best = cand2;
            }
            res[i] = best;
        }

        return res;
    }

    private int lca(int a, int b, int[] parent, int[] depth) {
        while (depth[a] > depth[b]) {
            a = parent[a];
        }
        while (depth[b] > depth[a]) {
            b = parent[b];
        }
        while (a != b) {
            a = parent[a];
            b = parent[b];
        }
        return a;
    }
}
```

```cpp
class Solution {
public:
    vector<int> closestNode(int n, vector<vector<int>>& edges, vector<vector<int>>& query) {
        vector<vector<int>> graph(n);
        for (const auto& e : edges) {
            graph[e[0]].push_back(e[1]);
            graph[e[1]].push_back(e[0]);
        }

        vector<int> parent(n, -1), depth(n, 0), order = {0};
        parent[0] = 0;
        for (int i = 0; i < (int)order.size(); i++) {
            int u = order[i];
            for (int v : graph[u]) {
                if (parent[v] == -1) {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    order.push_back(v);
                }
            }
        }

        auto lca = [&](int a, int b) {
            while (depth[a] > depth[b]) {
                a = parent[a];
            }
            while (depth[b] > depth[a]) {
                b = parent[b];
            }
            while (a != b) {
                a = parent[a];
                b = parent[b];
            }
            return a;
        };

        vector<int> res;
        res.reserve(query.size());
        for (const auto& q : query) {
            int best = lca(q[0], q[1]);
            int cand1 = lca(q[0], q[2]);
            int cand2 = lca(q[1], q[2]);
            if (depth[cand1] > depth[best]) {
                best = cand1;
            }
            if (depth[cand2] > depth[best]) {
                best = cand2;
            }
            res.push_back(best);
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
    closestNode(n, edges, query) {
        const graph = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            graph[u].push(v);
            graph[v].push(u);
        }

        const parent = new Array(n).fill(-1);
        const depth = new Array(n).fill(0);
        parent[0] = 0;
        const order = [0];

        for (let i = 0; i < order.length; i++) {
            const u = order[i];
            for (const v of graph[u]) {
                if (parent[v] === -1) {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    order.push(v);
                }
            }
        }

        const lca = (a, b) => {
            while (depth[a] > depth[b]) a = parent[a];
            while (depth[b] > depth[a]) b = parent[b];
            while (a !== b) {
                a = parent[a];
                b = parent[b];
            }
            return a;
        };

        const res = [];
        for (const [start, end, node] of query) {
            let best = lca(start, end);
            const cand1 = lca(start, node);
            const cand2 = lca(end, node);
            if (depth[cand1] > depth[best]) best = cand1;
            if (depth[cand2] > depth[best]) best = cand2;
            res.push(best);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] ClosestNode(int n, int[][] edges, int[][] query) {
        var graph = new List<int>[n];
        for (int i = 0; i < n; i++) {
            graph[i] = new List<int>();
        }
        foreach (var e in edges) {
            graph[e[0]].Add(e[1]);
            graph[e[1]].Add(e[0]);
        }

        int[] parent = new int[n];
        int[] depth = new int[n];
        int[] order = new int[n];
        Array.Fill(parent, -1);
        parent[0] = 0;
        int count = 1;

        for (int i = 0; i < count; i++) {
            int u = order[i];
            foreach (int v in graph[u]) {
                if (parent[v] == -1) {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    order[count++] = v;
                }
            }
        }

        int Lca(int a, int b) {
            while (depth[a] > depth[b]) a = parent[a];
            while (depth[b] > depth[a]) b = parent[b];
            while (a != b) {
                a = parent[a];
                b = parent[b];
            }
            return a;
        }

        int[] res = new int[query.Length];
        for (int i = 0; i < query.Length; i++) {
            int best = Lca(query[i][0], query[i][1]);
            int cand1 = Lca(query[i][0], query[i][2]);
            int cand2 = Lca(query[i][1], query[i][2]);
            if (depth[cand1] > depth[best]) best = cand1;
            if (depth[cand2] > depth[best]) best = cand2;
            res[i] = best;
        }

        return res;
    }
}
```

```go
func closestNode(n int, edges [][]int, query [][]int) []int {
    graph := make([][]int, n)
    for _, e := range edges {
        graph[e[0]] = append(graph[e[0]], e[1])
        graph[e[1]] = append(graph[e[1]], e[0])
    }

    parent := make([]int, n)
    depth := make([]int, n)
    for i := range parent {
        parent[i] = -1
    }
    parent[0] = 0
    order := []int{0}

    for i := 0; i < len(order); i++ {
        u := order[i]
        for _, v := range graph[u] {
            if parent[v] == -1 {
                parent[v] = u
                depth[v] = depth[u] + 1
                order = append(order, v)
            }
        }
    }

    lca := func(a, b int) int {
        for depth[a] > depth[b] {
            a = parent[a]
        }
        for depth[b] > depth[a] {
            b = parent[b]
        }
        for a != b {
            a = parent[a]
            b = parent[b]
        }
        return a
    }

    res := make([]int, len(query))
    for i, q := range query {
        best := lca(q[0], q[1])
        cand1 := lca(q[0], q[2])
        cand2 := lca(q[1], q[2])
        if depth[cand1] > depth[best] {
            best = cand1
        }
        if depth[cand2] > depth[best] {
            best = cand2
        }
        res[i] = best
    }

    return res
}
```

```kotlin
class Solution {
    fun closestNode(n: Int, edges: Array<IntArray>, query: Array<IntArray>): IntArray {
        val graph = Array(n) { ArrayList<Int>() }
        for (e in edges) {
            graph[e[0]].add(e[1])
            graph[e[1]].add(e[0])
        }

        val parent = IntArray(n) { -1 }
        val depth = IntArray(n)
        val order = IntArray(n)
        parent[0] = 0
        var count = 1

        var i = 0
        while (i < count) {
            val u = order[i++]
            for (v in graph[u]) {
                if (parent[v] == -1) {
                    parent[v] = u
                    depth[v] = depth[u] + 1
                    order[count++] = v
                }
            }
        }

        fun lca(u: Int, v: Int): Int {
            var a = u
            var b = v
            while (depth[a] > depth[b]) a = parent[a]
            while (depth[b] > depth[a]) b = parent[b]
            while (a != b) {
                a = parent[a]
                b = parent[b]
            }
            return a
        }

        val res = IntArray(query.size)
        for (qi in query.indices) {
            val q = query[qi]
            var best = lca(q[0], q[1])
            val cand1 = lca(q[0], q[2])
            val cand2 = lca(q[1], q[2])
            if (depth[cand1] > depth[best]) best = cand1
            if (depth[cand2] > depth[best]) best = cand2
            res[qi] = best
        }

        return res
    }
}
```

```swift
class Solution {
    func closestNode(_ n: Int, _ edges: [[Int]], _ query: [[Int]]) -> [Int] {
        var graph = Array(repeating: [Int](), count: n)
        for e in edges {
            graph[e[0]].append(e[1])
            graph[e[1]].append(e[0])
        }

        var parent = Array(repeating: -1, count: n)
        var depth = Array(repeating: 0, count: n)
        parent[0] = 0
        var order = [0]
        var i = 0

        while i < order.count {
            let u = order[i]
            i += 1
            for v in graph[u] where parent[v] == -1 {
                parent[v] = u
                depth[v] = depth[u] + 1
                order.append(v)
            }
        }

        func lca(_ u: Int, _ v: Int) -> Int {
            var a = u
            var b = v
            while depth[a] > depth[b] { a = parent[a] }
            while depth[b] > depth[a] { b = parent[b] }
            while a != b {
                a = parent[a]
                b = parent[b]
            }
            return a
        }

        return query.map { q in
            var best = lca(q[0], q[1])
            let cand1 = lca(q[0], q[2])
            let cand2 = lca(q[1], q[2])
            if depth[cand1] > depth[best] { best = cand1 }
            if depth[cand2] > depth[best] { best = cand2 }
            return best
        }
    }
}
```

```rust
impl Solution {
    pub fn closest_node(n: i32, edges: Vec<Vec<i32>>, query: Vec<Vec<i32>>) -> Vec<i32> {
        let n = n as usize;
        let mut graph = vec![vec![]; n];
        for e in edges {
            let (u, v) = (e[0] as usize, e[1] as usize);
            graph[u].push(v);
            graph[v].push(u);
        }

        let mut parent = vec![n; n];
        let mut depth = vec![0usize; n];
        parent[0] = 0;
        let mut order = vec![0];
        let mut i = 0;

        while i < order.len() {
            let u = order[i];
            i += 1;
            for &v in &graph[u] {
                if parent[v] == n {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    order.push(v);
                }
            }
        }

        let lca = |mut a: usize, mut b: usize| -> usize {
            while depth[a] > depth[b] {
                a = parent[a];
            }
            while depth[b] > depth[a] {
                b = parent[b];
            }
            while a != b {
                a = parent[a];
                b = parent[b];
            }
            a
        };

        query
            .iter()
            .map(|q| {
                let (u, v, w) = (q[0] as usize, q[1] as usize, q[2] as usize);
                let mut best = lca(u, v);
                let cand1 = lca(u, w);
                let cand2 = lca(v, w);
                if depth[cand1] > depth[best] {
                    best = cand1;
                }
                if depth[cand2] > depth[best] {
                    best = cand2;
                }
                best as i32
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
    closestNode(n: number, edges: number[][], query: number[][]): number[] {
        const graph: number[][] = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            graph[u].push(v);
            graph[v].push(u);
        }

        const parent: number[] = new Array(n).fill(-1);
        const depth: number[] = new Array(n).fill(0);
        parent[0] = 0;
        const order: number[] = [0];

        for (let i = 0; i < order.length; i++) {
            const u = order[i];
            for (const v of graph[u]) {
                if (parent[v] === -1) {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    order.push(v);
                }
            }
        }

        const lca = (a: number, b: number): number => {
            while (depth[a] > depth[b]) a = parent[a];
            while (depth[b] > depth[a]) b = parent[b];
            while (a !== b) {
                a = parent[a];
                b = parent[b];
            }
            return a;
        };

        const res: number[] = [];
        for (const [start, end, node] of query) {
            let best = lca(start, end);
            const cand1 = lca(start, node);
            const cand2 = lca(end, node);
            if (depth[cand1] > depth[best]) best = cand1;
            if (depth[cand2] > depth[best]) best = cand2;
            res.push(best);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + q \cdot h)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree, $h$ is the height of the tree rooted at `0` ($h < n$), and $q$ is the number of queries.

---

## 3. Lowest Common Ancestor (Binary Lifting)

### Intuition

We can accelerate the three pairwise LCA computations from $O(h)$ to $O(\log n)$ by precomputing a binary lifting table `up[k][u]` storing the $2^k$-th ancestor of node `u`. Equalizing node depths and climbing toward the LCA then takes at most $O(\log n)$ jumps per call. Once we have `lca(start, end)`, `lca(start, node)`, and `lca(end, node)`, the deepest of the three is still the exact answer.

### Algorithm

1. Build the undirected adjacency list `graph` from `edges` and compute `log` such that $2^{\text{log}} > n$ (at least `1`).
2. Run BFS from node `0` to populate `depth[u]` and `up[0][u]` (the immediate parent of `u`, with `up[0][0] = 0`).
3. Fill the binary lifting table for `k` from `1` to `log - 1` using `up[k][u] = up[k - 1][up[k - 1][u]]`.
4. Define `lca(a, b)`:
   - Swap `a` and `b` if `depth[a] < depth[b]`.
   - Lift `a` upward by `diff = depth[a] - depth[b]` using each set bit of `diff`.
   - If `a == b`, return `a`.
   - For `k` from `log - 1` down to `0`, if `up[k][a] != up[k][b]`, set `a = up[k][a]` and `b = up[k][b]`.
   - Return `up[0][a]`.
5. For each query `[start, end, node]`, return the deepest node among `lca(start, end)`, `lca(start, node)`, and `lca(end, node)`.

::tabs-start

```python
class Solution:
    def closestNode(self, n: int, edges: List[List[int]], query: List[List[int]]) -> List[int]:
        graph = [[] for _ in range(n)]
        for u, v in edges:
            graph[u].append(v)
            graph[v].append(u)

        log = 1
        while (1 << log) <= n:
            log += 1

        up = [[-1] * n for _ in range(log)]
        depth = [0] * n
        up[0][0] = 0
        order = [0]

        for u in order:
            for v in graph[u]:
                if up[0][v] == -1:
                    up[0][v] = u
                    depth[v] = depth[u] + 1
                    order.append(v)

        for k in range(1, log):
            for u in range(n):
                up[k][u] = up[k - 1][up[k - 1][u]]

        def lca(a: int, b: int) -> int:
            if depth[a] < depth[b]:
                a, b = b, a
            diff = depth[a] - depth[b]
            for k in range(log):
                if (diff >> k) & 1:
                    a = up[k][a]
            if a == b:
                return a
            for k in range(log - 1, -1, -1):
                if up[k][a] != up[k][b]:
                    a = up[k][a]
                    b = up[k][b]
            return up[0][a]

        res = []
        for start, end, node in query:
            best = lca(start, end)
            cand1 = lca(start, node)
            cand2 = lca(end, node)
            if depth[cand1] > depth[best]:
                best = cand1
            if depth[cand2] > depth[best]:
                best = cand2
            res.append(best)

        return res
```

```java
public class Solution {
    public int[] closestNode(int n, int[][] edges, int[][] query) {
        List<List<Integer>> graph = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            graph.add(new ArrayList<>());
        }
        for (int[] e : edges) {
            graph.get(e[0]).add(e[1]);
            graph.get(e[1]).add(e[0]);
        }

        int log = 1;
        while ((1 << log) <= n) {
            log++;
        }

        int[][] up = new int[log][n];
        Arrays.fill(up[0], -1);
        int[] depth = new int[n];
        int[] order = new int[n];
        up[0][0] = 0;
        int count = 1;

        for (int i = 0; i < count; i++) {
            int u = order[i];
            for (int v : graph.get(u)) {
                if (up[0][v] == -1) {
                    up[0][v] = u;
                    depth[v] = depth[u] + 1;
                    order[count++] = v;
                }
            }
        }

        for (int k = 1; k < log; k++) {
            for (int u = 0; u < n; u++) {
                up[k][u] = up[k - 1][up[k - 1][u]];
            }
        }

        int[] res = new int[query.length];
        for (int i = 0; i < query.length; i++) {
            int start = query[i][0], end = query[i][1], node = query[i][2];
            int best = lca(start, end, up, depth, log);
            int cand1 = lca(start, node, up, depth, log);
            int cand2 = lca(end, node, up, depth, log);
            if (depth[cand1] > depth[best]) {
                best = cand1;
            }
            if (depth[cand2] > depth[best]) {
                best = cand2;
            }
            res[i] = best;
        }

        return res;
    }

    private int lca(int a, int b, int[][] up, int[] depth, int log) {
        if (depth[a] < depth[b]) {
            int tmp = a;
            a = b;
            b = tmp;
        }
        int diff = depth[a] - depth[b];
        for (int k = 0; k < log; k++) {
            if (((diff >> k) & 1) != 0) {
                a = up[k][a];
            }
        }
        if (a == b) {
            return a;
        }
        for (int k = log - 1; k >= 0; k--) {
            if (up[k][a] != up[k][b]) {
                a = up[k][a];
                b = up[k][b];
            }
        }
        return up[0][a];
    }
}
```

```cpp
class Solution {
public:
    vector<int> closestNode(int n, vector<vector<int>>& edges, vector<vector<int>>& query) {
        vector<vector<int>> graph(n);
        for (const auto& e : edges) {
            graph[e[0]].push_back(e[1]);
            graph[e[1]].push_back(e[0]);
        }

        int log = 1;
        while ((1 << log) <= n) {
            log++;
        }

        vector<vector<int>> up(log, vector<int>(n, -1));
        vector<int> depth(n, 0), order = {0};
        up[0][0] = 0;

        for (int i = 0; i < (int)order.size(); i++) {
            int u = order[i];
            for (int v : graph[u]) {
                if (up[0][v] == -1) {
                    up[0][v] = u;
                    depth[v] = depth[u] + 1;
                    order.push_back(v);
                }
            }
        }

        for (int k = 1; k < log; k++) {
            for (int u = 0; u < n; u++) {
                up[k][u] = up[k - 1][up[k - 1][u]];
            }
        }

        auto lca = [&](int a, int b) {
            if (depth[a] < depth[b]) {
                swap(a, b);
            }
            int diff = depth[a] - depth[b];
            for (int k = 0; k < log; k++) {
                if ((diff >> k) & 1) {
                    a = up[k][a];
                }
            }
            if (a == b) {
                return a;
            }
            for (int k = log - 1; k >= 0; k--) {
                if (up[k][a] != up[k][b]) {
                    a = up[k][a];
                    b = up[k][b];
                }
            }
            return up[0][a];
        };

        vector<int> res;
        res.reserve(query.size());
        for (const auto& q : query) {
            int best = lca(q[0], q[1]);
            int cand1 = lca(q[0], q[2]);
            int cand2 = lca(q[1], q[2]);
            if (depth[cand1] > depth[best]) {
                best = cand1;
            }
            if (depth[cand2] > depth[best]) {
                best = cand2;
            }
            res.push_back(best);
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
    closestNode(n, edges, query) {
        const graph = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            graph[u].push(v);
            graph[v].push(u);
        }

        let log = 1;
        while ((1 << log) <= n) log++;

        const up = Array.from({ length: log }, () => new Array(n).fill(-1));
        const depth = new Array(n).fill(0);
        up[0][0] = 0;
        const order = [0];

        for (let i = 0; i < order.length; i++) {
            const u = order[i];
            for (const v of graph[u]) {
                if (up[0][v] === -1) {
                    up[0][v] = u;
                    depth[v] = depth[u] + 1;
                    order.push(v);
                }
            }
        }

        for (let k = 1; k < log; k++) {
            for (let u = 0; u < n; u++) {
                up[k][u] = up[k - 1][up[k - 1][u]];
            }
        }

        const lca = (a, b) => {
            if (depth[a] < depth[b]) [a, b] = [b, a];
            const diff = depth[a] - depth[b];
            for (let k = 0; k < log; k++) {
                if ((diff >> k) & 1) a = up[k][a];
            }
            if (a === b) return a;
            for (let k = log - 1; k >= 0; k--) {
                if (up[k][a] !== up[k][b]) {
                    a = up[k][a];
                    b = up[k][b];
                }
            }
            return up[0][a];
        };

        const res = [];
        for (const [start, end, node] of query) {
            let best = lca(start, end);
            const cand1 = lca(start, node);
            const cand2 = lca(end, node);
            if (depth[cand1] > depth[best]) best = cand1;
            if (depth[cand2] > depth[best]) best = cand2;
            res.push(best);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] ClosestNode(int n, int[][] edges, int[][] query) {
        var graph = new List<int>[n];
        for (int i = 0; i < n; i++) {
            graph[i] = new List<int>();
        }
        foreach (var e in edges) {
            graph[e[0]].Add(e[1]);
            graph[e[1]].Add(e[0]);
        }

        int log = 1;
        while ((1 << log) <= n) log++;

        int[][] up = new int[log][];
        for (int k = 0; k < log; k++) {
            up[k] = new int[n];
        }
        Array.Fill(up[0], -1);

        int[] depth = new int[n];
        int[] order = new int[n];
        up[0][0] = 0;
        int count = 1;

        for (int i = 0; i < count; i++) {
            int u = order[i];
            foreach (int v in graph[u]) {
                if (up[0][v] == -1) {
                    up[0][v] = u;
                    depth[v] = depth[u] + 1;
                    order[count++] = v;
                }
            }
        }

        for (int k = 1; k < log; k++) {
            for (int u = 0; u < n; u++) {
                up[k][u] = up[k - 1][up[k - 1][u]];
            }
        }

        int Lca(int a, int b) {
            if (depth[a] < depth[b]) {
                (a, b) = (b, a);
            }
            int diff = depth[a] - depth[b];
            for (int k = 0; k < log; k++) {
                if (((diff >> k) & 1) != 0) {
                    a = up[k][a];
                }
            }
            if (a == b) return a;
            for (int k = log - 1; k >= 0; k--) {
                if (up[k][a] != up[k][b]) {
                    a = up[k][a];
                    b = up[k][b];
                }
            }
            return up[0][a];
        }

        int[] res = new int[query.Length];
        for (int i = 0; i < query.Length; i++) {
            int best = Lca(query[i][0], query[i][1]);
            int cand1 = Lca(query[i][0], query[i][2]);
            int cand2 = Lca(query[i][1], query[i][2]);
            if (depth[cand1] > depth[best]) best = cand1;
            if (depth[cand2] > depth[best]) best = cand2;
            res[i] = best;
        }

        return res;
    }
}
```

```go
func closestNode(n int, edges [][]int, query [][]int) []int {
    graph := make([][]int, n)
    for _, e := range edges {
        graph[e[0]] = append(graph[e[0]], e[1])
        graph[e[1]] = append(graph[e[1]], e[0])
    }

    log := 1
    for (1 << log) <= n {
        log++
    }

    up := make([][]int, log)
    for k := 0; k < log; k++ {
        up[k] = make([]int, n)
    }
    for i := 0; i < n; i++ {
        up[0][i] = -1
    }

    depth := make([]int, n)
    up[0][0] = 0
    order := []int{0}

    for i := 0; i < len(order); i++ {
        u := order[i]
        for _, v := range graph[u] {
            if up[0][v] == -1 {
                up[0][v] = u
                depth[v] = depth[u] + 1
                order = append(order, v)
            }
        }
    }

    for k := 1; k < log; k++ {
        for u := 0; u < n; u++ {
            up[k][u] = up[k-1][up[k-1][u]]
        }
    }

    lca := func(a, b int) int {
        if depth[a] < depth[b] {
            a, b = b, a
        }
        diff := depth[a] - depth[b]
        for k := 0; k < log; k++ {
            if (diff>>k)&1 == 1 {
                a = up[k][a]
            }
        }
        if a == b {
            return a
        }
        for k := log - 1; k >= 0; k-- {
            if up[k][a] != up[k][b] {
                a = up[k][a]
                b = up[k][b]
            }
        }
        return up[0][a]
    }

    res := make([]int, len(query))
    for i, q := range query {
        best := lca(q[0], q[1])
        cand1 := lca(q[0], q[2])
        cand2 := lca(q[1], q[2])
        if depth[cand1] > depth[best] {
            best = cand1
        }
        if depth[cand2] > depth[best] {
            best = cand2
        }
        res[i] = best
    }

    return res
}
```

```kotlin
class Solution {
    fun closestNode(n: Int, edges: Array<IntArray>, query: Array<IntArray>): IntArray {
        val graph = Array(n) { ArrayList<Int>() }
        for (e in edges) {
            graph[e[0]].add(e[1])
            graph[e[1]].add(e[0])
        }

        var log = 1
        while ((1 shl log) <= n) log++

        val up = Array(log) { IntArray(n) }
        up[0].fill(-1)
        val depth = IntArray(n)
        val order = IntArray(n)
        up[0][0] = 0
        var count = 1

        var i = 0
        while (i < count) {
            val u = order[i++]
            for (v in graph[u]) {
                if (up[0][v] == -1) {
                    up[0][v] = u
                    depth[v] = depth[u] + 1
                    order[count++] = v
                }
            }
        }

        for (k in 1 until log) {
            for (u in 0 until n) {
                up[k][u] = up[k - 1][up[k - 1][u]]
            }
        }

        fun lca(u: Int, v: Int): Int {
            var a = u
            var b = v
            if (depth[a] < depth[b]) {
                val tmp = a
                a = b
                b = tmp
            }
            val diff = depth[a] - depth[b]
            for (k in 0 until log) {
                if (((diff shr k) and 1) != 0) {
                    a = up[k][a]
                }
            }
            if (a == b) return a
            for (k in log - 1 downTo 0) {
                if (up[k][a] != up[k][b]) {
                    a = up[k][a]
                    b = up[k][b]
                }
            }
            return up[0][a]
        }

        val res = IntArray(query.size)
        for (qi in query.indices) {
            val q = query[qi]
            var best = lca(q[0], q[1])
            val cand1 = lca(q[0], q[2])
            val cand2 = lca(q[1], q[2])
            if (depth[cand1] > depth[best]) best = cand1
            if (depth[cand2] > depth[best]) best = cand2
            res[qi] = best
        }

        return res
    }
}
```

```swift
class Solution {
    func closestNode(_ n: Int, _ edges: [[Int]], _ query: [[Int]]) -> [Int] {
        var graph = Array(repeating: [Int](), count: n)
        for e in edges {
            graph[e[0]].append(e[1])
            graph[e[1]].append(e[0])
        }

        var log = 1
        while (1 << log) <= n {
            log += 1
        }

        var up = Array(repeating: Array(repeating: 0, count: n), count: log)
        up[0] = Array(repeating: -1, count: n)
        var depth = Array(repeating: 0, count: n)
        up[0][0] = 0
        var order = [0]
        var i = 0

        while i < order.count {
            let u = order[i]
            i += 1
            for v in graph[u] where up[0][v] == -1 {
                up[0][v] = u
                depth[v] = depth[u] + 1
                order.append(v)
            }
        }

        for k in 1..<log {
            for u in 0..<n {
                up[k][u] = up[k - 1][up[k - 1][u]]
            }
        }

        func lca(_ u: Int, _ v: Int) -> Int {
            var a = u
            var b = v
            if depth[a] < depth[b] {
                swap(&a, &b)
            }
            let diff = depth[a] - depth[b]
            for k in 0..<log {
                if ((diff >> k) & 1) != 0 {
                    a = up[k][a]
                }
            }
            if a == b {
                return a
            }
            for k in stride(from: log - 1, through: 0, by: -1) {
                if up[k][a] != up[k][b] {
                    a = up[k][a]
                    b = up[k][b]
                }
            }
            return up[0][a]
        }

        return query.map { q in
            var best = lca(q[0], q[1])
            let cand1 = lca(q[0], q[2])
            let cand2 = lca(q[1], q[2])
            if depth[cand1] > depth[best] { best = cand1 }
            if depth[cand2] > depth[best] { best = cand2 }
            return best
        }
    }
}
```

```rust
impl Solution {
    pub fn closest_node(n: i32, edges: Vec<Vec<i32>>, query: Vec<Vec<i32>>) -> Vec<i32> {
        let n = n as usize;
        let mut graph = vec![vec![]; n];
        for e in edges {
            let (u, v) = (e[0] as usize, e[1] as usize);
            graph[u].push(v);
            graph[v].push(u);
        }

        let mut log = 1usize;
        while (1usize << log) <= n {
            log += 1;
        }

        let mut up = vec![vec![0usize; n]; log];
        up[0] = vec![n; n];
        let mut depth = vec![0usize; n];
        up[0][0] = 0;
        let mut order = vec![0];
        let mut i = 0;

        while i < order.len() {
            let u = order[i];
            i += 1;
            for &v in &graph[u] {
                if up[0][v] == n {
                    up[0][v] = u;
                    depth[v] = depth[u] + 1;
                    order.push(v);
                }
            }
        }

        for k in 1..log {
            for u in 0..n {
                up[k][u] = up[k - 1][up[k - 1][u]];
            }
        }

        let lca = |mut a: usize, mut b: usize| -> usize {
            if depth[a] < depth[b] {
                std::mem::swap(&mut a, &mut b);
            }
            let diff = depth[a] - depth[b];
            for k in 0..log {
                if ((diff >> k) & 1) != 0 {
                    a = up[k][a];
                }
            }
            if a == b {
                return a;
            }
            for k in (0..log).rev() {
                if up[k][a] != up[k][b] {
                    a = up[k][a];
                    b = up[k][b];
                }
            }
            up[0][a]
        };

        query
            .iter()
            .map(|q| {
                let (u, v, w) = (q[0] as usize, q[1] as usize, q[2] as usize);
                let mut best = lca(u, v);
                let cand1 = lca(u, w);
                let cand2 = lca(v, w);
                if depth[cand1] > depth[best] {
                    best = cand1;
                }
                if depth[cand2] > depth[best] {
                    best = cand2;
                }
                best as i32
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
    closestNode(n: number, edges: number[][], query: number[][]): number[] {
        const graph: number[][] = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            graph[u].push(v);
            graph[v].push(u);
        }

        let log = 1;
        while ((1 << log) <= n) log++;

        const up: number[][] = Array.from({ length: log }, () =>
            new Array(n).fill(-1),
        );
        const depth: number[] = new Array(n).fill(0);
        up[0][0] = 0;
        const order: number[] = [0];

        for (let i = 0; i < order.length; i++) {
            const u = order[i];
            for (const v of graph[u]) {
                if (up[0][v] === -1) {
                    up[0][v] = u;
                    depth[v] = depth[u] + 1;
                    order.push(v);
                }
            }
        }

        for (let k = 1; k < log; k++) {
            for (let u = 0; u < n; u++) {
                up[k][u] = up[k - 1][up[k - 1][u]];
            }
        }

        const lca = (a: number, b: number): number => {
            if (depth[a] < depth[b]) [a, b] = [b, a];
            const diff = depth[a] - depth[b];
            for (let k = 0; k < log; k++) {
                if ((diff >> k) & 1) a = up[k][a];
            }
            if (a === b) return a;
            for (let k = log - 1; k >= 0; k--) {
                if (up[k][a] !== up[k][b]) {
                    a = up[k][a];
                    b = up[k][b];
                }
            }
            return up[0][a];
        };

        const res: number[] = [];
        for (const [start, end, node] of query) {
            let best = lca(start, end);
            const cand1 = lca(start, node);
            const cand2 = lca(end, node);
            if (depth[cand1] > depth[best]) best = cand1;
            if (depth[cand2] > depth[best]) best = cand2;
            res.push(best);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + q) \log n)$
- Space complexity: $O(n \log n)$

> Where $n$ is the number of nodes in the tree and $q$ is the number of queries.

---

## Common Pitfalls

### Treating Edges as Directed

Each pair `[u, v]` in `edges` represents an undirected edge in the tree. Adding only `u -> v` causes nodes to become unreachable when rooting at `0` or searching from arbitrary query endpoints.

### Mishandling Single-Node Trees or Equal Endpoints

When `n = 1` (`edges` is empty) or `start == end`, the path consists of a single node. Make sure `log >= 1` when allocating the binary lifting table and that path-marking and LCA logic handle `start == end` and `node` already lying on the path.

### Picking the Shallowest Instead of Deepest Pairwise LCA

Among `lca(start, end)`, `lca(start, node)`, and `lca(end, node)`, the two matching values equal the overall LCA of all three nodes (the shallowest), whereas the unique **deepest** node is the junction on the path from `start` to `end` closest to `node`.
