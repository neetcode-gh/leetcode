## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Tree Traversal** - Exploring tree nodes and identifying leaf nodes (nodes with no left or right child)
- **Graph Representation** - Converting a rooted tree into an undirected adjacency list so edges can be traversed upward toward parents
- **Breadth-First Search (BFS)** - Finding the shortest unweighted path from a starting node to the nearest target

---

## 1. Graph Conversion + Breadth-First Search

### Intuition

A binary tree only gives downward pointers (`left` and `right`), but the closest leaf to node `k` might lie outside `k`'s subtree, requiring us to move upward through ancestors first. Because every node value is distinct, we can convert the binary tree into an undirected graph keyed by node value and record all leaf values in a set.

Once the tree is represented as an unweighted undirected graph, the problem reduces to finding the shortest path from `k` to any leaf. A standard Breadth-First Search (BFS) starting from `k` explores nodes in increasing order of distance, so the first leaf popped from the queue is guaranteed to be a closest leaf.

### Algorithm

1. Initialize an adjacency map `graph` and a set `leaves`.
2. Traverse the tree iteratively from `root` using a stack:
   - If a node has neither a left nor a right child, add its value to `leaves`.
   - For each non-null child, add an undirected edge between `node.val` and `child.val` in `graph` and push the child onto the stack.
3. Start a BFS queue with `[k]` and a `visited` set containing `k`.
4. While the queue is not empty:
   - Dequeue node value `u`.
   - If `u` is in `leaves`, return `u`.
   - For each unvisited neighbor `w` of `u` in `graph`, mark `w` visited and enqueue `w`.

::tabs-start

```python
class Solution:
    def findClosestLeaf(self, root: Optional[TreeNode], k: int) -> int:
        graph = defaultdict(list)
        leaves = set()
        stack = [root]

        while stack:
            node = stack.pop()
            if not node.left and not node.right:
                leaves.add(node.val)
            if node.left:
                graph[node.val].append(node.left.val)
                graph[node.left.val].append(node.val)
                stack.append(node.left)
            if node.right:
                graph[node.val].append(node.right.val)
                graph[node.right.val].append(node.val)
                stack.append(node.right)

        queue = deque([k])
        visited = {k}
        while queue:
            u = queue.popleft()
            if u in leaves:
                return u
            for w in graph[u]:
                if w not in visited:
                    visited.add(w)
                    queue.append(w)

        return -1
```

```java
class Solution {
    public int findClosestLeaf(TreeNode root, int k) {
        Map<Integer, List<Integer>> graph = new HashMap<>();
        Set<Integer> leaves = new HashSet<>();
        Deque<TreeNode> stack = new ArrayDeque<>();
        stack.push(root);

        while (!stack.isEmpty()) {
            TreeNode node = stack.pop();
            graph.putIfAbsent(node.val, new ArrayList<>());
            if (node.left == null && node.right == null) {
                leaves.add(node.val);
            }
            if (node.left != null) {
                graph.get(node.val).add(node.left.val);
                graph.computeIfAbsent(node.left.val, x -> new ArrayList<>()).add(node.val);
                stack.push(node.left);
            }
            if (node.right != null) {
                graph.get(node.val).add(node.right.val);
                graph.computeIfAbsent(node.right.val, x -> new ArrayList<>()).add(node.val);
                stack.push(node.right);
            }
        }

        Deque<Integer> queue = new ArrayDeque<>();
        Set<Integer> visited = new HashSet<>();
        queue.offer(k);
        visited.add(k);

        while (!queue.isEmpty()) {
            int u = queue.poll();
            if (leaves.contains(u)) {
                return u;
            }
            for (int w : graph.getOrDefault(u, Collections.emptyList())) {
                if (visited.add(w)) {
                    queue.offer(w);
                }
            }
        }

        return -1;
    }
}
```

```cpp
class Solution {
public:
    int findClosestLeaf(TreeNode* root, int k) {
        unordered_map<int, vector<int>> graph;
        unordered_set<int> leaves;
        vector<TreeNode*> stack = {root};

        while (!stack.empty()) {
            TreeNode* node = stack.back();
            stack.pop_back();
            if (!node->left && !node->right) {
                leaves.insert(node->val);
            }
            if (node->left) {
                graph[node->val].push_back(node->left->val);
                graph[node->left->val].push_back(node->val);
                stack.push_back(node->left);
            }
            if (node->right) {
                graph[node->val].push_back(node->right->val);
                graph[node->right->val].push_back(node->val);
                stack.push_back(node->right);
            }
        }

        queue<int> q;
        unordered_set<int> visited;
        q.push(k);
        visited.insert(k);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (leaves.count(u)) {
                return u;
            }
            for (int w : graph[u]) {
                if (!visited.count(w)) {
                    visited.insert(w);
                    q.push(w);
                }
            }
        }

        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {TreeNode} root
     * @param {number} k
     * @return {number}
     */
    findClosestLeaf(root, k) {
        const graph = new Map();
        const leaves = new Set();
        const stack = [root];

        while (stack.length > 0) {
            const node = stack.pop();
            if (!graph.has(node.val)) {
                graph.set(node.val, []);
            }
            if (!node.left && !node.right) {
                leaves.add(node.val);
            }
            if (node.left) {
                graph.get(node.val).push(node.left.val);
                if (!graph.has(node.left.val)) {
                    graph.set(node.left.val, []);
                }
                graph.get(node.left.val).push(node.val);
                stack.push(node.left);
            }
            if (node.right) {
                graph.get(node.val).push(node.right.val);
                if (!graph.has(node.right.val)) {
                    graph.set(node.right.val, []);
                }
                graph.get(node.right.val).push(node.val);
                stack.push(node.right);
            }
        }

        const queue = [k];
        const visited = new Set([k]);
        for (let head = 0; head < queue.length; head++) {
            const u = queue[head];
            if (leaves.has(u)) {
                return u;
            }
            for (const w of graph.get(u) || []) {
                if (!visited.has(w)) {
                    visited.add(w);
                    queue.push(w);
                }
            }
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int FindClosestLeaf(TreeNode root, int k) {
        Dictionary<int, List<int>> graph = new Dictionary<int, List<int>>();
        HashSet<int> leaves = new HashSet<int>();
        Stack<TreeNode> stack = new Stack<TreeNode>();
        stack.Push(root);

        while (stack.Count > 0) {
            TreeNode node = stack.Pop();
            if (!graph.ContainsKey(node.val)) {
                graph[node.val] = new List<int>();
            }
            if (node.left == null && node.right == null) {
                leaves.Add(node.val);
            }
            if (node.left != null) {
                graph[node.val].Add(node.left.val);
                if (!graph.ContainsKey(node.left.val)) {
                    graph[node.left.val] = new List<int>();
                }
                graph[node.left.val].Add(node.val);
                stack.Push(node.left);
            }
            if (node.right != null) {
                graph[node.val].Add(node.right.val);
                if (!graph.ContainsKey(node.right.val)) {
                    graph[node.right.val] = new List<int>();
                }
                graph[node.right.val].Add(node.val);
                stack.Push(node.right);
            }
        }

        Queue<int> queue = new Queue<int>();
        HashSet<int> visited = new HashSet<int>();
        queue.Enqueue(k);
        visited.Add(k);

        while (queue.Count > 0) {
            int u = queue.Dequeue();
            if (leaves.Contains(u)) {
                return u;
            }
            foreach (int w in graph[u]) {
                if (visited.Add(w)) {
                    queue.Enqueue(w);
                }
            }
        }

        return -1;
    }
}
```

```go
func findClosestLeaf(root *TreeNode, k int) int {
    graph := make(map[int][]int)
    leaves := make(map[int]bool)
    stack := []*TreeNode{root}

    for len(stack) > 0 {
        node := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        if node.Left == nil && node.Right == nil {
            leaves[node.Val] = true
        }
        if node.Left != nil {
            graph[node.Val] = append(graph[node.Val], node.Left.Val)
            graph[node.Left.Val] = append(graph[node.Left.Val], node.Val)
            stack = append(stack, node.Left)
        }
        if node.Right != nil {
            graph[node.Val] = append(graph[node.Val], node.Right.Val)
            graph[node.Right.Val] = append(graph[node.Right.Val], node.Val)
            stack = append(stack, node.Right)
        }
    }

    queue := []int{k}
    visited := map[int]bool{k: true}
    for head := 0; head < len(queue); head++ {
        u := queue[head]
        if leaves[u] {
            return u
        }
        for _, w := range graph[u] {
            if !visited[w] {
                visited[w] = true
                queue = append(queue, w)
            }
        }
    }

    return -1
}
```

```kotlin
class Solution {
    fun findClosestLeaf(root: TreeNode?, k: Int): Int {
        if (root == null) return -1
        val graph = HashMap<Int, MutableList<Int>>()
        val leaves = HashSet<Int>()
        val stack = java.util.ArrayDeque<TreeNode>()
        stack.push(root)

        while (stack.isNotEmpty()) {
            val node = stack.pop()
            graph.putIfAbsent(node.`val`, mutableListOf())
            if (node.left == null && node.right == null) {
                leaves.add(node.`val`)
            }
            node.left?.let { left ->
                graph[node.`val`]!!.add(left.`val`)
                graph.getOrPut(left.`val`) { mutableListOf() }.add(node.`val`)
                stack.push(left)
            }
            node.right?.let { right ->
                graph[node.`val`]!!.add(right.`val`)
                graph.getOrPut(right.`val`) { mutableListOf() }.add(node.`val`)
                stack.push(right)
            }
        }

        val queue = java.util.ArrayDeque<Int>()
        val visited = HashSet<Int>()
        queue.add(k)
        visited.add(k)

        while (queue.isNotEmpty()) {
            val u = queue.remove()
            if (u in leaves) {
                return u
            }
            for (w in graph[u] ?: emptyList()) {
                if (visited.add(w)) {
                    queue.add(w)
                }
            }
        }

        return -1
    }
}
```

```swift
class Solution {
    func findClosestLeaf(_ root: TreeNode?, _ k: Int) -> Int {
        guard let root = root else { return -1 }
        var graph = [Int: [Int]]()
        var leaves = Set<Int>()
        var stack = [root]

        while let node = stack.popLast() {
            if node.left == nil && node.right == nil {
                leaves.insert(node.val)
            }
            if let left = node.left {
                graph[node.val, default: []].append(left.val)
                graph[left.val, default: []].append(node.val)
                stack.append(left)
            }
            if let right = node.right {
                graph[node.val, default: []].append(right.val)
                graph[right.val, default: []].append(node.val)
                stack.append(right)
            }
        }

        var queue = [k]
        var visited: Set<Int> = [k]
        var head = 0
        while head < queue.count {
            let u = queue[head]
            head += 1
            if leaves.contains(u) {
                return u
            }
            for w in graph[u, default: []] {
                if visited.insert(w).inserted {
                    queue.append(w)
                }
            }
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn find_closest_leaf(root: Option<Rc<RefCell<TreeNode>>>, k: i32) -> i32 {
        let Some(root_node) = root else {
            return -1;
        };
        let mut graph: HashMap<i32, Vec<i32>> = HashMap::new();
        let mut leaves: HashSet<i32> = HashSet::new();
        let mut stack = vec![root_node];

        while let Some(node) = stack.pop() {
            let (val, left, right) = {
                let b = node.borrow();
                (b.val, b.left.clone(), b.right.clone())
            };
            if left.is_none() && right.is_none() {
                leaves.insert(val);
            }
            if let Some(l) = left {
                let lv = l.borrow().val;
                graph.entry(val).or_default().push(lv);
                graph.entry(lv).or_default().push(val);
                stack.push(l);
            }
            if let Some(r) = right {
                let rv = r.borrow().val;
                graph.entry(val).or_default().push(rv);
                graph.entry(rv).or_default().push(val);
                stack.push(r);
            }
        }

        let mut queue = VecDeque::new();
        let mut visited = HashSet::new();
        queue.push_back(k);
        visited.insert(k);

        while let Some(u) = queue.pop_front() {
            if leaves.contains(&u) {
                return u;
            }
            if let Some(neighbors) = graph.get(&u) {
                for &w in neighbors {
                    if visited.insert(w) {
                        queue.push_back(w);
                    }
                }
            }
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode} root
     * @param {number} k
     * @return {number}
     */
    findClosestLeaf(root: TreeNode | null, k: number): number {
        if (root === null) return -1;
        const graph = new Map<number, number[]>();
        const leaves = new Set<number>();
        const stack: TreeNode[] = [root];

        while (stack.length > 0) {
            const node = stack.pop()!;
            if (!graph.has(node.val)) {
                graph.set(node.val, []);
            }
            if (node.left === null && node.right === null) {
                leaves.add(node.val);
            }
            if (node.left !== null) {
                graph.get(node.val)!.push(node.left.val);
                if (!graph.has(node.left.val)) {
                    graph.set(node.left.val, []);
                }
                graph.get(node.left.val)!.push(node.val);
                stack.push(node.left);
            }
            if (node.right !== null) {
                graph.get(node.val)!.push(node.right.val);
                if (!graph.has(node.right.val)) {
                    graph.set(node.right.val, []);
                }
                graph.get(node.right.val)!.push(node.val);
                stack.push(node.right);
            }
        }

        const queue: number[] = [k];
        const visited = new Set<number>([k]);
        for (let head = 0; head < queue.length; head++) {
            const u = queue[head];
            if (leaves.has(u)) {
                return u;
            }
            for (const w of graph.get(u) || []) {
                if (!visited.has(w)) {
                    visited.add(w);
                    queue.push(w);
                }
            }
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the binary tree.

---

## 2. Bottom-Up Subtree Distance + Ancestor Walk

### Intuition

Every simple path from node `k` to a leaf climbs upward to some ancestor `a` of `k` (including `k` itself with `0` upward steps) and then descends into `a`'s subtree to a leaf. If we precompute for every node the shortest downward distance to a leaf inside its own subtree (`downDist` and `downLeaf`), then the candidate distance via ancestor `a` is simply `stepsUp + downDist[a]`.

Even if `a`'s closest downward leaf lies back in the branch we came from, its candidate distance is strictly larger than the distance already evaluated at the child below `a`, so taking the minimum over all ancestors of `k` is exact. Flattening the tree with BFS into index arrays lets us compute `downDist` in a single reverse loop with no hash maps or recursion.

### Algorithm

1. Run a BFS from `root` to store nodes in top-down order while recording `vals`, `parentIdx`, `leftIdx`, `rightIdx`, and the index `targetIdx` of node `k`.
2. Allocate `downDist` and `downLeaf` arrays of size `n` and iterate `i` from `n - 1` down to `0`:
   - If `leftIdx[i] == -1` and `rightIdx[i] == -1`, node `i` is a leaf: set `downDist[i] = 0` and `downLeaf[i] = vals[i]`.
   - Otherwise, choose the existing child with the smaller `downDist` and set `downDist[i] = 1 + downDist[child]` and `downLeaf[i] = downLeaf[child]`.
3. Walk upward from `curr = targetIdx` with `steps = 0` while `curr != -1`:
   - If `steps + downDist[curr] < bestDist`, update `bestDist` and `bestLeaf = downLeaf[curr]`.
   - Advance `curr = parentIdx[curr]` and increment `steps`.
4. Return `bestLeaf`.

::tabs-start

```python
class Solution:
    def findClosestLeaf(self, root: Optional[TreeNode], k: int) -> int:
        nodes = [root]
        vals = []
        parent_idx = [-1]
        left_idx = []
        right_idx = []
        target_idx = 0

        i = 0
        while i < len(nodes):
            node = nodes[i]
            vals.append(node.val)
            if node.val == k:
                target_idx = i
            if node.left:
                left_idx.append(len(nodes))
                nodes.append(node.left)
                parent_idx.append(i)
            else:
                left_idx.append(-1)
            if node.right:
                right_idx.append(len(nodes))
                nodes.append(node.right)
                parent_idx.append(i)
            else:
                right_idx.append(-1)
            i += 1

        n = len(nodes)
        down_dist = [0] * n
        down_leaf = [0] * n

        for idx in range(n - 1, -1, -1):
            l, r = left_idx[idx], right_idx[idx]
            if l == -1 and r == -1:
                down_dist[idx] = 0
                down_leaf[idx] = vals[idx]
            elif r == -1 or (l != -1 and down_dist[l] <= down_dist[r]):
                down_dist[idx] = 1 + down_dist[l]
                down_leaf[idx] = down_leaf[l]
            else:
                down_dist[idx] = 1 + down_dist[r]
                down_leaf[idx] = down_leaf[r]

        best_dist = n + 1
        best_leaf = k
        curr = target_idx
        steps = 0
        while curr != -1:
            if steps + down_dist[curr] < best_dist:
                best_dist = steps + down_dist[curr]
                best_leaf = down_leaf[curr]
            curr = parent_idx[curr]
            steps += 1

        return best_leaf
```

```java
class Solution {
    public int findClosestLeaf(TreeNode root, int k) {
        List<TreeNode> nodes = new ArrayList<>();
        List<Integer> parentIdx = new ArrayList<>();
        List<Integer> leftIdx = new ArrayList<>();
        List<Integer> rightIdx = new ArrayList<>();
        nodes.add(root);
        parentIdx.add(-1);
        int targetIdx = 0;

        for (int i = 0; i < nodes.size(); i++) {
            TreeNode node = nodes.get(i);
            if (node.val == k) {
                targetIdx = i;
            }
            if (node.left != null) {
                leftIdx.add(nodes.size());
                nodes.add(node.left);
                parentIdx.add(i);
            } else {
                leftIdx.add(-1);
            }
            if (node.right != null) {
                rightIdx.add(nodes.size());
                nodes.add(node.right);
                parentIdx.add(i);
            } else {
                rightIdx.add(-1);
            }
        }

        int n = nodes.size();
        int[] downDist = new int[n];
        int[] downLeaf = new int[n];

        for (int i = n - 1; i >= 0; i--) {
            int l = leftIdx.get(i);
            int r = rightIdx.get(i);
            if (l == -1 && r == -1) {
                downDist[i] = 0;
                downLeaf[i] = nodes.get(i).val;
            } else if (r == -1 || (l != -1 && downDist[l] <= downDist[r])) {
                downDist[i] = 1 + downDist[l];
                downLeaf[i] = downLeaf[l];
            } else {
                downDist[i] = 1 + downDist[r];
                downLeaf[i] = downLeaf[r];
            }
        }

        int bestDist = n + 1;
        int bestLeaf = k;
        int curr = targetIdx;
        int steps = 0;
        while (curr != -1) {
            if (steps + downDist[curr] < bestDist) {
                bestDist = steps + downDist[curr];
                bestLeaf = downLeaf[curr];
            }
            curr = parentIdx.get(curr);
            steps++;
        }

        return bestLeaf;
    }
}
```

```cpp
class Solution {
public:
    int findClosestLeaf(TreeNode* root, int k) {
        vector<TreeNode*> nodes = {root};
        vector<int> parentIdx = {-1};
        vector<int> leftIdx;
        vector<int> rightIdx;
        int targetIdx = 0;

        for (int i = 0; i < (int)nodes.size(); i++) {
            TreeNode* node = nodes[i];
            if (node->val == k) {
                targetIdx = i;
            }
            if (node->left) {
                leftIdx.push_back((int)nodes.size());
                nodes.push_back(node->left);
                parentIdx.push_back(i);
            } else {
                leftIdx.push_back(-1);
            }
            if (node->right) {
                rightIdx.push_back((int)nodes.size());
                nodes.push_back(node->right);
                parentIdx.push_back(i);
            } else {
                rightIdx.push_back(-1);
            }
        }

        int n = (int)nodes.size();
        vector<int> downDist(n, 0);
        vector<int> downLeaf(n, 0);

        for (int i = n - 1; i >= 0; i--) {
            int l = leftIdx[i];
            int r = rightIdx[i];
            if (l == -1 && r == -1) {
                downDist[i] = 0;
                downLeaf[i] = nodes[i]->val;
            } else if (r == -1 || (l != -1 && downDist[l] <= downDist[r])) {
                downDist[i] = 1 + downDist[l];
                downLeaf[i] = downLeaf[l];
            } else {
                downDist[i] = 1 + downDist[r];
                downLeaf[i] = downLeaf[r];
            }
        }

        int bestDist = n + 1;
        int bestLeaf = k;
        int curr = targetIdx;
        int steps = 0;
        while (curr != -1) {
            if (steps + downDist[curr] < bestDist) {
                bestDist = steps + downDist[curr];
                bestLeaf = downLeaf[curr];
            }
            curr = parentIdx[curr];
            steps++;
        }

        return bestLeaf;
    }
};
```

```javascript
class Solution {
    /**
     * @param {TreeNode} root
     * @param {number} k
     * @return {number}
     */
    findClosestLeaf(root, k) {
        const nodes = [root];
        const parentIdx = [-1];
        const leftIdx = [];
        const rightIdx = [];
        let targetIdx = 0;

        for (let i = 0; i < nodes.length; i++) {
            const node = nodes[i];
            if (node.val === k) {
                targetIdx = i;
            }
            if (node.left) {
                leftIdx.push(nodes.length);
                nodes.push(node.left);
                parentIdx.push(i);
            } else {
                leftIdx.push(-1);
            }
            if (node.right) {
                rightIdx.push(nodes.length);
                nodes.push(node.right);
                parentIdx.push(i);
            } else {
                rightIdx.push(-1);
            }
        }

        const n = nodes.length;
        const downDist = new Array(n).fill(0);
        const downLeaf = new Array(n).fill(0);

        for (let i = n - 1; i >= 0; i--) {
            const l = leftIdx[i];
            const r = rightIdx[i];
            if (l === -1 && r === -1) {
                downDist[i] = 0;
                downLeaf[i] = nodes[i].val;
            } else if (r === -1 || (l !== -1 && downDist[l] <= downDist[r])) {
                downDist[i] = 1 + downDist[l];
                downLeaf[i] = downLeaf[l];
            } else {
                downDist[i] = 1 + downDist[r];
                downLeaf[i] = downLeaf[r];
            }
        }

        let bestDist = n + 1;
        let bestLeaf = k;
        let curr = targetIdx;
        let steps = 0;
        while (curr !== -1) {
            if (steps + downDist[curr] < bestDist) {
                bestDist = steps + downDist[curr];
                bestLeaf = downLeaf[curr];
            }
            curr = parentIdx[curr];
            steps++;
        }

        return bestLeaf;
    }
}
```

```csharp
public class Solution {
    public int FindClosestLeaf(TreeNode root, int k) {
        List<TreeNode> nodes = new List<TreeNode> { root };
        List<int> parentIdx = new List<int> { -1 };
        List<int> leftIdx = new List<int>();
        List<int> rightIdx = new List<int>();
        int targetIdx = 0;

        for (int i = 0; i < nodes.Count; i++) {
            TreeNode node = nodes[i];
            if (node.val == k) {
                targetIdx = i;
            }
            if (node.left != null) {
                leftIdx.Add(nodes.Count);
                nodes.Add(node.left);
                parentIdx.Add(i);
            } else {
                leftIdx.Add(-1);
            }
            if (node.right != null) {
                rightIdx.Add(nodes.Count);
                nodes.Add(node.right);
                parentIdx.Add(i);
            } else {
                rightIdx.Add(-1);
            }
        }

        int n = nodes.Count;
        int[] downDist = new int[n];
        int[] downLeaf = new int[n];

        for (int i = n - 1; i >= 0; i--) {
            int l = leftIdx[i];
            int r = rightIdx[i];
            if (l == -1 && r == -1) {
                downDist[i] = 0;
                downLeaf[i] = nodes[i].val;
            } else if (r == -1 || (l != -1 && downDist[l] <= downDist[r])) {
                downDist[i] = 1 + downDist[l];
                downLeaf[i] = downLeaf[l];
            } else {
                downDist[i] = 1 + downDist[r];
                downLeaf[i] = downLeaf[r];
            }
        }

        int bestDist = n + 1;
        int bestLeaf = k;
        int curr = targetIdx;
        int steps = 0;
        while (curr != -1) {
            if (steps + downDist[curr] < bestDist) {
                bestDist = steps + downDist[curr];
                bestLeaf = downLeaf[curr];
            }
            curr = parentIdx[curr];
            steps++;
        }

        return bestLeaf;
    }
}
```

```go
func findClosestLeaf(root *TreeNode, k int) int {
    nodes := []*TreeNode{root}
    parentIdx := []int{-1}
    leftIdx := []int{}
    rightIdx := []int{}
    targetIdx := 0

    for i := 0; i < len(nodes); i++ {
        node := nodes[i]
        if node.Val == k {
            targetIdx = i
        }
        if node.Left != nil {
            leftIdx = append(leftIdx, len(nodes))
            nodes = append(nodes, node.Left)
            parentIdx = append(parentIdx, i)
        } else {
            leftIdx = append(leftIdx, -1)
        }
        if node.Right != nil {
            rightIdx = append(rightIdx, len(nodes))
            nodes = append(nodes, node.Right)
            parentIdx = append(parentIdx, i)
        } else {
            rightIdx = append(rightIdx, -1)
        }
    }

    n := len(nodes)
    downDist := make([]int, n)
    downLeaf := make([]int, n)

    for i := n - 1; i >= 0; i-- {
        l, r := leftIdx[i], rightIdx[i]
        if l == -1 && r == -1 {
            downDist[i] = 0
            downLeaf[i] = nodes[i].Val
        } else if r == -1 || (l != -1 && downDist[l] <= downDist[r]) {
            downDist[i] = 1 + downDist[l]
            downLeaf[i] = downLeaf[l]
        } else {
            downDist[i] = 1 + downDist[r]
            downLeaf[i] = downLeaf[r]
        }
    }

    bestDist := n + 1
    bestLeaf := k
    curr := targetIdx
    steps := 0
    for curr != -1 {
        if steps+downDist[curr] < bestDist {
            bestDist = steps + downDist[curr]
            bestLeaf = downLeaf[curr]
        }
        curr = parentIdx[curr]
        steps++
    }

    return bestLeaf
}
```

```kotlin
class Solution {
    fun findClosestLeaf(root: TreeNode?, k: Int): Int {
        if (root == null) return -1
        val nodes = mutableListOf(root)
        val parentIdx = mutableListOf(-1)
        val leftIdx = mutableListOf<Int>()
        val rightIdx = mutableListOf<Int>()
        var targetIdx = 0

        var i = 0
        while (i < nodes.size) {
            val node = nodes[i]
            if (node.`val` == k) {
                targetIdx = i
            }
            val left = node.left
            if (left != null) {
                leftIdx.add(nodes.size)
                nodes.add(left)
                parentIdx.add(i)
            } else {
                leftIdx.add(-1)
            }
            val right = node.right
            if (right != null) {
                rightIdx.add(nodes.size)
                nodes.add(right)
                parentIdx.add(i)
            } else {
                rightIdx.add(-1)
            }
            i++
        }

        val n = nodes.size
        val downDist = IntArray(n)
        val downLeaf = IntArray(n)

        for (idx in n - 1 downTo 0) {
            val l = leftIdx[idx]
            val r = rightIdx[idx]
            if (l == -1 && r == -1) {
                downDist[idx] = 0
                downLeaf[idx] = nodes[idx].`val`
            } else if (r == -1 || (l != -1 && downDist[l] <= downDist[r])) {
                downDist[idx] = 1 + downDist[l]
                downLeaf[idx] = downLeaf[l]
            } else {
                downDist[idx] = 1 + downDist[r]
                downLeaf[idx] = downLeaf[r]
            }
        }

        var bestDist = n + 1
        var bestLeaf = k
        var curr = targetIdx
        var steps = 0
        while (curr != -1) {
            if (steps + downDist[curr] < bestDist) {
                bestDist = steps + downDist[curr]
                bestLeaf = downLeaf[curr]
            }
            curr = parentIdx[curr]
            steps++
        }

        return bestLeaf
    }
}
```

```swift
class Solution {
    func findClosestLeaf(_ root: TreeNode?, _ k: Int) -> Int {
        guard let root = root else { return -1 }
        var nodes = [root]
        var parentIdx = [-1]
        var leftIdx = [Int]()
        var rightIdx = [Int]()
        var targetIdx = 0

        var i = 0
        while i < nodes.count {
            let node = nodes[i]
            if node.val == k {
                targetIdx = i
            }
            if let left = node.left {
                leftIdx.append(nodes.count)
                nodes.append(left)
                parentIdx.append(i)
            } else {
                leftIdx.append(-1)
            }
            if let right = node.right {
                rightIdx.append(nodes.count)
                nodes.append(right)
                parentIdx.append(i)
            } else {
                rightIdx.append(-1)
            }
            i += 1
        }

        let n = nodes.count
        var downDist = Array(repeating: 0, count: n)
        var downLeaf = Array(repeating: 0, count: n)

        for idx in stride(from: n - 1, through: 0, by: -1) {
            let l = leftIdx[idx]
            let r = rightIdx[idx]
            if l == -1 && r == -1 {
                downDist[idx] = 0
                downLeaf[idx] = nodes[idx].val
            } else if r == -1 || (l != -1 && downDist[l] <= downDist[r]) {
                downDist[idx] = 1 + downDist[l]
                downLeaf[idx] = downLeaf[l]
            } else {
                downDist[idx] = 1 + downDist[r]
                downLeaf[idx] = downLeaf[r]
            }
        }

        var bestDist = n + 1
        var bestLeaf = k
        var curr = targetIdx
        var steps = 0
        while curr != -1 {
            if steps + downDist[curr] < bestDist {
                bestDist = steps + downDist[curr]
                bestLeaf = downLeaf[curr]
            }
            curr = parentIdx[curr]
            steps += 1
        }

        return bestLeaf
    }
}
```

```rust
impl Solution {
    pub fn find_closest_leaf(root: Option<Rc<RefCell<TreeNode>>>, k: i32) -> i32 {
        let Some(root_node) = root else {
            return -1;
        };
        let mut nodes = vec![root_node];
        let mut vals = Vec::new();
        let mut parent_idx: Vec<isize> = vec![-1];
        let mut left_idx: Vec<isize> = Vec::new();
        let mut right_idx: Vec<isize> = Vec::new();
        let mut target_idx = 0usize;

        let mut i = 0;
        while i < nodes.len() {
            let (val, left, right) = {
                let b = nodes[i].borrow();
                (b.val, b.left.clone(), b.right.clone())
            };
            vals.push(val);
            if val == k {
                target_idx = i;
            }
            if let Some(l) = left {
                left_idx.push(nodes.len() as isize);
                nodes.push(l);
                parent_idx.push(i as isize);
            } else {
                left_idx.push(-1);
            }
            if let Some(r) = right {
                right_idx.push(nodes.len() as isize);
                nodes.push(r);
                parent_idx.push(i as isize);
            } else {
                right_idx.push(-1);
            }
            i += 1;
        }

        let n = nodes.len();
        let mut down_dist = vec![0usize; n];
        let mut down_leaf = vec![0i32; n];

        for idx in (0..n).rev() {
            let l = left_idx[idx];
            let r = right_idx[idx];
            if l == -1 && r == -1 {
                down_dist[idx] = 0;
                down_leaf[idx] = vals[idx];
            } else if r == -1 || (l != -1 && down_dist[l as usize] <= down_dist[r as usize]) {
                down_dist[idx] = 1 + down_dist[l as usize];
                down_leaf[idx] = down_leaf[l as usize];
            } else {
                down_dist[idx] = 1 + down_dist[r as usize];
                down_leaf[idx] = down_leaf[r as usize];
            }
        }

        let mut best_dist = n + 1;
        let mut best_leaf = k;
        let mut curr = target_idx as isize;
        let mut steps = 0usize;
        while curr != -1 {
            let c = curr as usize;
            if steps + down_dist[c] < best_dist {
                best_dist = steps + down_dist[c];
                best_leaf = down_leaf[c];
            }
            curr = parent_idx[c];
            steps += 1;
        }

        best_leaf
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode} root
     * @param {number} k
     * @return {number}
     */
    findClosestLeaf(root: TreeNode | null, k: number): number {
        if (root === null) return -1;
        const nodes: TreeNode[] = [root];
        const parentIdx: number[] = [-1];
        const leftIdx: number[] = [];
        const rightIdx: number[] = [];
        let targetIdx = 0;

        for (let i = 0; i < nodes.length; i++) {
            const node = nodes[i];
            if (node.val === k) {
                targetIdx = i;
            }
            if (node.left !== null) {
                leftIdx.push(nodes.length);
                nodes.push(node.left);
                parentIdx.push(i);
            } else {
                leftIdx.push(-1);
            }
            if (node.right !== null) {
                rightIdx.push(nodes.length);
                nodes.push(node.right);
                parentIdx.push(i);
            } else {
                rightIdx.push(-1);
            }
        }

        const n = nodes.length;
        const downDist: number[] = new Array(n).fill(0);
        const downLeaf: number[] = new Array(n).fill(0);

        for (let i = n - 1; i >= 0; i--) {
            const l = leftIdx[i];
            const r = rightIdx[i];
            if (l === -1 && r === -1) {
                downDist[i] = 0;
                downLeaf[i] = nodes[i].val;
            } else if (r === -1 || (l !== -1 && downDist[l] <= downDist[r])) {
                downDist[i] = 1 + downDist[l];
                downLeaf[i] = downLeaf[l];
            } else {
                downDist[i] = 1 + downDist[r];
                downLeaf[i] = downLeaf[r];
            }
        }

        let bestDist = n + 1;
        let bestLeaf = k;
        let curr = targetIdx;
        let steps = 0;
        while (curr !== -1) {
            if (steps + downDist[curr] < bestDist) {
                bestDist = steps + downDist[curr];
                bestLeaf = downLeaf[curr];
            }
            curr = parentIdx[curr];
            steps++;
        }

        return bestLeaf;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the binary tree.

---

## Common Pitfalls

### Only Searching Inside Node `k`'s Subtree

A leaf reachable by walking upward to an ancestor and down a sibling branch can be much closer than any leaf below `k` (as in Example 3). You must allow paths to move upward through parents, either by converting the tree into an undirected graph or by evaluating every ancestor on the path from `k` to the root.

### Treating the Root as a Leaf When It Has One Child

In a tree graph, the root has degree `1` if it has only one child, just like a leaf! Checking `graph[u].size() == 1` instead of explicitly checking `node.left == null && node.right == null` will mistakenly return the root when it is not a leaf.

### Forgetting That Node `k` Itself May Be a Leaf

If node `k` has no children (including a single-node tree), the shortest distance is `0` and the answer is `k` itself. Always check whether the current node is a leaf before expanding its neighbors.
