## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Directed Acyclic Graphs (DAGs)** - Understanding directed edges without cycles and transitive reachability
- **In-Degree of a Vertex** - Counting incoming edges to identify source nodes in a directed graph
- **Depth First Search (DFS)** - Traversing reachable vertices from a starting node in an adjacency list

---

## 1. Depth First Search

### Intuition

Because strength is transitive and the graph has no cycles, a team is the unique champion if and only if it can reach every other team through directed paths. If team `c` can reach all `n - 1` other teams, then no other team can have in-degree `0`, and `c` itself cannot have an incoming edge (which would create a cycle). We can build an adjacency list and run DFS from each team to check whether it reaches all `n` teams.

### Algorithm

1. Build a directed adjacency list `adj` where each edge `[u, v]` adds `v` to `adj[u]`.
2. For each team `i` from `0` to `n - 1`:
    - Initialize a `visited` array of size `n` and run `dfs(i)` to count how many teams are reachable from `i`.
    - If the count of reachable teams equals `n`, return `i` immediately (since in a DAG at most one node can reach all others).
3. If no team can reach all `n` teams, return `-1`.

::tabs-start

```python
class Solution:
    def findChampion(self, n: int, edges: List[List[int]]) -> int:
        adj = [[] for _ in range(n)]
        for u, v in edges:
            adj[u].append(v)

        def dfs(node, visited):
            visited[node] = True
            count = 1
            for nei in adj[node]:
                if not visited[nei]:
                    count += dfs(nei, visited)
            return count

        for i in range(n):
            visited = [False] * n
            if dfs(i, visited) == n:
                return i

        return -1
```

```java
public class Solution {
    public int findChampion(int n, int[][] edges) {
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            adj.add(new ArrayList<>());
        }
        for (int[] edge : edges) {
            adj.get(edge[0]).add(edge[1]);
        }

        for (int i = 0; i < n; i++) {
            boolean[] visited = new boolean[n];
            if (dfs(i, adj, visited) == n) {
                return i;
            }
        }

        return -1;
    }

    private int dfs(int node, List<List<Integer>> adj, boolean[] visited) {
        visited[node] = true;
        int count = 1;
        for (int nei : adj.get(node)) {
            if (!visited[nei]) {
                count += dfs(nei, adj, visited);
            }
        }
        return count;
    }
}
```

```cpp
class Solution {
public:
    int findChampion(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        for (const auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
        }

        for (int i = 0; i < n; i++) {
            vector<bool> visited(n, false);
            if (dfs(i, adj, visited) == n) {
                return i;
            }
        }

        return -1;
    }

private:
    int dfs(int node, const vector<vector<int>>& adj, vector<bool>& visited) {
        visited[node] = true;
        int count = 1;
        for (int nei : adj[node]) {
            if (!visited[nei]) {
                count += dfs(nei, adj, visited);
            }
        }
        return count;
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
    findChampion(n, edges) {
        const adj = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
        }

        const dfs = (node, visited) => {
            visited[node] = true;
            let count = 1;
            for (const nei of adj[node]) {
                if (!visited[nei]) {
                    count += dfs(nei, visited);
                }
            }
            return count;
        };

        for (let i = 0; i < n; i++) {
            const visited = new Array(n).fill(false);
            if (dfs(i, visited) === n) {
                return i;
            }
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int FindChampion(int n, int[][] edges) {
        var adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }
        foreach (var edge in edges) {
            adj[edge[0]].Add(edge[1]);
        }

        for (int i = 0; i < n; i++) {
            var visited = new bool[n];
            if (Dfs(i, adj, visited) == n) {
                return i;
            }
        }

        return -1;
    }

    private int Dfs(int node, List<int>[] adj, bool[] visited) {
        visited[node] = true;
        int count = 1;
        foreach (int nei in adj[node]) {
            if (!visited[nei]) {
                count += Dfs(nei, adj, visited);
            }
        }
        return count;
    }
}
```

```go
func findChampion(n int, edges [][]int) int {
    adj := make([][]int, n)
    for _, edge := range edges {
        adj[edge[0]] = append(adj[edge[0]], edge[1])
    }

    var dfs func(node int, visited []bool) int
    dfs = func(node int, visited []bool) int {
        visited[node] = true
        count := 1
        for _, nei := range adj[node] {
            if !visited[nei] {
                count += dfs(nei, visited)
            }
        }
        return count
    }

    for i := 0; i < n; i++ {
        visited := make([]bool, n)
        if dfs(i, visited) == n {
            return i
        }
    }

    return -1
}
```

```kotlin
class Solution {
    fun findChampion(n: Int, edges: Array<IntArray>): Int {
        val adj = Array(n) { mutableListOf<Int>() }
        for (edge in edges) {
            adj[edge[0]].add(edge[1])
        }

        fun dfs(node: Int, visited: BooleanArray): Int {
            visited[node] = true
            var count = 1
            for (nei in adj[node]) {
                if (!visited[nei]) {
                    count += dfs(nei, visited)
                }
            }
            return count
        }

        for (i in 0 until n) {
            val visited = BooleanArray(n)
            if (dfs(i, visited) == n) {
                return i
            }
        }

        return -1
    }
}
```

```swift
class Solution {
    func findChampion(_ n: Int, _ edges: [[Int]]) -> Int {
        var adj = Array(repeating: [Int](), count: n)
        for edge in edges {
            adj[edge[0]].append(edge[1])
        }

        func dfs(_ node: Int, _ visited: inout [Bool]) -> Int {
            visited[node] = true
            var count = 1
            for nei in adj[node] {
                if !visited[nei] {
                    count += dfs(nei, &visited)
                }
            }
            return count
        }

        for i in 0..<n {
            var visited = Array(repeating: false, count: n)
            if dfs(i, &visited) == n {
                return i
            }
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn find_champion(n: i32, edges: Vec<Vec<i32>>) -> i32 {
        let n = n as usize;
        let mut adj = vec![vec![]; n];
        for edge in edges {
            adj[edge[0] as usize].push(edge[1] as usize);
        }

        fn dfs(node: usize, adj: &Vec<Vec<usize>>, visited: &mut Vec<bool>) -> usize {
            visited[node] = true;
            let mut count = 1;
            for &nei in &adj[node] {
                if !visited[nei] {
                    count += dfs(nei, adj, visited);
                }
            }
            count
        }

        for i in 0..n {
            let mut visited = vec![false; n];
            if dfs(i, &adj, &mut visited) == n {
                return i as i32;
            }
        }

        -1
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
    findChampion(n: number, edges: number[][]): number {
        const adj: number[][] = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
        }

        const dfs = (node: number, visited: boolean[]): number => {
            visited[node] = true;
            let count = 1;
            for (const nei of adj[node]) {
                if (!visited[nei]) {
                    count += dfs(nei, visited);
                }
            }
            return count;
        };

        for (let i = 0; i < n; i++) {
            const visited: boolean[] = new Array(n).fill(false);
            if (dfs(i, visited) === n) {
                return i;
            }
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(V \cdot (V + E))$
- Space complexity: $O(V + E)$

> Where $V$ is the number of teams (`n`) and $E$ is the number of edges (`edges.length`).

---

## 2. In-Degree Counting

### Intuition

A team has a stronger opponent if and only if it has at least one incoming edge. Because the graph is a finite DAG, walking backwards from any team along incoming edges must eventually stop at a team with in-degree `0`. Therefore, if exactly one team has in-degree `0`, every other team is transitively weaker than it and that team is the unique champion; if two or more teams have in-degree `0`, no single champion exists.

### Algorithm

1. Create an `indegree` array of size `n` initialized to `0`.
2. For each directed edge `[u, v]` in `edges`, increment `indegree[v]`.
3. Scan all teams `i` from `0` to `n - 1`:
    - If `indegree[i] == 0`:
        - If we already found a champion candidate, return `-1`.
        - Otherwise, record `champion = i`.
4. Return `champion`.

::tabs-start

```python
class Solution:
    def findChampion(self, n: int, edges: List[List[int]]) -> int:
        indegree = [0] * n
        for u, v in edges:
            indegree[v] += 1

        champion = -1
        for i in range(n):
            if indegree[i] == 0:
                if champion != -1:
                    return -1
                champion = i

        return champion
```

```java
public class Solution {
    public int findChampion(int n, int[][] edges) {
        int[] indegree = new int[n];
        for (int[] edge : edges) {
            indegree[edge[1]]++;
        }

        int champion = -1;
        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                if (champion != -1) {
                    return -1;
                }
                champion = i;
            }
        }

        return champion;
    }
}
```

```cpp
class Solution {
public:
    int findChampion(int n, vector<vector<int>>& edges) {
        vector<int> indegree(n, 0);
        for (const auto& edge : edges) {
            indegree[edge[1]]++;
        }

        int champion = -1;
        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                if (champion != -1) {
                    return -1;
                }
                champion = i;
            }
        }

        return champion;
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
    findChampion(n, edges) {
        const indegree = new Array(n).fill(0);
        for (const [, v] of edges) {
            indegree[v]++;
        }

        let champion = -1;
        for (let i = 0; i < n; i++) {
            if (indegree[i] === 0) {
                if (champion !== -1) {
                    return -1;
                }
                champion = i;
            }
        }

        return champion;
    }
}
```

```csharp
public class Solution {
    public int FindChampion(int n, int[][] edges) {
        var indegree = new int[n];
        foreach (var edge in edges) {
            indegree[edge[1]]++;
        }

        int champion = -1;
        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                if (champion != -1) {
                    return -1;
                }
                champion = i;
            }
        }

        return champion;
    }
}
```

```go
func findChampion(n int, edges [][]int) int {
    indegree := make([]int, n)
    for _, edge := range edges {
        indegree[edge[1]]++
    }

    champion := -1
    for i := 0; i < n; i++ {
        if indegree[i] == 0 {
            if champion != -1 {
                return -1
            }
            champion = i
        }
    }

    return champion
}
```

```kotlin
class Solution {
    fun findChampion(n: Int, edges: Array<IntArray>): Int {
        val indegree = IntArray(n)
        for (edge in edges) {
            indegree[edge[1]]++
        }

        var champion = -1
        for (i in 0 until n) {
            if (indegree[i] == 0) {
                if (champion != -1) {
                    return -1
                }
                champion = i
            }
        }

        return champion
    }
}
```

```swift
class Solution {
    func findChampion(_ n: Int, _ edges: [[Int]]) -> Int {
        var indegree = Array(repeating: 0, count: n)
        for edge in edges {
            indegree[edge[1]] += 1
        }

        var champion = -1
        for i in 0..<n {
            if indegree[i] == 0 {
                if champion != -1 {
                    return -1
                }
                champion = i
            }
        }

        return champion
    }
}
```

```rust
impl Solution {
    pub fn find_champion(n: i32, edges: Vec<Vec<i32>>) -> i32 {
        let n = n as usize;
        let mut indegree = vec![0; n];
        for edge in edges {
            indegree[edge[1] as usize] += 1;
        }

        let mut champion = -1;
        for i in 0..n {
            if indegree[i] == 0 {
                if champion != -1 {
                    return -1;
                }
                champion = i as i32;
            }
        }

        champion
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
    findChampion(n: number, edges: number[][]): number {
        const indegree: number[] = new Array(n).fill(0);
        for (const [, v] of edges) {
            indegree[v]++;
        }

        let champion = -1;
        for (let i = 0; i < n; i++) {
            if (indegree[i] === 0) {
                if (champion !== -1) {
                    return -1;
                }
                champion = i;
            }
        }

        return champion;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(V + E)$
- Space complexity: $O(V)$

> Where $V$ is the number of teams (`n`) and $E$ is the number of edges (`edges.length`).

---

## Common Pitfalls

### Confusing In-Degree with Out-Degree

An edge `[u, v]` means `u` is stronger than `v`, so `v` is the weaker team and receives the incoming edge. Incrementing `indegree[u]` instead of `indegree[v]` finds teams that beat nobody rather than teams that nobody beats.

### Ignoring Isolated Teams

When `edges` is empty or some teams do not appear in any edge, those teams still have in-degree `0` and count as champion candidates. Tracking only vertices seen in `edges` fails on cases like `n = 1, edges = []` (should return `0`) or `n = 3, edges = [[0, 1]]` (should return `-1`, since team `2` is also undefeated).
