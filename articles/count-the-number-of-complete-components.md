## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Undirected Graphs & Adjacency Lists** - Representing bidirectional edges and computing vertex degrees
- **Connected Components (DFS/BFS)** - Grouping mutually reachable vertices in an undirected graph
- **Complete Graphs & Handshaking Lemma** - Knowing that a complete graph on $k$ vertices has exactly $k(k - 1)/2$ undirected edges (degree sum $k(k - 1)$)
- **Union-Find (Disjoint Set Union)** - Tracking both vertex counts and edge counts per component in $O(V)$ space

---

## 1. Depth First Search

### Intuition

A simple undirected connected component with $k$ vertices is complete if and only if every pair of distinct vertices is connected by an edge, which happens precisely when the component contains $k(k - 1) / 2$ undirected edges. Because each undirected edge contributes `2` to the sum of vertex degrees (once at each endpoint), a component is complete if and only if the sum of degrees of its vertices equals $k(k - 1)$. Using DFS from each unvisited vertex, we can simultaneously count the vertices and sum their degrees.

### Algorithm

1. Build an undirected adjacency list `adj` of size `n` from `edges`.
2. Create a `visited` boolean array of size `n` and set `complete = 0`.
3. For each vertex `i` from `0` to `n - 1`:
    - If `visited[i]` is `true`, skip it.
    - Run `dfs(i)` to accumulate the component's vertex count `vCount` and total degree sum `degSum`.
    - If `degSum == vCount * (vCount - 1)`, increment `complete`.
4. Return `complete`.

::tabs-start

```python
class Solution:
    def countCompleteComponents(self, n: int, edges: List[List[int]]) -> int:
        adj = [[] for _ in range(n)]
        for u, v in edges:
            adj[u].append(v)
            adj[v].append(u)

        visited = [False] * n

        def dfs(node):
            visited[node] = True
            vCount = 1
            degSum = len(adj[node])
            for nei in adj[node]:
                if not visited[nei]:
                    subV, subDeg = dfs(nei)
                    vCount += subV
                    degSum += subDeg
            return vCount, degSum

        complete = 0
        for i in range(n):
            if not visited[i]:
                vCount, degSum = dfs(i)
                if degSum == vCount * (vCount - 1):
                    complete += 1

        return complete
```

```java
public class Solution {
    public int countCompleteComponents(int n, int[][] edges) {
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            adj.add(new ArrayList<>());
        }
        for (int[] edge : edges) {
            adj.get(edge[0]).add(edge[1]);
            adj.get(edge[1]).add(edge[0]);
        }

        boolean[] visited = new boolean[n];
        int complete = 0;

        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                int[] counts = new int[2]; // [vCount, degSum]
                dfs(i, adj, visited, counts);
                if (counts[1] == counts[0] * (counts[0] - 1)) {
                    complete++;
                }
            }
        }

        return complete;
    }

    private void dfs(int node, List<List<Integer>> adj, boolean[] visited, int[] counts) {
        visited[node] = true;
        counts[0]++;
        counts[1] += adj.get(node).size();
        for (int nei : adj.get(node)) {
            if (!visited[nei]) {
                dfs(nei, adj, visited, counts);
            }
        }
    }
}
```

```cpp
class Solution {
public:
    int countCompleteComponents(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        for (const auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }

        vector<bool> visited(n, false);
        int complete = 0;

        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                int vCount = 0, degSum = 0;
                dfs(i, adj, visited, vCount, degSum);
                if (degSum == vCount * (vCount - 1)) {
                    complete++;
                }
            }
        }

        return complete;
    }

private:
    void dfs(int node, const vector<vector<int>>& adj, vector<bool>& visited,
             int& vCount, int& degSum) {
        visited[node] = true;
        vCount++;
        degSum += adj[node].size();
        for (int nei : adj[node]) {
            if (!visited[nei]) {
                dfs(nei, adj, visited, vCount, degSum);
            }
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @return {number}
     */
    countCompleteComponents(n, edges) {
        const adj = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const visited = new Array(n).fill(false);

        const dfs = (node, counts) => {
            visited[node] = true;
            counts[0]++;
            counts[1] += adj[node].length;
            for (const nei of adj[node]) {
                if (!visited[nei]) {
                    dfs(nei, counts);
                }
            }
        };

        let complete = 0;
        for (let i = 0; i < n; i++) {
            if (!visited[i]) {
                const counts = [0, 0]; // [vCount, degSum]
                dfs(i, counts);
                if (counts[1] === counts[0] * (counts[0] - 1)) {
                    complete++;
                }
            }
        }

        return complete;
    }
}
```

```csharp
public class Solution {
    public int CountCompleteComponents(int n, int[][] edges) {
        var adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }
        foreach (var edge in edges) {
            adj[edge[0]].Add(edge[1]);
            adj[edge[1]].Add(edge[0]);
        }

        var visited = new bool[n];
        int complete = 0;

        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                int vCount = 0, degSum = 0;
                Dfs(i, adj, visited, ref vCount, ref degSum);
                if (degSum == vCount * (vCount - 1)) {
                    complete++;
                }
            }
        }

        return complete;
    }

    private void Dfs(int node, List<int>[] adj, bool[] visited, ref int vCount, ref int degSum) {
        visited[node] = true;
        vCount++;
        degSum += adj[node].Count;
        foreach (int nei in adj[node]) {
            if (!visited[nei]) {
                Dfs(nei, adj, visited, ref vCount, ref degSum);
            }
        }
    }
}
```

```go
func countCompleteComponents(n int, edges [][]int) int {
    adj := make([][]int, n)
    for _, edge := range edges {
        u, v := edge[0], edge[1]
        adj[u] = append(adj[u], v)
        adj[v] = append(adj[v], u)
    }

    visited := make([]bool, n)
    var dfs func(node int) (int, int)
    dfs = func(node int) (int, int) {
        visited[node] = true
        vCount := 1
        degSum := len(adj[node])
        for _, nei := range adj[node] {
            if !visited[nei] {
                subV, subDeg := dfs(nei)
                vCount += subV
                degSum += subDeg
            }
        }
        return vCount, degSum
    }

    complete := 0
    for i := 0; i < n; i++ {
        if !visited[i] {
            vCount, degSum := dfs(i)
            if degSum == vCount*(vCount-1) {
                complete++
            }
        }
    }

    return complete
}
```

```kotlin
class Solution {
    fun countCompleteComponents(n: Int, edges: Array<IntArray>): Int {
        val adj = Array(n) { mutableListOf<Int>() }
        for (edge in edges) {
            adj[edge[0]].add(edge[1])
            adj[edge[1]].add(edge[0])
        }

        val visited = BooleanArray(n)
        var complete = 0

        fun dfs(node: Int, counts: IntArray) {
            visited[node] = true
            counts[0]++
            counts[1] += adj[node].size
            for (nei in adj[node]) {
                if (!visited[nei]) {
                    dfs(nei, counts)
                }
            }
        }

        for (i in 0 until n) {
            if (!visited[i]) {
                val counts = IntArray(2)
                dfs(i, counts)
                if (counts[1] == counts[0] * (counts[0] - 1)) {
                    complete++
                }
            }
        }

        return complete
    }
}
```

```swift
class Solution {
    func countCompleteComponents(_ n: Int, _ edges: [[Int]]) -> Int {
        var adj = Array(repeating: [Int](), count: n)
        for edge in edges {
            adj[edge[0]].append(edge[1])
            adj[edge[1]].append(edge[0])
        }

        var visited = Array(repeating: false, count: n)

        func dfs(_ node: Int, _ vCount: inout Int, _ degSum: inout Int) {
            visited[node] = true
            vCount += 1
            degSum += adj[node].count
            for nei in adj[node] {
                if !visited[nei] {
                    dfs(nei, &vCount, &degSum)
                }
            }
        }

        var complete = 0
        for i in 0..<n {
            if !visited[i] {
                var vCount = 0
                var degSum = 0
                dfs(i, &vCount, &degSum)
                if degSum == vCount * (vCount - 1) {
                    complete += 1
                }
            }
        }

        return complete
    }
}
```

```rust
impl Solution {
    pub fn count_complete_components(n: i32, edges: Vec<Vec<i32>>) -> i32 {
        let n = n as usize;
        let mut adj = vec![vec![]; n];
        for edge in edges {
            let (u, v) = (edge[0] as usize, edge[1] as usize);
            adj[u].push(v);
            adj[v].push(u);
        }

        fn dfs(
            node: usize,
            adj: &Vec<Vec<usize>>,
            visited: &mut Vec<bool>,
        ) -> (usize, usize) {
            visited[node] = true;
            let mut v_count = 1;
            let mut deg_sum = adj[node].len();
            for &nei in &adj[node] {
                if !visited[nei] {
                    let (sub_v, sub_deg) = dfs(nei, adj, visited);
                    v_count += sub_v;
                    deg_sum += sub_deg;
                }
            }
            (v_count, deg_sum)
        }

        let mut visited = vec![false; n];
        let mut complete = 0;

        for i in 0..n {
            if !visited[i] {
                let (v_count, deg_sum) = dfs(i, &adj, &mut visited);
                if deg_sum == v_count * (v_count - 1) {
                    complete += 1;
                }
            }
        }

        complete
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @return {number}
     */
    countCompleteComponents(n: number, edges: number[][]): number {
        const adj: number[][] = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const visited: boolean[] = new Array(n).fill(false);

        const dfs = (node: number, counts: [number, number]): void => {
            visited[node] = true;
            counts[0]++;
            counts[1] += adj[node].length;
            for (const nei of adj[node]) {
                if (!visited[nei]) {
                    dfs(nei, counts);
                }
            }
        };

        let complete = 0;
        for (let i = 0; i < n; i++) {
            if (!visited[i]) {
                const counts: [number, number] = [0, 0];
                dfs(i, counts);
                if (counts[1] === counts[0] * (counts[0] - 1)) {
                    complete++;
                }
            }
        }

        return complete;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(V + E)$
- Space complexity: $O(V + E)$

> Where $V$ is the number of vertices (`n`) and $E$ is the number of edges (`edges.length`).

---

## 2. Breadth First Search

### Intuition

We can apply the same degree-sum check iteratively with BFS. For each unvisited vertex, we enqueue it and traverse its entire connected component, tracking how many vertices are discovered and summing their degrees. Once the queue empties, we check whether `degSum == vCount * (vCount - 1)` to determine if the component is complete.

### Algorithm

1. Build an undirected adjacency list `adj` of size `n` from `edges`.
2. Initialize a `visited` array of size `n` and `complete = 0`.
3. For each vertex `i` from `0` to `n - 1`:
    - If `visited[i]` is `true`, continue.
    - Mark `visited[i] = true`, enqueue `i`, and initialize `vCount = 0` and `degSum = 0`.
    - While the queue is not empty:
        - Pop `u`, increment `vCount`, and add `adj[u].length` to `degSum`.
        - For each unvisited neighbor `v` in `adj[u]`, mark `visited[v] = true` and enqueue `v`.
    - If `degSum == vCount * (vCount - 1)`, increment `complete`.
4. Return `complete`.

::tabs-start

```python
class Solution:
    def countCompleteComponents(self, n: int, edges: List[List[int]]) -> int:
        adj = [[] for _ in range(n)]
        for u, v in edges:
            adj[u].append(v)
            adj[v].append(u)

        visited = [False] * n
        complete = 0

        for i in range(n):
            if visited[i]:
                continue
            visited[i] = True
            queue = deque([i])
            vCount = 0
            degSum = 0

            while queue:
                u = queue.popleft()
                vCount += 1
                degSum += len(adj[u])
                for v in adj[u]:
                    if not visited[v]:
                        visited[v] = True
                        queue.append(v)

            if degSum == vCount * (vCount - 1):
                complete += 1

        return complete
```

```java
public class Solution {
    public int countCompleteComponents(int n, int[][] edges) {
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            adj.add(new ArrayList<>());
        }
        for (int[] edge : edges) {
            adj.get(edge[0]).add(edge[1]);
            adj.get(edge[1]).add(edge[0]);
        }

        boolean[] visited = new boolean[n];
        int complete = 0;

        for (int i = 0; i < n; i++) {
            if (visited[i]) continue;
            visited[i] = true;
            Queue<Integer> queue = new ArrayDeque<>();
            queue.offer(i);
            int vCount = 0, degSum = 0;

            while (!queue.isEmpty()) {
                int u = queue.poll();
                vCount++;
                degSum += adj.get(u).size();
                for (int v : adj.get(u)) {
                    if (!visited[v]) {
                        visited[v] = true;
                        queue.offer(v);
                    }
                }
            }

            if (degSum == vCount * (vCount - 1)) {
                complete++;
            }
        }

        return complete;
    }
}
```

```cpp
class Solution {
public:
    int countCompleteComponents(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        for (const auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }

        vector<bool> visited(n, false);
        int complete = 0;

        for (int i = 0; i < n; i++) {
            if (visited[i]) continue;
            visited[i] = true;
            queue<int> q;
            q.push(i);
            int vCount = 0, degSum = 0;

            while (!q.empty()) {
                int u = q.front();
                q.pop();
                vCount++;
                degSum += adj[u].size();
                for (int v : adj[u]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        q.push(v);
                    }
                }
            }

            if (degSum == vCount * (vCount - 1)) {
                complete++;
            }
        }

        return complete;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @return {number}
     */
    countCompleteComponents(n, edges) {
        const adj = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const visited = new Array(n).fill(false);
        let complete = 0;

        for (let i = 0; i < n; i++) {
            if (visited[i]) continue;
            visited[i] = true;
            const queue = [i];
            let head = 0;
            let degSum = 0;

            while (head < queue.length) {
                const u = queue[head++];
                degSum += adj[u].length;
                for (const v of adj[u]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        queue.push(v);
                    }
                }
            }

            const vCount = queue.length;
            if (degSum === vCount * (vCount - 1)) {
                complete++;
            }
        }

        return complete;
    }
}
```

```csharp
public class Solution {
    public int CountCompleteComponents(int n, int[][] edges) {
        var adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }
        foreach (var edge in edges) {
            adj[edge[0]].Add(edge[1]);
            adj[edge[1]].Add(edge[0]);
        }

        var visited = new bool[n];
        int complete = 0;

        for (int i = 0; i < n; i++) {
            if (visited[i]) continue;
            visited[i] = true;
            var queue = new Queue<int>();
            queue.Enqueue(i);
            int vCount = 0, degSum = 0;

            while (queue.Count > 0) {
                int u = queue.Dequeue();
                vCount++;
                degSum += adj[u].Count;
                foreach (int v in adj[u]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        queue.Enqueue(v);
                    }
                }
            }

            if (degSum == vCount * (vCount - 1)) {
                complete++;
            }
        }

        return complete;
    }
}
```

```go
func countCompleteComponents(n int, edges [][]int) int {
    adj := make([][]int, n)
    for _, edge := range edges {
        u, v := edge[0], edge[1]
        adj[u] = append(adj[u], v)
        adj[v] = append(adj[v], u)
    }

    visited := make([]bool, n)
    complete := 0

    for i := 0; i < n; i++ {
        if visited[i] {
            continue
        }
        visited[i] = true
        queue := []int{i}
        degSum := 0

        for head := 0; head < len(queue); head++ {
            u := queue[head]
            degSum += len(adj[u])
            for _, v := range adj[u] {
                if !visited[v] {
                    visited[v] = true
                    queue = append(queue, v)
                }
            }
        }

        vCount := len(queue)
        if degSum == vCount*(vCount-1) {
            complete++
        }
    }

    return complete
}
```

```kotlin
class Solution {
    fun countCompleteComponents(n: Int, edges: Array<IntArray>): Int {
        val adj = Array(n) { mutableListOf<Int>() }
        for (edge in edges) {
            adj[edge[0]].add(edge[1])
            adj[edge[1]].add(edge[0])
        }

        val visited = BooleanArray(n)
        var complete = 0

        for (i in 0 until n) {
            if (visited[i]) continue
            visited[i] = true
            val queue = ArrayDeque<Int>()
            queue.addLast(i)
            var vCount = 0
            var degSum = 0

            while (queue.isNotEmpty()) {
                val u = queue.removeFirst()
                vCount++
                degSum += adj[u].size
                for (v in adj[u]) {
                    if (!visited[v]) {
                        visited[v] = true
                        queue.addLast(v)
                    }
                }
            }

            if (degSum == vCount * (vCount - 1)) {
                complete++
            }
        }

        return complete
    }
}
```

```swift
class Solution {
    func countCompleteComponents(_ n: Int, _ edges: [[Int]]) -> Int {
        var adj = Array(repeating: [Int](), count: n)
        for edge in edges {
            adj[edge[0]].append(edge[1])
            adj[edge[1]].append(edge[0])
        }

        var visited = Array(repeating: false, count: n)
        var complete = 0

        for i in 0..<n {
            if visited[i] { continue }
            visited[i] = true
            var queue = [i]
            var head = 0
            var degSum = 0

            while head < queue.count {
                let u = queue[head]
                head += 1
                degSum += adj[u].count
                for v in adj[u] {
                    if !visited[v] {
                        visited[v] = true
                        queue.append(v)
                    }
                }
            }

            let vCount = queue.count
            if degSum == vCount * (vCount - 1) {
                complete += 1
            }
        }

        return complete
    }
}
```

```rust
use std::collections::VecDeque;

impl Solution {
    pub fn count_complete_components(n: i32, edges: Vec<Vec<i32>>) -> i32 {
        let n = n as usize;
        let mut adj = vec![vec![]; n];
        for edge in edges {
            let (u, v) = (edge[0] as usize, edge[1] as usize);
            adj[u].push(v);
            adj[v].push(u);
        }

        let mut visited = vec![false; n];
        let mut complete = 0;

        for i in 0..n {
            if visited[i] {
                continue;
            }
            visited[i] = true;
            let mut queue = VecDeque::new();
            queue.push_back(i);
            let mut v_count = 0;
            let mut deg_sum = 0;

            while let Some(u) = queue.pop_front() {
                v_count += 1;
                deg_sum += adj[u].len();
                for &v in &adj[u] {
                    if !visited[v] {
                        visited[v] = true;
                        queue.push_back(v);
                    }
                }
            }

            if deg_sum == v_count * (v_count - 1) {
                complete += 1;
            }
        }

        complete
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @return {number}
     */
    countCompleteComponents(n: number, edges: number[][]): number {
        const adj: number[][] = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const visited: boolean[] = new Array(n).fill(false);
        let complete = 0;

        for (let i = 0; i < n; i++) {
            if (visited[i]) continue;
            visited[i] = true;
            const queue: number[] = [i];
            let head = 0;
            let degSum = 0;

            while (head < queue.length) {
                const u = queue[head++];
                degSum += adj[u].length;
                for (const v of adj[u]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        queue.push(v);
                    }
                }
            }

            const vCount = queue.length;
            if (degSum === vCount * (vCount - 1)) {
                complete++;
            }
        }

        return complete;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(V + E)$
- Space complexity: $O(V + E)$

> Where $V$ is the number of vertices (`n`) and $E$ is the number of edges (`edges.length`).

---

## 3. Disjoint Set Union (Union-Find)

### Intuition

We do not even need to construct an adjacency list. Using Union-Find, we can track two counters at each component root: the number of vertices `size[root]` and the number of undirected edges `edgeCount[root]`. When processing an edge `[u, v]`, if `u` and `v` are in different components we merge them and combine their vertex and edge counts plus `1` for the new edge; if they are already in the same component we simply increment `edgeCount[root]` by `1`. Afterward, any root `i` satisfies completeness if and only if `edgeCount[i] == size[i] * (size[i] - 1) / 2`, reducing auxiliary space to $O(V)$.

### Algorithm

1. Initialize `parent[i] = i`, `size[i] = 1`, and `edgeCount[i] = 0` for `0 <= i < n`.
2. For each edge `[u, v]` in `edges`:
    - Find roots `pu = find(u)` and `pv = find(v)`.
    - If `pu == pv`, increment `edgeCount[pu]`.
    - Otherwise, attach the smaller component under the larger: set `parent[smaller] = larger`, add `size[smaller]` to `size[larger]`, and add `edgeCount[smaller] + 1` to `edgeCount[larger]`.
3. Count how many indices `i` from `0` to `n - 1` have `parent[i] == i` and `edgeCount[i] == size[i] * (size[i] - 1) / 2`.
4. Return the count.

::tabs-start

```python
class Solution:
    def countCompleteComponents(self, n: int, edges: List[List[int]]) -> int:
        parent = list(range(n))
        size = [1] * n
        edgeCount = [0] * n

        def find(x):
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        for u, v in edges:
            pu, pv = find(u), find(v)
            if pu == pv:
                edgeCount[pu] += 1
            else:
                if size[pu] < size[pv]:
                    pu, pv = pv, pu
                parent[pv] = pu
                size[pu] += size[pv]
                edgeCount[pu] += edgeCount[pv] + 1

        complete = 0
        for i in range(n):
            if parent[i] == i and edgeCount[i] == size[i] * (size[i] - 1) // 2:
                complete += 1

        return complete
```

```java
public class Solution {
    private class DSU {
        int[] parent;
        int[] size;
        int[] edgeCount;

        DSU(int n) {
            parent = new int[n];
            size = new int[n];
            edgeCount = new int[n];
            for (int i = 0; i < n; i++) {
                parent[i] = i;
                size[i] = 1;
            }
        }

        int find(int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        }

        void union(int u, int v) {
            int pu = find(u), pv = find(v);
            if (pu == pv) {
                edgeCount[pu]++;
                return;
            }
            if (size[pu] < size[pv]) {
                int tmp = pu;
                pu = pv;
                pv = tmp;
            }
            parent[pv] = pu;
            size[pu] += size[pv];
            edgeCount[pu] += edgeCount[pv] + 1;
        }
    }

    public int countCompleteComponents(int n, int[][] edges) {
        DSU dsu = new DSU(n);
        for (int[] edge : edges) {
            dsu.union(edge[0], edge[1]);
        }

        int complete = 0;
        for (int i = 0; i < n; i++) {
            if (dsu.parent[i] == i && dsu.edgeCount[i] == dsu.size[i] * (dsu.size[i] - 1) / 2) {
                complete++;
            }
        }
        return complete;
    }
}
```

```cpp
class Solution {
    struct DSU {
        vector<int> parent, size, edgeCount;

        DSU(int n) : parent(n), size(n, 1), edgeCount(n, 0) {
            iota(parent.begin(), parent.end(), 0);
        }

        int find(int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        }

        void unite(int u, int v) {
            int pu = find(u), pv = find(v);
            if (pu == pv) {
                edgeCount[pu]++;
                return;
            }
            if (size[pu] < size[pv]) swap(pu, pv);
            parent[pv] = pu;
            size[pu] += size[pv];
            edgeCount[pu] += edgeCount[pv] + 1;
        }
    };

public:
    int countCompleteComponents(int n, vector<vector<int>>& edges) {
        DSU dsu(n);
        for (const auto& edge : edges) {
            dsu.unite(edge[0], edge[1]);
        }

        int complete = 0;
        for (int i = 0; i < n; i++) {
            if (dsu.parent[i] == i && dsu.edgeCount[i] == dsu.size[i] * (dsu.size[i] - 1) / 2) {
                complete++;
            }
        }
        return complete;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @return {number}
     */
    countCompleteComponents(n, edges) {
        const parent = Array.from({ length: n }, (_, i) => i);
        const size = new Array(n).fill(1);
        const edgeCount = new Array(n).fill(0);

        const find = (x) => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        for (const [u, v] of edges) {
            let pu = find(u);
            let pv = find(v);
            if (pu === pv) {
                edgeCount[pu]++;
            } else {
                if (size[pu] < size[pv]) {
                    [pu, pv] = [pv, pu];
                }
                parent[pv] = pu;
                size[pu] += size[pv];
                edgeCount[pu] += edgeCount[pv] + 1;
            }
        }

        let complete = 0;
        for (let i = 0; i < n; i++) {
            if (parent[i] === i && edgeCount[i] === (size[i] * (size[i] - 1)) / 2) {
                complete++;
            }
        }
        return complete;
    }
}
```

```csharp
public class Solution {
    private class DSU {
        public int[] Parent;
        public int[] Size;
        public int[] EdgeCount;

        public DSU(int n) {
            Parent = new int[n];
            Size = new int[n];
            EdgeCount = new int[n];
            for (int i = 0; i < n; i++) {
                Parent[i] = i;
                Size[i] = 1;
            }
        }

        public int Find(int x) {
            while (Parent[x] != x) {
                Parent[x] = Parent[Parent[x]];
                x = Parent[x];
            }
            return x;
        }

        public void Union(int u, int v) {
            int pu = Find(u), pv = Find(v);
            if (pu == pv) {
                EdgeCount[pu]++;
                return;
            }
            if (Size[pu] < Size[pv]) {
                (pu, pv) = (pv, pu);
            }
            Parent[pv] = pu;
            Size[pu] += Size[pv];
            EdgeCount[pu] += EdgeCount[pv] + 1;
        }
    }

    public int CountCompleteComponents(int n, int[][] edges) {
        var dsu = new DSU(n);
        foreach (var edge in edges) {
            dsu.Union(edge[0], edge[1]);
        }

        int complete = 0;
        for (int i = 0; i < n; i++) {
            if (dsu.Parent[i] == i && dsu.EdgeCount[i] == dsu.Size[i] * (dsu.Size[i] - 1) / 2) {
                complete++;
            }
        }
        return complete;
    }
}
```

```go
func countCompleteComponents(n int, edges [][]int) int {
    parent := make([]int, n)
    size := make([]int, n)
    edgeCount := make([]int, n)
    for i := 0; i < n; i++ {
        parent[i] = i
        size[i] = 1
    }

    find := func(x int) int {
        for parent[x] != x {
            parent[x] = parent[parent[x]]
            x = parent[x]
        }
        return x
    }

    for _, edge := range edges {
        pu, pv := find(edge[0]), find(edge[1])
        if pu == pv {
            edgeCount[pu]++
        } else {
            if size[pu] < size[pv] {
                pu, pv = pv, pu
            }
            parent[pv] = pu
            size[pu] += size[pv]
            edgeCount[pu] += edgeCount[pv] + 1
        }
    }

    complete := 0
    for i := 0; i < n; i++ {
        if parent[i] == i && edgeCount[i] == size[i]*(size[i]-1)/2 {
            complete++
        }
    }
    return complete
}
```

```kotlin
class Solution {
    fun countCompleteComponents(n: Int, edges: Array<IntArray>): Int {
        val parent = IntArray(n) { it }
        val size = IntArray(n) { 1 }
        val edgeCount = IntArray(n)

        fun find(x: Int): Int {
            var cur = x
            while (parent[cur] != cur) {
                parent[cur] = parent[parent[cur]]
                cur = parent[cur]
            }
            return cur
        }

        for (edge in edges) {
            var pu = find(edge[0])
            var pv = find(edge[1])
            if (pu == pv) {
                edgeCount[pu]++
            } else {
                if (size[pu] < size[pv]) {
                    val tmp = pu
                    pu = pv
                    pv = tmp
                }
                parent[pv] = pu
                size[pu] += size[pv]
                edgeCount[pu] += edgeCount[pv] + 1
            }
        }

        var complete = 0
        for (i in 0 until n) {
            if (parent[i] == i && edgeCount[i] == size[i] * (size[i] - 1) / 2) {
                complete++
            }
        }
        return complete
    }
}
```

```swift
class Solution {
    func countCompleteComponents(_ n: Int, _ edges: [[Int]]) -> Int {
        var parent = Array(0..<n)
        var size = Array(repeating: 1, count: n)
        var edgeCount = Array(repeating: 0, count: n)

        func find(_ x: Int) -> Int {
            var cur = x
            while parent[cur] != cur {
                parent[cur] = parent[parent[cur]]
                cur = parent[cur]
            }
            return cur
        }

        for edge in edges {
            var pu = find(edge[0])
            var pv = find(edge[1])
            if pu == pv {
                edgeCount[pu] += 1
            } else {
                if size[pu] < size[pv] {
                    swap(&pu, &pv)
                }
                parent[pv] = pu
                size[pu] += size[pv]
                edgeCount[pu] += edgeCount[pv] + 1
            }
        }

        var complete = 0
        for i in 0..<n {
            if parent[i] == i && edgeCount[i] == size[i] * (size[i] - 1) / 2 {
                complete += 1
            }
        }
        return complete
    }
}
```

```rust
impl Solution {
    pub fn count_complete_components(n: i32, edges: Vec<Vec<i32>>) -> i32 {
        let n = n as usize;
        let mut parent: Vec<usize> = (0..n).collect();
        let mut size = vec![1usize; n];
        let mut edge_count = vec![0usize; n];

        fn find(parent: &mut Vec<usize>, mut x: usize) -> usize {
            while parent[x] != x {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            x
        }

        for edge in edges {
            let mut pu = find(&mut parent, edge[0] as usize);
            let mut pv = find(&mut parent, edge[1] as usize);
            if pu == pv {
                edge_count[pu] += 1;
            } else {
                if size[pu] < size[pv] {
                    std::mem::swap(&mut pu, &mut pv);
                }
                parent[pv] = pu;
                size[pu] += size[pv];
                edge_count[pu] += edge_count[pv] + 1;
            }
        }

        let mut complete = 0;
        for i in 0..n {
            if parent[i] == i && edge_count[i] == size[i] * (size[i] - 1) / 2 {
                complete += 1;
            }
        }
        complete
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @return {number}
     */
    countCompleteComponents(n: number, edges: number[][]): number {
        const parent: number[] = Array.from({ length: n }, (_, i) => i);
        const size: number[] = new Array(n).fill(1);
        const edgeCount: number[] = new Array(n).fill(0);

        const find = (x: number): number => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        for (const [u, v] of edges) {
            let pu = find(u);
            let pv = find(v);
            if (pu === pv) {
                edgeCount[pu]++;
            } else {
                if (size[pu] < size[pv]) {
                    [pu, pv] = [pv, pu];
                }
                parent[pv] = pu;
                size[pu] += size[pv];
                edgeCount[pu] += edgeCount[pv] + 1;
            }
        }

        let complete = 0;
        for (let i = 0; i < n; i++) {
            if (parent[i] === i && edgeCount[i] === (size[i] * (size[i] - 1)) / 2) {
                complete++;
            }
        }
        return complete;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(V + E \cdot \alpha(V))$
- Space complexity: $O(V)$

> Where $V$ is the number of vertices (`n`), $E$ is the number of edges (`edges.length`), and $\alpha$ is the inverse Ackermann function.

---

## Common Pitfalls

### Double-Counting Edges in Adjacency Lists

Each undirected edge `[u, v]` appears twice in an adjacency list (once in `adj[u]` and once in `adj[v]`). Comparing the sum of degrees against `vCount * (vCount - 1) / 2` instead of `vCount * (vCount - 1)` rejects valid complete components whenever `vCount >= 2`.

### Forgetting Edges Within the Same Union-Find Component

In the Union-Find approach, when `find(u) == find(v)`, the edge still belongs to that component and must increment `edgeCount[pu]`. Skipping the increment when `pu == pv` misses every cycle-closing edge and prevents any component of size 3 or more from being recognized as complete.
