## Prerequisites

- **Adjacency lists** — Represent each pair as an undirected edge.
- **Graph traversal** — Explore all neighbors of a vertex before moving to the next one.

---

## 1. Two-Coloring With Breadth-First Search

### Intuition

Assign a color to the first person. All their neighbors must have the other color, and each neighbor’s neighbors must take the original color. If two adjacent people end up with the same color, changing the starting color would only swap all labels in that component. The conflict would remain.

### Walkthrough

For `[[1,2],[1,4],[2,5],[3,4]]`, color person `1` blue. People `2` and `4` must both be red. Person `5` is adjacent to `2`, and `3` is adjacent to `4`, so both are blue. Every pair connects different colors.

### Algorithm

1. Build an undirected graph with one vertex per person.
2. Start a queue at every uncolored vertex and set its color to `1`.
3. When processing a vertex, give any uncolored neighbor the opposite sign and enqueue it. Return `false` if a neighbor already has the current color.
4. Return `true` after every connected component passes.

::tabs-start

```python
class Solution:
    def possibleBipartition(self, n: int, dislikes: List[List[int]]) -> bool:
        graph = [[] for _ in range(n + 1)]
        for a, b in dislikes:
            graph[a].append(b)
            graph[b].append(a)

        color = [0] * (n + 1)
        for start in range(1,n+1):
            if color[start]:
                continue
            color[start] = 1
            queue = deque([start])
            while queue:
                u = queue.popleft()
                for v in graph[u]:
                    if color[v] == color[u]:
                        return False
                    if not color[v]:
                        color[v] = -color[u]
                        queue.append(v)
        return True
```

```java
class Solution {
    public boolean possibleBipartition(int n, int[][] dislikes) {
        List<List<Integer>> graph = new ArrayList<>();
        for (int i = 0; i < n + 1; i++) graph.add(new ArrayList<>());
        for (int[] edge : dislikes) {
            graph.get(edge[0]).add(edge[1]);
            graph.get(edge[1]).add(edge[0]);
        }

        int[] color = new int[n + 1];
        for (int start = 1; start <= n; start++) {
            if (color[start] != 0) continue;
            color[start] = 1;
            Queue<Integer> q = new ArrayDeque<>();
            q.add(start);
            while (!q.isEmpty()) {
                int u = q.remove();
                for (int v : graph.get(u)) {
                    if (color[v] == color[u]) return false;
                    if (color[v] == 0) {
                        color[v] = -color[u];
                        q.add(v);
                    }
                }
            }
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    bool possibleBipartition(int n, vector<vector<int>>& dislikes) {
        vector<vector<int>> graph(n + 1);
        for (auto& e : dislikes) {
            graph[e[0]].push_back(e[1]);
            graph[e[1]].push_back(e[0]);
        }

        vector<int> color(n+1);
        for (int start = 1; start <= n; start++) {
            if (color[start]) continue;
            color[start] = 1;
            queue<int> q;
            q.push(start);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (int v : graph[u]) {
                    if (color[v] == color[u]) return false;
                    if (!color[v]) {
                        color[v] = -color[u];
                        q.push(v);
                    }
                }
            }
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} dislikes
     * @return {boolean}
     */
    possibleBipartition(n, dislikes) {
        const graph = Array.from({ length: n + 1 }, () => []);
        for (const [a, b] of dislikes) {
            graph[a].push(b);
            graph[b].push(a);
        }

        const color = new Array(n + 1).fill(0);
        for (let start = 1; start <= n; start++) {
            if (color[start]) continue;
            color[start] = 1;
            const queue = [start];
            for (let i = 0; i < queue.length; i++) {
                const u = queue[i];
                for (const v of graph[u]) {
                    if (color[v] === color[u]) return false;
                    if (!color[v]) {
                        color[v] = -color[u];
                        queue.push(v);
                    }
                }
            }
        }
        return true;
    }
}
```

```csharp
public class Solution {
    public bool PossibleBipartition(int n, int[][] dislikes) {
        var graph = new List<int>[n + 1];
        for (int i = 0; i < graph.Length; i++) graph[i] = new List<int>();
        foreach (var edge in dislikes) {
            graph[edge[0]].Add(edge[1]);
            graph[edge[1]].Add(edge[0]);
        }

        int[] color = new int[n + 1];
        for (int start = 1; start <= n; start++) {
            if (color[start] != 0) continue;
            color[start] = 1;
            var q = new Queue<int>();
            q.Enqueue(start);
            while (q.Count > 0) {
                int u = q.Dequeue();
                foreach (var v in graph[u]) {
                    if (color[v] == color[u]) return false;
                    if (color[v] == 0) {
                        color[v] = -color[u];
                        q.Enqueue(v);
                    }
                }
            }
        }
        return true;
    }
}
```

```go
func possibleBipartition(n int, dislikes [][]int) bool {
	graph := make([][]int, n+1)
	for _, edge := range dislikes {
		a, b := edge[0], edge[1]
		graph[a] = append(graph[a], b)
		graph[b] = append(graph[b], a)
	}

	color := make([]int, n+1)
	for start := 1; start <= n; start++ {
		if color[start] != 0 {
			continue
		}
		color[start] = 1
		q := []int{start}
		for i := 0; i < len(q); i++ {
			u := q[i]
			for _, v := range graph[u] {
				if color[v] == color[u] {
					return false
				}
				if color[v] == 0 {
					color[v] = -color[u]
					q = append(q, v)
				}
			}
		}
	}
	return true
}
```

```kotlin
class Solution {
    fun possibleBipartition(n: Int, dislikes: Array<IntArray>): Boolean {
        val graph = Array(n + 1) { mutableListOf<Int>() }
        for ((a,b) in dislikes) {
            graph[a].add(b)
            graph[b].add(a)
        }

        val color = IntArray(n + 1)
        for (start in 1..n) {
            if (color[start] != 0) continue
            color[start] = 1
            val q = ArrayDeque<Int>()
            q.add(start)
            while (q.isNotEmpty()) {
                val u = q.removeFirst()
                for (v in graph[u]) {
                    if (color[v] == color[u]) return false
                    if (color[v] == 0) {
                        color[v] = -color[u]
                        q.add(v)
                    }
                }
            }
        }
        return true
    }
}
```

```swift
class Solution {
    func possibleBipartition(_ n: Int, _ dislikes: [[Int]]) -> Bool {
        var graph = [[Int]](repeating: [], count: n + 1)
        for e in dislikes {
            graph[e[0]].append(e[1])
            graph[e[1]].append(e[0])
        }

        var color = [Int](repeating: 0, count: n + 1)
        for start in 1...n where color[start] == 0 {
            color[start] = 1
            var queue = [start], i = 0
            while i < queue.count {
                let u = queue[i]
                i += 1
                for v in graph[u] {
                    if color[v] == color[u] { return false }
                    if color[v] == 0 {
                        color[v] = -color[u]
                        queue.append(v)
                    }
                }
            }
        }
        return true
    }
}
```

```rust
impl Solution {
    pub fn possible_bipartition(n: i32, dislikes: Vec<Vec<i32>>) -> bool {
        let n = n as usize;
        let mut graph = vec![vec![]; n + 1];
        for edge in dislikes {
            let (a, b) = (edge[0] as usize, edge[1] as usize);
            graph[a].push(b);
            graph[b].push(a);
        }

        let mut color = vec![0i8; n + 1];
        for start in 1..=n {
            if color[start] != 0 {
                continue;
            }
            color[start] = 1;
            let mut q = VecDeque::from([start]);
            while let Some(u) = q.pop_front() {
                for &v in &graph[u] {
                    if color[v] == color[u] {
                        return false;
                    }
                    if color[v] == 0 {
                        color[v] = -color[u];
                        q.push_back(v);
                    }
                }
            }
        }
        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[][]} dislikes
     * @return {boolean}
     */
    possibleBipartition(n: number, dislikes: number[][]): boolean {
        const graph: number[][] = Array.from({ length: n + 1 }, () => []);
        for (const [a, b] of dislikes) {
            graph[a].push(b);
            graph[b].push(a);
        }

        const color = new Array(n + 1).fill(0);
        for (let start = 1; start <= n; start++) {
            if (color[start]) continue;
            color[start] = 1;
            const queue = [start];
            for (let i = 0; i < queue.length; i++) {
                const u = queue[i];
                for (const v of graph[u]) {
                    if (color[v] === color[u]) return false;
                    if (!color[v]) {
                        color[v] = -color[u];
                        queue.push(v);
                    }
                }
            }
        }
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- **Time complexity:** $O(n + m)$ for $n$ people and $m$ dislike pairs. Each pair is inspected twice.
- **Space complexity:** $O(n + m)$ for the graph, colors and queue.

---

## Common Pitfalls

A single traversal can miss a conflict. A valid isolated pair such as `[1,2]` tells you nothing about a separate triangle among `3`, `4` and `5`.
