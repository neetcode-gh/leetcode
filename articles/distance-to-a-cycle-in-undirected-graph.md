## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Graph Representation** - Building and traversing undirected adjacency lists
- **Breadth First Search (BFS)** - Multi-source BFS for computing shortest distances from a set of source nodes
- **Cycle Detection & Topological Sort** - Finding cycles with DFS or iteratively peeling degree-1 leaves (Kahn's algorithm)

---

## 1. Iterative DFS + Multi-Source BFS

### Intuition

Because the graph is connected and has $n$ nodes and $n$ edges, it contains exactly one cycle with trees branching off from nodes on that cycle. If we identify all nodes belonging to the cycle first, we can find every other node's distance to the cycle in one pass using a multi-source BFS starting from all cycle nodes simultaneously.

To find the cycle without risking recursion stack overflow on graphs of up to $10^5$ nodes, we run an iterative DFS from node `0` while tracking each node's DFS parent. In an undirected graph, DFS trees contain only tree edges and back edges, so the first already-visited neighbor `v` (other than `parent[u]`) is guaranteed to be an ancestor of `u` on the current stack. Walking backward from `u` to `v` via `parent` pointers marks every node on the unique cycle.

### Algorithm

1. Build an undirected adjacency list `adj` from `edges`.
2. Initialize `visited` and `onCycle` arrays of size `n`, a `parent` array filled with `-1`, and an explicit stack storing `(node, nextNeighborIndex)` starting with `(0, 0)` and `visited[0] = true`.
3. Run iterative DFS:
   - Peek the top `(u, idx)` of the stack. If all neighbors of `u` have been checked, pop it.
   - Otherwise, advance `idx` and inspect `v = adj[u][idx]`. Skip `v` if `v == parent[u]`.
   - If `visited[v]` is `true`, trace `curr = u` backward through `parent[curr]` until reaching `v`, marking each node (including `v`) in `onCycle`, then stop the DFS.
   - Otherwise, mark `visited[v] = true`, set `parent[v] = u`, and push `(v, 0)`.
4. Initialize `distance` with `-1` and enqueue every node `i` where `onCycle[i]` is `true`, setting `distance[i] = 0`.
5. Run multi-source BFS: for each popped node `u` and unvisited neighbor `v` (`distance[v] == -1`), set `distance[v] = distance[u] + 1` and enqueue `v`.
6. Return `distance`.

::tabs-start

```python
class Solution:
    def distanceToCycle(self, n: int, edges: List[List[int]]) -> List[int]:
        adj = [[] for _ in range(n)]
        for a, b in edges:
            adj[a].append(b)
            adj[b].append(a)

        visited = [False] * n
        parent = [-1] * n
        on_cycle = [False] * n

        visited[0] = True
        stack = [[0, 0]]
        while stack:
            u, idx = stack[-1]
            if idx == len(adj[u]):
                stack.pop()
                continue
            stack[-1][1] += 1
            v = adj[u][idx]
            if v == parent[u]:
                continue
            if visited[v]:
                curr = u
                while curr != v:
                    on_cycle[curr] = True
                    curr = parent[curr]
                on_cycle[v] = True
                break
            visited[v] = True
            parent[v] = u
            stack.append([v, 0])

        distance = [-1] * n
        queue = deque()
        for i in range(n):
            if on_cycle[i]:
                distance[i] = 0
                queue.append(i)

        while queue:
            u = queue.popleft()
            for v in adj[u]:
                if distance[v] == -1:
                    distance[v] = distance[u] + 1
                    queue.append(v)

        return distance
```

```java
class Solution {
    public int[] distanceToCycle(int n, int[][] edges) {
        List<Integer>[] adj = new ArrayList[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
        }
        for (int[] e : edges) {
            adj[e[0]].add(e[1]);
            adj[e[1]].add(e[0]);
        }

        boolean[] visited = new boolean[n];
        boolean[] onCycle = new boolean[n];
        int[] parent = new int[n];
        Arrays.fill(parent, -1);

        int[] stackNode = new int[n];
        int[] stackIdx = new int[n];
        int top = 0;
        visited[0] = true;
        stackNode[0] = 0;
        stackIdx[0] = 0;

        while (top >= 0) {
            int u = stackNode[top];
            int idx = stackIdx[top];
            if (idx == adj[u].size()) {
                top--;
                continue;
            }
            stackIdx[top]++;
            int v = adj[u].get(idx);
            if (v == parent[u]) {
                continue;
            }
            if (visited[v]) {
                int curr = u;
                while (curr != v) {
                    onCycle[curr] = true;
                    curr = parent[curr];
                }
                onCycle[v] = true;
                break;
            }
            visited[v] = true;
            parent[v] = u;
            top++;
            stackNode[top] = v;
            stackIdx[top] = 0;
        }

        int[] distance = new int[n];
        Arrays.fill(distance, -1);
        ArrayDeque<Integer> queue = new ArrayDeque<>();
        for (int i = 0; i < n; i++) {
            if (onCycle[i]) {
                distance[i] = 0;
                queue.add(i);
            }
        }

        while (!queue.isEmpty()) {
            int u = queue.poll();
            for (int v : adj[u]) {
                if (distance[v] == -1) {
                    distance[v] = distance[u] + 1;
                    queue.add(v);
                }
            }
        }

        return distance;
    }
}
```

```cpp
class Solution {
public:
    vector<int> distanceToCycle(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        for (const auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        vector<bool> visited(n, false), onCycle(n, false);
        vector<int> parent(n, -1);
        vector<pair<int, int>> st;
        visited[0] = true;
        st.push_back({0, 0});

        while (!st.empty()) {
            auto& [u, idx] = st.back();
            if (idx == (int)adj[u].size()) {
                st.pop_back();
                continue;
            }
            int v = adj[u][idx++];
            if (v == parent[u]) {
                continue;
            }
            if (visited[v]) {
                int curr = u;
                while (curr != v) {
                    onCycle[curr] = true;
                    curr = parent[curr];
                }
                onCycle[v] = true;
                break;
            }
            visited[v] = true;
            parent[v] = u;
            st.push_back({v, 0});
        }

        vector<int> distance(n, -1);
        queue<int> q;
        for (int i = 0; i < n; i++) {
            if (onCycle[i]) {
                distance[i] = 0;
                q.push(i);
            }
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (distance[v] == -1) {
                    distance[v] = distance[u] + 1;
                    q.push(v);
                }
            }
        }

        return distance;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @return {number[]}
     */
    distanceToCycle(n, edges) {
        const adj = Array.from({ length: n }, () => []);
        for (const [a, b] of edges) {
            adj[a].push(b);
            adj[b].push(a);
        }

        const visited = new Array(n).fill(false);
        const onCycle = new Array(n).fill(false);
        const parent = new Array(n).fill(-1);

        visited[0] = true;
        const stackNode = [0];
        const stackIdx = [0];

        while (stackNode.length > 0) {
            const top = stackNode.length - 1;
            const u = stackNode[top];
            const idx = stackIdx[top];
            if (idx === adj[u].length) {
                stackNode.pop();
                stackIdx.pop();
                continue;
            }
            stackIdx[top]++;
            const v = adj[u][idx];
            if (v === parent[u]) {
                continue;
            }
            if (visited[v]) {
                let curr = u;
                while (curr !== v) {
                    onCycle[curr] = true;
                    curr = parent[curr];
                }
                onCycle[v] = true;
                break;
            }
            visited[v] = true;
            parent[v] = u;
            stackNode.push(v);
            stackIdx.push(0);
        }

        const distance = new Array(n).fill(-1);
        const queue = [];
        for (let i = 0; i < n; i++) {
            if (onCycle[i]) {
                distance[i] = 0;
                queue.push(i);
            }
        }

        for (let head = 0; head < queue.length; head++) {
            const u = queue[head];
            for (const v of adj[u]) {
                if (distance[v] === -1) {
                    distance[v] = distance[u] + 1;
                    queue.push(v);
                }
            }
        }

        return distance;
    }
}
```

```csharp
public class Solution {
    public int[] DistanceToCycle(int n, int[][] edges) {
        var adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }
        foreach (var e in edges) {
            adj[e[0]].Add(e[1]);
            adj[e[1]].Add(e[0]);
        }

        bool[] visited = new bool[n];
        bool[] onCycle = new bool[n];
        int[] parent = new int[n];
        Array.Fill(parent, -1);

        int[] stackNode = new int[n];
        int[] stackIdx = new int[n];
        int top = 0;
        visited[0] = true;
        stackNode[0] = 0;
        stackIdx[0] = 0;

        while (top >= 0) {
            int u = stackNode[top];
            int idx = stackIdx[top];
            if (idx == adj[u].Count) {
                top--;
                continue;
            }
            stackIdx[top]++;
            int v = adj[u][idx];
            if (v == parent[u]) {
                continue;
            }
            if (visited[v]) {
                int curr = u;
                while (curr != v) {
                    onCycle[curr] = true;
                    curr = parent[curr];
                }
                onCycle[v] = true;
                break;
            }
            visited[v] = true;
            parent[v] = u;
            top++;
            stackNode[top] = v;
            stackIdx[top] = 0;
        }

        int[] distance = new int[n];
        Array.Fill(distance, -1);
        var queue = new Queue<int>();
        for (int i = 0; i < n; i++) {
            if (onCycle[i]) {
                distance[i] = 0;
                queue.Enqueue(i);
            }
        }

        while (queue.Count > 0) {
            int u = queue.Dequeue();
            foreach (int v in adj[u]) {
                if (distance[v] == -1) {
                    distance[v] = distance[u] + 1;
                    queue.Enqueue(v);
                }
            }
        }

        return distance;
    }
}
```

```go
func distanceToCycle(n int, edges [][]int) []int {
    adj := make([][]int, n)
    for _, e := range edges {
        adj[e[0]] = append(adj[e[0]], e[1])
        adj[e[1]] = append(adj[e[1]], e[0])
    }

    visited := make([]bool, n)
    onCycle := make([]bool, n)
    parent := make([]int, n)
    for i := range parent {
        parent[i] = -1
    }

    visited[0] = true
    stackNode := []int{0}
    stackIdx := []int{0}

    for len(stackNode) > 0 {
        top := len(stackNode) - 1
        u := stackNode[top]
        idx := stackIdx[top]
        if idx == len(adj[u]) {
            stackNode = stackNode[:top]
            stackIdx = stackIdx[:top]
            continue
        }
        stackIdx[top]++
        v := adj[u][idx]
        if v == parent[u] {
            continue
        }
        if visited[v] {
            curr := u
            for curr != v {
                onCycle[curr] = true
                curr = parent[curr]
            }
            onCycle[v] = true
            break
        }
        visited[v] = true
        parent[v] = u
        stackNode = append(stackNode, v)
        stackIdx = append(stackIdx, 0)
    }

    distance := make([]int, n)
    queue := make([]int, 0, n)
    for i := 0; i < n; i++ {
        if onCycle[i] {
            distance[i] = 0
            queue = append(queue, i)
        } else {
            distance[i] = -1
        }
    }

    for head := 0; head < len(queue); head++ {
        u := queue[head]
        for _, v := range adj[u] {
            if distance[v] == -1 {
                distance[v] = distance[u] + 1
                queue = append(queue, v)
            }
        }
    }

    return distance
}
```

```kotlin
class Solution {
    fun distanceToCycle(n: Int, edges: Array<IntArray>): IntArray {
        val adj = Array(n) { mutableListOf<Int>() }
        for (e in edges) {
            adj[e[0]].add(e[1])
            adj[e[1]].add(e[0])
        }

        val visited = BooleanArray(n)
        val onCycle = BooleanArray(n)
        val parent = IntArray(n) { -1 }

        val stackNode = IntArray(n)
        val stackIdx = IntArray(n)
        var top = 0
        visited[0] = true
        stackNode[0] = 0
        stackIdx[0] = 0

        while (top >= 0) {
            val u = stackNode[top]
            val idx = stackIdx[top]
            if (idx == adj[u].size) {
                top--
                continue
            }
            stackIdx[top]++
            val v = adj[u][idx]
            if (v == parent[u]) {
                continue
            }
            if (visited[v]) {
                var curr = u
                while (curr != v) {
                    onCycle[curr] = true
                    curr = parent[curr]
                }
                onCycle[v] = true
                break
            }
            visited[v] = true
            parent[v] = u
            top++
            stackNode[top] = v
            stackIdx[top] = 0
        }

        val distance = IntArray(n) { -1 }
        val queue = ArrayDeque<Int>()
        for (i in 0 until n) {
            if (onCycle[i]) {
                distance[i] = 0
                queue.add(i)
            }
        }

        while (queue.isNotEmpty()) {
            val u = queue.removeFirst()
            for (v in adj[u]) {
                if (distance[v] == -1) {
                    distance[v] = distance[u] + 1
                    queue.add(v)
                }
            }
        }

        return distance
    }
}
```

```swift
class Solution {
    func distanceToCycle(_ n: Int, _ edges: [[Int]]) -> [Int] {
        var adj = Array(repeating: [Int](), count: n)
        for e in edges {
            adj[e[0]].append(e[1])
            adj[e[1]].append(e[0])
        }

        var visited = Array(repeating: false, count: n)
        var onCycle = Array(repeating: false, count: n)
        var parent = Array(repeating: -1, count: n)

        visited[0] = true
        var stackNode = [0]
        var stackIdx = [0]

        while !stackNode.isEmpty {
            let top = stackNode.count - 1
            let u = stackNode[top]
            let idx = stackIdx[top]
            if idx == adj[u].count {
                stackNode.removeLast()
                stackIdx.removeLast()
                continue
            }
            stackIdx[top] += 1
            let v = adj[u][idx]
            if v == parent[u] {
                continue
            }
            if visited[v] {
                var curr = u
                while curr != v {
                    onCycle[curr] = true
                    curr = parent[curr]
                }
                onCycle[v] = true
                break
            }
            visited[v] = true
            parent[v] = u
            stackNode.append(v)
            stackIdx.append(0)
        }

        var distance = Array(repeating: -1, count: n)
        var queue = [Int]()
        queue.reserveCapacity(n)
        for i in 0..<n {
            if onCycle[i] {
                distance[i] = 0
                queue.append(i)
            }
        }

        var head = 0
        while head < queue.count {
            let u = queue[head]
            head += 1
            for v in adj[u] {
                if distance[v] == -1 {
                    distance[v] = distance[u] + 1
                    queue.append(v)
                }
            }
        }

        return distance
    }
}
```

```rust
impl Solution {
    pub fn distance_to_cycle(n: i32, edges: Vec<Vec<i32>>) -> Vec<i32> {
        let n = n as usize;
        let mut adj = vec![vec![]; n];
        for e in edges {
            let (a, b) = (e[0] as usize, e[1] as usize);
            adj[a].push(b);
            adj[b].push(a);
        }

        let mut visited = vec![false; n];
        let mut on_cycle = vec![false; n];
        let mut parent = vec![usize::MAX; n];

        visited[0] = true;
        let mut stack: Vec<(usize, usize)> = vec![(0, 0)];

        while let Some((u, idx)) = stack.last_mut() {
            let u = *u;
            if *idx == adj[u].len() {
                stack.pop();
                continue;
            }
            let v = adj[u][*idx];
            *idx += 1;
            if v == parent[u] {
                continue;
            }
            if visited[v] {
                let mut curr = u;
                while curr != v {
                    on_cycle[curr] = true;
                    curr = parent[curr];
                }
                on_cycle[v] = true;
                break;
            }
            visited[v] = true;
            parent[v] = u;
            stack.push((v, 0));
        }

        let mut distance = vec![-1; n];
        let mut queue = Vec::with_capacity(n);
        for i in 0..n {
            if on_cycle[i] {
                distance[i] = 0;
                queue.push(i);
            }
        }

        let mut head = 0;
        while head < queue.len() {
            let u = queue[head];
            head += 1;
            for &v in &adj[u] {
                if distance[v] == -1 {
                    distance[v] = distance[u] + 1;
                    queue.push(v);
                }
            }
        }

        distance
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @return {number[]}
     */
    distanceToCycle(n: number, edges: number[][]): number[] {
        const adj: number[][] = Array.from({ length: n }, () => []);
        for (const [a, b] of edges) {
            adj[a].push(b);
            adj[b].push(a);
        }

        const visited: boolean[] = new Array(n).fill(false);
        const onCycle: boolean[] = new Array(n).fill(false);
        const parent: number[] = new Array(n).fill(-1);

        visited[0] = true;
        const stackNode: number[] = [0];
        const stackIdx: number[] = [0];

        while (stackNode.length > 0) {
            const top = stackNode.length - 1;
            const u = stackNode[top];
            const idx = stackIdx[top];
            if (idx === adj[u].length) {
                stackNode.pop();
                stackIdx.pop();
                continue;
            }
            stackIdx[top]++;
            const v = adj[u][idx];
            if (v === parent[u]) {
                continue;
            }
            if (visited[v]) {
                let curr = u;
                while (curr !== v) {
                    onCycle[curr] = true;
                    curr = parent[curr];
                }
                onCycle[v] = true;
                break;
            }
            visited[v] = true;
            parent[v] = u;
            stackNode.push(v);
            stackIdx.push(0);
        }

        const distance: number[] = new Array(n).fill(-1);
        const queue: number[] = [];
        for (let i = 0; i < n; i++) {
            if (onCycle[i]) {
                distance[i] = 0;
                queue.push(i);
            }
        }

        for (let head = 0; head < queue.length; head++) {
            const u = queue[head];
            for (const v of adj[u]) {
                if (distance[v] === -1) {
                    distance[v] = distance[u] + 1;
                    queue.push(v);
                }
            }
        }

        return distance;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes (and edges) in the graph.

---

## 2. Topological Sort (Leaf Peeling) + Multi-Source BFS

### Intuition

Every node outside the cycle belongs to a tree rooted on the cycle, so these branches always have leaf nodes with degree `1`. If we iteratively peel off all degree-1 nodes (like Kahn's topological sort for undirected graphs) and decrement their neighbors' degrees, the branches vanish layer by layer until only the cycle remains.

Nodes on the cycle always maintain degree at least `2` from their two cycle neighbors, so they are never peeled. Once peeling finishes, every node with remaining `degree[i] > 0` lies on the cycle. We then launch a multi-source BFS from all cycle nodes at distance `0` to fill in the exact distance to every peeled node.

### Algorithm

1. Build an undirected adjacency list `adj` and record `degree[i] = adj[i].length` for each node.
2. Enqueue all nodes with `degree[i] == 1` into a queue.
3. While the queue is not empty:
   - Pop leaf `u` and mark it peeled by setting `degree[u] = 0`.
   - For each neighbor `v` of `u` with `degree[v] > 0`, decrement `degree[v]`. If `degree[v]` becomes `1`, enqueue `v`.
4. Initialize `distance` to `-1`. For every node `i` with `degree[i] > 0`, set `distance[i] = 0` and enqueue `i`.
5. Run multi-source BFS: for each popped node `u` and neighbor `v` with `distance[v] == -1`, set `distance[v] = distance[u] + 1` and enqueue `v`.
6. Return `distance`.

::tabs-start

```python
class Solution:
    def distanceToCycle(self, n: int, edges: List[List[int]]) -> List[int]:
        adj = [[] for _ in range(n)]
        for a, b in edges:
            adj[a].append(b)
            adj[b].append(a)

        degree = [len(adj[i]) for i in range(n)]
        queue = deque(i for i in range(n) if degree[i] == 1)

        while queue:
            u = queue.popleft()
            degree[u] = 0
            for v in adj[u]:
                if degree[v] > 0:
                    degree[v] -= 1
                    if degree[v] == 1:
                        queue.append(v)

        distance = [-1] * n
        for i in range(n):
            if degree[i] > 0:
                distance[i] = 0
                queue.append(i)

        while queue:
            u = queue.popleft()
            for v in adj[u]:
                if distance[v] == -1:
                    distance[v] = distance[u] + 1
                    queue.append(v)

        return distance
```

```java
class Solution {
    public int[] distanceToCycle(int n, int[][] edges) {
        List<Integer>[] adj = new ArrayList[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
        }
        for (int[] e : edges) {
            adj[e[0]].add(e[1]);
            adj[e[1]].add(e[0]);
        }

        int[] degree = new int[n];
        int[] distance = new int[n];
        Arrays.fill(distance, -1);
        ArrayDeque<Integer> queue = new ArrayDeque<>();

        for (int i = 0; i < n; i++) {
            degree[i] = adj[i].size();
            if (degree[i] == 1) {
                queue.add(i);
            }
        }

        while (!queue.isEmpty()) {
            int u = queue.poll();
            degree[u] = 0;
            for (int v : adj[u]) {
                if (degree[v] > 0 && --degree[v] == 1) {
                    queue.add(v);
                }
            }
        }

        for (int i = 0; i < n; i++) {
            if (degree[i] > 0) {
                distance[i] = 0;
                queue.add(i);
            }
        }

        while (!queue.isEmpty()) {
            int u = queue.poll();
            for (int v : adj[u]) {
                if (distance[v] == -1) {
                    distance[v] = distance[u] + 1;
                    queue.add(v);
                }
            }
        }

        return distance;
    }
}
```

```cpp
class Solution {
public:
    vector<int> distanceToCycle(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        for (const auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        vector<int> degree(n), distance(n, -1);
        queue<int> q;
        for (int i = 0; i < n; i++) {
            degree[i] = adj[i].size();
            if (degree[i] == 1) {
                q.push(i);
            }
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            degree[u] = 0;
            for (int v : adj[u]) {
                if (degree[v] > 0 && --degree[v] == 1) {
                    q.push(v);
                }
            }
        }

        for (int i = 0; i < n; i++) {
            if (degree[i] > 0) {
                distance[i] = 0;
                q.push(i);
            }
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (distance[v] == -1) {
                    distance[v] = distance[u] + 1;
                    q.push(v);
                }
            }
        }

        return distance;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @return {number[]}
     */
    distanceToCycle(n, edges) {
        const adj = Array.from({ length: n }, () => []);
        for (const [a, b] of edges) {
            adj[a].push(b);
            adj[b].push(a);
        }

        const degree = adj.map((neighbors) => neighbors.length);
        const queue = [];
        for (let i = 0; i < n; i++) {
            if (degree[i] === 1) {
                queue.push(i);
            }
        }

        for (let head = 0; head < queue.length; head++) {
            const u = queue[head];
            degree[u] = 0;
            for (const v of adj[u]) {
                if (degree[v] > 0 && --degree[v] === 1) {
                    queue.push(v);
                }
            }
        }

        const distance = new Array(n).fill(-1);
        queue.length = 0;
        for (let i = 0; i < n; i++) {
            if (degree[i] > 0) {
                distance[i] = 0;
                queue.push(i);
            }
        }

        for (let head = 0; head < queue.length; head++) {
            const u = queue[head];
            for (const v of adj[u]) {
                if (distance[v] === -1) {
                    distance[v] = distance[u] + 1;
                    queue.push(v);
                }
            }
        }

        return distance;
    }
}
```

```csharp
public class Solution {
    public int[] DistanceToCycle(int n, int[][] edges) {
        var adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }
        foreach (var e in edges) {
            adj[e[0]].Add(e[1]);
            adj[e[1]].Add(e[0]);
        }

        int[] degree = new int[n];
        int[] distance = new int[n];
        Array.Fill(distance, -1);
        var queue = new Queue<int>();

        for (int i = 0; i < n; i++) {
            degree[i] = adj[i].Count;
            if (degree[i] == 1) {
                queue.Enqueue(i);
            }
        }

        while (queue.Count > 0) {
            int u = queue.Dequeue();
            degree[u] = 0;
            foreach (int v in adj[u]) {
                if (degree[v] > 0 && --degree[v] == 1) {
                    queue.Enqueue(v);
                }
            }
        }

        for (int i = 0; i < n; i++) {
            if (degree[i] > 0) {
                distance[i] = 0;
                queue.Enqueue(i);
            }
        }

        while (queue.Count > 0) {
            int u = queue.Dequeue();
            foreach (int v in adj[u]) {
                if (distance[v] == -1) {
                    distance[v] = distance[u] + 1;
                    queue.Enqueue(v);
                }
            }
        }

        return distance;
    }
}
```

```go
func distanceToCycle(n int, edges [][]int) []int {
    adj := make([][]int, n)
    for _, e := range edges {
        adj[e[0]] = append(adj[e[0]], e[1])
        adj[e[1]] = append(adj[e[1]], e[0])
    }

    degree := make([]int, n)
    distance := make([]int, n)
    queue := make([]int, 0, n)
    for i := 0; i < n; i++ {
        degree[i] = len(adj[i])
        distance[i] = -1
        if degree[i] == 1 {
            queue = append(queue, i)
        }
    }

    for head := 0; head < len(queue); head++ {
        u := queue[head]
        degree[u] = 0
        for _, v := range adj[u] {
            if degree[v] > 0 {
                degree[v]--
                if degree[v] == 1 {
                    queue = append(queue, v)
                }
            }
        }
    }

    queue = queue[:0]
    for i := 0; i < n; i++ {
        if degree[i] > 0 {
            distance[i] = 0
            queue = append(queue, i)
        }
    }

    for head := 0; head < len(queue); head++ {
        u := queue[head]
        for _, v := range adj[u] {
            if distance[v] == -1 {
                distance[v] = distance[u] + 1
                queue = append(queue, v)
            }
        }
    }

    return distance
}
```

```kotlin
class Solution {
    fun distanceToCycle(n: Int, edges: Array<IntArray>): IntArray {
        val adj = Array(n) { mutableListOf<Int>() }
        for (e in edges) {
            adj[e[0]].add(e[1])
            adj[e[1]].add(e[0])
        }

        val degree = IntArray(n) { adj[it].size }
        val distance = IntArray(n) { -1 }
        val queue = ArrayDeque<Int>()

        for (i in 0 until n) {
            if (degree[i] == 1) {
                queue.add(i)
            }
        }

        while (queue.isNotEmpty()) {
            val u = queue.removeFirst()
            degree[u] = 0
            for (v in adj[u]) {
                if (degree[v] > 0 && --degree[v] == 1) {
                    queue.add(v)
                }
            }
        }

        for (i in 0 until n) {
            if (degree[i] > 0) {
                distance[i] = 0
                queue.add(i)
            }
        }

        while (queue.isNotEmpty()) {
            val u = queue.removeFirst()
            for (v in adj[u]) {
                if (distance[v] == -1) {
                    distance[v] = distance[u] + 1
                    queue.add(v)
                }
            }
        }

        return distance
    }
}
```

```swift
class Solution {
    func distanceToCycle(_ n: Int, _ edges: [[Int]]) -> [Int] {
        var adj = Array(repeating: [Int](), count: n)
        for e in edges {
            adj[e[0]].append(e[1])
            adj[e[1]].append(e[0])
        }

        var degree = adj.map { $0.count }
        var distance = Array(repeating: -1, count: n)
        var queue = [Int]()
        queue.reserveCapacity(n)

        for i in 0..<n {
            if degree[i] == 1 {
                queue.append(i)
            }
        }

        var head = 0
        while head < queue.count {
            let u = queue[head]
            head += 1
            degree[u] = 0
            for v in adj[u] {
                if degree[v] > 0 {
                    degree[v] -= 1
                    if degree[v] == 1 {
                        queue.append(v)
                    }
                }
            }
        }

        queue.removeAll(keepingCapacity: true)
        for i in 0..<n {
            if degree[i] > 0 {
                distance[i] = 0
                queue.append(i)
            }
        }

        head = 0
        while head < queue.count {
            let u = queue[head]
            head += 1
            for v in adj[u] {
                if distance[v] == -1 {
                    distance[v] = distance[u] + 1
                    queue.append(v)
                }
            }
        }

        return distance
    }
}
```

```rust
impl Solution {
    pub fn distance_to_cycle(n: i32, edges: Vec<Vec<i32>>) -> Vec<i32> {
        let n = n as usize;
        let mut adj = vec![vec![]; n];
        for e in edges {
            let (a, b) = (e[0] as usize, e[1] as usize);
            adj[a].push(b);
            adj[b].push(a);
        }

        let mut degree: Vec<usize> = adj.iter().map(Vec::len).collect();
        let mut queue: Vec<usize> = (0..n).filter(|&i| degree[i] == 1).collect();
        let mut head = 0;

        while head < queue.len() {
            let u = queue[head];
            head += 1;
            degree[u] = 0;
            for &v in &adj[u] {
                if degree[v] > 0 {
                    degree[v] -= 1;
                    if degree[v] == 1 {
                        queue.push(v);
                    }
                }
            }
        }

        let mut distance = vec![-1; n];
        queue.clear();
        for i in 0..n {
            if degree[i] > 0 {
                distance[i] = 0;
                queue.push(i);
            }
        }

        head = 0;
        while head < queue.len() {
            let u = queue[head];
            head += 1;
            for &v in &adj[u] {
                if distance[v] == -1 {
                    distance[v] = distance[u] + 1;
                    queue.push(v);
                }
            }
        }

        distance
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @return {number[]}
     */
    distanceToCycle(n: number, edges: number[][]): number[] {
        const adj: number[][] = Array.from({ length: n }, () => []);
        for (const [a, b] of edges) {
            adj[a].push(b);
            adj[b].push(a);
        }

        const degree: number[] = adj.map((neighbors) => neighbors.length);
        const queue: number[] = [];
        for (let i = 0; i < n; i++) {
            if (degree[i] === 1) {
                queue.push(i);
            }
        }

        for (let head = 0; head < queue.length; head++) {
            const u = queue[head];
            degree[u] = 0;
            for (const v of adj[u]) {
                if (degree[v] > 0 && --degree[v] === 1) {
                    queue.push(v);
                }
            }
        }

        const distance: number[] = new Array(n).fill(-1);
        queue.length = 0;
        for (let i = 0; i < n; i++) {
            if (degree[i] > 0) {
                distance[i] = 0;
                queue.push(i);
            }
        }

        for (let head = 0; head < queue.length; head++) {
            const u = queue[head];
            for (const v of adj[u]) {
                if (distance[v] === -1) {
                    distance[v] = distance[u] + 1;
                    queue.push(v);
                }
            }
        }

        return distance;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes (and edges) in the graph.

---

## Common Pitfalls

### Stack Overflow with Recursive DFS

With $n$ up to $10^5$, a long linear branch attached to the cycle can create a recursion depth of nearly $10^5$. This exceeds default recursion limits in languages like Python and can cause stack overflow errors in Java, C#, or JavaScript; use an iterative DFS stack or Kahn's leaf peeling instead.

### Running BFS Separately from Each Node

Running a fresh BFS from each non-cycle node to locate the nearest cycle node results in $O(n^2)$ time and times out on large inputs. Enqueuing all cycle nodes simultaneously at distance `0` computes every shortest distance in a single $O(n)$ multi-source BFS.

### Not Ignoring the Parent Edge in Undirected DFS

In an undirected adjacency list, every tree edge `{u, v}` appears in both `adj[u]` and `adj[v]`. Forgetting to skip `v == parent[u]` during DFS causes the traversal to immediately treat the edge back to the parent as a cycle.
