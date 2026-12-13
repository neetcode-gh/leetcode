## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Tree Representation** - Building an undirected adjacency list from an edge list and avoiding parent revisits
- **Breadth First Search (BFS)** - Computing node depths, parent pointers, and level-order traversals in a tree
- **Bottom-Up Tree DP (Post-Order Traversal)** - Aggregating subtree information from leaves back to the root

---

## 1. Two-Phase Traversal (Bob's Path + Alice BFS)

### Intuition

Because the graph is a tree, Bob's route from `bob` to root `0` is completely fixed—there is only one simple path between any two nodes in a tree. If we first root the tree at `0` using BFS to record each node's `parent` and `depth` (which is also the exact second Alice reaches that node), we can walk up `parent` pointers from `bob` to `0` to compute `bobTime[u]`, the second Bob arrives at node `u`. Once `bobTime` is known, we sweep down the tree in topological (BFS) order: at each node `u`, Alice earns `amount[u]` if `depth[u] < bobTime[u]`, `amount[u] / 2` if they arrive together, and `0` if Bob arrived earlier. Taking the maximum cumulative income over all leaves (`u != 0` with degree `1`) yields the answer.

### Algorithm

1. Build an undirected adjacency list `adj` from `edges`.
2. Run a BFS from node `0` to record `order`, `parent[u]`, and `depth[u]` for every node.
3. Initialize `bobTime` of size `n` with `n` (representing never visited by Bob). Walk `u` from `bob` up to `0` via `parent[u]`, setting `bobTime[u] = t` and incrementing `t`.
4. Initialize `profit` of size `n` and `res = -infinity`. Iterate through `u` in `order`:
   - Determine Alice's `gain` at `u` by comparing `depth[u]` against `bobTime[u]`.
   - Set `profit[u] = gain + (0 if u == 0 else profit[parent[u]])`.
   - If `u != 0` and `adj[u].length == 1` (a leaf), update `res = max(res, profit[u])`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def mostProfitablePath(self, edges: List[List[int]], bob: int, amount: List[int]) -> int:
        n = len(amount)
        adj = [[] for _ in range(n)]
        for u, v in edges:
            adj[u].append(v)
            adj[v].append(u)

        parent = [-1] * n
        depth = [0] * n
        order = [0]
        head = 0
        while head < len(order):
            u = order[head]
            head += 1
            for v in adj[u]:
                if v != parent[u]:
                    parent[v] = u
                    depth[v] = depth[u] + 1
                    order.append(v)

        bobTime = [n] * n
        u, t = bob, 0
        while u != -1:
            bobTime[u] = t
            t += 1
            u = parent[u]

        profit = [0] * n
        res = -10**18
        for u in order:
            if depth[u] < bobTime[u]:
                gain = amount[u]
            elif depth[u] == bobTime[u]:
                gain = amount[u] // 2
            else:
                gain = 0

            profit[u] = gain + (0 if u == 0 else profit[parent[u]])
            if u != 0 and len(adj[u]) == 1:
                res = max(res, profit[u])

        return res
```

```java
class Solution {
    public int mostProfitablePath(int[][] edges, int bob, int[] amount) {
        int n = amount.length;
        List<Integer>[] adj = new ArrayList[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
        }
        for (int[] e : edges) {
            adj[e[0]].add(e[1]);
            adj[e[1]].add(e[0]);
        }

        int[] parent = new int[n];
        int[] depth = new int[n];
        Arrays.fill(parent, -1);
        int[] order = new int[n];
        int tail = 0;
        order[tail++] = 0;

        for (int head = 0; head < tail; head++) {
            int u = order[head];
            for (int v : adj[u]) {
                if (v != parent[u]) {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    order[tail++] = v;
                }
            }
        }

        int[] bobTime = new int[n];
        Arrays.fill(bobTime, n);
        for (int u = bob, t = 0; u != -1; u = parent[u], t++) {
            bobTime[u] = t;
        }

        int[] profit = new int[n];
        int res = Integer.MIN_VALUE;
        for (int u : order) {
            int gain = 0;
            if (depth[u] < bobTime[u]) {
                gain = amount[u];
            } else if (depth[u] == bobTime[u]) {
                gain = amount[u] / 2;
            }
            profit[u] = gain + (u == 0 ? 0 : profit[parent[u]]);
            if (u != 0 && adj[u].size() == 1) {
                res = Math.max(res, profit[u]);
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int mostProfitablePath(vector<vector<int>>& edges, int bob, vector<int>& amount) {
        int n = amount.size();
        vector<vector<int>> adj(n);
        for (const auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        vector<int> parent(n, -1), depth(n, 0);
        vector<int> order;
        order.reserve(n);
        order.push_back(0);

        for (int head = 0; head < (int)order.size(); head++) {
            int u = order[head];
            for (int v : adj[u]) {
                if (v != parent[u]) {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    order.push_back(v);
                }
            }
        }

        vector<int> bobTime(n, n);
        for (int u = bob, t = 0; u != -1; u = parent[u], t++) {
            bobTime[u] = t;
        }

        vector<int> profit(n, 0);
        int res = INT_MIN;
        for (int u : order) {
            int gain = 0;
            if (depth[u] < bobTime[u]) {
                gain = amount[u];
            } else if (depth[u] == bobTime[u]) {
                gain = amount[u] / 2;
            }
            profit[u] = gain + (u == 0 ? 0 : profit[parent[u]]);
            if (u != 0 && adj[u].size() == 1) {
                res = max(res, profit[u]);
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} edges
     * @param {number} bob
     * @param {number[]} amount
     * @return {number}
     */
    mostProfitablePath(edges, bob, amount) {
        const n = amount.length;
        const adj = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const parent = new Array(n).fill(-1);
        const depth = new Array(n).fill(0);
        const order = [0];

        for (let head = 0; head < order.length; head++) {
            const u = order[head];
            for (const v of adj[u]) {
                if (v !== parent[u]) {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    order.push(v);
                }
            }
        }

        const bobTime = new Array(n).fill(n);
        for (let u = bob, t = 0; u !== -1; u = parent[u], t++) {
            bobTime[u] = t;
        }

        const profit = new Array(n).fill(0);
        let res = -Infinity;
        for (const u of order) {
            let gain = 0;
            if (depth[u] < bobTime[u]) {
                gain = amount[u];
            } else if (depth[u] === bobTime[u]) {
                gain = amount[u] / 2;
            }
            profit[u] = gain + (u === 0 ? 0 : profit[parent[u]]);
            if (u !== 0 && adj[u].length === 1) {
                res = Math.max(res, profit[u]);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MostProfitablePath(int[][] edges, int bob, int[] amount) {
        int n = amount.Length;
        var adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }
        foreach (var e in edges) {
            adj[e[0]].Add(e[1]);
            adj[e[1]].Add(e[0]);
        }

        int[] parent = new int[n];
        int[] depth = new int[n];
        Array.Fill(parent, -1);
        int[] order = new int[n];
        int tail = 0;
        order[tail++] = 0;

        for (int head = 0; head < tail; head++) {
            int u = order[head];
            foreach (int v in adj[u]) {
                if (v != parent[u]) {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    order[tail++] = v;
                }
            }
        }

        int[] bobTime = new int[n];
        Array.Fill(bobTime, n);
        for (int u = bob, t = 0; u != -1; u = parent[u], t++) {
            bobTime[u] = t;
        }

        int[] profit = new int[n];
        int res = int.MinValue;
        foreach (int u in order) {
            int gain = 0;
            if (depth[u] < bobTime[u]) {
                gain = amount[u];
            } else if (depth[u] == bobTime[u]) {
                gain = amount[u] / 2;
            }
            profit[u] = gain + (u == 0 ? 0 : profit[parent[u]]);
            if (u != 0 && adj[u].Count == 1) {
                res = Math.Max(res, profit[u]);
            }
        }

        return res;
    }
}
```

```go
func mostProfitablePath(edges [][]int, bob int, amount []int) int {
	n := len(amount)
	adj := make([][]int, n)
	for _, e := range edges {
		adj[e[0]] = append(adj[e[0]], e[1])
		adj[e[1]] = append(adj[e[1]], e[0])
	}

	parent := make([]int, n)
	depth := make([]int, n)
	for i := range parent {
		parent[i] = -1
	}

	order := make([]int, 0, n)
	order = append(order, 0)
	for head := 0; head < len(order); head++ {
		u := order[head]
		for _, v := range adj[u] {
			if v != parent[u] {
				parent[v] = u
				depth[v] = depth[u] + 1
				order = append(order, v)
			}
		}
	}

	bobTime := make([]int, n)
	for i := range bobTime {
		bobTime[i] = n
	}
	for u, t := bob, 0; u != -1; u, t = parent[u], t+1 {
		bobTime[u] = t
	}

	profit := make([]int, n)
	res := -(1 << 31)
	for _, u := range order {
		gain := 0
		if depth[u] < bobTime[u] {
			gain = amount[u]
		} else if depth[u] == bobTime[u] {
			gain = amount[u] / 2
		}
		profit[u] = gain
		if u != 0 {
			profit[u] += profit[parent[u]]
		}
		if u != 0 && len(adj[u]) == 1 && profit[u] > res {
			res = profit[u]
		}
	}

	return res
}
```

```kotlin
class Solution {
    fun mostProfitablePath(edges: Array<IntArray>, bob: Int, amount: IntArray): Int {
        val n = amount.size
        val adj = Array(n) { mutableListOf<Int>() }
        for (e in edges) {
            adj[e[0]].add(e[1])
            adj[e[1]].add(e[0])
        }

        val parent = IntArray(n) { -1 }
        val depth = IntArray(n)
        val order = IntArray(n)
        var tail = 0
        order[tail++] = 0

        var head = 0
        while (head < tail) {
            val u = order[head++]
            for (v in adj[u]) {
                if (v != parent[u]) {
                    parent[v] = u
                    depth[v] = depth[u] + 1
                    order[tail++] = v
                }
            }
        }

        val bobTime = IntArray(n) { n }
        var cur = bob
        var t = 0
        while (cur != -1) {
            bobTime[cur] = t++
            cur = parent[cur]
        }

        val profit = IntArray(n)
        var res = Int.MIN_VALUE
        for (u in order) {
            val gain = when {
                depth[u] < bobTime[u] -> amount[u]
                depth[u] == bobTime[u] -> amount[u] / 2
                else -> 0
            }
            profit[u] = gain + if (u == 0) 0 else profit[parent[u]]
            if (u != 0 && adj[u].size == 1) {
                res = maxOf(res, profit[u])
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func mostProfitablePath(_ edges: [[Int]], _ bob: Int, _ amount: [Int]) -> Int {
        let n = amount.count
        var adj = Array(repeating: [Int](), count: n)
        for e in edges {
            adj[e[0]].append(e[1])
            adj[e[1]].append(e[0])
        }

        var parent = Array(repeating: -1, count: n)
        var depth = Array(repeating: 0, count: n)
        var order = [0]
        order.reserveCapacity(n)
        var head = 0

        while head < order.count {
            let u = order[head]
            head += 1
            for v in adj[u] where v != parent[u] {
                parent[v] = u
                depth[v] = depth[u] + 1
                order.append(v)
            }
        }

        var bobTime = Array(repeating: n, count: n)
        var cur = bob
        var t = 0
        while cur != -1 {
            bobTime[cur] = t
            t += 1
            cur = parent[cur]
        }

        var profit = Array(repeating: 0, count: n)
        var res = Int.min
        for u in order {
            let gain: Int
            if depth[u] < bobTime[u] {
                gain = amount[u]
            } else if depth[u] == bobTime[u] {
                gain = amount[u] / 2
            } else {
                gain = 0
            }
            profit[u] = gain + (u == 0 ? 0 : profit[parent[u]])
            if u != 0 && adj[u].count == 1 {
                res = max(res, profit[u])
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn most_profitable_path(edges: Vec<Vec<i32>>, bob: i32, amount: Vec<i32>) -> i32 {
        let n = amount.len();
        let mut adj = vec![Vec::new(); n];
        for e in edges {
            let (u, v) = (e[0] as usize, e[1] as usize);
            adj[u].push(v);
            adj[v].push(u);
        }

        let mut parent = vec![n; n];
        let mut depth = vec![0usize; n];
        let mut order = Vec::with_capacity(n);
        order.push(0usize);
        let mut head = 0;

        while head < order.len() {
            let u = order[head];
            head += 1;
            for &v in &adj[u] {
                if v != parent[u] {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    order.push(v);
                }
            }
        }

        let mut bob_time = vec![n; n];
        let mut cur = bob as usize;
        let mut t = 0usize;
        while cur != n {
            bob_time[cur] = t;
            t += 1;
            cur = parent[cur];
        }

        let mut profit = vec![0i32; n];
        let mut res = i32::MIN;
        for &u in &order {
            let gain = if depth[u] < bob_time[u] {
                amount[u]
            } else if depth[u] == bob_time[u] {
                amount[u] / 2
            } else {
                0
            };
            profit[u] = gain + if u == 0 { 0 } else { profit[parent[u]] };
            if u != 0 && adj[u].len() == 1 {
                res = res.max(profit[u]);
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} edges
     * @param {number} bob
     * @param {number[]} amount
     * @return {number}
     */
    mostProfitablePath(
        edges: number[][],
        bob: number,
        amount: number[],
    ): number {
        const n = amount.length;
        const adj: number[][] = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const parent: number[] = new Array(n).fill(-1);
        const depth: number[] = new Array(n).fill(0);
        const order: number[] = [0];

        for (let head = 0; head < order.length; head++) {
            const u = order[head];
            for (const v of adj[u]) {
                if (v !== parent[u]) {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    order.push(v);
                }
            }
        }

        const bobTime: number[] = new Array(n).fill(n);
        for (let u = bob, t = 0; u !== -1; u = parent[u], t++) {
            bobTime[u] = t;
        }

        const profit: number[] = new Array(n).fill(0);
        let res = -Infinity;
        for (const u of order) {
            let gain = 0;
            if (depth[u] < bobTime[u]) {
                gain = amount[u];
            } else if (depth[u] === bobTime[u]) {
                gain = amount[u] / 2;
            }
            profit[u] = gain + (u === 0 ? 0 : profit[parent[u]]);
            if (u !== 0 && adj[u].length === 1) {
                res = Math.max(res, profit[u]);
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree. Building the adjacency list, BFS traversal, tracing Bob's path, and propagating profits each run in linear time and space.

---

## 2. Bottom-Up Tree DP (Iterative Post-Order DFS)

### Intuition

Notice that Bob visits a node `u` if and only if `bob` lies inside `u`'s subtree, and the time Bob arrives at `u` is simply the upward distance from `bob` to `u`. That means we can compute both Bob's arrival time `distFromBob[u]` and Alice's best subtree income `dp[u]` in a single bottom-up pass! Using an iterative DFS to produce a root-to-leaf order and then iterating in reverse gives a stack-safe post-order traversal (even on a skewed $10^5$-node tree) where every child's values are ready before its parent's.

### Algorithm

1. Build the undirected adjacency list `adj` from `edges`.
2. Run an iterative DFS with an explicit stack from root `0` to populate `parent`, `depth`, and `order`.
3. Initialize `distFromBob` of size `n` to `n` (with `distFromBob[bob] = 0`) and `dp` of size `n`.
4. Iterate `u` in reverse `order` (post-order):
   - Loop over all children `v` of `u` (`v != parent[u]`):
     - Track the maximum child profit `bestChild`.
     - Update `distFromBob[u] = min(distFromBob[u], distFromBob[v] + 1)`.
   - Compute Alice's `gain` at `u` by comparing `depth[u]` with `distFromBob[u]`.
   - Set `dp[u] = gain` if `u` has no children, otherwise `gain + bestChild`.
5. Return `dp[0]`.

::tabs-start

```python
class Solution:
    def mostProfitablePath(self, edges: List[List[int]], bob: int, amount: List[int]) -> int:
        n = len(amount)
        adj = [[] for _ in range(n)]
        for u, v in edges:
            adj[u].append(v)
            adj[v].append(u)

        parent = [-1] * n
        depth = [0] * n
        order = []
        stack = [0]
        while stack:
            u = stack.pop()
            order.append(u)
            for v in adj[u]:
                if v != parent[u]:
                    parent[v] = u
                    depth[v] = depth[u] + 1
                    stack.append(v)

        distFromBob = [n] * n
        distFromBob[bob] = 0
        dp = [0] * n

        for u in reversed(order):
            bestChild = -10**18
            hasChild = False
            for v in adj[u]:
                if v == parent[u]:
                    continue
                hasChild = True
                if dp[v] > bestChild:
                    bestChild = dp[v]
                if distFromBob[v] + 1 < distFromBob[u]:
                    distFromBob[u] = distFromBob[v] + 1

            if depth[u] < distFromBob[u]:
                gain = amount[u]
            elif depth[u] == distFromBob[u]:
                gain = amount[u] // 2
            else:
                gain = 0

            dp[u] = gain + (bestChild if hasChild else 0)

        return dp[0]
```

```java
class Solution {
    public int mostProfitablePath(int[][] edges, int bob, int[] amount) {
        int n = amount.length;
        List<Integer>[] adj = new ArrayList[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new ArrayList<>();
        }
        for (int[] e : edges) {
            adj[e[0]].add(e[1]);
            adj[e[1]].add(e[0]);
        }

        int[] parent = new int[n];
        int[] depth = new int[n];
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
                    depth[v] = depth[u] + 1;
                    stack[top++] = v;
                }
            }
        }

        int[] distFromBob = new int[n];
        Arrays.fill(distFromBob, n);
        distFromBob[bob] = 0;
        int[] dp = new int[n];

        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            int bestChild = Integer.MIN_VALUE;
            boolean hasChild = false;
            for (int v : adj[u]) {
                if (v == parent[u]) {
                    continue;
                }
                hasChild = true;
                bestChild = Math.max(bestChild, dp[v]);
                distFromBob[u] = Math.min(distFromBob[u], distFromBob[v] + 1);
            }

            int gain = 0;
            if (depth[u] < distFromBob[u]) {
                gain = amount[u];
            } else if (depth[u] == distFromBob[u]) {
                gain = amount[u] / 2;
            }
            dp[u] = gain + (hasChild ? bestChild : 0);
        }

        return dp[0];
    }
}
```

```cpp
class Solution {
public:
    int mostProfitablePath(vector<vector<int>>& edges, int bob, vector<int>& amount) {
        int n = amount.size();
        vector<vector<int>> adj(n);
        for (const auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        vector<int> parent(n, -1), depth(n, 0), order;
        order.reserve(n);
        vector<int> stk = {0};

        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            order.push_back(u);
            for (int v : adj[u]) {
                if (v != parent[u]) {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    stk.push_back(v);
                }
            }
        }

        vector<int> distFromBob(n, n);
        distFromBob[bob] = 0;
        vector<int> dp(n, 0);

        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            int bestChild = INT_MIN;
            bool hasChild = false;
            for (int v : adj[u]) {
                if (v == parent[u]) {
                    continue;
                }
                hasChild = true;
                bestChild = max(bestChild, dp[v]);
                distFromBob[u] = min(distFromBob[u], distFromBob[v] + 1);
            }

            int gain = 0;
            if (depth[u] < distFromBob[u]) {
                gain = amount[u];
            } else if (depth[u] == distFromBob[u]) {
                gain = amount[u] / 2;
            }
            dp[u] = gain + (hasChild ? bestChild : 0);
        }

        return dp[0];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} edges
     * @param {number} bob
     * @param {number[]} amount
     * @return {number}
     */
    mostProfitablePath(edges, bob, amount) {
        const n = amount.length;
        const adj = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const parent = new Array(n).fill(-1);
        const depth = new Array(n).fill(0);
        const order = [];
        const stack = [0];

        while (stack.length > 0) {
            const u = stack.pop();
            order.push(u);
            for (const v of adj[u]) {
                if (v !== parent[u]) {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    stack.push(v);
                }
            }
        }

        const distFromBob = new Array(n).fill(n);
        distFromBob[bob] = 0;
        const dp = new Array(n).fill(0);

        for (let i = n - 1; i >= 0; i--) {
            const u = order[i];
            let bestChild = -Infinity;
            let hasChild = false;
            for (const v of adj[u]) {
                if (v === parent[u]) {
                    continue;
                }
                hasChild = true;
                if (dp[v] > bestChild) {
                    bestChild = dp[v];
                }
                if (distFromBob[v] + 1 < distFromBob[u]) {
                    distFromBob[u] = distFromBob[v] + 1;
                }
            }

            let gain = 0;
            if (depth[u] < distFromBob[u]) {
                gain = amount[u];
            } else if (depth[u] === distFromBob[u]) {
                gain = amount[u] / 2;
            }
            dp[u] = gain + (hasChild ? bestChild : 0);
        }

        return dp[0];
    }
}
```

```csharp
public class Solution {
    public int MostProfitablePath(int[][] edges, int bob, int[] amount) {
        int n = amount.Length;
        var adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }
        foreach (var e in edges) {
            adj[e[0]].Add(e[1]);
            adj[e[1]].Add(e[0]);
        }

        int[] parent = new int[n];
        int[] depth = new int[n];
        Array.Fill(parent, -1);
        int[] order = new int[n];
        var stack = new Stack<int>();
        stack.Push(0);
        int idx = 0;

        while (stack.Count > 0) {
            int u = stack.Pop();
            order[idx++] = u;
            foreach (int v in adj[u]) {
                if (v != parent[u]) {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    stack.Push(v);
                }
            }
        }

        int[] distFromBob = new int[n];
        Array.Fill(distFromBob, n);
        distFromBob[bob] = 0;
        int[] dp = new int[n];

        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            int bestChild = int.MinValue;
            bool hasChild = false;
            foreach (int v in adj[u]) {
                if (v == parent[u]) {
                    continue;
                }
                hasChild = true;
                bestChild = Math.Max(bestChild, dp[v]);
                distFromBob[u] = Math.Min(distFromBob[u], distFromBob[v] + 1);
            }

            int gain = 0;
            if (depth[u] < distFromBob[u]) {
                gain = amount[u];
            } else if (depth[u] == distFromBob[u]) {
                gain = amount[u] / 2;
            }
            dp[u] = gain + (hasChild ? bestChild : 0);
        }

        return dp[0];
    }
}
```

```go
func mostProfitablePath(edges [][]int, bob int, amount []int) int {
	n := len(amount)
	adj := make([][]int, n)
	for _, e := range edges {
		adj[e[0]] = append(adj[e[0]], e[1])
		adj[e[1]] = append(adj[e[1]], e[0])
	}

	parent := make([]int, n)
	depth := make([]int, n)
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
				depth[v] = depth[u] + 1
				stack = append(stack, v)
			}
		}
	}

	distFromBob := make([]int, n)
	for i := range distFromBob {
		distFromBob[i] = n
	}
	distFromBob[bob] = 0
	dp := make([]int, n)

	for i := n - 1; i >= 0; i-- {
		u := order[i]
		bestChild := -(1 << 31)
		hasChild := false
		for _, v := range adj[u] {
			if v == parent[u] {
				continue
			}
			hasChild = true
			if dp[v] > bestChild {
				bestChild = dp[v]
			}
			if distFromBob[v]+1 < distFromBob[u] {
				distFromBob[u] = distFromBob[v] + 1
			}
		}

		gain := 0
		if depth[u] < distFromBob[u] {
			gain = amount[u]
		} else if depth[u] == distFromBob[u] {
			gain = amount[u] / 2
		}
		dp[u] = gain
		if hasChild {
			dp[u] += bestChild
		}
	}

	return dp[0]
}
```

```kotlin
class Solution {
    fun mostProfitablePath(edges: Array<IntArray>, bob: Int, amount: IntArray): Int {
        val n = amount.size
        val adj = Array(n) { mutableListOf<Int>() }
        for (e in edges) {
            adj[e[0]].add(e[1])
            adj[e[1]].add(e[0])
        }

        val parent = IntArray(n) { -1 }
        val depth = IntArray(n)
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
                    depth[v] = depth[u] + 1
                    stack[top++] = v
                }
            }
        }

        val distFromBob = IntArray(n) { n }
        distFromBob[bob] = 0
        val dp = IntArray(n)

        for (i in n - 1 downTo 0) {
            val u = order[i]
            var bestChild = Int.MIN_VALUE
            var hasChild = false
            for (v in adj[u]) {
                if (v == parent[u]) continue
                hasChild = true
                bestChild = maxOf(bestChild, dp[v])
                distFromBob[u] = minOf(distFromBob[u], distFromBob[v] + 1)
            }

            val gain = when {
                depth[u] < distFromBob[u] -> amount[u]
                depth[u] == distFromBob[u] -> amount[u] / 2
                else -> 0
            }
            dp[u] = gain + if (hasChild) bestChild else 0
        }

        return dp[0]
    }
}
```

```swift
class Solution {
    func mostProfitablePath(_ edges: [[Int]], _ bob: Int, _ amount: [Int]) -> Int {
        let n = amount.count
        var adj = Array(repeating: [Int](), count: n)
        for e in edges {
            adj[e[0]].append(e[1])
            adj[e[1]].append(e[0])
        }

        var parent = Array(repeating: -1, count: n)
        var depth = Array(repeating: 0, count: n)
        var order = [Int]()
        order.reserveCapacity(n)
        var stack = [0]

        while let u = stack.popLast() {
            order.append(u)
            for v in adj[u] where v != parent[u] {
                parent[v] = u
                depth[v] = depth[u] + 1
                stack.append(v)
            }
        }

        var distFromBob = Array(repeating: n, count: n)
        distFromBob[bob] = 0
        var dp = Array(repeating: 0, count: n)

        for u in order.reversed() {
            var bestChild = Int.min
            var hasChild = false
            for v in adj[u] where v != parent[u] {
                hasChild = true
                bestChild = max(bestChild, dp[v])
                distFromBob[u] = min(distFromBob[u], distFromBob[v] + 1)
            }

            let gain: Int
            if depth[u] < distFromBob[u] {
                gain = amount[u]
            } else if depth[u] == distFromBob[u] {
                gain = amount[u] / 2
            } else {
                gain = 0
            }
            dp[u] = gain + (hasChild ? bestChild : 0)
        }

        return dp[0]
    }
}
```

```rust
impl Solution {
    pub fn most_profitable_path(edges: Vec<Vec<i32>>, bob: i32, amount: Vec<i32>) -> i32 {
        let n = amount.len();
        let mut adj = vec![Vec::new(); n];
        for e in edges {
            let (u, v) = (e[0] as usize, e[1] as usize);
            adj[u].push(v);
            adj[v].push(u);
        }

        let mut parent = vec![n; n];
        let mut depth = vec![0usize; n];
        let mut order = Vec::with_capacity(n);
        let mut stack = vec![0usize];

        while let Some(u) = stack.pop() {
            order.push(u);
            for &v in &adj[u] {
                if v != parent[u] {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    stack.push(v);
                }
            }
        }

        let mut dist_from_bob = vec![n; n];
        dist_from_bob[bob as usize] = 0;
        let mut dp = vec![0i32; n];

        for &u in order.iter().rev() {
            let mut best_child = i32::MIN;
            let mut has_child = false;
            for &v in &adj[u] {
                if v == parent[u] {
                    continue;
                }
                has_child = true;
                best_child = best_child.max(dp[v]);
                dist_from_bob[u] = dist_from_bob[u].min(dist_from_bob[v] + 1);
            }

            let gain = if depth[u] < dist_from_bob[u] {
                amount[u]
            } else if depth[u] == dist_from_bob[u] {
                amount[u] / 2
            } else {
                0
            };
            dp[u] = gain + if has_child { best_child } else { 0 };
        }

        dp[0]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} edges
     * @param {number} bob
     * @param {number[]} amount
     * @return {number}
     */
    mostProfitablePath(
        edges: number[][],
        bob: number,
        amount: number[],
    ): number {
        const n = amount.length;
        const adj: number[][] = Array.from({ length: n }, () => []);
        for (const [u, v] of edges) {
            adj[u].push(v);
            adj[v].push(u);
        }

        const parent: number[] = new Array(n).fill(-1);
        const depth: number[] = new Array(n).fill(0);
        const order: number[] = [];
        const stack: number[] = [0];

        while (stack.length > 0) {
            const u = stack.pop()!;
            order.push(u);
            for (const v of adj[u]) {
                if (v !== parent[u]) {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    stack.push(v);
                }
            }
        }

        const distFromBob: number[] = new Array(n).fill(n);
        distFromBob[bob] = 0;
        const dp: number[] = new Array(n).fill(0);

        for (let i = n - 1; i >= 0; i--) {
            const u = order[i];
            let bestChild = -Infinity;
            let hasChild = false;
            for (const v of adj[u]) {
                if (v === parent[u]) {
                    continue;
                }
                hasChild = true;
                if (dp[v] > bestChild) {
                    bestChild = dp[v];
                }
                if (distFromBob[v] + 1 < distFromBob[u]) {
                    distFromBob[u] = distFromBob[v] + 1;
                }
            }

            let gain = 0;
            if (depth[u] < distFromBob[u]) {
                gain = amount[u];
            } else if (depth[u] === distFromBob[u]) {
                gain = amount[u] / 2;
            }
            dp[u] = gain + (hasChild ? bestChild : 0);
        }

        return dp[0];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree. Every edge and node is visited a constant number of times without recursion stack overflow risk.

---

## Common Pitfalls

### Treating Node `0` as a Leaf

When root `0` has only one incident edge (such as `edges = [[0, 1]]`), `adj[0].length == 1`, yet node `0` is the root, not a leaf. Alice must end at a leaf node (`u != 0` with `adj[u].length == 1`), so always exclude `u == 0` from leaf checks.

### Initializing Maximum Profit to `0`

All root-to-leaf paths can have strictly negative net income (for example, when every gate has a negative cost). Initializing `res` or `bestChild` to `0` returns `0` instead of the least negative valid path sum; always initialize with negative infinity (or `Integer.MIN_VALUE` / `INT_MIN`).

### Stack Overflow on Skewed Trees

Because $n$ can be up to $10^5$, a tree shaped like a single path has depth $10^5$. Recursive DFS can exceed default call-stack limits in Python, Java, and other runtimes, so prefer iterative BFS or iterative post-order DFS.
