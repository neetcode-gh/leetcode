## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Trees as Graphs** - The tree arrives as an undirected edge list, so we build adjacency lists and treat node `0` as the root
- **Depth First and Breadth First Search** - Traversing the tree, and handling every child before its parent (postorder in DFS, or BFS order reversed)
- **Frequency Counting** - Tracking how many nodes of each of the 26 letters appear in a group of nodes

---

## 1. Merge Letter Counts from Children

### Intuition

The answer for a node depends only on its subtree, so if every node knows how many of each letter its subtree holds, we can read the answer straight off. A node's letter counts are its own letter plus the sum of its children's counts.

To combine children before parents without recursion, we first run a BFS from node `0` and record the visiting order and each node's parent. In that order a parent always appears before its children, so walking it backwards guarantees every child is finished before its parent. For each node we add one to its own letter, record `ans[node] = cnt[node][letter]`, and then add its whole 26-entry array into its parent's array.

### Algorithm

1. Build an adjacency list from `edges`.
2. Run a BFS from node `0`, recording the `order` of nodes and each node's `parent`.
3. Create a `cnt` table with one row of 26 zeros per node.
4. Go through `order` from the end to the start. For each `node`:
    - Increase `cnt[node][c]` by `1`, where `c` is the index of its label.
    - Set `ans[node] = cnt[node][c]`.
    - If it has a parent, add every entry of `cnt[node]` to `cnt[parent]`.
5. Return `ans`.

::tabs-start

```python
class Solution:
    def countSubTrees(self, n: int, edges: List[List[int]], labels: str) -> List[int]:
        adj = [[] for _ in range(n)]
        for a, b in edges:
            adj[a].append(b)
            adj[b].append(a)

        parent = [-1] * n
        visited = [False] * n
        visited[0] = True
        order = [0]
        for node in order:
            for nxt in adj[node]:
                if not visited[nxt]:
                    visited[nxt] = True
                    parent[nxt] = node
                    order.append(nxt)

        cnt = [[0] * 26 for _ in range(n)]
        ans = [0] * n
        for node in reversed(order):
            c = ord(labels[node]) - ord('a')
            cnt[node][c] += 1
            ans[node] = cnt[node][c]
            p = parent[node]
            if p >= 0:
                for k in range(26):
                    cnt[p][k] += cnt[node][k]

        return ans
```

```java

public class Solution {
    public int[] countSubTrees(int n, int[][] edges, String labels) {
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            adj.add(new ArrayList<>());
        }
        for (int[] e : edges) {
            adj.get(e[0]).add(e[1]);
            adj.get(e[1]).add(e[0]);
        }

        int[] parent = new int[n];
        Arrays.fill(parent, -1);
        boolean[] visited = new boolean[n];
        int[] order = new int[n];
        int head = 0, tail = 0;
        order[tail++] = 0;
        visited[0] = true;
        while (head < tail) {
            int node = order[head++];
            for (int nxt : adj.get(node)) {
                if (!visited[nxt]) {
                    visited[nxt] = true;
                    parent[nxt] = node;
                    order[tail++] = nxt;
                }
            }
        }

        int[][] cnt = new int[n][26];
        int[] ans = new int[n];
        for (int i = n - 1; i >= 0; i--) {
            int node = order[i];
            int c = labels.charAt(node) - 'a';
            cnt[node][c]++;
            ans[node] = cnt[node][c];
            int p = parent[node];
            if (p >= 0) {
                for (int k = 0; k < 26; k++) {
                    cnt[p][k] += cnt[node][k];
                }
            }
        }

        return ans;
    }
}
```

```cpp

class Solution {
public:
    vector<int> countSubTrees(int n, vector<vector<int>>& edges, string labels) {
        vector<vector<int>> adj(n);
        for (auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        vector<int> parent(n, -1);
        vector<bool> visited(n, false);
        vector<int> order = {0};
        visited[0] = true;
        for (int i = 0; i < (int)order.size(); i++) {
            int node = order[i];
            for (int nxt : adj[node]) {
                if (!visited[nxt]) {
                    visited[nxt] = true;
                    parent[nxt] = node;
                    order.push_back(nxt);
                }
            }
        }

        vector<array<int, 26>> cnt(n);
        for (auto& row : cnt) {
            row.fill(0);
        }
        vector<int> ans(n, 0);
        for (int i = n - 1; i >= 0; i--) {
            int node = order[i];
            int c = labels[node] - 'a';
            cnt[node][c]++;
            ans[node] = cnt[node][c];
            int p = parent[node];
            if (p >= 0) {
                for (int k = 0; k < 26; k++) {
                    cnt[p][k] += cnt[node][k];
                }
            }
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
     * @param {string} labels
     * @return {number[]}
     */
    countSubTrees(n, edges, labels) {
        const adj = Array.from({ length: n }, () => []);
        for (const [a, b] of edges) {
            adj[a].push(b);
            adj[b].push(a);
        }

        const parent = new Array(n).fill(-1);
        const visited = new Array(n).fill(false);
        visited[0] = true;
        const order = [0];
        for (let i = 0; i < order.length; i++) {
            const node = order[i];
            for (const nxt of adj[node]) {
                if (!visited[nxt]) {
                    visited[nxt] = true;
                    parent[nxt] = node;
                    order.push(nxt);
                }
            }
        }

        const cnt = Array.from({ length: n }, () => new Array(26).fill(0));
        const ans = new Array(n).fill(0);
        for (let i = n - 1; i >= 0; i--) {
            const node = order[i];
            const c = labels.charCodeAt(node) - 97;
            cnt[node][c]++;
            ans[node] = cnt[node][c];
            const p = parent[node];
            if (p >= 0) {
                for (let k = 0; k < 26; k++) {
                    cnt[p][k] += cnt[node][k];
                }
            }
        }

        return ans;
    }
}
```

```csharp

public class Solution {
    public int[] CountSubTrees(int n, int[][] edges, string labels) {
        var adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }
        foreach (var e in edges) {
            adj[e[0]].Add(e[1]);
            adj[e[1]].Add(e[0]);
        }

        int[] parent = new int[n];
        Array.Fill(parent, -1);
        bool[] visited = new bool[n];
        int[] order = new int[n];
        int head = 0, tail = 0;
        order[tail++] = 0;
        visited[0] = true;
        while (head < tail) {
            int node = order[head++];
            foreach (int nxt in adj[node]) {
                if (!visited[nxt]) {
                    visited[nxt] = true;
                    parent[nxt] = node;
                    order[tail++] = nxt;
                }
            }
        }

        int[][] cnt = new int[n][];
        for (int i = 0; i < n; i++) {
            cnt[i] = new int[26];
        }
        int[] ans = new int[n];
        for (int i = n - 1; i >= 0; i--) {
            int node = order[i];
            int c = labels[node] - 'a';
            cnt[node][c]++;
            ans[node] = cnt[node][c];
            int p = parent[node];
            if (p >= 0) {
                for (int k = 0; k < 26; k++) {
                    cnt[p][k] += cnt[node][k];
                }
            }
        }

        return ans;
    }
}
```

```go

func countSubTrees(n int, edges [][]int, labels string) []int {
    adj := make([][]int, n)
    for _, e := range edges {
        adj[e[0]] = append(adj[e[0]], e[1])
        adj[e[1]] = append(adj[e[1]], e[0])
    }

    parent := make([]int, n)
    for i := range parent {
        parent[i] = -1
    }
    visited := make([]bool, n)
    visited[0] = true
    order := []int{0}
    for i := 0; i < len(order); i++ {
        node := order[i]
        for _, nxt := range adj[node] {
            if !visited[nxt] {
                visited[nxt] = true
                parent[nxt] = node
                order = append(order, nxt)
            }
        }
    }

    cnt := make([][26]int, n)
    ans := make([]int, n)
    for i := n - 1; i >= 0; i-- {
        node := order[i]
        c := int(labels[node] - 'a')
        cnt[node][c]++
        ans[node] = cnt[node][c]
        if p := parent[node]; p >= 0 {
            for k := 0; k < 26; k++ {
                cnt[p][k] += cnt[node][k]
            }
        }
    }

    return ans
}
```

```kotlin

class Solution {
    fun countSubTrees(n: Int, edges: Array<IntArray>, labels: String): IntArray {
        val adj = Array(n) { mutableListOf<Int>() }
        for (e in edges) {
            adj[e[0]].add(e[1])
            adj[e[1]].add(e[0])
        }

        val parent = IntArray(n) { -1 }
        val visited = BooleanArray(n)
        val order = IntArray(n)
        var head = 0
        var tail = 0
        order[tail++] = 0
        visited[0] = true
        while (head < tail) {
            val node = order[head++]
            for (nxt in adj[node]) {
                if (!visited[nxt]) {
                    visited[nxt] = true
                    parent[nxt] = node
                    order[tail++] = nxt
                }
            }
        }

        val cnt = Array(n) { IntArray(26) }
        val ans = IntArray(n)
        for (i in n - 1 downTo 0) {
            val node = order[i]
            val c = labels[node] - 'a'
            cnt[node][c]++
            ans[node] = cnt[node][c]
            val p = parent[node]
            if (p >= 0) {
                for (k in 0 until 26) {
                    cnt[p][k] += cnt[node][k]
                }
            }
        }

        return ans
    }
}
```

```swift

class Solution {
    func countSubTrees(_ n: Int, _ edges: [[Int]], _ labels: String) -> [Int] {
        var adj = [[Int]](repeating: [], count: n)
        for e in edges {
            adj[e[0]].append(e[1])
            adj[e[1]].append(e[0])
        }

        let chars = Array(labels.utf8)
        var parent = [Int](repeating: -1, count: n)
        var visited = [Bool](repeating: false, count: n)
        visited[0] = true
        var order = [0]
        var head = 0
        while head < order.count {
            let node = order[head]
            head += 1
            for nxt in adj[node] {
                if !visited[nxt] {
                    visited[nxt] = true
                    parent[nxt] = node
                    order.append(nxt)
                }
            }
        }

        var cnt = [[Int]](repeating: [Int](repeating: 0, count: 26), count: n)
        var ans = [Int](repeating: 0, count: n)
        for node in order.reversed() {
            let c = Int(chars[node]) - 97
            cnt[node][c] += 1
            ans[node] = cnt[node][c]
            let p = parent[node]
            if p >= 0 {
                for k in 0..<26 {
                    cnt[p][k] += cnt[node][k]
                }
            }
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn count_sub_trees(n: i32, edges: Vec<Vec<i32>>, labels: String) -> Vec<i32> {
        let n = n as usize;
        let mut adj = vec![Vec::new(); n];
        for e in &edges {
            let (a, b) = (e[0] as usize, e[1] as usize);
            adj[a].push(b);
            adj[b].push(a);
        }

        let chars = labels.as_bytes();
        let mut parent = vec![usize::MAX; n];
        let mut visited = vec![false; n];
        visited[0] = true;
        let mut order = vec![0usize];
        let mut head = 0;
        while head < order.len() {
            let node = order[head];
            head += 1;
            for &nxt in &adj[node] {
                if !visited[nxt] {
                    visited[nxt] = true;
                    parent[nxt] = node;
                    order.push(nxt);
                }
            }
        }

        let mut cnt = vec![[0i32; 26]; n];
        let mut ans = vec![0; n];
        for &node in order.iter().rev() {
            let c = (chars[node] - b'a') as usize;
            cnt[node][c] += 1;
            ans[node] = cnt[node][c];
            let p = parent[node];
            if p != usize::MAX {
                let child = cnt[node];
                for k in 0..26 {
                    cnt[p][k] += child[k];
                }
            }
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
     * @param {string} labels
     * @return {number[]}
     */
    countSubTrees(n: number, edges: number[][], labels: string): number[] {
        const adj: number[][] = Array.from({ length: n }, () => []);
        for (const [a, b] of edges) {
            adj[a].push(b);
            adj[b].push(a);
        }

        const parent: number[] = new Array(n).fill(-1);
        const visited: boolean[] = new Array(n).fill(false);
        visited[0] = true;
        const order: number[] = [0];
        for (let i = 0; i < order.length; i++) {
            const node = order[i];
            for (const nxt of adj[node]) {
                if (!visited[nxt]) {
                    visited[nxt] = true;
                    parent[nxt] = node;
                    order.push(nxt);
                }
            }
        }

        const cnt: number[][] = Array.from({ length: n }, () => new Array(26).fill(0));
        const ans: number[] = new Array(n).fill(0);
        for (let i = n - 1; i >= 0; i--) {
            const node = order[i];
            const c = labels.charCodeAt(node) - 97;
            cnt[node][c]++;
            ans[node] = cnt[node][c];
            const p = parent[node];
            if (p >= 0) {
                for (let k = 0; k < 26; k++) {
                    cnt[p][k] += cnt[node][k];
                }
            }
        }

        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(26 \cdot n)$
- Space complexity: $O(26 \cdot n)$

> Where $n$ is the number of nodes in the tree.

---

## 2. Depth First Search with a Global Counter

### Intuition

We do not need a 26-entry array for every node. Keep one array `counts` for the whole traversal that records how many nodes of each letter have been **entered** so far. For a node with letter `c`, the nodes of that letter inside its subtree are exactly the ones entered between the moment we enter the node and the moment we leave it.

So when we enter a node we remember `before = counts[c]` and then increment `counts[c]`. When we leave it, every descendant has been entered, and `counts[c] - before` is the number of `c` nodes in its subtree, including itself.

To make the enter and exit moments explicit without recursion, we push `~node` onto the stack as an exit marker before pushing the children.

### Algorithm

1. Build an adjacency list from `edges`, and create `counts` (26 zeros), `before`, `ans` and a `visited` array.
2. Push node `0` onto a stack.
3. Pop `node` from the stack:
    - If `node >= 0` (entering): mark it visited, set `before[node] = counts[c]`, increment `counts[c]`, push `~node` as the exit marker, then push every unvisited neighbor.
    - Otherwise (leaving): recover `node = ~node` and set `ans[node] = counts[c] - before[node]`.
4. Return `ans`.

::tabs-start

```python
class Solution:
    def countSubTrees(self, n: int, edges: List[List[int]], labels: str) -> List[int]:
        adj = [[] for _ in range(n)]
        for a, b in edges:
            adj[a].append(b)
            adj[b].append(a)

        letters = [ord(c) - ord('a') for c in labels]
        counts = [0] * 26
        before = [0] * n
        ans = [0] * n
        visited = [False] * n
        stack = [0]

        while stack:
            node = stack.pop()
            if node >= 0:
                visited[node] = True
                before[node] = counts[letters[node]]
                counts[letters[node]] += 1
                stack.append(~node)
                for nxt in adj[node]:
                    if not visited[nxt]:
                        stack.append(nxt)
            else:
                node = ~node
                ans[node] = counts[letters[node]] - before[node]

        return ans
```

```java

public class Solution {
    public int[] countSubTrees(int n, int[][] edges, String labels) {
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            adj.add(new ArrayList<>());
        }
        for (int[] e : edges) {
            adj.get(e[0]).add(e[1]);
            adj.get(e[1]).add(e[0]);
        }

        int[] counts = new int[26];
        int[] before = new int[n];
        int[] ans = new int[n];
        boolean[] visited = new boolean[n];
        Deque<Integer> stack = new ArrayDeque<>();
        stack.push(0);

        while (!stack.isEmpty()) {
            int node = stack.pop();
            if (node >= 0) {
                visited[node] = true;
                int c = labels.charAt(node) - 'a';
                before[node] = counts[c];
                counts[c]++;
                stack.push(~node);
                for (int nxt : adj.get(node)) {
                    if (!visited[nxt]) {
                        stack.push(nxt);
                    }
                }
            } else {
                node = ~node;
                int c = labels.charAt(node) - 'a';
                ans[node] = counts[c] - before[node];
            }
        }

        return ans;
    }
}
```

```cpp

class Solution {
public:
    vector<int> countSubTrees(int n, vector<vector<int>>& edges, string labels) {
        vector<vector<int>> adj(n);
        for (auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        vector<int> counts(26, 0);
        vector<int> before(n, 0);
        vector<int> ans(n, 0);
        vector<bool> visited(n, false);
        stack<int> stk;
        stk.push(0);

        while (!stk.empty()) {
            int node = stk.top();
            stk.pop();
            if (node >= 0) {
                visited[node] = true;
                int c = labels[node] - 'a';
                before[node] = counts[c];
                counts[c]++;
                stk.push(~node);
                for (int nxt : adj[node]) {
                    if (!visited[nxt]) {
                        stk.push(nxt);
                    }
                }
            } else {
                node = ~node;
                int c = labels[node] - 'a';
                ans[node] = counts[c] - before[node];
            }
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
     * @param {string} labels
     * @return {number[]}
     */
    countSubTrees(n, edges, labels) {
        const adj = Array.from({ length: n }, () => []);
        for (const [a, b] of edges) {
            adj[a].push(b);
            adj[b].push(a);
        }

        const counts = new Array(26).fill(0);
        const before = new Array(n).fill(0);
        const ans = new Array(n).fill(0);
        const visited = new Array(n).fill(false);
        const stack = [0];

        while (stack.length) {
            let node = stack.pop();
            if (node >= 0) {
                visited[node] = true;
                const c = labels.charCodeAt(node) - 97;
                before[node] = counts[c];
                counts[c]++;
                stack.push(~node);
                for (const nxt of adj[node]) {
                    if (!visited[nxt]) {
                        stack.push(nxt);
                    }
                }
            } else {
                node = ~node;
                const c = labels.charCodeAt(node) - 97;
                ans[node] = counts[c] - before[node];
            }
        }

        return ans;
    }
}
```

```csharp

public class Solution {
    public int[] CountSubTrees(int n, int[][] edges, string labels) {
        var adj = new List<int>[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new List<int>();
        }
        foreach (var e in edges) {
            adj[e[0]].Add(e[1]);
            adj[e[1]].Add(e[0]);
        }

        int[] counts = new int[26];
        int[] before = new int[n];
        int[] ans = new int[n];
        bool[] visited = new bool[n];
        var stack = new Stack<int>();
        stack.Push(0);

        while (stack.Count > 0) {
            int node = stack.Pop();
            if (node >= 0) {
                visited[node] = true;
                int c = labels[node] - 'a';
                before[node] = counts[c];
                counts[c]++;
                stack.Push(~node);
                foreach (int nxt in adj[node]) {
                    if (!visited[nxt]) {
                        stack.Push(nxt);
                    }
                }
            } else {
                node = ~node;
                int c = labels[node] - 'a';
                ans[node] = counts[c] - before[node];
            }
        }

        return ans;
    }
}
```

```go

func countSubTrees(n int, edges [][]int, labels string) []int {
    adj := make([][]int, n)
    for _, e := range edges {
        adj[e[0]] = append(adj[e[0]], e[1])
        adj[e[1]] = append(adj[e[1]], e[0])
    }

    counts := make([]int, 26)
    before := make([]int, n)
    ans := make([]int, n)
    visited := make([]bool, n)
    stack := []int{0}

    for len(stack) > 0 {
        node := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        if node >= 0 {
            visited[node] = true
            c := int(labels[node] - 'a')
            before[node] = counts[c]
            counts[c]++
            stack = append(stack, ^node)
            for _, nxt := range adj[node] {
                if !visited[nxt] {
                    stack = append(stack, nxt)
                }
            }
        } else {
            node = ^node
            c := int(labels[node] - 'a')
            ans[node] = counts[c] - before[node]
        }
    }

    return ans
}
```

```kotlin

class Solution {
    fun countSubTrees(n: Int, edges: Array<IntArray>, labels: String): IntArray {
        val adj = Array(n) { mutableListOf<Int>() }
        for (e in edges) {
            adj[e[0]].add(e[1])
            adj[e[1]].add(e[0])
        }

        val counts = IntArray(26)
        val before = IntArray(n)
        val ans = IntArray(n)
        val visited = BooleanArray(n)
        val stack = ArrayDeque<Int>()
        stack.addLast(0)

        while (stack.isNotEmpty()) {
            var node = stack.removeLast()
            if (node >= 0) {
                visited[node] = true
                val c = labels[node] - 'a'
                before[node] = counts[c]
                counts[c]++
                stack.addLast(node.inv())
                for (nxt in adj[node]) {
                    if (!visited[nxt]) {
                        stack.addLast(nxt)
                    }
                }
            } else {
                node = node.inv()
                val c = labels[node] - 'a'
                ans[node] = counts[c] - before[node]
            }
        }

        return ans
    }
}
```

```swift

class Solution {
    func countSubTrees(_ n: Int, _ edges: [[Int]], _ labels: String) -> [Int] {
        var adj = [[Int]](repeating: [], count: n)
        for e in edges {
            adj[e[0]].append(e[1])
            adj[e[1]].append(e[0])
        }

        let chars = Array(labels.utf8)
        var counts = [Int](repeating: 0, count: 26)
        var before = [Int](repeating: 0, count: n)
        var ans = [Int](repeating: 0, count: n)
        var visited = [Bool](repeating: false, count: n)
        var stack = [0]

        while var node = stack.popLast() {
            if node >= 0 {
                visited[node] = true
                let c = Int(chars[node]) - 97
                before[node] = counts[c]
                counts[c] += 1
                stack.append(~node)
                for nxt in adj[node] {
                    if !visited[nxt] {
                        stack.append(nxt)
                    }
                }
            } else {
                node = ~node
                let c = Int(chars[node]) - 97
                ans[node] = counts[c] - before[node]
            }
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn count_sub_trees(n: i32, edges: Vec<Vec<i32>>, labels: String) -> Vec<i32> {
        let n = n as usize;
        let mut adj = vec![Vec::new(); n];
        for e in &edges {
            let (a, b) = (e[0] as usize, e[1] as usize);
            adj[a].push(b);
            adj[b].push(a);
        }

        let chars = labels.as_bytes();
        let mut counts = [0i32; 26];
        let mut before = vec![0i32; n];
        let mut ans = vec![0i32; n];
        let mut visited = vec![false; n];
        let mut stack: Vec<(usize, bool)> = vec![(0, true)];

        while let Some((node, entering)) = stack.pop() {
            let c = (chars[node] - b'a') as usize;
            if entering {
                visited[node] = true;
                before[node] = counts[c];
                counts[c] += 1;
                stack.push((node, false));
                for &nxt in &adj[node] {
                    if !visited[nxt] {
                        stack.push((nxt, true));
                    }
                }
            } else {
                ans[node] = counts[c] - before[node];
            }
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
     * @param {string} labels
     * @return {number[]}
     */
    countSubTrees(n: number, edges: number[][], labels: string): number[] {
        const adj: number[][] = Array.from({ length: n }, () => []);
        for (const [a, b] of edges) {
            adj[a].push(b);
            adj[b].push(a);
        }

        const counts: number[] = new Array(26).fill(0);
        const before: number[] = new Array(n).fill(0);
        const ans: number[] = new Array(n).fill(0);
        const visited: boolean[] = new Array(n).fill(false);
        const stack: number[] = [0];

        while (stack.length) {
            let node = stack.pop()!;
            if (node >= 0) {
                visited[node] = true;
                const c = labels.charCodeAt(node) - 97;
                before[node] = counts[c];
                counts[c]++;
                stack.push(~node);
                for (const nxt of adj[node]) {
                    if (!visited[nxt]) {
                        stack.push(nxt);
                    }
                }
            } else {
                node = ~node;
                const c = labels.charCodeAt(node) - 97;
                ans[node] = counts[c] - before[node];
            }
        }

        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree.

---

## Common Pitfalls

### Treating the Edges as Directed

The pairs in `edges` can list the two nodes in either order, as in `[2,0]` and `[1,2]`. Build the adjacency list in both directions and track visited nodes (or parents) so the traversal from node `0` does not walk back up the tree.

### Counting Only Descendants

A node's own label counts toward its answer, so every leaf has `ans = 1`. When using the before-and-after trick, take `before` before incrementing the counter for the node itself, otherwise the node is left out.

### Deep Recursion on a Path-Shaped Tree

With up to $10^5$ nodes the tree can be a single chain, and a recursive DFS may overflow the call stack in some languages. Using an explicit stack or a BFS order, as both approaches do, avoids the problem.
