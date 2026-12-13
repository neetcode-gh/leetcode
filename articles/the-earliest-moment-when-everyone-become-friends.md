## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Ordering friendship logs chronologically by timestamp before processing events
- **Graph Representation (Adjacency List)** - Modeling friendships as undirected edges between people
- **Depth-First Search (DFS)** - Checking whether all nodes belong to a single connected component
- **Binary Search** - Narrowing down the earliest timestamp using the monotonicity of graph connectivity
- **Disjoint Set Union (Union-Find)** - Efficiently merging connected components and tracking component count as edges arrive

---

## 1. Brute Force (DFS)

### Intuition

Since acquaintance is transitive, everyone becomes mutually acquainted at the earliest timestamp when the friendship graph forms a single connected component. We can sort the logs chronologically and add edges one by one. After adding each edge, running a DFS from node `0` tells us whether all $n$ people are now reachable; the first timestamp where all $n$ nodes are reached is the answer.

### Algorithm

1. Sort `logs` in ascending order by timestamp.
2. Initialize an empty adjacency list `adj` for $n$ people.
3. Iterate through each log `[t, x, y]`:
    - Add `y` to `adj[x]` and `x` to `adj[y]`.
    - Run a DFS starting from node `0` with a fresh `visit` array to count how many nodes are reachable.
    - If the count equals `n`, return `t`.
4. If the loop finishes without connecting all $n$ people, return `-1`.

::tabs-start

```python
class Solution:
    def earliestAcq(self, logs: List[List[int]], n: int) -> int:
        logs.sort()
        adj = [[] for _ in range(n)]

        def dfs(node, visit):
            visit[node] = True
            count = 1
            for nei in adj[node]:
                if not visit[nei]:
                    count += dfs(nei, visit)
            return count

        for t, x, y in logs:
            adj[x].append(y)
            adj[y].append(x)
            if dfs(0, [False] * n) == n:
                return t
        return -1
```

```java
public class Solution {
    public int earliestAcq(int[][] logs, int n) {
        Arrays.sort(logs, (a, b) -> Integer.compare(a[0], b[0]));
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            adj.add(new ArrayList<>());
        }

        for (int[] log : logs) {
            adj.get(log[1]).add(log[2]);
            adj.get(log[2]).add(log[1]);
            if (dfs(0, adj, new boolean[n]) == n) {
                return log[0];
            }
        }
        return -1;
    }

    private int dfs(int node, List<List<Integer>> adj, boolean[] visit) {
        visit[node] = true;
        int count = 1;
        for (int nei : adj.get(node)) {
            if (!visit[nei]) {
                count += dfs(nei, adj, visit);
            }
        }
        return count;
    }
}
```

```cpp
class Solution {
    int dfs(int node, vector<vector<int>>& adj, vector<bool>& visit) {
        visit[node] = true;
        int count = 1;
        for (int nei : adj[node]) {
            if (!visit[nei]) {
                count += dfs(nei, adj, visit);
            }
        }
        return count;
    }

public:
    int earliestAcq(vector<vector<int>>& logs, int n) {
        sort(logs.begin(), logs.end());
        vector<vector<int>> adj(n);

        for (auto& log : logs) {
            adj[log[1]].push_back(log[2]);
            adj[log[2]].push_back(log[1]);
            vector<bool> visit(n, false);
            if (dfs(0, adj, visit) == n) {
                return log[0];
            }
        }
        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} logs
     * @param {number} n
     * @return {number}
     */
    earliestAcq(logs, n) {
        logs.sort((a, b) => a[0] - b[0]);
        const adj = Array.from({ length: n }, () => []);

        const dfs = (node, visit) => {
            visit[node] = true;
            let count = 1;
            for (const nei of adj[node]) {
                if (!visit[nei]) {
                    count += dfs(nei, visit);
                }
            }
            return count;
        };

        for (const [t, x, y] of logs) {
            adj[x].push(y);
            adj[y].push(x);
            if (dfs(0, new Array(n).fill(false)) === n) {
                return t;
            }
        }
        return -1;
    }
}
```

```csharp
public class Solution {
    public int EarliestAcq(int[][] logs, int n) {
        Array.Sort(logs, (a, b) => a[0].CompareTo(b[0]));
        var adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }

        foreach (var log in logs) {
            adj[log[1]].Add(log[2]);
            adj[log[2]].Add(log[1]);
            if (Dfs(0, adj, new bool[n]) == n) {
                return log[0];
            }
        }
        return -1;
    }

    private int Dfs(int node, List<int>[] adj, bool[] visit) {
        visit[node] = true;
        int count = 1;
        foreach (int nei in adj[node]) {
            if (!visit[nei]) {
                count += Dfs(nei, adj, visit);
            }
        }
        return count;
    }
}
```

```go
func earliestAcq(logs [][]int, n int) int {
    sort.Slice(logs, func(i, j int) bool {
        return logs[i][0] < logs[j][0]
    })
    adj := make([][]int, n)

    var dfs func(node int, visit []bool) int
    dfs = func(node int, visit []bool) int {
        visit[node] = true
        count := 1
        for _, nei := range adj[node] {
            if !visit[nei] {
                count += dfs(nei, visit)
            }
        }
        return count
    }

    for _, log := range logs {
        t, x, y := log[0], log[1], log[2]
        adj[x] = append(adj[x], y)
        adj[y] = append(adj[y], x)
        if dfs(0, make([]bool, n)) == n {
            return t
        }
    }
    return -1
}
```

```kotlin
class Solution {
    fun earliestAcq(logs: Array<IntArray>, n: Int): Int {
        logs.sortBy { it[0] }
        val adj = Array(n) { mutableListOf<Int>() }

        for ((t, x, y) in logs) {
            adj[x].add(y)
            adj[y].add(x)
            if (dfs(0, adj, BooleanArray(n)) == n) {
                return t
            }
        }
        return -1
    }

    private fun dfs(node: Int, adj: Array<MutableList<Int>>, visit: BooleanArray): Int {
        visit[node] = true
        var count = 1
        for (nei in adj[node]) {
            if (!visit[nei]) {
                count += dfs(nei, adj, visit)
            }
        }
        return count
    }
}
```

```swift
class Solution {
    func earliestAcq(_ logs: [[Int]], _ n: Int) -> Int {
        let logs = logs.sorted { $0[0] < $1[0] }
        var adj = Array(repeating: [Int](), count: n)

        for log in logs {
            let t = log[0], x = log[1], y = log[2]
            adj[x].append(y)
            adj[y].append(x)
            var visit = Array(repeating: false, count: n)
            if dfs(0, adj, &visit) == n {
                return t
            }
        }
        return -1
    }

    private func dfs(_ node: Int, _ adj: [[Int]], _ visit: inout [Bool]) -> Int {
        visit[node] = true
        var count = 1
        for nei in adj[node] {
            if !visit[nei] {
                count += dfs(nei, adj, &visit)
            }
        }
        return count
    }
}
```

```rust
impl Solution {
    pub fn earliest_acq(mut logs: Vec<Vec<i32>>, n: i32) -> i32 {
        let n = n as usize;
        logs.sort_unstable_by_key(|log| log[0]);
        let mut adj = vec![vec![]; n];

        for log in &logs {
            let (x, y) = (log[1] as usize, log[2] as usize);
            adj[x].push(y);
            adj[y].push(x);
            let mut visit = vec![false; n];
            if Self::dfs(0, &adj, &mut visit) == n {
                return log[0];
            }
        }
        -1
    }

    fn dfs(node: usize, adj: &Vec<Vec<usize>>, visit: &mut Vec<bool>) -> usize {
        visit[node] = true;
        let mut count = 1;
        for &nei in &adj[node] {
            if !visit[nei] {
                count += Self::dfs(nei, adj, visit);
            }
        }
        count
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} logs
     * @param {number} n
     * @return {number}
     */
    earliestAcq(logs: number[][], n: number): number {
        logs.sort((a, b) => a[0] - b[0]);
        const adj: number[][] = Array.from({ length: n }, () => []);

        const dfs = (node: number, visit: boolean[]): number => {
            visit[node] = true;
            let count = 1;
            for (const nei of adj[node]) {
                if (!visit[nei]) {
                    count += dfs(nei, visit);
                }
            }
            return count;
        };

        for (const [t, x, y] of logs) {
            adj[x].push(y);
            adj[y].push(x);
            if (dfs(0, new Array(n).fill(false)) === n) {
                return t;
            }
        }
        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \log m + m * (n + m))$
- Space complexity: $O(n + m)$

> Where $n$ is the number of people and $m$ is the number of logs.

---

## 2. Binary Search + DFS

### Intuition

Once the graph becomes fully connected after processing the first $k$ chronological logs, adding any later logs keeps it connected. This monotonic property lets us binary search on the number of logs $k \in [1, m]$ instead of checking connectivity after every single log. For each midpoint `mid`, we build the graph from the first `mid` logs and run a single DFS from node `0` to test connectivity.

### Algorithm

1. Sort `logs` in ascending order by timestamp and let `m` be the number of logs.
2. Define a helper `connected(k)` that constructs an adjacency list from the first `k` logs and returns whether a DFS from node `0` visits all `n` nodes.
3. Initialize `res = -1` and binary search bounds `l = 1`, `r = m`.
4. While `l <= r`, compute `mid = (l + r) // 2`:
    - If `connected(mid)` is true, record `res = logs[mid - 1][0]` and search left with `r = mid - 1`.
    - Otherwise, search right with `l = mid + 1`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def earliestAcq(self, logs: List[List[int]], n: int) -> int:
        logs.sort()
        m = len(logs)

        def dfs(node, adj, visit):
            visit[node] = True
            count = 1
            for nei in adj[node]:
                if not visit[nei]:
                    count += dfs(nei, adj, visit)
            return count

        def connected(k):
            adj = [[] for _ in range(n)]
            for i in range(k):
                _, x, y = logs[i]
                adj[x].append(y)
                adj[y].append(x)
            return dfs(0, adj, [False] * n) == n

        res = -1
        l, r = 1, m
        while l <= r:
            mid = (l + r) // 2
            if connected(mid):
                res = logs[mid - 1][0]
                r = mid - 1
            else:
                l = mid + 1
        return res
```

```java
public class Solution {
    public int earliestAcq(int[][] logs, int n) {
        Arrays.sort(logs, (a, b) -> Integer.compare(a[0], b[0]));
        int m = logs.length;

        int res = -1;
        int l = 1, r = m;
        while (l <= r) {
            int mid = (l + r) / 2;
            if (connected(logs, mid, n)) {
                res = logs[mid - 1][0];
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return res;
    }

    private boolean connected(int[][] logs, int k, int n) {
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            adj.add(new ArrayList<>());
        }
        for (int i = 0; i < k; i++) {
            adj.get(logs[i][1]).add(logs[i][2]);
            adj.get(logs[i][2]).add(logs[i][1]);
        }
        return dfs(0, adj, new boolean[n]) == n;
    }

    private int dfs(int node, List<List<Integer>> adj, boolean[] visit) {
        visit[node] = true;
        int count = 1;
        for (int nei : adj.get(node)) {
            if (!visit[nei]) {
                count += dfs(nei, adj, visit);
            }
        }
        return count;
    }
}
```

```cpp
class Solution {
    int dfs(int node, vector<vector<int>>& adj, vector<bool>& visit) {
        visit[node] = true;
        int count = 1;
        for (int nei : adj[node]) {
            if (!visit[nei]) {
                count += dfs(nei, adj, visit);
            }
        }
        return count;
    }

    bool connected(vector<vector<int>>& logs, int k, int n) {
        vector<vector<int>> adj(n);
        for (int i = 0; i < k; i++) {
            adj[logs[i][1]].push_back(logs[i][2]);
            adj[logs[i][2]].push_back(logs[i][1]);
        }
        vector<bool> visit(n, false);
        return dfs(0, adj, visit) == n;
    }

public:
    int earliestAcq(vector<vector<int>>& logs, int n) {
        sort(logs.begin(), logs.end());
        int m = logs.size();

        int res = -1;
        int l = 1, r = m;
        while (l <= r) {
            int mid = (l + r) / 2;
            if (connected(logs, mid, n)) {
                res = logs[mid - 1][0];
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} logs
     * @param {number} n
     * @return {number}
     */
    earliestAcq(logs, n) {
        logs.sort((a, b) => a[0] - b[0]);
        const m = logs.length;

        const dfs = (node, adj, visit) => {
            visit[node] = true;
            let count = 1;
            for (const nei of adj[node]) {
                if (!visit[nei]) {
                    count += dfs(nei, adj, visit);
                }
            }
            return count;
        };

        const connected = (k) => {
            const adj = Array.from({ length: n }, () => []);
            for (let i = 0; i < k; i++) {
                const [, x, y] = logs[i];
                adj[x].push(y);
                adj[y].push(x);
            }
            return dfs(0, adj, new Array(n).fill(false)) === n;
        };

        let res = -1;
        let l = 1, r = m;
        while (l <= r) {
            const mid = Math.floor((l + r) / 2);
            if (connected(mid)) {
                res = logs[mid - 1][0];
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int EarliestAcq(int[][] logs, int n) {
        Array.Sort(logs, (a, b) => a[0].CompareTo(b[0]));
        int m = logs.Length;

        int res = -1;
        int l = 1, r = m;
        while (l <= r) {
            int mid = (l + r) / 2;
            if (Connected(logs, mid, n)) {
                res = logs[mid - 1][0];
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return res;
    }

    private bool Connected(int[][] logs, int k, int n) {
        var adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }
        for (int i = 0; i < k; i++) {
            adj[logs[i][1]].Add(logs[i][2]);
            adj[logs[i][2]].Add(logs[i][1]);
        }
        return Dfs(0, adj, new bool[n]) == n;
    }

    private int Dfs(int node, List<int>[] adj, bool[] visit) {
        visit[node] = true;
        int count = 1;
        foreach (int nei in adj[node]) {
            if (!visit[nei]) {
                count += Dfs(nei, adj, visit);
            }
        }
        return count;
    }
}
```

```go
func earliestAcq(logs [][]int, n int) int {
    sort.Slice(logs, func(i, j int) bool {
        return logs[i][0] < logs[j][0]
    })
    m := len(logs)

    var dfs func(node int, adj [][]int, visit []bool) int
    dfs = func(node int, adj [][]int, visit []bool) int {
        visit[node] = true
        count := 1
        for _, nei := range adj[node] {
            if !visit[nei] {
                count += dfs(nei, adj, visit)
            }
        }
        return count
    }

    connected := func(k int) bool {
        adj := make([][]int, n)
        for i := 0; i < k; i++ {
            x, y := logs[i][1], logs[i][2]
            adj[x] = append(adj[x], y)
            adj[y] = append(adj[y], x)
        }
        return dfs(0, adj, make([]bool, n)) == n
    }

    res := -1
    l, r := 1, m
    for l <= r {
        mid := (l + r) / 2
        if connected(mid) {
            res = logs[mid-1][0]
            r = mid - 1
        } else {
            l = mid + 1
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun earliestAcq(logs: Array<IntArray>, n: Int): Int {
        logs.sortBy { it[0] }
        val m = logs.size

        var res = -1
        var l = 1
        var r = m
        while (l <= r) {
            val mid = (l + r) / 2
            if (connected(logs, mid, n)) {
                res = logs[mid - 1][0]
                r = mid - 1
            } else {
                l = mid + 1
            }
        }
        return res
    }

    private fun connected(logs: Array<IntArray>, k: Int, n: Int): Boolean {
        val adj = Array(n) { mutableListOf<Int>() }
        for (i in 0 until k) {
            adj[logs[i][1]].add(logs[i][2])
            adj[logs[i][2]].add(logs[i][1])
        }
        return dfs(0, adj, BooleanArray(n)) == n
    }

    private fun dfs(node: Int, adj: Array<MutableList<Int>>, visit: BooleanArray): Int {
        visit[node] = true
        var count = 1
        for (nei in adj[node]) {
            if (!visit[nei]) {
                count += dfs(nei, adj, visit)
            }
        }
        return count
    }
}
```

```swift
class Solution {
    func earliestAcq(_ logs: [[Int]], _ n: Int) -> Int {
        let logs = logs.sorted { $0[0] < $1[0] }
        let m = logs.count

        var res = -1
        var l = 1, r = m
        while l <= r {
            let mid = (l + r) / 2
            if connected(logs, mid, n) {
                res = logs[mid - 1][0]
                r = mid - 1
            } else {
                l = mid + 1
            }
        }
        return res
    }

    private func connected(_ logs: [[Int]], _ k: Int, _ n: Int) -> Bool {
        var adj = Array(repeating: [Int](), count: n)
        for i in 0..<k {
            adj[logs[i][1]].append(logs[i][2])
            adj[logs[i][2]].append(logs[i][1])
        }
        var visit = Array(repeating: false, count: n)
        return dfs(0, adj, &visit) == n
    }

    private func dfs(_ node: Int, _ adj: [[Int]], _ visit: inout [Bool]) -> Int {
        visit[node] = true
        var count = 1
        for nei in adj[node] {
            if !visit[nei] {
                count += dfs(nei, adj, &visit)
            }
        }
        return count
    }
}
```

```rust
impl Solution {
    pub fn earliest_acq(mut logs: Vec<Vec<i32>>, n: i32) -> i32 {
        let n = n as usize;
        logs.sort_unstable_by_key(|log| log[0]);
        let m = logs.len();

        let mut res = -1;
        let (mut l, mut r) = (1, m);
        while l <= r {
            let mid = (l + r) / 2;
            if Self::connected(&logs, mid, n) {
                res = logs[mid - 1][0];
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        res
    }

    fn connected(logs: &Vec<Vec<i32>>, k: usize, n: usize) -> bool {
        let mut adj = vec![vec![]; n];
        for log in &logs[..k] {
            let (x, y) = (log[1] as usize, log[2] as usize);
            adj[x].push(y);
            adj[y].push(x);
        }
        let mut visit = vec![false; n];
        Self::dfs(0, &adj, &mut visit) == n
    }

    fn dfs(node: usize, adj: &Vec<Vec<usize>>, visit: &mut Vec<bool>) -> usize {
        visit[node] = true;
        let mut count = 1;
        for &nei in &adj[node] {
            if !visit[nei] {
                count += Self::dfs(nei, adj, visit);
            }
        }
        count
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} logs
     * @param {number} n
     * @return {number}
     */
    earliestAcq(logs: number[][], n: number): number {
        logs.sort((a, b) => a[0] - b[0]);
        const m = logs.length;

        const dfs = (node: number, adj: number[][], visit: boolean[]): number => {
            visit[node] = true;
            let count = 1;
            for (const nei of adj[node]) {
                if (!visit[nei]) {
                    count += dfs(nei, adj, visit);
                }
            }
            return count;
        };

        const connected = (k: number): boolean => {
            const adj: number[][] = Array.from({ length: n }, () => []);
            for (let i = 0; i < k; i++) {
                const [, x, y] = logs[i];
                adj[x].push(y);
                adj[y].push(x);
            }
            return dfs(0, adj, new Array(n).fill(false)) === n;
        };

        let res = -1;
        let l = 1,
            r = m;
        while (l <= r) {
            const mid = Math.floor((l + r) / 2);
            if (connected(mid)) {
                res = logs[mid - 1][0];
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \log m + (n + m) \log m)$
- Space complexity: $O(n + m)$

> Where $n$ is the number of people and $m$ is the number of logs.

---

## 3. Disjoint Set Union

### Intuition

Rebuilding the graph or re-running DFS repeats work because edges are only ever added, never removed. A Disjoint Set Union (DSU) structure tracks connected components incrementally as we process logs in chronological order. Starting with $n$ separate components, each union between two previously disconnected people reduces the component count by $1$; the moment the count drops to $1$, everyone is connected.

### Algorithm

1. Sort `logs` in ascending order by timestamp.
2. Initialize a `DSU` structure for $n$ nodes (using path halving in `find` and union by size/rank) and set `components = n`.
3. Iterate through each log `[t, x, y]`:
    - Call `dsu.union(x, y)`.
    - If `x` and `y` belonged to different components, decrement `components`.
    - If `components == 1`, return `t`.
4. If the loop completes with more than one component remaining, return `-1`.

::tabs-start

```python
class DSU:
    def __init__(self, n):
        self.parent = list(range(n))
        self.rank = [1] * n

    def find(self, node):
        cur = node
        while cur != self.parent[cur]:
            self.parent[cur] = self.parent[self.parent[cur]]
            cur = self.parent[cur]
        return cur

    def union(self, u, v):
        pu = self.find(u)
        pv = self.find(v)
        if pu == pv:
            return False
        if self.rank[pv] > self.rank[pu]:
            pu, pv = pv, pu
        self.parent[pv] = pu
        self.rank[pu] += self.rank[pv]
        return True

class Solution:
    def earliestAcq(self, logs: List[List[int]], n: int) -> int:
        logs.sort()
        dsu = DSU(n)
        components = n
        for t, x, y in logs:
            if dsu.union(x, y):
                components -= 1
                if components == 1:
                    return t
        return -1
```

```java
class DSU {
    int[] parent;
    int[] rank;

    public DSU(int n) {
        parent = new int[n];
        rank = new int[n];
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            rank[i] = 1;
        }
    }

    public int find(int node) {
        int cur = node;
        while (cur != parent[cur]) {
            parent[cur] = parent[parent[cur]];
            cur = parent[cur];
        }
        return cur;
    }

    public boolean union(int u, int v) {
        int pu = find(u);
        int pv = find(v);
        if (pu == pv) {
            return false;
        }
        if (rank[pv] > rank[pu]) {
            int temp = pu;
            pu = pv;
            pv = temp;
        }
        parent[pv] = pu;
        rank[pu] += rank[pv];
        return true;
    }
}

public class Solution {
    public int earliestAcq(int[][] logs, int n) {
        Arrays.sort(logs, (a, b) -> Integer.compare(a[0], b[0]));
        DSU dsu = new DSU(n);
        int components = n;
        for (int[] log : logs) {
            if (dsu.union(log[1], log[2])) {
                components--;
                if (components == 1) {
                    return log[0];
                }
            }
        }
        return -1;
    }
}
```

```cpp
class DSU {
public:
    vector<int> parent;
    vector<int> rank;

    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 1);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int node) {
        int cur = node;
        while (cur != parent[cur]) {
            parent[cur] = parent[parent[cur]];
            cur = parent[cur];
        }
        return cur;
    }

    bool unionSets(int u, int v) {
        int pu = find(u);
        int pv = find(v);
        if (pu == pv) {
            return false;
        }
        if (rank[pv] > rank[pu]) {
            swap(pu, pv);
        }
        parent[pv] = pu;
        rank[pu] += rank[pv];
        return true;
    }
};

class Solution {
public:
    int earliestAcq(vector<vector<int>>& logs, int n) {
        sort(logs.begin(), logs.end());
        DSU dsu(n);
        int components = n;
        for (auto& log : logs) {
            if (dsu.unionSets(log[1], log[2])) {
                components--;
                if (components == 1) {
                    return log[0];
                }
            }
        }
        return -1;
    }
};
```

```javascript
class DSU {
    /**
     * @param {number} n
     */
    constructor(n) {
        this.parent = Array.from({ length: n }, (_, i) => i);
        this.rank = Array(n).fill(1);
    }

    /**
     * @param {number} node
     * @return {number}
     */
    find(node) {
        let cur = node;
        while (cur !== this.parent[cur]) {
            this.parent[cur] = this.parent[this.parent[cur]];
            cur = this.parent[cur];
        }
        return cur;
    }

    /**
     * @param {number} u
     * @param {number} v
     * @return {boolean}
     */
    union(u, v) {
        let pu = this.find(u);
        let pv = this.find(v);
        if (pu === pv) {
            return false;
        }
        if (this.rank[pv] > this.rank[pu]) {
            [pu, pv] = [pv, pu];
        }
        this.parent[pv] = pu;
        this.rank[pu] += this.rank[pv];
        return true;
    }
}

class Solution {
    /**
     * @param {number[][]} logs
     * @param {number} n
     * @return {number}
     */
    earliestAcq(logs, n) {
        logs.sort((a, b) => a[0] - b[0]);
        const dsu = new DSU(n);
        let components = n;
        for (const [t, x, y] of logs) {
            if (dsu.union(x, y)) {
                components--;
                if (components === 1) {
                    return t;
                }
            }
        }
        return -1;
    }
}
```

```csharp
public class DSU {
    private int[] parent;
    private int[] rank;

    public DSU(int n) {
        parent = new int[n];
        rank = new int[n];
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            rank[i] = 1;
        }
    }

    public int Find(int node) {
        int cur = node;
        while (cur != parent[cur]) {
            parent[cur] = parent[parent[cur]];
            cur = parent[cur];
        }
        return cur;
    }

    public bool Union(int u, int v) {
        int pu = Find(u);
        int pv = Find(v);
        if (pu == pv) {
            return false;
        }
        if (rank[pv] > rank[pu]) {
            int temp = pu;
            pu = pv;
            pv = temp;
        }
        parent[pv] = pu;
        rank[pu] += rank[pv];
        return true;
    }
}

public class Solution {
    public int EarliestAcq(int[][] logs, int n) {
        Array.Sort(logs, (a, b) => a[0].CompareTo(b[0]));
        DSU dsu = new DSU(n);
        int components = n;
        foreach (var log in logs) {
            if (dsu.Union(log[1], log[2])) {
                components--;
                if (components == 1) {
                    return log[0];
                }
            }
        }
        return -1;
    }
}
```

```go
type DSU struct {
    parent []int
    rank   []int
}

func NewDSU(n int) *DSU {
    dsu := &DSU{
        parent: make([]int, n),
        rank:   make([]int, n),
    }
    for i := 0; i < n; i++ {
        dsu.parent[i] = i
        dsu.rank[i] = 1
    }
    return dsu
}

func (dsu *DSU) Find(node int) int {
    cur := node
    for cur != dsu.parent[cur] {
        dsu.parent[cur] = dsu.parent[dsu.parent[cur]]
        cur = dsu.parent[cur]
    }
    return cur
}

func (dsu *DSU) Union(u, v int) bool {
    pu := dsu.Find(u)
    pv := dsu.Find(v)
    if pu == pv {
        return false
    }
    if dsu.rank[pv] > dsu.rank[pu] {
        pu, pv = pv, pu
    }
    dsu.parent[pv] = pu
    dsu.rank[pu] += dsu.rank[pv]
    return true
}

func earliestAcq(logs [][]int, n int) int {
    sort.Slice(logs, func(i, j int) bool {
        return logs[i][0] < logs[j][0]
    })
    dsu := NewDSU(n)
    components := n
    for _, log := range logs {
        if dsu.Union(log[1], log[2]) {
            components--
            if components == 1 {
                return log[0]
            }
        }
    }
    return -1
}
```

```kotlin
class DSU(n: Int) {
    val parent = IntArray(n) { it }
    val rank = IntArray(n) { 1 }

    fun find(node: Int): Int {
        var cur = node
        while (cur != parent[cur]) {
            parent[cur] = parent[parent[cur]]
            cur = parent[cur]
        }
        return cur
    }

    fun union(u: Int, v: Int): Boolean {
        val pu = find(u)
        val pv = find(v)
        if (pu == pv) {
            return false
        }
        if (rank[pv] > rank[pu]) {
            parent[pu] = pv
            rank[pv] += rank[pu]
        } else {
            parent[pv] = pu
            rank[pu] += rank[pv]
        }
        return true
    }
}

class Solution {
    fun earliestAcq(logs: Array<IntArray>, n: Int): Int {
        logs.sortBy { it[0] }
        val dsu = DSU(n)
        var components = n
        for ((t, x, y) in logs) {
            if (dsu.union(x, y)) {
                components--
                if (components == 1) {
                    return t
                }
            }
        }
        return -1
    }
}
```

```swift
class DSU {
    var parent: [Int]
    var rank: [Int]

    init(_ n: Int) {
        parent = Array(0..<n)
        rank = Array(repeating: 1, count: n)
    }

    func find(_ node: Int) -> Int {
        var cur = node
        while cur != parent[cur] {
            parent[cur] = parent[parent[cur]]
            cur = parent[cur]
        }
        return cur
    }

    func union(_ u: Int, _ v: Int) -> Bool {
        var pu = find(u)
        var pv = find(v)
        if pu == pv {
            return false
        }
        if rank[pv] > rank[pu] {
            swap(&pu, &pv)
        }
        parent[pv] = pu
        rank[pu] += rank[pv]
        return true
    }
}

class Solution {
    func earliestAcq(_ logs: [[Int]], _ n: Int) -> Int {
        let logs = logs.sorted { $0[0] < $1[0] }
        let dsu = DSU(n)
        var components = n
        for log in logs {
            if dsu.union(log[1], log[2]) {
                components -= 1
                if components == 1 {
                    return log[0]
                }
            }
        }
        return -1
    }
}
```

```rust
struct DSU {
    parent: Vec<usize>,
    rank: Vec<usize>,
}

impl DSU {
    fn new(n: usize) -> Self {
        DSU {
            parent: (0..n).collect(),
            rank: vec![1; n],
        }
    }

    fn find(&mut self, node: usize) -> usize {
        let mut cur = node;
        while cur != self.parent[cur] {
            self.parent[cur] = self.parent[self.parent[cur]];
            cur = self.parent[cur];
        }
        cur
    }

    fn union(&mut self, u: usize, v: usize) -> bool {
        let mut pu = self.find(u);
        let mut pv = self.find(v);
        if pu == pv {
            return false;
        }
        if self.rank[pv] > self.rank[pu] {
            std::mem::swap(&mut pu, &mut pv);
        }
        self.parent[pv] = pu;
        self.rank[pu] += self.rank[pv];
        true
    }
}

impl Solution {
    pub fn earliest_acq(mut logs: Vec<Vec<i32>>, n: i32) -> i32 {
        logs.sort_unstable_by_key(|log| log[0]);
        let mut dsu = DSU::new(n as usize);
        let mut components = n;
        for log in &logs {
            if dsu.union(log[1] as usize, log[2] as usize) {
                components -= 1;
                if components == 1 {
                    return log[0];
                }
            }
        }
        -1
    }
}
```

```typescript
class DSU {
    parent: number[];
    rank: number[];

    /**
     * @param {number} n
     */
    constructor(n: number) {
        this.parent = Array.from({ length: n }, (_, i) => i);
        this.rank = Array(n).fill(1);
    }

    /**
     * @param {number} node
     * @return {number}
     */
    find(node: number): number {
        let cur = node;
        while (cur !== this.parent[cur]) {
            this.parent[cur] = this.parent[this.parent[cur]];
            cur = this.parent[cur];
        }
        return cur;
    }

    /**
     * @param {number} u
     * @param {number} v
     * @return {boolean}
     */
    union(u: number, v: number): boolean {
        let pu = this.find(u);
        let pv = this.find(v);
        if (pu === pv) {
            return false;
        }
        if (this.rank[pv] > this.rank[pu]) {
            [pu, pv] = [pv, pu];
        }
        this.parent[pv] = pu;
        this.rank[pu] += this.rank[pv];
        return true;
    }
}

class Solution {
    /**
     * @param {number[][]} logs
     * @param {number} n
     * @return {number}
     */
    earliestAcq(logs: number[][], n: number): number {
        logs.sort((a, b) => a[0] - b[0]);
        const dsu = new DSU(n);
        let components = n;
        for (const [t, x, y] of logs) {
            if (dsu.union(x, y)) {
                components--;
                if (components === 1) {
                    return t;
                }
            }
        }
        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \log m + m * α(n))$
- Space complexity: $O(n)$

> Where $n$ is the number of people and $m$ is the number of logs.

---

## Common Pitfalls

### Forgetting to Sort Logs by Timestamp

The input `logs` is not guaranteed to be in chronological order. Processing logs in their original order can merge components at the wrong time and return a timestamp other than the true earliest moment.

### Decrementing Component Count on Redundant Edges

A log may connect two people who are already indirectly acquainted in the same component. Always verify that `union` actually merged two distinct components before decrementing `components`, or the count will reach `1` prematurely.

### Off-by-One Indexing in Binary Search

When binary searching on the prefix length `mid` in $[1, m]$, the timestamp of the `mid`-th log is `logs[mid - 1][0]`, not `logs[mid][0]`. Also initialize `res = -1` so inputs that never become fully connected return `-1`.
