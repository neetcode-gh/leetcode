## Prerequisites

- **Tree Traversal** — Recording each node's parent and visiting parents before children
- **Dynamic Programming on Trees** — Combining answers from independent branches

---

## 1. Rerooting Dynamic Programming

### Intuition

Give each good node a weight of `+1` and each bad node a weight of `-1`. We want the largest total weight of a connected set containing each particular node.

Imagine rooting the tree at node `0`. For a connected set containing a node `u`, using any part of a child branch requires including that child. There is only one path from the branch to `u`. This gives us two choices for each child. We can include its best connected set containing the child, or skip the branch for a contribution of zero.

First work from the leaves toward the root. Start each score with the node's own weight and add the positive contributions from its children. The root's answer is now complete. Every other node still needs to consider the branch through its parent.

Suppose the parent's answer is complete and we are about to visit child `v`. The parent's score already includes `max(0, score[v])` from this child. Subtract that contribution to isolate the best connected set on the parent's side of the edge. Add it to the child's score only if it is positive. This gives the child its complete answer, ready to pass on to its children.

Consider a chain `0 - 1 - 2 - 3` with `good = [1, 1, 0, 0]`. The bottom-up scores are `[2, 1, -1, -1]`. Node `1` gains one from node `0`. Node `2` can now add two from node `1`, bringing its score to one. Node `3` gains that one, finishing with zero. The answers are `[2, 2, 1, 0]`.

### Algorithm

1. Build an undirected adjacency list. Starting at node zero, record each parent and a traversal order with parents before children.
2. Initialize each score to the corresponding node weight.
3. Traverse the order backward, skipping the root. Add each positive score to its parent.
4. Traverse forward, skipping the root. For each node `v`, compute `outside = score[parent[v]] - max(0, score[v])` and add `max(0, outside)` to `score[v]`.
5. Return the scores.

::tabs-start

```python
class Solution:
    def maxSubgraphScore(self, n: int, edges: List[List[int]], good: List[int]) -> List[int]:
        graph = [[] for _ in range(n)]
        for a, b in edges:
            graph[a].append(b)
            graph[b].append(a)

        parent = [-1] * n
        order = [0]
        for u in order:
            for v in graph[u]:
                if v != parent[u]:
                    parent[v] = u
                    order.append(v)

        score = [2 * bit - 1 for bit in good]
        for i in range(n - 1, 0, -1):
            v = order[i]
            score[parent[v]] += max(0, score[v])

        for i in range(1, n):
            v = order[i]
            outside = score[parent[v]] - max(0, score[v])
            score[v] += max(0, outside)
        return score
```

```java
class Solution {
    public int[] maxSubgraphScore(int n, int[][] edges, int[] good) {
        List<List<Integer>> graph = new ArrayList<>();
        int[] score = new int[n];
        for (int i = 0; i < n; i++) {
            graph.add(new ArrayList<>());
            score[i] = 2 * good[i] - 1;
        }
        for (int[] e : edges) {
            graph.get(e[0]).add(e[1]);
            graph.get(e[1]).add(e[0]);
        }
        int[] parent = new int[n], order = new int[n];
        parent[0] = -1;
        int size = 1;
        for (int i = 0; i < n; i++) {
            int u = order[i];
            for (int v : graph.get(u)) {
                if (v == parent[u]) continue;
                parent[v] = u;
                order[size++] = v;
            }
        }
        for (int i = n - 1; i > 0; i--) {
            int v = order[i];
            score[parent[v]] += Math.max(0, score[v]);
        }
        for (int i = 1; i < n; i++) {
            int v = order[i];
            int outside = score[parent[v]] - Math.max(0, score[v]);
            score[v] += Math.max(0, outside);
        }
        return score;
    }
}
```

```cpp
class Solution {
public:
    vector<int> maxSubgraphScore(int n, vector<vector<int>>& edges, vector<int>& good) {
        vector<vector<int>> graph(n);
        vector<int> score(n);
        for (int i = 0; i < n; i++) {
            score[i] = 2 * good[i] - 1;
        }
        for (auto& e : edges) {
            graph[e[0]].push_back(e[1]);
            graph[e[1]].push_back(e[0]);
        }
        vector<int> parent(n), order(n);
        parent[0] = -1;
        int size = 1;
        for (int i = 0; i < n; i++) {
            int u = order[i];
            for (int v : graph[u]) {
                if (v == parent[u]) continue;
                parent[v] = u;
                order[size++] = v;
            }
        }
        for (int i = n - 1; i > 0; i--) {
            int v = order[i];
            score[parent[v]] += max(0, score[v]);
        }
        for (int i = 1; i < n; i++) {
            int v = order[i];
            int outside = score[parent[v]] - max(0, score[v]);
            score[v] += max(0, outside);
        }
        return score;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @param {number[]} good
     * @return {number[]}
     */
    maxSubgraphScore(n, edges, good) {
        const graph = Array.from({ length: n }, () => []);
        for (const [a, b] of edges) {
            graph[a].push(b);
            graph[b].push(a);
        }
        const parent = Array(n).fill(-1);
        const order = [0];
        for (let i = 0; i < n; i++) {
            const u = order[i];
            for (const v of graph[u]) {
                if (v === parent[u]) continue;
                parent[v] = u;
                order.push(v);
            }
        }
        const score = good.map(bit => 2 * bit - 1);
        for (let i = n - 1; i > 0; i--) {
            const v = order[i];
            score[parent[v]] += Math.max(0, score[v]);
        }
        for (let i = 1; i < n; i++) {
            const v = order[i];
            const outside = score[parent[v]] - Math.max(0, score[v]);
            score[v] += Math.max(0, outside);
        }
        return score;
    }
}
```

```csharp
public class Solution {
    public int[] MaxSubgraphScore(int n, int[][] edges, int[] good) {
        var graph = new List<int>[n];
        int[] score = new int[n];
        for (int i = 0; i < n; i++) {
            graph[i] = new List<int>();
            score[i] = 2 * good[i] - 1;
        }
        foreach (int[] e in edges) {
            graph[e[0]].Add(e[1]);
            graph[e[1]].Add(e[0]);
        }
        int[] parent = new int[n], order = new int[n];
        parent[0] = -1;
        int size = 1;
        for (int i = 0; i < n; i++) {
            int u = order[i];
            foreach (int v in graph[u]) {
                if (v == parent[u]) continue;
                parent[v] = u;
                order[size++] = v;
            }
        }
        for (int i = n - 1; i > 0; i--) {
            int v = order[i];
            score[parent[v]] += Math.Max(0, score[v]);
        }
        for (int i = 1; i < n; i++) {
            int v = order[i];
            int outside = score[parent[v]] - Math.Max(0, score[v]);
            score[v] += Math.Max(0, outside);
        }
        return score;
    }
}
```

```go
func maxSubgraphScore(n int, edges [][]int, good []int) []int {
    graph := make([][]int, n)
    for _, e := range edges {
        a, b := e[0], e[1]
        graph[a] = append(graph[a], b)
        graph[b] = append(graph[b], a)
    }
    parent := make([]int, n)
    parent[0] = -1
    order := []int{0}
    for i := 0; i < n; i++ {
        u := order[i]
        for _, v := range graph[u] {
            if v == parent[u] { continue }
            parent[v] = u
            order = append(order, v)
        }
    }
    positive := func(x int) int {
        if x < 0 { return 0 }
        return x
    }
    score := make([]int, n)
    for i, bit := range good { score[i] = 2*bit - 1 }
    for i := n-1; i > 0; i-- {
        v := order[i]
        score[parent[v]] += positive(score[v])
    }
    for i := 1; i < n; i++ {
        v := order[i]
        outside := score[parent[v]] - positive(score[v])
        score[v] += positive(outside)
    }
    return score
}
```

```kotlin
class Solution {
    fun maxSubgraphScore(n: Int, edges: Array<IntArray>, good: IntArray): IntArray {
        val graph = Array(n) { mutableListOf<Int>() }
        for ((a, b) in edges) {
            graph[a].add(b)
            graph[b].add(a)
        }
        val parent = IntArray(n) { -1 }
        val order = mutableListOf(0)
        for (i in 0 until n) {
            val u = order[i]
            for (v in graph[u]) {
                if (v == parent[u]) continue
                parent[v] = u
                order.add(v)
            }
        }
        val score = IntArray(n) { 2 * good[it] - 1 }
        for (i in n - 1 downTo 1) {
            val v = order[i]
            score[parent[v]] += maxOf(0, score[v])
        }
        for (i in 1 until n) {
            val v = order[i]
            val outside = score[parent[v]] - maxOf(0, score[v])
            score[v] += maxOf(0, outside)
        }
        return score
    }
}
```

```swift
class Solution {
    func maxSubgraphScore(_ n: Int, _ edges: [[Int]], _ good: [Int]) -> [Int] {
        var graph = Array(repeating: [Int](), count: n)
        for e in edges {
            graph[e[0]].append(e[1])
            graph[e[1]].append(e[0])
        }
        var parent = Array(repeating: -1, count: n)
        var order = [0]
        for i in 0..<n {
            let u = order[i]
            for v in graph[u] where v != parent[u] {
                parent[v] = u
                order.append(v)
            }
        }
        var score = good.map { 2 * $0 - 1 }
        for i in (1..<n).reversed() {
            let v = order[i]
            let contribution = max(0, score[v])
            score[parent[v]] += contribution
        }
        for i in 1..<n {
            let v = order[i]
            let outside = score[parent[v]] - max(0, score[v])
            score[v] += max(0, outside)
        }
        return score
    }
}
```

```rust
impl Solution {
    pub fn max_subgraph_score(n: i32, edges: Vec<Vec<i32>>, good: Vec<i32>) -> Vec<i32> {
        let n = n as usize;
        let mut graph = vec![vec![]; n];
        for e in edges {
            let (a, b) = (e[0] as usize, e[1] as usize);
            graph[a].push(b);
            graph[b].push(a);
        }
        let mut parent = vec![n; n];
        let mut order = vec![0];
        for i in 0..n {
            let u = order[i];
            for &v in &graph[u] {
                if v == parent[u] { continue; }
                parent[v] = u;
                order.push(v);
            }
        }
        let mut score: Vec<i32> = good.into_iter().map(|x| 2 * x - 1).collect();
        for i in (1..n).rev() {
            let v = order[i];
            let contribution = score[v].max(0);
            score[parent[v]] += contribution;
        }
        for i in 1..n {
            let v = order[i];
            let outside = score[parent[v]] - score[v].max(0);
            score[v] += outside.max(0);
        }
        score
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} edges
     * @param {number[]} good
     * @return {number[]}
     */
    maxSubgraphScore(n: number, edges: number[][], good: number[]): number[] {
        const graph: number[][] = Array.from({ length: n }, () => []);
        for (const [a, b] of edges) {
            graph[a].push(b);
            graph[b].push(a);
        }
        const parent = Array(n).fill(-1);
        const order = [0];
        for (let i = 0; i < n; i++) {
            const u = order[i];
            for (const v of graph[u]) {
                if (v === parent[u]) continue;
                parent[v] = u;
                order.push(v);
            }
        }
        const score = good.map(bit => 2 * bit - 1);
        for (let i = n - 1; i > 0; i--) {
            const v = order[i];
            score[parent[v]] += Math.max(0, score[v]);
        }
        for (let i = 1; i < n; i++) {
            const v = order[i];
            const outside = score[parent[v]] - Math.max(0, score[v]);
            score[v] += Math.max(0, outside);
        }
        return score;
    }
}
```

::tabs-end

### Time & Space Complexity

- A tree with $n$ nodes has $n-1$ edges. Building and traversing it takes $O(n)$ time.
- The adjacency list, parent array, traversal order and scores use $O(n)$ space.

---

## Common Pitfalls

### Counting a Branch Twice

Adding the entire parent score to a child can include the child's own branch twice. Subtract exactly what that child contributed in the bottom-up pass.

### Allowing an Empty Answer

A branch is optional, but the node whose answer we are computing is mandatory. If every node is bad, the best score at each node is `-1`.
