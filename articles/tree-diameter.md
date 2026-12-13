## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Graph Representation (Adjacency Lists)** - Building an undirected tree from a list of edges
- **Breadth-First Search (BFS) & Depth-First Search (DFS)** - Computing shortest-path distances and subtree heights in acyclic graphs
- **Topological Sorting / Leaf Peeling** - Iteratively pruning degree-1 nodes to locate the center(s) of a tree

---

## 1. Two-Pass Breadth-First Search

### Intuition

A fundamental property of undirected trees is that starting from any arbitrary node and finding the farthest node `u` guarantees that `u` is one endpoint of a longest path (diameter) in the tree. Running a second BFS starting from `u` finds the node farthest from `u`, and that distance is the exact diameter of the tree.

### Algorithm

1. Build an undirected adjacency list `adj` for the `n = edges.length + 1` nodes.
2. Define a helper `bfs(start)` that runs a level-order traversal from `start`, tracking visited nodes, and returns `(farthestNode, maxDist)`.
3. Run `u, _ = bfs(0)` to find one endpoint of a diameter.
4. Run `_, diameter = bfs(u)` to find the longest distance from `u`.
5. Return `diameter`.

::tabs-start

```python
class Solution:
    def treeDiameter(self, edges: List[List[int]]) -> int:
        n = len(edges) + 1
        adj = [[] for _ in range(n)]
        for u, v in edges:
            adj[u].append(v)
            adj[v].append(u)

        def bfs(start: int):
            visited = [False] * n
            visited[start] = True
            queue = deque([(start, 0)])
            farthest_node, max_dist = start, 0

            while queue:
                node, dist = queue.popleft()
                farthest_node, max_dist = node, dist
                for nei in adj[node]:
                    if not visited[nei]:
                        visited[nei] = True
                        queue.append((nei, dist + 1))

            return farthest_node, max_dist

        endpoint, _ = bfs(0)
        _, diameter = bfs(endpoint)
        return diameter
```

```java
class Solution {
    public int treeDiameter(int[][] edges) {
        int n = edges.length + 1;
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            adj.add(new ArrayList<>());
        }
        for (int[] edge : edges) {
            adj.get(edge[0]).add(edge[1]);
            adj.get(edge[1]).add(edge[0]);
        }

        int[] first = bfs(0, n, adj);
        int[] second = bfs(first[0], n, adj);
        return second[1];
    }

    private int[] bfs(int start, int n, List<List<Integer>> adj) {
        boolean[] visited = new boolean[n];
        visited[start] = true;
        Queue<int[]> queue = new ArrayDeque<>();
        queue.offer(new int[]{start, 0});
        int farthestNode = start;
        int maxDist = 0;

        while (!queue.isEmpty()) {
            int[] curr = queue.poll();
            farthestNode = curr[0];
            maxDist = curr[1];
            for (int nei : adj.get(curr[0])) {
                if (!visited[nei]) {
                    visited[nei] = true;
                    queue.offer(new int[]{nei, curr[1] + 1});
                }
            }
        }

        return new int[]{farthestNode, maxDist};
    }
}
```

```cpp
class Solution {
public:
    int treeDiameter(vector<vector<int>>& edges) {
        int n = edges.size() + 1;
        vector<vector<int>> adj(n);
        for (const auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }

        auto bfs = [&](int start) -> pair<int, int> {
            vector<bool> visited(n, false);
            visited[start] = true;
            queue<pair<int, int>> q;
            q.push({start, 0});
            int farthestNode = start;
            int maxDist = 0;

            while (!q.empty()) {
                auto [node, dist] = q.front();
                q.pop();
                farthestNode = node;
                maxDist = dist;
                for (int nei : adj[node]) {
                    if (!visited[nei]) {
                        visited[nei] = true;
                        q.push({nei, dist + 1});
                    }
                }
            }

            return {farthestNode, maxDist};
        };

        auto [endpoint, _] = bfs(0);
        auto [__, diameter] = bfs(endpoint);
        return diameter;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} edges
     * @return {number}
     */
    treeDiameter(edges) {
        const n = edges.length + 1;
        const adj = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const bfs = (start) => {
            const visited = new Array(n).fill(false);
            visited[start] = true;
            const queue = [[start, 0]];
            let head = 0;
            let farthestNode = start;
            let maxDist = 0;

            while (head < queue.length) {
                const [node, dist] = queue[head++];
                farthestNode = node;
                maxDist = dist;
                for (const nei of adj[node]) {
                    if (!visited[nei]) {
                        visited[nei] = true;
                        queue.push([nei, dist + 1]);
                    }
                }
            }

            return [farthestNode, maxDist];
        };

        const [endpoint] = bfs(0);
        const [, diameter] = bfs(endpoint);
        return diameter;
    }
}
```

```csharp
public class Solution {
    public int TreeDiameter(int[][] edges) {
        int n = edges.Length + 1;
        List<int>[] adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }
        foreach (int[] edge in edges) {
            adj[edge[0]].Add(edge[1]);
            adj[edge[1]].Add(edge[0]);
        }

        (int endpoint, _) = Bfs(0, n, adj);
        (_, int diameter) = Bfs(endpoint, n, adj);
        return diameter;
    }

    private (int, int) Bfs(int start, int n, List<int>[] adj) {
        bool[] visited = new bool[n];
        visited[start] = true;
        Queue<(int node, int dist)> queue = new Queue<(int, int)>();
        queue.Enqueue((start, 0));
        int farthestNode = start;
        int maxDist = 0;

        while (queue.Count > 0) {
            var (node, dist) = queue.Dequeue();
            farthestNode = node;
            maxDist = dist;
            foreach (int nei in adj[node]) {
                if (!visited[nei]) {
                    visited[nei] = true;
                    queue.Enqueue((nei, dist + 1));
                }
            }
        }

        return (farthestNode, maxDist);
    }
}
```

```go
func treeDiameter(edges [][]int) int {
    n := len(edges) + 1
    adj := make([][]int, n)
    for _, edge := range edges {
        u, v := edge[0], edge[1]
        adj[u] = append(adj[u], v)
        adj[v] = append(adj[v], u)
    }

    bfs := func(start int) (int, int) {
        visited := make([]bool, n)
        visited[start] = true
        queue := [][2]int{{start, 0}}
        farthestNode, maxDist := start, 0

        for head := 0; head < len(queue); head++ {
            node, dist := queue[head][0], queue[head][1]
            farthestNode, maxDist = node, dist
            for _, nei := range adj[node] {
                if !visited[nei] {
                    visited[nei] = true
                    queue = append(queue, [2]int{nei, dist + 1})
                }
            }
        }

        return farthestNode, maxDist
    }

    endpoint, _ := bfs(0)
    _, diameter := bfs(endpoint)
    return diameter
}
```

```kotlin
class Solution {
    fun treeDiameter(edges: Array<IntArray>): Int {
        val n = edges.size + 1
        val adj = Array(n) { mutableListOf<Int>() }
        for (edge in edges) {
            adj[edge[0]].add(edge[1])
            adj[edge[1]].add(edge[0])
        }

        fun bfs(start: Int): Pair<Int, Int> {
            val visited = BooleanArray(n)
            visited[start] = true
            val queue = ArrayDeque<Pair<Int, Int>>()
            queue.addLast(start to 0)
            var farthestNode = start
            var maxDist = 0

            while (queue.isNotEmpty()) {
                val (node, dist) = queue.removeFirst()
                farthestNode = node
                maxDist = dist
                for (nei in adj[node]) {
                    if (!visited[nei]) {
                        visited[nei] = true
                        queue.addLast(nei to dist + 1)
                    }
                }
            }

            return farthestNode to maxDist
        }

        val (endpoint, _) = bfs(0)
        val (_, diameter) = bfs(endpoint)
        return diameter
    }
}
```

```swift
class Solution {
    func treeDiameter(_ edges: [[Int]]) -> Int {
        let n = edges.count + 1
        var adj = Array(repeating: [Int](), count: n)
        for edge in edges {
            adj[edge[0]].append(edge[1])
            adj[edge[1]].append(edge[0])
        }

        func bfs(_ start: Int) -> (Int, Int) {
            var visited = Array(repeating: false, count: n)
            visited[start] = true
            var queue = [(start, 0)]
            var head = 0
            var farthestNode = start
            var maxDist = 0

            while head < queue.count {
                let (node, dist) = queue[head]
                head += 1
                farthestNode = node
                maxDist = dist
                for nei in adj[node] {
                    if !visited[nei] {
                        visited[nei] = true
                        queue.append((nei, dist + 1))
                    }
                }
            }

            return (farthestNode, maxDist)
        }

        let (endpoint, _) = bfs(0)
        let (_, diameter) = bfs(endpoint)
        return diameter
    }
}
```

```rust
use std::collections::VecDeque;

impl Solution {
    pub fn tree_diameter(edges: Vec<Vec<i32>>) -> i32 {
        let n = edges.len() + 1;
        let mut adj = vec![vec![]; n];
        for edge in &edges {
            let u = edge[0] as usize;
            let v = edge[1] as usize;
            adj[u].push(v);
            adj[v].push(u);
        }

        let bfs = |start: usize| -> (usize, i32) {
            let mut visited = vec![false; n];
            visited[start] = true;
            let mut queue = VecDeque::new();
            queue.push_back((start, 0));
            let mut farthest_node = start;
            let mut max_dist = 0;

            while let Some((node, dist)) = queue.pop_front() {
                farthest_node = node;
                max_dist = dist;
                for &nei in &adj[node] {
                    if !visited[nei] {
                        visited[nei] = true;
                        queue.push_back((nei, dist + 1));
                    }
                }
            }

            (farthest_node, max_dist)
        };

        let (endpoint, _) = bfs(0);
        let (_, diameter) = bfs(endpoint);
        diameter
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} edges
     * @return {number}
     */
    treeDiameter(edges: number[][]): number {
        const n = edges.length + 1;
        const adj: number[][] = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const bfs = (start: number): [number, number] => {
            const visited = new Array<boolean>(n).fill(false);
            visited[start] = true;
            const queue: [number, number][] = [[start, 0]];
            let head = 0;
            let farthestNode = start;
            let maxDist = 0;

            while (head < queue.length) {
                const [node, dist] = queue[head++];
                farthestNode = node;
                maxDist = dist;
                for (const nei of adj[node]) {
                    if (!visited[nei]) {
                        visited[nei] = true;
                        queue.push([nei, dist + 1]);
                    }
                }
            }

            return [farthestNode, maxDist];
        };

        const [endpoint] = bfs(0);
        const [, diameter] = bfs(endpoint);
        return diameter;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree ($n = \text{edges.length} + 1$). Each BFS visits every node and edge once.

---

## 2. Depth-First Search

### Intuition

Root the tree arbitrarily at node `0`. Every simple path in the tree has a unique highest node (lowest common ancestor of its two endpoints). For any node `u`, the longest path whose highest node is `u` combines the two deepest downward branches entering distinct child subtrees of `u`. Using a single post-order DFS, each node computes its two largest child branch depths (`max1` and `max2`), updates the global `diameter` with `max1 + max2`, and returns `max1` to its parent.

### Algorithm

1. Build an undirected adjacency list `adj` for the `n = edges.length + 1` nodes and initialize `diameter = 0`.
2. Define `dfs(curr, parent)` to return the maximum edge distance from `curr` down to any node in its subtree:
   - Initialize `max1 = 0` and `max2 = 0` for the two longest child branch lengths.
   - For each neighbor `nei` of `curr` with `nei != parent`:
     - Compute `depth = 1 + dfs(nei, curr)`.
     - Update `max1` and `max2` so they hold the top two depths seen so far.
   - Update `diameter = max(diameter, max1 + max2)`.
   - Return `max1`.
3. Call `dfs(0, -1)` and return `diameter`.

::tabs-start

```python
class Solution:
    def treeDiameter(self, edges: List[List[int]]) -> int:
        n = len(edges) + 1
        adj = [[] for _ in range(n)]
        for u, v in edges:
            adj[u].append(v)
            adj[v].append(u)

        diameter = 0

        def dfs(curr: int, parent: int) -> int:
            nonlocal diameter
            max1 = max2 = 0
            for nei in adj[curr]:
                if nei == parent:
                    continue
                depth = 1 + dfs(nei, curr)
                if depth > max1:
                    max1, max2 = depth, max1
                elif depth > max2:
                    max2 = depth
            diameter = max(diameter, max1 + max2)
            return max1

        dfs(0, -1)
        return diameter
```

```java
class Solution {
    public int treeDiameter(int[][] edges) {
        int n = edges.length + 1;
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            adj.add(new ArrayList<>());
        }
        for (int[] edge : edges) {
            adj.get(edge[0]).add(edge[1]);
            adj.get(edge[1]).add(edge[0]);
        }

        int[] diameter = new int[1];
        dfs(0, -1, adj, diameter);
        return diameter[0];
    }

    private int dfs(int curr, int parent, List<List<Integer>> adj, int[] diameter) {
        int max1 = 0, max2 = 0;
        for (int nei : adj.get(curr)) {
            if (nei == parent) continue;
            int depth = 1 + dfs(nei, curr, adj, diameter);
            if (depth > max1) {
                max2 = max1;
                max1 = depth;
            } else if (depth > max2) {
                max2 = depth;
            }
        }
        diameter[0] = Math.max(diameter[0], max1 + max2);
        return max1;
    }
}
```

```cpp
class Solution {
public:
    int treeDiameter(vector<vector<int>>& edges) {
        int n = edges.size() + 1;
        vector<vector<int>> adj(n);
        for (const auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }

        int diameter = 0;
        function<int(int, int)> dfs = [&](int curr, int parent) -> int {
            int max1 = 0, max2 = 0;
            for (int nei : adj[curr]) {
                if (nei == parent) continue;
                int depth = 1 + dfs(nei, curr);
                if (depth > max1) {
                    max2 = max1;
                    max1 = depth;
                } else if (depth > max2) {
                    max2 = depth;
                }
            }
            diameter = max(diameter, max1 + max2);
            return max1;
        };

        dfs(0, -1);
        return diameter;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} edges
     * @return {number}
     */
    treeDiameter(edges) {
        const n = edges.length + 1;
        const adj = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        let diameter = 0;

        const dfs = (curr, parent) => {
            let max1 = 0;
            let max2 = 0;
            for (const nei of adj[curr]) {
                if (nei === parent) continue;
                const depth = 1 + dfs(nei, curr);
                if (depth > max1) {
                    max2 = max1;
                    max1 = depth;
                } else if (depth > max2) {
                    max2 = depth;
                }
            }
            diameter = Math.max(diameter, max1 + max2);
            return max1;
        };

        dfs(0, -1);
        return diameter;
    }
}
```

```csharp
public class Solution {
    public int TreeDiameter(int[][] edges) {
        int n = edges.Length + 1;
        List<int>[] adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }
        foreach (int[] edge in edges) {
            adj[edge[0]].Add(edge[1]);
            adj[edge[1]].Add(edge[0]);
        }

        int diameter = 0;
        Dfs(0, -1, adj, ref diameter);
        return diameter;
    }

    private int Dfs(int curr, int parent, List<int>[] adj, ref int diameter) {
        int max1 = 0, max2 = 0;
        foreach (int nei in adj[curr]) {
            if (nei == parent) continue;
            int depth = 1 + Dfs(nei, curr, adj, ref diameter);
            if (depth > max1) {
                max2 = max1;
                max1 = depth;
            } else if (depth > max2) {
                max2 = depth;
            }
        }
        diameter = Math.Max(diameter, max1 + max2);
        return max1;
    }
}
```

```go
func treeDiameter(edges [][]int) int {
    n := len(edges) + 1
    adj := make([][]int, n)
    for _, edge := range edges {
        u, v := edge[0], edge[1]
        adj[u] = append(adj[u], v)
        adj[v] = append(adj[v], u)
    }

    diameter := 0
    var dfs func(curr, parent int) int
    dfs = func(curr, parent int) int {
        max1, max2 := 0, 0
        for _, nei := range adj[curr] {
            if nei == parent {
                continue
            }
            depth := 1 + dfs(nei, curr)
            if depth > max1 {
                max2 = max1
                max1 = depth
            } else if depth > max2 {
                max2 = depth
            }
        }
        if max1+max2 > diameter {
            diameter = max1 + max2
        }
        return max1
    }

    dfs(0, -1)
    return diameter
}
```

```kotlin
class Solution {
    fun treeDiameter(edges: Array<IntArray>): Int {
        val n = edges.size + 1
        val adj = Array(n) { mutableListOf<Int>() }
        for (edge in edges) {
            adj[edge[0]].add(edge[1])
            adj[edge[1]].add(edge[0])
        }

        var diameter = 0

        fun dfs(curr: Int, parent: Int): Int {
            var max1 = 0
            var max2 = 0
            for (nei in adj[curr]) {
                if (nei == parent) continue
                val depth = 1 + dfs(nei, curr)
                if (depth > max1) {
                    max2 = max1
                    max1 = depth
                } else if (depth > max2) {
                    max2 = depth
                }
            }
            diameter = maxOf(diameter, max1 + max2)
            return max1
        }

        dfs(0, -1)
        return diameter
    }
}
```

```swift
class Solution {
    func treeDiameter(_ edges: [[Int]]) -> Int {
        let n = edges.count + 1
        var adj = Array(repeating: [Int](), count: n)
        for edge in edges {
            adj[edge[0]].append(edge[1])
            adj[edge[1]].append(edge[0])
        }

        var diameter = 0

        func dfs(_ curr: Int, _ parent: Int) -> Int {
            var max1 = 0
            var max2 = 0
            for nei in adj[curr] {
                if nei == parent { continue }
                let depth = 1 + dfs(nei, curr)
                if depth > max1 {
                    max2 = max1
                    max1 = depth
                } else if depth > max2 {
                    max2 = depth
                }
            }
            diameter = max(diameter, max1 + max2)
            return max1
        }

        _ = dfs(0, -1)
        return diameter
    }
}
```

```rust
impl Solution {
    pub fn tree_diameter(edges: Vec<Vec<i32>>) -> i32 {
        let n = edges.len() + 1;
        let mut adj = vec![vec![]; n];
        for edge in &edges {
            let u = edge[0] as usize;
            let v = edge[1] as usize;
            adj[u].push(v);
            adj[v].push(u);
        }

        let mut diameter = 0;
        Self::dfs(0, usize::MAX, &adj, &mut diameter);
        diameter
    }

    fn dfs(curr: usize, parent: usize, adj: &[Vec<usize>], diameter: &mut i32) -> i32 {
        let mut max1 = 0;
        let mut max2 = 0;
        for &nei in &adj[curr] {
            if nei == parent {
                continue;
            }
            let depth = 1 + Self::dfs(nei, curr, adj, diameter);
            if depth > max1 {
                max2 = max1;
                max1 = depth;
            } else if depth > max2 {
                max2 = depth;
            }
        }
        *diameter = (*diameter).max(max1 + max2);
        max1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} edges
     * @return {number}
     */
    treeDiameter(edges: number[][]): number {
        const n = edges.length + 1;
        const adj: number[][] = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        let diameter = 0;

        const dfs = (curr: number, parent: number): number => {
            let max1 = 0;
            let max2 = 0;
            for (const nei of adj[curr]) {
                if (nei === parent) continue;
                const depth = 1 + dfs(nei, curr);
                if (depth > max1) {
                    max2 = max1;
                    max1 = depth;
                } else if (depth > max2) {
                    max2 = depth;
                }
            }
            diameter = Math.max(diameter, max1 + max2);
            return max1;
        };

        dfs(0, -1);
        return diameter;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree ($n = \text{edges.length} + 1$). Both the adjacency list and the recursion stack use up to $O(n)$ space.

---

## 3. Topological Sort (Leaf Peeling)

### Intuition

Every tree has either `1` or `2` center nodes (centroids) that lie in the middle of every longest path. If we repeatedly strip off all current leaf nodes (nodes with degree `1`) layer by layer like peeling an onion, each peeled layer trims `2` edges off the diameter (one from each end of the longest path). When at most `2` nodes remain:

- If `1` node remains, the diameter is `2 * layers`.
- If `2` nodes remain (connected by one final edge), the diameter is `2 * layers + 1`.

### Algorithm

1. Build an adjacency list `adj` and a `degree` array for all `n = edges.length + 1` nodes.
2. Initialize `leaves` with all nodes having `degree[v] == 1`, `remaining = n`, and `layers = 0`.
3. While `remaining > 2`:
   - Subtract `leaves.length` from `remaining`.
   - Create `nextLeaves`. For each `leaf` in `leaves`, decrement the degree of each of its neighbors; if a neighbor's degree becomes `1`, add it to `nextLeaves`.
   - Increment `layers` and set `leaves = nextLeaves`.
4. Return `layers * 2` if `remaining == 1`, otherwise `layers * 2 + 1`.

::tabs-start

```python
class Solution:
    def treeDiameter(self, edges: List[List[int]]) -> int:
        n = len(edges) + 1
        adj = [[] for _ in range(n)]
        degree = [0] * n
        for u, v in edges:
            adj[u].append(v)
            adj[v].append(u)
            degree[u] += 1
            degree[v] += 1

        leaves = [v for v in range(n) if degree[v] == 1]
        remaining = n
        layers = 0

        while remaining > 2:
            remaining -= len(leaves)
            next_leaves = []
            for leaf in leaves:
                for nei in adj[leaf]:
                    degree[nei] -= 1
                    if degree[nei] == 1:
                        next_leaves.append(nei)
            layers += 1
            leaves = next_leaves

        return layers * 2 if remaining == 1 else layers * 2 + 1
```

```java
class Solution {
    public int treeDiameter(int[][] edges) {
        int n = edges.length + 1;
        List<List<Integer>> adj = new ArrayList<>();
        int[] degree = new int[n];
        for (int i = 0; i < n; i++) {
            adj.add(new ArrayList<>());
        }
        for (int[] edge : edges) {
            adj.get(edge[0]).add(edge[1]);
            adj.get(edge[1]).add(edge[0]);
            degree[edge[0]]++;
            degree[edge[1]]++;
        }

        List<Integer> leaves = new ArrayList<>();
        for (int v = 0; v < n; v++) {
            if (degree[v] == 1) leaves.add(v);
        }

        int remaining = n;
        int layers = 0;
        while (remaining > 2) {
            remaining -= leaves.size();
            List<Integer> nextLeaves = new ArrayList<>();
            for (int leaf : leaves) {
                for (int nei : adj.get(leaf)) {
                    if (--degree[nei] == 1) {
                        nextLeaves.add(nei);
                    }
                }
            }
            layers++;
            leaves = nextLeaves;
        }

        return remaining == 1 ? layers * 2 : layers * 2 + 1;
    }
}
```

```cpp
class Solution {
public:
    int treeDiameter(vector<vector<int>>& edges) {
        int n = edges.size() + 1;
        vector<vector<int>> adj(n);
        vector<int> degree(n, 0);
        for (const auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
            degree[edge[0]]++;
            degree[edge[1]]++;
        }

        vector<int> leaves;
        for (int v = 0; v < n; v++) {
            if (degree[v] == 1) leaves.push_back(v);
        }

        int remaining = n;
        int layers = 0;
        while (remaining > 2) {
            remaining -= leaves.size();
            vector<int> nextLeaves;
            for (int leaf : leaves) {
                for (int nei : adj[leaf]) {
                    if (--degree[nei] == 1) {
                        nextLeaves.push_back(nei);
                    }
                }
            }
            layers++;
            leaves = move(nextLeaves);
        }

        return remaining == 1 ? layers * 2 : layers * 2 + 1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} edges
     * @return {number}
     */
    treeDiameter(edges) {
        const n = edges.length + 1;
        const adj = Array.from({ length: n }, () => []);
        const degree = new Array(n).fill(0);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
            degree[u]++;
            degree[v]++;
        }

        let leaves = [];
        for (let v = 0; v < n; v++) {
            if (degree[v] === 1) leaves.push(v);
        }

        let remaining = n;
        let layers = 0;
        while (remaining > 2) {
            remaining -= leaves.length;
            const nextLeaves = [];
            for (const leaf of leaves) {
                for (const nei of adj[leaf]) {
                    if (--degree[nei] === 1) {
                        nextLeaves.push(nei);
                    }
                }
            }
            layers++;
            leaves = nextLeaves;
        }

        return remaining === 1 ? layers * 2 : layers * 2 + 1;
    }
}
```

```csharp
public class Solution {
    public int TreeDiameter(int[][] edges) {
        int n = edges.Length + 1;
        List<int>[] adj = new List<int>[n];
        int[] degree = new int[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }
        foreach (int[] edge in edges) {
            adj[edge[0]].Add(edge[1]);
            adj[edge[1]].Add(edge[0]);
            degree[edge[0]]++;
            degree[edge[1]]++;
        }

        List<int> leaves = new List<int>();
        for (int v = 0; v < n; v++) {
            if (degree[v] == 1) leaves.Add(v);
        }

        int remaining = n;
        int layers = 0;
        while (remaining > 2) {
            remaining -= leaves.Count;
            List<int> nextLeaves = new List<int>();
            foreach (int leaf in leaves) {
                foreach (int nei in adj[leaf]) {
                    if (--degree[nei] == 1) {
                        nextLeaves.Add(nei);
                    }
                }
            }
            layers++;
            leaves = nextLeaves;
        }

        return remaining == 1 ? layers * 2 : layers * 2 + 1;
    }
}
```

```go
func treeDiameter(edges [][]int) int {
    n := len(edges) + 1
    adj := make([][]int, n)
    degree := make([]int, n)
    for _, edge := range edges {
        u, v := edge[0], edge[1]
        adj[u] = append(adj[u], v)
        adj[v] = append(adj[v], u)
        degree[u]++
        degree[v]++
    }

    leaves := []int{}
    for v := 0; v < n; v++ {
        if degree[v] == 1 {
            leaves = append(leaves, v)
        }
    }

    remaining := n
    layers := 0
    for remaining > 2 {
        remaining -= len(leaves)
        nextLeaves := []int{}
        for _, leaf := range leaves {
            for _, nei := range adj[leaf] {
                degree[nei]--
                if degree[nei] == 1 {
                    nextLeaves = append(nextLeaves, nei)
                }
            }
        }
        layers++
        leaves = nextLeaves
    }

    if remaining == 1 {
        return layers * 2
    }
    return layers*2 + 1
}
```

```kotlin
class Solution {
    fun treeDiameter(edges: Array<IntArray>): Int {
        val n = edges.size + 1
        val adj = Array(n) { mutableListOf<Int>() }
        val degree = IntArray(n)
        for (edge in edges) {
            adj[edge[0]].add(edge[1])
            adj[edge[1]].add(edge[0])
            degree[edge[0]]++
            degree[edge[1]]++
        }

        var leaves = mutableListOf<Int>()
        for (v in 0 until n) {
            if (degree[v] == 1) leaves.add(v)
        }

        var remaining = n
        var layers = 0
        while (remaining > 2) {
            remaining -= leaves.size
            val nextLeaves = mutableListOf<Int>()
            for (leaf in leaves) {
                for (nei in adj[leaf]) {
                    if (--degree[nei] == 1) {
                        nextLeaves.add(nei)
                    }
                }
            }
            layers++
            leaves = nextLeaves
        }

        return if (remaining == 1) layers * 2 else layers * 2 + 1
    }
}
```

```swift
class Solution {
    func treeDiameter(_ edges: [[Int]]) -> Int {
        let n = edges.count + 1
        var adj = Array(repeating: [Int](), count: n)
        var degree = Array(repeating: 0, count: n)
        for edge in edges {
            adj[edge[0]].append(edge[1])
            adj[edge[1]].append(edge[0])
            degree[edge[0]] += 1
            degree[edge[1]] += 1
        }

        var leaves = [Int]()
        for v in 0..<n {
            if degree[v] == 1 {
                leaves.append(v)
            }
        }

        var remaining = n
        var layers = 0
        while remaining > 2 {
            remaining -= leaves.count
            var nextLeaves = [Int]()
            for leaf in leaves {
                for nei in adj[leaf] {
                    degree[nei] -= 1
                    if degree[nei] == 1 {
                        nextLeaves.append(nei)
                    }
                }
            }
            layers += 1
            leaves = nextLeaves
        }

        return remaining == 1 ? layers * 2 : layers * 2 + 1
    }
}
```

```rust
impl Solution {
    pub fn tree_diameter(edges: Vec<Vec<i32>>) -> i32 {
        let n = edges.len() + 1;
        let mut adj = vec![vec![]; n];
        let mut degree = vec![0usize; n];
        for edge in &edges {
            let u = edge[0] as usize;
            let v = edge[1] as usize;
            adj[u].push(v);
            adj[v].push(u);
            degree[u] += 1;
            degree[v] += 1;
        }

        let mut leaves: Vec<usize> = (0..n).filter(|&v| degree[v] == 1).collect();
        let mut remaining = n;
        let mut layers = 0;

        while remaining > 2 {
            remaining -= leaves.len();
            let mut next_leaves = Vec::new();
            for &leaf in &leaves {
                for &nei in &adj[leaf] {
                    degree[nei] -= 1;
                    if degree[nei] == 1 {
                        next_leaves.push(nei);
                    }
                }
            }
            layers += 1;
            leaves = next_leaves;
        }

        if remaining == 1 {
            layers * 2
        } else {
            layers * 2 + 1
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} edges
     * @return {number}
     */
    treeDiameter(edges: number[][]): number {
        const n = edges.length + 1;
        const adj: number[][] = Array.from({ length: n }, () => []);
        const degree = new Array<number>(n).fill(0);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
            degree[u]++;
            degree[v]++;
        }

        let leaves: number[] = [];
        for (let v = 0; v < n; v++) {
            if (degree[v] === 1) leaves.push(v);
        }

        let remaining = n;
        let layers = 0;
        while (remaining > 2) {
            remaining -= leaves.length;
            const nextLeaves: number[] = [];
            for (const leaf of leaves) {
                for (const nei of adj[leaf]) {
                    if (--degree[nei] === 1) {
                        nextLeaves.push(nei);
                    }
                }
            }
            layers++;
            leaves = nextLeaves;
        }

        return remaining === 1 ? layers * 2 : layers * 2 + 1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree ($n = \text{edges.length} + 1$). Each node is peeled at most once and each edge is examined a constant number of times.

---

## Common Pitfalls

### Counting Nodes Instead of Edges

The diameter is defined as the number of **edges** along the longest path, not the number of nodes. For an empty `edges` array (`n = 1` node), the diameter is `0`, not `1`.

### Assuming the Longest Path Passes Through Node `0`

In a general tree, the diameter often passes through an internal node deep inside a subtree rather than the arbitrarily chosen root `0`. When using DFS, you must evaluate `max1 + max2` at every node (not just the root) and track the global maximum across the entire tree.
