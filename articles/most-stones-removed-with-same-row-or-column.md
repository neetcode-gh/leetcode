## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Graph Connected Components** - Grouping nodes that can reach each other through edges
- **Depth First Search (DFS)** - Traversing a graph with a stack to visit every node in a component
- **Union-Find (Disjoint Set Union)** - Merging groups and finding which group an element belongs to

---

## 1. Depth First Search

### Intuition

Treat each stone as a node and connect two stones with an edge if they share an x-coordinate or a y-coordinate. Consider one connected group of stones. We can always remove all of them except one: pick a stone that is a leaf of a DFS traversal of the group (so removing it does not disconnect the rest), remove it, and repeat. The last stone in the group has no neighbor left, so it stays.

Stones in different groups never share a row or a column, so removals in one group never help another one. That means every group keeps exactly one stone, and the answer is `n - (number of connected groups)`.

We find the groups with a DFS. For each unvisited stone, start a traversal that visits every stone that can be reached through shared rows or columns, and count one more group.

### Algorithm

1. Create a `visit` array of size `n` filled with `false`, and set `groups = 0`.
2. For each stone `i` that is not visited:
    - Increment `groups`.
    - Push `i` on a stack and mark it visited.
    - While the stack is not empty, pop `cur`. For every stone `j` that is not visited and has the same x or the same y as `cur`, mark it visited and push it.
3. Return `n - groups`.

::tabs-start

```python
class Solution:
    def removeStones(self, stones: List[List[int]]) -> int:
        n = len(stones)
        visit = [False] * n
        groups = 0

        for i in range(n):
            if visit[i]:
                continue
            groups += 1
            visit[i] = True
            stack = [i]
            while stack:
                cur = stack.pop()
                for j in range(n):
                    if not visit[j] and (stones[j][0] == stones[cur][0] or
                                         stones[j][1] == stones[cur][1]):
                        visit[j] = True
                        stack.append(j)

        return n - groups
```

```java
public class Solution {
    public int removeStones(int[][] stones) {
        int n = stones.length;
        boolean[] visit = new boolean[n];
        int groups = 0;

        for (int i = 0; i < n; i++) {
            if (visit[i]) {
                continue;
            }
            groups++;
            visit[i] = true;
            Deque<Integer> stack = new ArrayDeque<>();
            stack.push(i);
            while (!stack.isEmpty()) {
                int cur = stack.pop();
                for (int j = 0; j < n; j++) {
                    if (!visit[j] && (stones[j][0] == stones[cur][0] ||
                                      stones[j][1] == stones[cur][1])) {
                        visit[j] = true;
                        stack.push(j);
                    }
                }
            }
        }

        return n - groups;
    }
}
```

```cpp
class Solution {
public:
    int removeStones(vector<vector<int>>& stones) {
        int n = stones.size();
        vector<bool> visit(n, false);
        int groups = 0;

        for (int i = 0; i < n; i++) {
            if (visit[i]) {
                continue;
            }
            groups++;
            visit[i] = true;
            vector<int> stack = {i};
            while (!stack.empty()) {
                int cur = stack.back();
                stack.pop_back();
                for (int j = 0; j < n; j++) {
                    if (!visit[j] && (stones[j][0] == stones[cur][0] ||
                                      stones[j][1] == stones[cur][1])) {
                        visit[j] = true;
                        stack.push_back(j);
                    }
                }
            }
        }

        return n - groups;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} stones
     * @return {number}
     */
    removeStones(stones) {
        const n = stones.length;
        const visit = new Array(n).fill(false);
        let groups = 0;

        for (let i = 0; i < n; i++) {
            if (visit[i]) {
                continue;
            }
            groups++;
            visit[i] = true;
            const stack = [i];
            while (stack.length > 0) {
                const cur = stack.pop();
                for (let j = 0; j < n; j++) {
                    if (!visit[j] && (stones[j][0] === stones[cur][0] ||
                                      stones[j][1] === stones[cur][1])) {
                        visit[j] = true;
                        stack.push(j);
                    }
                }
            }
        }

        return n - groups;
    }
}
```

```csharp
public class Solution {
    public int RemoveStones(int[][] stones) {
        int n = stones.Length;
        bool[] visit = new bool[n];
        int groups = 0;

        for (int i = 0; i < n; i++) {
            if (visit[i]) {
                continue;
            }
            groups++;
            visit[i] = true;
            Stack<int> stack = new Stack<int>();
            stack.Push(i);
            while (stack.Count > 0) {
                int cur = stack.Pop();
                for (int j = 0; j < n; j++) {
                    if (!visit[j] && (stones[j][0] == stones[cur][0] ||
                                      stones[j][1] == stones[cur][1])) {
                        visit[j] = true;
                        stack.Push(j);
                    }
                }
            }
        }

        return n - groups;
    }
}
```

```go
func removeStones(stones [][]int) int {
    n := len(stones)
    visit := make([]bool, n)
    groups := 0

    for i := 0; i < n; i++ {
        if visit[i] {
            continue
        }
        groups++
        visit[i] = true
        stack := []int{i}
        for len(stack) > 0 {
            cur := stack[len(stack)-1]
            stack = stack[:len(stack)-1]
            for j := 0; j < n; j++ {
                if !visit[j] && (stones[j][0] == stones[cur][0] ||
                    stones[j][1] == stones[cur][1]) {
                    visit[j] = true
                    stack = append(stack, j)
                }
            }
        }
    }

    return n - groups
}
```

```kotlin
class Solution {
    fun removeStones(stones: Array<IntArray>): Int {
        val n = stones.size
        val visit = BooleanArray(n)
        var groups = 0

        for (i in 0 until n) {
            if (visit[i]) {
                continue
            }
            groups++
            visit[i] = true
            val stack = ArrayDeque<Int>()
            stack.addLast(i)
            while (stack.isNotEmpty()) {
                val cur = stack.removeLast()
                for (j in 0 until n) {
                    if (!visit[j] && (stones[j][0] == stones[cur][0] ||
                                      stones[j][1] == stones[cur][1])) {
                        visit[j] = true
                        stack.addLast(j)
                    }
                }
            }
        }

        return n - groups
    }
}
```

```swift
class Solution {
    func removeStones(_ stones: [[Int]]) -> Int {
        let n = stones.count
        var visit = Array(repeating: false, count: n)
        var groups = 0

        for i in 0..<n {
            if visit[i] {
                continue
            }
            groups += 1
            visit[i] = true
            var stack = [i]
            while let cur = stack.popLast() {
                for j in 0..<n {
                    if !visit[j] && (stones[j][0] == stones[cur][0] ||
                                     stones[j][1] == stones[cur][1]) {
                        visit[j] = true
                        stack.append(j)
                    }
                }
            }
        }

        return n - groups
    }
}
```

```rust
impl Solution {
    pub fn remove_stones(stones: Vec<Vec<i32>>) -> i32 {
        let n = stones.len();
        let mut visit = vec![false; n];
        let mut groups = 0;

        for i in 0..n {
            if visit[i] {
                continue;
            }
            groups += 1;
            visit[i] = true;
            let mut stack = vec![i];
            while let Some(cur) = stack.pop() {
                for j in 0..n {
                    if !visit[j] && (stones[j][0] == stones[cur][0] || stones[j][1] == stones[cur][1]) {
                        visit[j] = true;
                        stack.push(j);
                    }
                }
            }
        }

        n as i32 - groups
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} stones
     * @return {number}
     */
    removeStones(stones: number[][]): number {
        const n = stones.length;
        const visit: boolean[] = new Array(n).fill(false);
        let groups = 0;

        for (let i = 0; i < n; i++) {
            if (visit[i]) {
                continue;
            }
            groups++;
            visit[i] = true;
            const stack: number[] = [i];
            while (stack.length > 0) {
                const cur = stack.pop()!;
                for (let j = 0; j < n; j++) {
                    if (!visit[j] && (stones[j][0] === stones[cur][0] ||
                                      stones[j][1] === stones[cur][1])) {
                        visit[j] = true;
                        stack.push(j);
                    }
                }
            }
        }

        return n - groups;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the number of stones.

---

## 2. Union-Find on Rows and Columns

### Intuition

Comparing every pair of stones is wasteful. A stone is really just a link between its row and its column: placing a stone at `(x, y)` says that row `x` and column `y` belong together. If we make each row and each column a node and union `x` with `y` for every stone, then two stones end up in the same group exactly when their rows and columns are connected.

The x-coordinates and y-coordinates both go from `0` to $10^4$, so we shift every column by `10001` to keep them from colliding with row numbers. Then one array of size `20002` covers all nodes.

The array also holds a node for every row and column that has no stone, and each of those stays a group of its own. Only the groups that contain a stone count, and the answer is still `n - (number of those groups)`. We count them by collecting the root of each stone's row node in a set.

### Algorithm

1. Create `parent` of size `20002` with `parent[i] = i`.
2. For each stone `(x, y)`, union `x` with `y + 10001`.
3. Create an empty set `roots`. For each stone `(x, y)`, add `find(x)` to `roots`.
4. Return `n - roots.size()`.

::tabs-start

```python
class Solution:
    def removeStones(self, stones: List[List[int]]) -> int:
        offset = 10001
        parent = list(range(2 * offset))

        def find(x):
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        def union(a, b):
            parent[find(a)] = find(b)

        for x, y in stones:
            union(x, y + offset)

        roots = set()
        for x, y in stones:
            roots.add(find(x))

        return len(stones) - len(roots)
```

```java
public class Solution {
    private int[] parent;

    public int removeStones(int[][] stones) {
        int offset = 10001;
        parent = new int[2 * offset];
        for (int i = 0; i < parent.length; i++) {
            parent[i] = i;
        }

        for (int[] stone : stones) {
            union(stone[0], stone[1] + offset);
        }

        Set<Integer> roots = new HashSet<>();
        for (int[] stone : stones) {
            roots.add(find(stone[0]));
        }

        return stones.length - roots.size();
    }

    private int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    private void union(int a, int b) {
        parent[find(a)] = find(b);
    }
}
```

```cpp
class Solution {
    vector<int> parent;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    void unite(int a, int b) {
        parent[find(a)] = find(b);
    }

public:
    int removeStones(vector<vector<int>>& stones) {
        int offset = 10001;
        parent.resize(2 * offset);
        for (int i = 0; i < 2 * offset; i++) {
            parent[i] = i;
        }

        for (auto& stone : stones) {
            unite(stone[0], stone[1] + offset);
        }

        unordered_set<int> roots;
        for (auto& stone : stones) {
            roots.insert(find(stone[0]));
        }

        return stones.size() - roots.size();
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} stones
     * @return {number}
     */
    removeStones(stones) {
        const offset = 10001;
        const parent = Array.from({ length: 2 * offset }, (_, i) => i);

        const find = (x) => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const union = (a, b) => {
            parent[find(a)] = find(b);
        };

        for (const [x, y] of stones) {
            union(x, y + offset);
        }

        const roots = new Set();
        for (const [x] of stones) {
            roots.add(find(x));
        }

        return stones.length - roots.size;
    }
}
```

```csharp
public class Solution {
    private int[] parent;

    public int RemoveStones(int[][] stones) {
        int offset = 10001;
        parent = new int[2 * offset];
        for (int i = 0; i < parent.Length; i++) {
            parent[i] = i;
        }

        foreach (int[] stone in stones) {
            Union(stone[0], stone[1] + offset);
        }

        HashSet<int> roots = new HashSet<int>();
        foreach (int[] stone in stones) {
            roots.Add(Find(stone[0]));
        }

        return stones.Length - roots.Count;
    }

    private int Find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    private void Union(int a, int b) {
        parent[Find(a)] = Find(b);
    }
}
```

```go
func removeStones(stones [][]int) int {
    offset := 10001
    parent := make([]int, 2*offset)
    for i := range parent {
        parent[i] = i
    }

    find := func(x int) int {
        for parent[x] != x {
            parent[x] = parent[parent[x]]
            x = parent[x]
        }
        return x
    }

    for _, stone := range stones {
        ra, rb := find(stone[0]), find(stone[1]+offset)
        parent[ra] = rb
    }

    roots := make(map[int]bool)
    for _, stone := range stones {
        roots[find(stone[0])] = true
    }

    return len(stones) - len(roots)
}
```

```kotlin
class Solution {
    fun removeStones(stones: Array<IntArray>): Int {
        val offset = 10001
        val parent = IntArray(2 * offset) { it }

        fun find(x: Int): Int {
            var cur = x
            while (parent[cur] != cur) {
                parent[cur] = parent[parent[cur]]
                cur = parent[cur]
            }
            return cur
        }

        for (stone in stones) {
            val ra = find(stone[0])
            val rb = find(stone[1] + offset)
            parent[ra] = rb
        }

        val roots = HashSet<Int>()
        for (stone in stones) {
            roots.add(find(stone[0]))
        }

        return stones.size - roots.size
    }
}
```

```swift
class Solution {
    func removeStones(_ stones: [[Int]]) -> Int {
        let offset = 10001
        var parent = Array(0..<(2 * offset))

        func find(_ x: Int) -> Int {
            var cur = x
            while parent[cur] != cur {
                parent[cur] = parent[parent[cur]]
                cur = parent[cur]
            }
            return cur
        }

        for stone in stones {
            let ra = find(stone[0])
            let rb = find(stone[1] + offset)
            parent[ra] = rb
        }

        var roots = Set<Int>()
        for stone in stones {
            roots.insert(find(stone[0]))
        }

        return stones.count - roots.count
    }
}
```

```rust
impl Solution {
    pub fn remove_stones(stones: Vec<Vec<i32>>) -> i32 {
        fn find(parent: &mut Vec<usize>, mut x: usize) -> usize {
            while parent[x] != x {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            x
        }

        let offset = 10001usize;
        let mut parent: Vec<usize> = (0..2 * offset).collect();

        for stone in &stones {
            let ra = find(&mut parent, stone[0] as usize);
            let rb = find(&mut parent, stone[1] as usize + offset);
            parent[ra] = rb;
        }

        let mut roots = std::collections::HashSet::new();
        for stone in &stones {
            roots.insert(find(&mut parent, stone[0] as usize));
        }

        (stones.len() - roots.len()) as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} stones
     * @return {number}
     */
    removeStones(stones: number[][]): number {
        const offset = 10001;
        const parent: number[] = Array.from({ length: 2 * offset }, (_, i) => i);

        const find = (x: number): number => {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const union = (a: number, b: number): void => {
            parent[find(a)] = find(b);
        };

        for (const [x, y] of stones) {
            union(x, y + offset);
        }

        const roots = new Set<number>();
        for (const [x] of stones) {
            roots.add(find(x));
        }

        return stones.length - roots.size;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log m)$ amortized, plus $O(m)$ to initialize
- Space complexity: $O(m + n)$

> Where $n$ is the number of stones and $m$ is the number of row and column nodes (here $2 \cdot 10001 = 20002$). With path halving but no union by size or rank, each `find` costs $O(\log m)$ amortized.

---

## Common Pitfalls

### Counting Stones Instead of Groups

The number of removable stones is not the number of stones that share a row or column with another stone. Each connected group must leave exactly one stone behind, so the answer is `n - groups`. In the group `[0,1], [1,1], [1,0]` from Example 1, every stone shares a row or column with another stone, but only two of the three can be removed, because the last stone left has no partner.

### Letting Rows and Columns Collide in Union-Find

A row `5` and a column `5` are different things. If both use node `5`, unrelated stones become connected. Shift the columns by an offset larger than any row value so the two kinds of nodes never share an id.

### Only Comparing Adjacent Stones in the Input

Two stones that share a row or column may be far apart in the input list, and a chain such as `[0,1] - [1,1] - [1,0]` links stones that do not share a coordinate directly. The group must be found through full traversal or union operations, not by comparing each stone only to the next one.
