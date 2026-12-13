## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Tree Traversal (DFS / BFS)** - Visiting nodes in a tree using adjacency lists while tracking parent pointers to avoid revisiting edges
- **Modular Arithmetic** - Maintaining sums modulo $k$ so large node values never overflow 32-bit integers
- **Greedy Algorithms** - Recognizing when cutting a valid subtree immediately is always safe and optimal
- **Topological Sort (Leaf Peeling)** - Processing a tree from its leaves inward by tracking node degrees

---

## 1. Iterative Post-Order DFS

### Intuition

Root the undirected tree arbitrarily at node `0`. Because the sum of all node values in the entire tree is guaranteed to be divisible by $k$, whenever any subtree has a total sum divisible by $k$, cutting the edge between that subtree's root and its parent leaves the remaining tree's sum still divisible by $k$.

Making this cut is always greedily optimal: keeping the subtree attached to its parent adds $0 \pmod k$ to the parent's sum, so cutting it never prevents any other valid cut while strictly increasing the component count by $1$. Since $n$ can be up to $30{,}000$ and the tree can form a single long chain, an iterative bottom-up traversal (recording a pre-order via a stack and processing nodes in reverse) avoids recursion stack overflow while computing subtree remainders modulo $k$.

### Algorithm

1. Build an undirected adjacency list `adj` for the $n$ nodes from `edges`.
2. Traverse the tree starting from node `0` using an explicit stack, recording each node's `parent` and appending visited nodes to `order`.
3. Initialize `rem[i] = values[i] % k` for every node `i` (using 64-bit integers to prevent overflow when adding remainders).
4. Iterate through `order` in reverse (bottom-up post-order):
   - If `rem[u] == 0`, increment `components` (the subtree rooted at `u` forms a valid component).
   - Otherwise, if `parent[u] != -1`, add `rem[u]` into `rem[parent[u]]` modulo $k$.
5. Return `components`.

::tabs-start

```python
class Solution:
    def maxKDivisibleComponents(self, n: int, edges: List[List[int]], values: List[int], k: int) -> int:
        adj = [[] for _ in range(n)]
        for u, v in edges:
            adj[u].append(v)
            adj[v].append(u)

        parent = [-1] * n
        order = []
        stack = [0]
        while stack:
            u = stack.pop()
            order.append(u)
            for v in adj[u]:
                if v != parent[u]:
                    parent[v] = u
                    stack.append(v)

        rem = [v % k for v in values]
        components = 0
        for u in reversed(order):
            if rem[u] == 0:
                components += 1
            elif parent[u] != -1:
                rem[parent[u]] = (rem[parent[u]] + rem[u]) % k

        return components
```

```java
class Solution {
    public int maxKDivisibleComponents(int n, int[][] edges, int[] values, int k) {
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
        int[] order = new int[n];
        int[] stack = new int[n];
        int top = 0, idx = 0;
        stack[top++] = 0;

        while (top > 0) {
            int u = stack[--top];
            order[idx++] = u;
            for (int v : adj[u]) {
                if (v != parent[u]) {
                    parent[v] = u;
                    stack[top++] = v;
                }
            }
        }

        long[] rem = new long[n];
        for (int i = 0; i < n; i++) {
            rem[i] = values[i] % k;
        }

        int components = 0;
        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            if (rem[u] == 0) {
                components++;
            } else if (parent[u] != -1) {
                rem[parent[u]] = (rem[parent[u]] + rem[u]) % k;
            }
        }

        return components;
    }
}
```

```cpp
class Solution {
public:
    int maxKDivisibleComponents(int n, vector<vector<int>>& edges, vector<int>& values, int k) {
        vector<vector<int>> adj(n);
        for (const auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        vector<int> parent(n, -1);
        vector<int> order;
        order.reserve(n);
        vector<int> stack = {0};

        while (!stack.empty()) {
            int u = stack.back();
            stack.pop_back();
            order.push_back(u);
            for (int v : adj[u]) {
                if (v != parent[u]) {
                    parent[v] = u;
                    stack.push_back(v);
                }
            }
        }

        vector<long long> rem(n);
        for (int i = 0; i < n; i++) {
            rem[i] = values[i] % k;
        }

        int components = 0;
        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            if (rem[u] == 0) {
                components++;
            } else if (parent[u] != -1) {
                rem[parent[u]] = (rem[parent[u]] + rem[u]) % k;
            }
        }

        return components;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @param {number[]} values
     * @param {number} k
     * @returns {number}
     */
    maxKDivisibleComponents(n, edges, values, k) {
        const adj = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const parent = new Int32Array(n).fill(-1);
        const order = [];
        const stack = [0];

        while (stack.length > 0) {
            const u = stack.pop();
            order.push(u);
            for (const v of adj[u]) {
                if (v !== parent[u]) {
                    parent[v] = u;
                    stack.push(v);
                }
            }
        }

        const rem = values.map((v) => v % k);
        let components = 0;
        for (let i = n - 1; i >= 0; i--) {
            const u = order[i];
            if (rem[u] === 0) {
                components++;
            } else if (parent[u] !== -1) {
                rem[parent[u]] = (rem[parent[u]] + rem[u]) % k;
            }
        }

        return components;
    }
}
```

```csharp
public class Solution {
    public int MaxKDivisibleComponents(int n, int[][] edges, int[] values, int k) {
        var adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }
        foreach (var e in edges) {
            adj[e[0]].Add(e[1]);
            adj[e[1]].Add(e[0]);
        }

        var parent = new int[n];
        Array.Fill(parent, -1);
        var order = new int[n];
        var stack = new int[n];
        int top = 0, idx = 0;
        stack[top++] = 0;

        while (top > 0) {
            int u = stack[--top];
            order[idx++] = u;
            foreach (int v in adj[u]) {
                if (v != parent[u]) {
                    parent[v] = u;
                    stack[top++] = v;
                }
            }
        }

        var rem = new long[n];
        for (int i = 0; i < n; i++) {
            rem[i] = values[i] % k;
        }

        int components = 0;
        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            if (rem[u] == 0) {
                components++;
            } else if (parent[u] != -1) {
                rem[parent[u]] = (rem[parent[u]] + rem[u]) % k;
            }
        }

        return components;
    }
}
```

```go
func maxKDivisibleComponents(n int, edges [][]int, values []int, k int) int {
    adj := make([][]int, n)
    for _, e := range edges {
        adj[e[0]] = append(adj[e[0]], e[1])
        adj[e[1]] = append(adj[e[1]], e[0])
    }

    parent := make([]int, n)
    for i := range parent {
        parent[i] = -1
    }
    order := make([]int, 0, n)
    stack := []int{0}

    for len(stack) > 0 {
        u := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        order = append(order, u)
        for _, v := range adj[u] {
            if v != parent[u] {
                parent[v] = u
                stack = append(stack, v)
            }
        }
    }

    rem := make([]int64, n)
    k64 := int64(k)
    for i := 0; i < n; i++ {
        rem[i] = int64(values[i]) % k64
    }

    components := 0
    for i := n - 1; i >= 0; i-- {
        u := order[i]
        if rem[u] == 0 {
            components++
        } else if parent[u] != -1 {
            rem[parent[u]] = (rem[parent[u]] + rem[u]) % k64
        }
    }

    return components
}
```

```kotlin
class Solution {
    fun maxKDivisibleComponents(n: Int, edges: Array<IntArray>, values: IntArray, k: Int): Int {
        val adj = Array(n) { mutableListOf<Int>() }
        for (e in edges) {
            adj[e[0]].add(e[1])
            adj[e[1]].add(e[0])
        }

        val parent = IntArray(n) { -1 }
        val order = IntArray(n)
        val stack = IntArray(n)
        var top = 0
        var idx = 0
        stack[top++] = 0

        while (top > 0) {
            val u = stack[--top]
            order[idx++] = u
            for (v in adj[u]) {
                if (v != parent[u]) {
                    parent[v] = u
                    stack[top++] = v
                }
            }
        }

        val kLong = k.toLong()
        val rem = LongArray(n) { values[it].toLong() % kLong }
        var components = 0
        for (i in n - 1 downTo 0) {
            val u = order[i]
            if (rem[u] == 0L) {
                components++
            } else if (parent[u] != -1) {
                rem[parent[u]] = (rem[parent[u]] + rem[u]) % kLong
            }
        }

        return components
    }
}
```

```swift
class Solution {
    func maxKDivisibleComponents(_ n: Int, _ edges: [[Int]], _ values: [Int], _ k: Int) -> Int {
        var adj = Array(repeating: [Int](), count: n)
        for e in edges {
            adj[e[0]].append(e[1])
            adj[e[1]].append(e[0])
        }

        var parent = Array(repeating: -1, count: n)
        var order = [Int]()
        order.reserveCapacity(n)
        var stack = [0]

        while let u = stack.popLast() {
            order.append(u)
            for v in adj[u] where v != parent[u] {
                parent[v] = u
                stack.append(v)
            }
        }

        var rem = values.map { Int64($0) % Int64(k) }
        let k64 = Int64(k)
        var components = 0
        for u in order.reversed() {
            if rem[u] == 0 {
                components += 1
            } else if parent[u] != -1 {
                rem[parent[u]] = (rem[parent[u]] + rem[u]) % k64
            }
        }

        return components
    }
}
```

```rust
impl Solution {
    pub fn max_k_divisible_components(
        n: i32,
        edges: Vec<Vec<i32>>,
        values: Vec<i32>,
        k: i32,
    ) -> i32 {
        let n = n as usize;
        let mut adj = vec![vec![]; n];
        for e in edges {
            let (u, v) = (e[0] as usize, e[1] as usize);
            adj[u].push(v);
            adj[v].push(u);
        }

        let mut parent = vec![usize::MAX; n];
        let mut order = Vec::with_capacity(n);
        let mut stack = vec![0usize];

        while let Some(u) = stack.pop() {
            order.push(u);
            for &v in &adj[u] {
                if v != parent[u] {
                    parent[v] = u;
                    stack.push(v);
                }
            }
        }

        let k64 = k as i64;
        let mut rem: Vec<i64> = values.iter().map(|&v| (v as i64) % k64).collect();
        let mut components = 0;

        for &u in order.iter().rev() {
            if rem[u] == 0 {
                components += 1;
            } else if parent[u] != usize::MAX {
                rem[parent[u]] = (rem[parent[u]] + rem[u]) % k64;
            }
        }

        components
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @param {number[]} values
     * @param {number} k
     * @returns {number}
     */
    maxKDivisibleComponents(
        n: number,
        edges: number[][],
        values: number[],
        k: number,
    ): number {
        const adj: number[][] = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const parent = new Int32Array(n).fill(-1);
        const order: number[] = [];
        const stack: number[] = [0];

        while (stack.length > 0) {
            const u = stack.pop()!;
            order.push(u);
            for (const v of adj[u]) {
                if (v !== parent[u]) {
                    parent[v] = u;
                    stack.push(v);
                }
            }
        }

        const rem: number[] = values.map((v) => v % k);
        let components = 0;
        for (let i = n - 1; i >= 0; i--) {
            const u = order[i];
            if (rem[u] === 0) {
                components++;
            } else if (parent[u] !== -1) {
                rem[parent[u]] = (rem[parent[u]] + rem[u]) % k;
            }
        }

        return components;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree. Each node and each of the $n - 1$ edges is processed a constant number of times.

---

## 2. Topological Sort (Leaf Peeling / BFS)

### Intuition

Instead of rooting the tree explicitly, we can peel leaves inward using a BFS queue similar to Kahn's algorithm. Every leaf has only one remaining neighbor: if the leaf's accumulated remainder modulo $k$ is $0$, we can cut it off immediately as its own component; otherwise, we must merge its remainder into its sole remaining neighbor before peeling it away.

As neighbors lose their peeled leaves, their degrees drop until they become leaves themselves (`degree == 1`) and enter the queue. Every node is enqueued and processed exactly once, and the final remaining node is guaranteed to have remainder $0$ because the total tree sum is divisible by $k$.

### Algorithm

1. If $n = 1$, return `1` immediately (the single node has no edges and its value is divisible by $k$).
2. Build the adjacency list `adj`, track each node's `degree`, and initialize `rem[i] = values[i] % k`.
3. Enqueue all nodes with `degree[i] == 1` into a BFS queue, and maintain a `visited` array to mark peeled nodes.
4. While the queue is not empty:
   - Pop node `u` and mark `visited[u] = true`.
   - If `rem[u] == 0`, increment `components`.
   - For each unvisited neighbor `v` of `u`:
     - Add `rem[u]` into `rem[v]` modulo $k$.
     - Decrement `degree[v]`, and if `degree[v] == 1`, push `v` into the queue.
5. Return `components`.

::tabs-start

```python
class Solution:
    def maxKDivisibleComponents(self, n: int, edges: List[List[int]], values: List[int], k: int) -> int:
        if n == 1:
            return 1

        adj = [[] for _ in range(n)]
        degree = [0] * n
        for u, v in edges:
            adj[u].append(v)
            adj[v].append(u)
            degree[u] += 1
            degree[v] += 1

        rem = [v % k for v in values]
        visited = [False] * n
        queue = deque(i for i in range(n) if degree[i] == 1)
        components = 0

        while queue:
            u = queue.popleft()
            visited[u] = True
            if rem[u] == 0:
                components += 1
            for v in adj[u]:
                if not visited[v]:
                    rem[v] = (rem[v] + rem[u]) % k
                    degree[v] -= 1
                    if degree[v] == 1:
                        queue.append(v)

        return components
```

```java
class Solution {
    public int maxKDivisibleComponents(int n, int[][] edges, int[] values, int k) {
        if (n == 1) {
            return 1;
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

        long[] rem = new long[n];
        Queue<Integer> queue = new ArrayDeque<>();
        for (int i = 0; i < n; i++) {
            rem[i] = values[i] % k;
            if (degree[i] == 1) {
                queue.offer(i);
            }
        }

        boolean[] visited = new boolean[n];
        int components = 0;

        while (!queue.isEmpty()) {
            int u = queue.poll();
            visited[u] = true;
            if (rem[u] == 0) {
                components++;
            }
            for (int v : adj[u]) {
                if (!visited[v]) {
                    rem[v] = (rem[v] + rem[u]) % k;
                    if (--degree[v] == 1) {
                        queue.offer(v);
                    }
                }
            }
        }

        return components;
    }
}
```

```cpp
class Solution {
public:
    int maxKDivisibleComponents(int n, vector<vector<int>>& edges, vector<int>& values, int k) {
        if (n == 1) {
            return 1;
        }

        vector<vector<int>> adj(n);
        vector<int> degree(n, 0);
        for (const auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
            degree[e[0]]++;
            degree[e[1]]++;
        }

        vector<long long> rem(n);
        queue<int> q;
        for (int i = 0; i < n; i++) {
            rem[i] = values[i] % k;
            if (degree[i] == 1) {
                q.push(i);
            }
        }

        vector<bool> visited(n, false);
        int components = 0;

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            visited[u] = true;
            if (rem[u] == 0) {
                components++;
            }
            for (int v : adj[u]) {
                if (!visited[v]) {
                    rem[v] = (rem[v] + rem[u]) % k;
                    if (--degree[v] == 1) {
                        q.push(v);
                    }
                }
            }
        }

        return components;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @param {number[]} values
     * @param {number} k
     * @returns {number}
     */
    maxKDivisibleComponents(n, edges, values, k) {
        if (n === 1) {
            return 1;
        }

        const adj = Array.from({ length: n }, () => []);
        const degree = new Int32Array(n);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
            degree[u]++;
            degree[v]++;
        }

        const rem = values.map((v) => v % k);
        const visited = new Uint8Array(n);
        const queue = [];
        for (let i = 0; i < n; i++) {
            if (degree[i] === 1) {
                queue.push(i);
            }
        }

        let head = 0;
        let components = 0;

        while (head < queue.length) {
            const u = queue[head++];
            visited[u] = 1;
            if (rem[u] === 0) {
                components++;
            }
            for (const v of adj[u]) {
                if (!visited[v]) {
                    rem[v] = (rem[v] + rem[u]) % k;
                    degree[v]--;
                    if (degree[v] === 1) {
                        queue.push(v);
                    }
                }
            }
        }

        return components;
    }
}
```

```csharp
public class Solution {
    public int MaxKDivisibleComponents(int n, int[][] edges, int[] values, int k) {
        if (n == 1) {
            return 1;
        }

        var adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }
        var degree = new int[n];
        foreach (var e in edges) {
            adj[e[0]].Add(e[1]);
            adj[e[1]].Add(e[0]);
            degree[e[0]]++;
            degree[e[1]]++;
        }

        var rem = new long[n];
        var queue = new Queue<int>();
        for (int i = 0; i < n; i++) {
            rem[i] = values[i] % k;
            if (degree[i] == 1) {
                queue.Enqueue(i);
            }
        }

        var visited = new bool[n];
        int components = 0;

        while (queue.Count > 0) {
            int u = queue.Dequeue();
            visited[u] = true;
            if (rem[u] == 0) {
                components++;
            }
            foreach (int v in adj[u]) {
                if (!visited[v]) {
                    rem[v] = (rem[v] + rem[u]) % k;
                    if (--degree[v] == 1) {
                        queue.Enqueue(v);
                    }
                }
            }
        }

        return components;
    }
}
```

```go
func maxKDivisibleComponents(n int, edges [][]int, values []int, k int) int {
    if n == 1 {
        return 1
    }

    adj := make([][]int, n)
    degree := make([]int, n)
    for _, e := range edges {
        adj[e[0]] = append(adj[e[0]], e[1])
        adj[e[1]] = append(adj[e[1]], e[0])
        degree[e[0]]++
        degree[e[1]]++
    }

    rem := make([]int64, n)
    k64 := int64(k)
    queue := make([]int, 0, n)
    for i := 0; i < n; i++ {
        rem[i] = int64(values[i]) % k64
        if degree[i] == 1 {
            queue = append(queue, i)
        }
    }

    visited := make([]bool, n)
    components := 0

    for head := 0; head < len(queue); head++ {
        u := queue[head]
        visited[u] = true
        if rem[u] == 0 {
            components++
        }
        for _, v := range adj[u] {
            if !visited[v] {
                rem[v] = (rem[v] + rem[u]) % k64
                degree[v]--
                if degree[v] == 1 {
                    queue = append(queue, v)
                }
            }
        }
    }

    return components
}
```

```kotlin
class Solution {
    fun maxKDivisibleComponents(n: Int, edges: Array<IntArray>, values: IntArray, k: Int): Int {
        if (n == 1) {
            return 1
        }

        val adj = Array(n) { mutableListOf<Int>() }
        val degree = IntArray(n)
        for (e in edges) {
            adj[e[0]].add(e[1])
            adj[e[1]].add(e[0])
            degree[e[0]]++
            degree[e[1]]++
        }

        val kLong = k.toLong()
        val rem = LongArray(n)
        val queue = ArrayDeque<Int>()
        for (i in 0 until n) {
            rem[i] = values[i].toLong() % kLong
            if (degree[i] == 1) {
                queue.addLast(i)
            }
        }

        val visited = BooleanArray(n)
        var components = 0

        while (queue.isNotEmpty()) {
            val u = queue.removeFirst()
            visited[u] = true
            if (rem[u] == 0L) {
                components++
            }
            for (v in adj[u]) {
                if (!visited[v]) {
                    rem[v] = (rem[v] + rem[u]) % kLong
                    if (--degree[v] == 1) {
                        queue.addLast(v)
                    }
                }
            }
        }

        return components
    }
}
```

```swift
class Solution {
    func maxKDivisibleComponents(_ n: Int, _ edges: [[Int]], _ values: [Int], _ k: Int) -> Int {
        if n == 1 {
            return 1
        }

        var adj = Array(repeating: [Int](), count: n)
        var degree = Array(repeating: 0, count: n)
        for e in edges {
            adj[e[0]].append(e[1])
            adj[e[1]].append(e[0])
            degree[e[0]] += 1
            degree[e[1]] += 1
        }

        let k64 = Int64(k)
        var rem = values.map { Int64($0) % k64 }
        var queue = [Int]()
        queue.reserveCapacity(n)
        for i in 0..<n where degree[i] == 1 {
            queue.append(i)
        }

        var visited = Array(repeating: false, count: n)
        var head = 0
        var components = 0

        while head < queue.count {
            let u = queue[head]
            head += 1
            visited[u] = true
            if rem[u] == 0 {
                components += 1
            }
            for v in adj[u] where !visited[v] {
                rem[v] = (rem[v] + rem[u]) % k64
                degree[v] -= 1
                if degree[v] == 1 {
                    queue.append(v)
                }
            }
        }

        return components
    }
}
```

```rust
impl Solution {
    pub fn max_k_divisible_components(
        n: i32,
        edges: Vec<Vec<i32>>,
        values: Vec<i32>,
        k: i32,
    ) -> i32 {
        use std::collections::VecDeque;

        let n = n as usize;
        if n == 1 {
            return 1;
        }

        let mut adj = vec![vec![]; n];
        let mut degree = vec![0usize; n];
        for e in edges {
            let (u, v) = (e[0] as usize, e[1] as usize);
            adj[u].push(v);
            adj[v].push(u);
            degree[u] += 1;
            degree[v] += 1;
        }

        let k64 = k as i64;
        let mut rem: Vec<i64> = values.iter().map(|&v| (v as i64) % k64).collect();
        let mut queue = VecDeque::new();
        for i in 0..n {
            if degree[i] == 1 {
                queue.push_back(i);
            }
        }

        let mut visited = vec![false; n];
        let mut components = 0;

        while let Some(u) = queue.pop_front() {
            visited[u] = true;
            if rem[u] == 0 {
                components += 1;
            }
            for &v in &adj[u] {
                if !visited[v] {
                    rem[v] = (rem[v] + rem[u]) % k64;
                    degree[v] -= 1;
                    if degree[v] == 1 {
                        queue.push_back(v);
                    }
                }
            }
        }

        components
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @param {number[]} values
     * @param {number} k
     * @returns {number}
     */
    maxKDivisibleComponents(
        n: number,
        edges: number[][],
        values: number[],
        k: number,
    ): number {
        if (n === 1) {
            return 1;
        }

        const adj: number[][] = Array.from({ length: n }, () => []);
        const degree = new Int32Array(n);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
            degree[u]++;
            degree[v]++;
        }

        const rem: number[] = values.map((v) => v % k);
        const visited = new Uint8Array(n);
        const queue: number[] = [];
        for (let i = 0; i < n; i++) {
            if (degree[i] === 1) {
                queue.push(i);
            }
        }

        let head = 0;
        let components = 0;

        while (head < queue.length) {
            const u = queue[head++];
            visited[u] = 1;
            if (rem[u] === 0) {
                components++;
            }
            for (const v of adj[u]) {
                if (!visited[v]) {
                    rem[v] = (rem[v] + rem[u]) % k;
                    degree[v]--;
                    if (degree[v] === 1) {
                        queue.push(v);
                    }
                }
            }
        }

        return components;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree. Each node is pushed onto and popped from the queue once, and each edge is inspected at most twice.

---

## Common Pitfalls

### 32-Bit Integer Overflow When Summing Subtrees

Each node value can be up to $10^9$ and there can be up to $30{,}000$ nodes, so accumulating raw subtree sums in a 32-bit signed integer easily overflows. Always take values modulo $k$ and use 64-bit integers (`long`, `long long`, `int64`, `i64`) when adding remainders before applying `% k`.

### Recursion Stack Overflow on Skewed Trees

When $n = 30{,}000$ and the tree is a single linear path, a naive recursive DFS reaches depth $30{,}000$, which exceeds default call-stack limits in Python, JavaScript, and Java. Use an explicit stack for iterative post-order traversal or BFS leaf peeling to stay strictly $O(1)$ in call-stack depth.

### Forgetting the Single-Node Edge Case in Leaf Peeling

When $n = 1$, there are no edges, so node `0` has `degree[0] == 0` instead of `1`. In the BFS leaf-peeling approach, handle `n == 1` upfront by returning `1`, otherwise the queue starts empty and returns `0`.
