## Prerequisites

- **Tree traversal** — Visit each node after its parent, then process that order in reverse.
- **Subtree sizes** — Combine independent counts from child subtrees.

---

## 1. Reroot the Tree

### Intuition

Root the tree at node `0` and find the distance sum there. When we shift the root from a parent to a child, every node in the child’s subtree gets one step closer. All remaining nodes get one step farther away. If the child’s subtree has `s` vertices, the total changes by `n - 2 * s`.

We can compute every subtree size in one bottom-up pass. In that same pass we add each child’s internal distance sum plus its size to its parent. The extra size counts the single edge that leads to the child from its parent.

### Walkthrough

For `[[0,2],[2,1],[2,3],[3,4]]`, the sum at `0` is `8`. Node `2` has four nodes in its subtree, including itself. Moving to `2` gives `8 + 5 - 2 * 4 = 5`. The subtree at `3` has two nodes, so its sum is `5 + 5 - 2 * 2 = 6`. Moving one step farther to `4` gives `6 + 5 - 2 * 1 = 9`.

### Algorithm

1. Record each node’s parent and place the nodes in an order where every parent precedes its children.
2. Give every node an initial size of one and a distance sum of zero.
3. Process the order in reverse, skipping the root. Add each size and distance contribution to its parent.
4. Process the order forward. Use `answer[child] = answer[parent] + n - 2 * size[child]` to get distances to all nodes.

::tabs-start

```python
class Solution:
    def sumOfDistancesInTree(self, n: int, edges: List[List[int]]) -> List[int]:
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

        size = [1] * n
        ans = [0] * n
        for v in reversed(order[1:]):
            p = parent[v]
            size[p] += size[v]
            ans[p] += ans[v] + size[v]
        for v in order[1:]:
            ans[v] = ans[parent[v]] + n - 2 * size[v]
        return ans
```

```java
class Solution {
    public int[] sumOfDistancesInTree(int n, int[][] edges) {
        List<List<Integer>> graph = new ArrayList<>();
        for (int i = 0; i < n; i++) graph.add(new ArrayList<>());
        for (int[] edge : edges) {
            graph.get(edge[0]).add(edge[1]);
            graph.get(edge[1]).add(edge[0]);
        }

        int[] parent = new int[n], order = new int[n];
        int[] size = new int[n], ans = new int[n];
        Arrays.fill(size, 1);
        parent[0] = -1;
        int count = 1;
        for (int i = 0; i < n; i++) {
            int u = order[i];
            for (int v : graph.get(u)) {
                if (v == parent[u]) continue;
                parent[v] = u;
                order[count++] = v;
            }
        }
        for (int i = n - 1; i > 0; i--) {
            int v = order[i], p = parent[v];
            size[p] += size[v];
            ans[p] += ans[v] + size[v];
        }
        for (int i = 1; i < n; i++) {
            int v = order[i];
            ans[v] = ans[parent[v]] + n - 2 * size[v];
        }
        return ans;
    }
}
```

```cpp
class Solution {
public:
    vector<int> sumOfDistancesInTree(int n, vector<vector<int>>& edges) {
        vector<vector<int>> graph(n);
        for (auto& e : edges) {
            graph[e[0]].push_back(e[1]);
            graph[e[1]].push_back(e[0]);
        }

        vector<int> parent(n, -1), order(n), size(n, 1), ans(n);
        int count = 1;
        for (int i = 0; i < n; i++) {
            int u = order[i];
            for (int v : graph[u]) {
                if (v == parent[u]) continue;
                parent[v] = u;
                order[count++] = v;
            }
        }
        for (int i = n - 1; i > 0; i--) {
            int v = order[i], p = parent[v];
            size[p] += size[v];
            ans[p] += ans[v] + size[v];
        }
        for (int i = 1; i < n; i++) {
            int v = order[i];
            ans[v] = ans[parent[v]] + n - 2 * size[v];
        }
        return ans;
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
    sumOfDistancesInTree(n, edges) {
        const graph = Array.from({ length: n }, () => []);
        for (const [a, b] of edges) {
            graph[a].push(b);
            graph[b].push(a);
        }

        const parent = Array(n).fill(-1),
            order = [0];
        const size = Array(n).fill(1),
            ans = Array(n).fill(0);
        for (let i = 0; i < n; i++) {
            const u = order[i];
            for (const v of graph[u]) {
                if (v === parent[u]) continue;
                parent[v] = u;
                order.push(v);
            }
        }
        for (let i = n - 1; i > 0; i--) {
            const v = order[i],
                p = parent[v];
            size[p] += size[v];
            ans[p] += ans[v] + size[v];
        }
        for (let i = 1; i < n; i++) {
            const v = order[i];
            ans[v] = ans[parent[v]] + n - 2 * size[v];
        }
        return ans;
    }
}
```

```csharp
public class Solution {
    public int[] SumOfDistancesInTree(int n, int[][] edges) {
        var graph = new List<int>[n];
        for (int i = 0; i < graph.Length; i++) graph[i] = new List<int>();
        foreach (var edge in edges) {
            graph[edge[0]].Add(edge[1]);
            graph[edge[1]].Add(edge[0]);
        }

        int[] parent = new int[n], order = new int[n];
        int[] size = new int[n], ans = new int[n];
        for (int i = 0; i < n; i++) size[i] = 1;
        parent[0] = -1;
        int count = 1;
        for (int i = 0; i < n; i++) {
            int u = order[i];
            foreach (int v in graph[u]) {
                if (v == parent[u]) continue;
                parent[v] = u;
                order[count++] = v;
            }
        }
        for (int i = n - 1; i > 0; i--) {
            int v = order[i], p = parent[v];
            size[p] += size[v];
            ans[p] += ans[v] + size[v];
        }
        for (int i = 1; i < n; i++) {
            int v = order[i];
            ans[v] = ans[parent[v]] + n - 2 * size[v];
        }
        return ans;
    }
}
```

```go
func sumOfDistancesInTree(n int, edges [][]int) []int {
	graph := make([][]int, n)
	for _, edge := range edges {
		a, b := edge[0], edge[1]
		graph[a] = append(graph[a], b)
		graph[b] = append(graph[b], a)
	}

	parent := make([]int, n)
	parent[0] = -1
	order := []int{0}
	size, ans := make([]int, n), make([]int, n)
	for i := 0; i < n; i++ {
		size[i] = 1
		u := order[i]
		for _, v := range graph[u] {
			if v == parent[u] {
				continue
			}
			parent[v] = u
			order = append(order, v)
		}
	}
	for i := n - 1; i > 0; i-- {
		v := order[i]
		p := parent[v]
		size[p] += size[v]
		ans[p] += ans[v] + size[v]
	}
	for _, v := range order[1:] {
		ans[v] = ans[parent[v]] + n - 2*size[v]
	}
	return ans
}
```

```kotlin
class Solution {
    fun sumOfDistancesInTree(n: Int, edges: Array<IntArray>): IntArray {
        val graph = Array(n) { mutableListOf<Int>() }
        for ((a,b) in edges) {
            graph[a].add(b)
            graph[b].add(a)
        }

        val parent = IntArray(n) { -1 }
        val order = IntArray(n)
        val size = IntArray(n) { 1 }
        val ans = IntArray(n)
        var count = 1
        for (i in 0 until n) {
            val u = order[i]
            for (v in graph[u]) {
                if (v == parent[u]) continue
                parent[v] = u
                order[count++] = v
            }
        }
        for (i in n-1 downTo 1) {
            val v = order[i]
            val p = parent[v]
            size[p] += size[v]
            ans[p] += ans[v] + size[v]
        }
        for (i in 1 until n) {
            val v = order[i]
            ans[v] = ans[parent[v]] + n - 2 * size[v]
        }
        return ans
    }
}
```

```swift
class Solution {
    func sumOfDistancesInTree(_ n: Int, _ edges: [[Int]]) -> [Int] {
        var graph = [[Int]](repeating: [], count: n)
        for e in edges {
            graph[e[0]].append(e[1])
            graph[e[1]].append(e[0])
        }

        var parent = [Int](repeating: -1, count: n)
        var order = [0]
        var size = [Int](repeating: 1, count: n)
        var ans = [Int](repeating: 0, count: n)
        for i in 0..<n {
            let u = order[i]
            for v in graph[u] where v != parent[u] {
                parent[v] = u
                order.append(v)
            }
        }
        for v in order.dropFirst().reversed() {
            let p = parent[v]
            size[p] += size[v]
            ans[p] += ans[v] + size[v]
        }
        for v in order.dropFirst() {
            ans[v] = ans[parent[v]] + n - 2 * size[v]
        }
        return ans
    }
}
```

```rust
impl Solution {
    pub fn sum_of_distances_in_tree(n: i32, edges: Vec<Vec<i32>>) -> Vec<i32> {
        let n = n as usize;
        let mut graph = vec![vec![]; n];
        for edge in edges {
            let (a, b) = (edge[0] as usize, edge[1] as usize);
            graph[a].push(b);
            graph[b].push(a);
        }

        let mut parent = vec![n; n];
        let mut order = vec![0usize];
        let mut size = vec![1i32; n];
        let mut ans = vec![0i32; n];
        for i in 0..n {
            let u = order[i];
            for &v in &graph[u] {
                if v == parent[u] {
                    continue;
                }
                parent[v] = u;
                order.push(v);
            }
        }
        for &v in order[1..].iter().rev() {
            let p = parent[v];
            size[p] += size[v];
            ans[p] += ans[v] + size[v];
        }
        for &v in &order[1..] {
            ans[v] = ans[parent[v]] + n as i32 - 2 * size[v];
        }
        ans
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
    sumOfDistancesInTree(n: number, edges: number[][]): number[] {
        const graph: number[][] = Array.from({ length: n }, () => []);
        for (const [a, b] of edges) {
            graph[a].push(b);
            graph[b].push(a);
        }

        const parent = Array(n).fill(-1),
            order = [0];
        const size = Array(n).fill(1),
            ans = Array(n).fill(0);
        for (let i = 0; i < n; i++) {
            const u = order[i];
            for (const v of graph[u]) {
                if (v === parent[u]) continue;
                parent[v] = u;
                order.push(v);
            }
        }
        for (let i = n - 1; i > 0; i--) {
            const v = order[i],
                p = parent[v];
            size[p] += size[v];
            ans[p] += ans[v] + size[v];
        }
        for (let i = 1; i < n; i++) {
            const v = order[i];
            ans[v] = ans[parent[v]] + n - 2 * size[v];
        }
        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- **Time complexity:** $O(n)$ because a tree has $n-1$ edges and each pass does constant work per edge or node.
- **Space complexity:** $O(n)$ for the adjacency lists, traversal order, parents and subtree sizes.

---

## Common Pitfalls

Count the child itself when computing the subtree size. Its distance drops from one to zero on a root shift. Traverse the second pass from parents to children so that the parent’s answer is already the full distance sum.
