## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Tree Traversal (DFS and BFS)** - Iteratively visiting nodes using an explicit stack or queue
- **Lowest Common Ancestor (LCA)** - Understanding how the unique path between two tree nodes passes through their deepest shared ancestor
- **Hash Maps and Hash Sets** - Recording parent pointers, adjacency lists, and visited nodes in $O(1)$ average time

---

## 1. Undirected Graph + Breadth-First Search

### Intuition

A binary tree only stores downward pointers from parents to children, so you cannot directly walk upward from `p` toward `q`. Because all node values in the tree are unique, we can view the tree as an undirected graph where each parent-child edge connects both values in both directions.

Once the tree is represented as an undirected adjacency list, the shortest path between `p` and `q` in this unweighted graph is the exact tree distance. A standard Breadth-First Search (BFS) starting from `p` explores nodes layer by layer and finds `q` in the minimum number of edges.

### Algorithm

1. If `p == q`, return `0`.
2. Traverse the tree iteratively using a stack to build an undirected adjacency map `adj`: for each non-null child of `node`, append `child.val` to `adj[node.val]` and `node.val` to `adj[child.val]`.
3. Initialize a BFS queue with `(p, 0)` and a `visited` set containing `p`.
4. While the queue is not empty:
    - Dequeue `(cur, dist)`.
    - If `cur == q`, return `dist`.
    - For each unvisited neighbor `nei` in `adj[cur]`, mark `nei` as visited and enqueue `(nei, dist + 1)`.
5. Return `0` (unreachable since both `p` and `q` exist in the tree).

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def findDistance(self, root: Optional[TreeNode], p: int, q: int) -> int:
        if p == q:
            return 0

        adj = defaultdict(list)
        stack = [root]
        while stack:
            node = stack.pop()
            for child in (node.left, node.right):
                if child:
                    adj[node.val].append(child.val)
                    adj[child.val].append(node.val)
                    stack.append(child)

        queue = deque([(p, 0)])
        visited = {p}
        while queue:
            cur, dist = queue.popleft()
            if cur == q:
                return dist
            for nei in adj[cur]:
                if nei not in visited:
                    visited.add(nei)
                    queue.append((nei, dist + 1))
        return 0
```

```java
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     int val;
 *     TreeNode left;
 *     TreeNode right;
 *     TreeNode() {}
 *     TreeNode(int val) { this.val = val; }
 *     TreeNode(int val, TreeNode left, TreeNode right) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    public int findDistance(TreeNode root, int p, int q) {
        if (p == q) {
            return 0;
        }

        Map<Integer, List<Integer>> adj = new HashMap<>();
        Deque<TreeNode> stack = new ArrayDeque<>();
        stack.push(root);
        while (!stack.isEmpty()) {
            TreeNode node = stack.pop();
            if (node.left != null) {
                adj.computeIfAbsent(node.val, k -> new ArrayList<>()).add(node.left.val);
                adj.computeIfAbsent(node.left.val, k -> new ArrayList<>()).add(node.val);
                stack.push(node.left);
            }
            if (node.right != null) {
                adj.computeIfAbsent(node.val, k -> new ArrayList<>()).add(node.right.val);
                adj.computeIfAbsent(node.right.val, k -> new ArrayList<>()).add(node.val);
                stack.push(node.right);
            }
        }

        Deque<int[]> queue = new ArrayDeque<>();
        Set<Integer> visited = new HashSet<>();
        queue.offer(new int[] {p, 0});
        visited.add(p);

        while (!queue.isEmpty()) {
            int[] curr = queue.poll();
            int val = curr[0], dist = curr[1];
            if (val == q) {
                return dist;
            }
            for (int nei : adj.getOrDefault(val, Collections.emptyList())) {
                if (visited.add(nei)) {
                    queue.offer(new int[] {nei, dist + 1});
                }
            }
        }
        return 0;
    }
}
```

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    int findDistance(TreeNode* root, int p, int q) {
        if (p == q) {
            return 0;
        }

        unordered_map<int, vector<int>> adj;
        vector<TreeNode*> stack = {root};
        while (!stack.empty()) {
            TreeNode* node = stack.back();
            stack.pop_back();
            if (node->left) {
                adj[node->val].push_back(node->left->val);
                adj[node->left->val].push_back(node->val);
                stack.push_back(node->left);
            }
            if (node->right) {
                adj[node->val].push_back(node->right->val);
                adj[node->right->val].push_back(node->val);
                stack.push_back(node->right);
            }
        }

        queue<pair<int, int>> bfs;
        unordered_set<int> visited;
        bfs.push({p, 0});
        visited.insert(p);

        while (!bfs.empty()) {
            auto [cur, dist] = bfs.front();
            bfs.pop();
            if (cur == q) {
                return dist;
            }
            for (int nei : adj[cur]) {
                if (visited.insert(nei).second) {
                    bfs.push({nei, dist + 1});
                }
            }
        }
        return 0;
    }
};
```

```javascript
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     constructor(val = 0, left = null, right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    /**
     * @param {TreeNode} root
     * @param {number} p
     * @param {number} q
     * @return {number}
     */
    findDistance(root, p, q) {
        if (p === q) {
            return 0;
        }

        const adj = new Map();
        const addEdge = (u, v) => {
            if (!adj.has(u)) adj.set(u, []);
            adj.get(u).push(v);
        };

        const stack = [root];
        while (stack.length > 0) {
            const node = stack.pop();
            if (node.left) {
                addEdge(node.val, node.left.val);
                addEdge(node.left.val, node.val);
                stack.push(node.left);
            }
            if (node.right) {
                addEdge(node.val, node.right.val);
                addEdge(node.right.val, node.val);
                stack.push(node.right);
            }
        }

        const queue = [[p, 0]];
        const visited = new Set([p]);
        let head = 0;

        while (head < queue.length) {
            const [cur, dist] = queue[head++];
            if (cur === q) {
                return dist;
            }
            for (const nei of adj.get(cur) || []) {
                if (!visited.has(nei)) {
                    visited.add(nei);
                    queue.push([nei, dist + 1]);
                }
            }
        }
        return 0;
    }
}
```

```csharp
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     public int val;
 *     public TreeNode left;
 *     public TreeNode right;
 *     public TreeNode(int val=0, TreeNode left=null, TreeNode right=null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
public class Solution {
    public int FindDistance(TreeNode root, int p, int q) {
        if (p == q) {
            return 0;
        }

        var adj = new Dictionary<int, List<int>>();
        void AddEdge(int u, int v) {
            if (!adj.TryGetValue(u, out var list)) {
                list = new List<int>();
                adj[u] = list;
            }
            list.Add(v);
        }

        var stack = new Stack<TreeNode>();
        stack.Push(root);
        while (stack.Count > 0) {
            TreeNode node = stack.Pop();
            if (node.left != null) {
                AddEdge(node.val, node.left.val);
                AddEdge(node.left.val, node.val);
                stack.Push(node.left);
            }
            if (node.right != null) {
                AddEdge(node.val, node.right.val);
                AddEdge(node.right.val, node.val);
                stack.Push(node.right);
            }
        }

        var queue = new Queue<(int val, int dist)>();
        var visited = new HashSet<int> { p };
        queue.Enqueue((p, 0));

        while (queue.Count > 0) {
            var (cur, dist) = queue.Dequeue();
            if (cur == q) {
                return dist;
            }
            if (adj.TryGetValue(cur, out var neighbors)) {
                foreach (int nei in neighbors) {
                    if (visited.Add(nei)) {
                        queue.Enqueue((nei, dist + 1));
                    }
                }
            }
        }
        return 0;
    }
}
```

```go
/**
 * Definition for a binary tree node.
 * type TreeNode struct {
 *     Val int
 *     Left *TreeNode
 *     Right *TreeNode
 * }
 */
func findDistance(root *TreeNode, p int, q int) int {
    if p == q {
        return 0
    }

    adj := make(map[int][]int)
    stack := []*TreeNode{root}
    for len(stack) > 0 {
        node := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        if node.Left != nil {
            adj[node.Val] = append(adj[node.Val], node.Left.Val)
            adj[node.Left.Val] = append(adj[node.Left.Val], node.Val)
            stack = append(stack, node.Left)
        }
        if node.Right != nil {
            adj[node.Val] = append(adj[node.Val], node.Right.Val)
            adj[node.Right.Val] = append(adj[node.Right.Val], node.Val)
            stack = append(stack, node.Right)
        }
    }

    type pair struct {
        val  int
        dist int
    }
    queue := []pair{{p, 0}}
    visited := map[int]bool{p: true}

    for head := 0; head < len(queue); head++ {
        cur := queue[head]
        if cur.val == q {
            return cur.dist
        }
        for _, nei := range adj[cur.val] {
            if !visited[nei] {
                visited[nei] = true
                queue = append(queue, pair{nei, cur.dist + 1})
            }
        }
    }
    return 0
}
```

```kotlin
/**
 * Definition for a binary tree node.
 * class TreeNode(var `val`: Int) {
 *     var left: TreeNode? = null
 *     var right: TreeNode? = null
 * }
 */
class Solution {
    fun findDistance(root: TreeNode?, p: Int, q: Int): Int {
        if (p == q) {
            return 0
        }

        val adj = HashMap<Int, MutableList<Int>>()
        val stack = mutableListOf(root!!)
        while (stack.isNotEmpty()) {
            val node = stack.removeAt(stack.lastIndex)
            node.left?.let { child ->
                adj.getOrPut(node.`val`) { mutableListOf() }.add(child.`val`)
                adj.getOrPut(child.`val`) { mutableListOf() }.add(node.`val`)
                stack.add(child)
            }
            node.right?.let { child ->
                adj.getOrPut(node.`val`) { mutableListOf() }.add(child.`val`)
                adj.getOrPut(child.`val`) { mutableListOf() }.add(node.`val`)
                stack.add(child)
            }
        }

        val queue = mutableListOf(p to 0)
        val visited = HashSet<Int>()
        visited.add(p)
        var head = 0

        while (head < queue.size) {
            val (cur, dist) = queue[head++]
            if (cur == q) {
                return dist
            }
            for (nei in adj[cur] ?: emptyList()) {
                if (visited.add(nei)) {
                    queue.add(nei to (dist + 1))
                }
            }
        }
        return 0
    }
}
```

```swift
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     var val: Int
 *     var left: TreeNode?
 *     var right: TreeNode?
 *     init(_ val: Int) {
 *         self.val = val
 *         self.left = nil
 *         self.right = nil
 *     }
 * }
 */
class Solution {
    func findDistance(_ root: TreeNode?, _ p: Int, _ q: Int) -> Int {
        if p == q {
            return 0
        }

        var adj = [Int: [Int]]()
        var stack = [root!]
        while let node = stack.popLast() {
            if let left = node.left {
                adj[node.val, default: []].append(left.val)
                adj[left.val, default: []].append(node.val)
                stack.append(left)
            }
            if let right = node.right {
                adj[node.val, default: []].append(right.val)
                adj[right.val, default: []].append(node.val)
                stack.append(right)
            }
        }

        var queue = [(p, 0)]
        var visited: Set<Int> = [p]
        var head = 0

        while head < queue.count {
            let (cur, dist) = queue[head]
            head += 1
            if cur == q {
                return dist
            }
            for nei in adj[cur] ?? [] {
                if visited.insert(nei).inserted {
                    queue.append((nei, dist + 1))
                }
            }
        }
        return 0
    }
}
```

```rust
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct TreeNode {
//     pub val: i32,
//     pub left: Option<Rc<RefCell<TreeNode>>>,
//     pub right: Option<Rc<RefCell<TreeNode>>>,
// }
//
// impl TreeNode {
//     #[inline]
//     pub fn new(val: i32) -> Self {
//         TreeNode {
//             val,
//             left: None,
//             right: None,
//         }
//     }
// }
use std::cell::RefCell;
use std::collections::{HashMap, HashSet, VecDeque};
use std::rc::Rc;

impl Solution {
    pub fn find_distance(root: Option<Rc<RefCell<TreeNode>>>, p: i32, q: i32) -> i32 {
        if p == q {
            return 0;
        }

        let mut adj: HashMap<i32, Vec<i32>> = HashMap::new();
        let mut stack = vec![root.unwrap()];
        while let Some(node) = stack.pop() {
            let nb = node.borrow();
            for child in [&nb.left, &nb.right] {
                if let Some(c) = child {
                    let cval = c.borrow().val;
                    adj.entry(nb.val).or_default().push(cval);
                    adj.entry(cval).or_default().push(nb.val);
                    stack.push(c.clone());
                }
            }
        }

        let mut queue = VecDeque::new();
        let mut visited = HashSet::new();
        queue.push_back((p, 0));
        visited.insert(p);

        while let Some((cur, dist)) = queue.pop_front() {
            if cur == q {
                return dist;
            }
            if let Some(neighbors) = adj.get(&cur) {
                for &nei in neighbors {
                    if visited.insert(nei) {
                        queue.push_back((nei, dist + 1));
                    }
                }
            }
        }
        0
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     constructor(val = 0, left = null, right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    /**
     * @param {TreeNode} root
     * @param {number} p
     * @param {number} q
     * @return {number}
     */
    findDistance(root: TreeNode | null, p: number, q: number): number {
        if (p === q) {
            return 0;
        }

        const adj = new Map<number, number[]>();
        const addEdge = (u: number, v: number) => {
            if (!adj.has(u)) adj.set(u, []);
            adj.get(u)!.push(v);
        };

        const stack: TreeNode[] = [root!];
        while (stack.length > 0) {
            const node = stack.pop()!;
            if (node.left) {
                addEdge(node.val, node.left.val);
                addEdge(node.left.val, node.val);
                stack.push(node.left);
            }
            if (node.right) {
                addEdge(node.val, node.right.val);
                addEdge(node.right.val, node.val);
                stack.push(node.right);
            }
        }

        const queue: [number, number][] = [[p, 0]];
        const visited = new Set<number>([p]);
        let head = 0;

        while (head < queue.length) {
            const [cur, dist] = queue[head++];
            if (cur === q) {
                return dist;
            }
            for (const nei of adj.get(cur) || []) {
                if (!visited.has(nei)) {
                    visited.add(nei);
                    queue.push([nei, dist + 1]);
                }
            }
        }
        return 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the binary tree.

---

## 2. Parent Map + Ancestor Distance Map

### Intuition

Instead of storing all three undirected edges per node and running a full BFS, we only need each node's single parent pointer. Since node values are non-negative (`0 <= Node.val <= 10^9`), we can use `-1` as a sentinel for the root's parent.

After recording `parent[child.val] = node.val`, we walk upward from `p` to the root and record how many steps each ancestor is from `p`. Then we walk upward from `q`: the first ancestor of `q` that appears in `p`'s ancestor map is their lowest common ancestor, and the total distance is the sum of steps taken from `p` and from `q` to that ancestor.

### Algorithm

1. Traverse the tree iteratively with a stack, storing `parent[root.val] = -1` and `parent[child.val] = node.val` for every child.
2. Create a map `ancestors` and initialize `v = p` and `steps = 0`.
3. While `v != -1`, record `ancestors[v] = steps`, increment `steps`, and move `v = parent[v]`.
4. Initialize `v = q` and `dist = 0`.
5. While `v` is not in `ancestors`, increment `dist` and move `v = parent[v]`.
6. Return `dist + ancestors[v]`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def findDistance(self, root: Optional[TreeNode], p: int, q: int) -> int:
        parent = {root.val: -1}
        stack = [root]
        while stack:
            node = stack.pop()
            for child in (node.left, node.right):
                if child:
                    parent[child.val] = node.val
                    stack.append(child)

        ancestors = {}
        v = p
        steps = 0
        while v != -1:
            ancestors[v] = steps
            steps += 1
            v = parent[v]

        v = q
        dist = 0
        while v not in ancestors:
            dist += 1
            v = parent[v]
        return dist + ancestors[v]
```

```java
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     int val;
 *     TreeNode left;
 *     TreeNode right;
 *     TreeNode() {}
 *     TreeNode(int val) { this.val = val; }
 *     TreeNode(int val, TreeNode left, TreeNode right) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    public int findDistance(TreeNode root, int p, int q) {
        Map<Integer, Integer> parent = new HashMap<>();
        parent.put(root.val, -1);
        Deque<TreeNode> stack = new ArrayDeque<>();
        stack.push(root);
        while (!stack.isEmpty()) {
            TreeNode node = stack.pop();
            if (node.left != null) {
                parent.put(node.left.val, node.val);
                stack.push(node.left);
            }
            if (node.right != null) {
                parent.put(node.right.val, node.val);
                stack.push(node.right);
            }
        }

        Map<Integer, Integer> ancestors = new HashMap<>();
        int v = p;
        int steps = 0;
        while (v != -1) {
            ancestors.put(v, steps++);
            v = parent.get(v);
        }

        v = q;
        int dist = 0;
        while (!ancestors.containsKey(v)) {
            dist++;
            v = parent.get(v);
        }
        return dist + ancestors.get(v);
    }
}
```

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    int findDistance(TreeNode* root, int p, int q) {
        unordered_map<int, int> parent;
        parent[root->val] = -1;
        vector<TreeNode*> stack = {root};
        while (!stack.empty()) {
            TreeNode* node = stack.back();
            stack.pop_back();
            if (node->left) {
                parent[node->left->val] = node->val;
                stack.push_back(node->left);
            }
            if (node->right) {
                parent[node->right->val] = node->val;
                stack.push_back(node->right);
            }
        }

        unordered_map<int, int> ancestors;
        int v = p;
        int steps = 0;
        while (v != -1) {
            ancestors[v] = steps++;
            v = parent[v];
        }

        v = q;
        int dist = 0;
        while (!ancestors.count(v)) {
            dist++;
            v = parent[v];
        }
        return dist + ancestors[v];
    }
};
```

```javascript
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     constructor(val = 0, left = null, right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    /**
     * @param {TreeNode} root
     * @param {number} p
     * @param {number} q
     * @return {number}
     */
    findDistance(root, p, q) {
        const parent = new Map([[root.val, -1]]);
        const stack = [root];
        while (stack.length > 0) {
            const node = stack.pop();
            if (node.left) {
                parent.set(node.left.val, node.val);
                stack.push(node.left);
            }
            if (node.right) {
                parent.set(node.right.val, node.val);
                stack.push(node.right);
            }
        }

        const ancestors = new Map();
        let v = p;
        let steps = 0;
        while (v !== -1) {
            ancestors.set(v, steps++);
            v = parent.get(v);
        }

        v = q;
        let dist = 0;
        while (!ancestors.has(v)) {
            dist++;
            v = parent.get(v);
        }
        return dist + ancestors.get(v);
    }
}
```

```csharp
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     public int val;
 *     public TreeNode left;
 *     public TreeNode right;
 *     public TreeNode(int val=0, TreeNode left=null, TreeNode right=null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
public class Solution {
    public int FindDistance(TreeNode root, int p, int q) {
        var parent = new Dictionary<int, int> { [root.val] = -1 };
        var stack = new Stack<TreeNode>();
        stack.Push(root);
        while (stack.Count > 0) {
            TreeNode node = stack.Pop();
            if (node.left != null) {
                parent[node.left.val] = node.val;
                stack.Push(node.left);
            }
            if (node.right != null) {
                parent[node.right.val] = node.val;
                stack.Push(node.right);
            }
        }

        var ancestors = new Dictionary<int, int>();
        int v = p;
        int steps = 0;
        while (v != -1) {
            ancestors[v] = steps++;
            v = parent[v];
        }

        v = q;
        int dist = 0;
        while (!ancestors.ContainsKey(v)) {
            dist++;
            v = parent[v];
        }
        return dist + ancestors[v];
    }
}
```

```go
/**
 * Definition for a binary tree node.
 * type TreeNode struct {
 *     Val int
 *     Left *TreeNode
 *     Right *TreeNode
 * }
 */
func findDistance(root *TreeNode, p int, q int) int {
    parent := map[int]int{root.Val: -1}
    stack := []*TreeNode{root}
    for len(stack) > 0 {
        node := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        if node.Left != nil {
            parent[node.Left.Val] = node.Val
            stack = append(stack, node.Left)
        }
        if node.Right != nil {
            parent[node.Right.Val] = node.Val
            stack = append(stack, node.Right)
        }
    }

    ancestors := make(map[int]int)
    v, steps := p, 0
    for v != -1 {
        ancestors[v] = steps
        steps++
        v = parent[v]
    }

    v, dist := q, 0
    for {
        if d, ok := ancestors[v]; ok {
            return dist + d
        }
        dist++
        v = parent[v]
    }
}
```

```kotlin
/**
 * Definition for a binary tree node.
 * class TreeNode(var `val`: Int) {
 *     var left: TreeNode? = null
 *     var right: TreeNode? = null
 * }
 */
class Solution {
    fun findDistance(root: TreeNode?, p: Int, q: Int): Int {
        val parent = hashMapOf(root!!.`val` to -1)
        val stack = mutableListOf(root)
        while (stack.isNotEmpty()) {
            val node = stack.removeAt(stack.lastIndex)
            node.left?.let { child ->
                parent[child.`val`] = node.`val`
                stack.add(child)
            }
            node.right?.let { child ->
                parent[child.`val`] = node.`val`
                stack.add(child)
            }
        }

        val ancestors = HashMap<Int, Int>()
        var v = p
        var steps = 0
        while (v != -1) {
            ancestors[v] = steps++
            v = parent[v]!!
        }

        v = q
        var dist = 0
        while (!ancestors.containsKey(v)) {
            dist++
            v = parent[v]!!
        }
        return dist + ancestors[v]!!
    }
}
```

```swift
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     var val: Int
 *     var left: TreeNode?
 *     var right: TreeNode?
 *     init(_ val: Int) {
 *         self.val = val
 *         self.left = nil
 *         self.right = nil
 *     }
 * }
 */
class Solution {
    func findDistance(_ root: TreeNode?, _ p: Int, _ q: Int) -> Int {
        var parent = [root!.val: -1]
        var stack = [root!]
        while let node = stack.popLast() {
            if let left = node.left {
                parent[left.val] = node.val
                stack.append(left)
            }
            if let right = node.right {
                parent[right.val] = node.val
                stack.append(right)
            }
        }

        var ancestors = [Int: Int]()
        var v = p
        var steps = 0
        while v != -1 {
            ancestors[v] = steps
            steps += 1
            v = parent[v]!
        }

        v = q
        var dist = 0
        while ancestors[v] == nil {
            dist += 1
            v = parent[v]!
        }
        return dist + ancestors[v]!
    }
}
```

```rust
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct TreeNode {
//     pub val: i32,
//     pub left: Option<Rc<RefCell<TreeNode>>>,
//     pub right: Option<Rc<RefCell<TreeNode>>>,
// }
//
// impl TreeNode {
//     #[inline]
//     pub fn new(val: i32) -> Self {
//         TreeNode {
//             val,
//             left: None,
//             right: None,
//         }
//     }
// }
use std::cell::RefCell;
use std::collections::HashMap;
use std::rc::Rc;

impl Solution {
    pub fn find_distance(root: Option<Rc<RefCell<TreeNode>>>, p: i32, q: i32) -> i32 {
        let root = root.unwrap();
        let mut parent = HashMap::new();
        parent.insert(root.borrow().val, -1);
        let mut stack = vec![root];
        while let Some(node) = stack.pop() {
            let nb = node.borrow();
            for child in [&nb.left, &nb.right] {
                if let Some(c) = child {
                    parent.insert(c.borrow().val, nb.val);
                    stack.push(c.clone());
                }
            }
        }

        let mut ancestors = HashMap::new();
        let mut v = p;
        let mut steps = 0;
        while v != -1 {
            ancestors.insert(v, steps);
            steps += 1;
            v = parent[&v];
        }

        v = q;
        let mut dist = 0;
        while !ancestors.contains_key(&v) {
            dist += 1;
            v = parent[&v];
        }
        dist + ancestors[&v]
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     constructor(val = 0, left = null, right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    /**
     * @param {TreeNode} root
     * @param {number} p
     * @param {number} q
     * @return {number}
     */
    findDistance(root: TreeNode | null, p: number, q: number): number {
        const parent = new Map<number, number>([[root!.val, -1]]);
        const stack: TreeNode[] = [root!];
        while (stack.length > 0) {
            const node = stack.pop()!;
            if (node.left) {
                parent.set(node.left.val, node.val);
                stack.push(node.left);
            }
            if (node.right) {
                parent.set(node.right.val, node.val);
                stack.push(node.right);
            }
        }

        const ancestors = new Map<number, number>();
        let v = p;
        let steps = 0;
        while (v !== -1) {
            ancestors.set(v, steps++);
            v = parent.get(v)!;
        }

        v = q;
        let dist = 0;
        while (!ancestors.has(v)) {
            dist++;
            v = parent.get(v)!;
        }
        return dist + ancestors.get(v)!;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the binary tree.

---

## 3. Single-Pass Iterative DFS (LCA Depth Tracking)

### Intuition

We can eliminate all hash maps and compute the distance in a single iterative DFS traversal using only $O(h)$ stack space. Recall that the distance between `p` and `q` equals `depth(p) + depth(q) - 2 * depth(LCA(p, q))`.

During a depth-first traversal with an explicit stack (where the stack always holds the current root-to-node path), once we visit the first target (`p` or `q`), the DFS must backtrack up to `LCA(p, q)` before descending toward the second target—and it can never backtrack strictly above `LCA(p, q)` before visiting the second target. Therefore, the minimum stack depth observed between discovering the first target and discovering the second target is guaranteed to be `depth(LCA(p, q))`.

### Algorithm

1. If `p == q`, return `0`.
2. Initialize an explicit stack with `(root, 0)`, where state `0` means entering the node, `1` means after visiting its left subtree, and `2` means finished. Also set `firstDepth = -1` and `lcaDepth = 0`.
3. While the stack is not empty:
    - Let `depth = stack.size - 1`. If `firstDepth != -1`, update `lcaDepth = min(lcaDepth, depth)`.
    - Inspect the top frame `(node, state)`.
    - If `state == 0`:
        - If `node.val == p` or `node.val == q`:
            - If `firstDepth == -1`, set `firstDepth = depth` and `lcaDepth = depth`.
            - Else return `firstDepth + depth - 2 * lcaDepth`.
        - Set top's state to `1`, and if `node.left` is non-null, push `(node.left, 0)`.
    - Else if `state == 1`:
        - Set top's state to `2`, and if `node.right` is non-null, push `(node.right, 0)`.
    - Else pop the top frame from the stack.
4. Return `0`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def findDistance(self, root: Optional[TreeNode], p: int, q: int) -> int:
        if p == q:
            return 0

        stack = [[root, 0]]
        first_depth = -1
        lca_depth = 0

        while stack:
            depth = len(stack) - 1
            if first_depth != -1 and depth < lca_depth:
                lca_depth = depth

            node, state = stack[-1]
            if state == 0:
                if node.val == p or node.val == q:
                    if first_depth == -1:
                        first_depth = depth
                        lca_depth = depth
                    else:
                        return first_depth + depth - 2 * lca_depth
                stack[-1][1] = 1
                if node.left:
                    stack.append([node.left, 0])
            elif state == 1:
                stack[-1][1] = 2
                if node.right:
                    stack.append([node.right, 0])
            else:
                stack.pop()
        return 0
```

```java
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     int val;
 *     TreeNode left;
 *     TreeNode right;
 *     TreeNode() {}
 *     TreeNode(int val) { this.val = val; }
 *     TreeNode(int val, TreeNode left, TreeNode right) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    public int findDistance(TreeNode root, int p, int q) {
        if (p == q) {
            return 0;
        }

        Deque<TreeNode> nodes = new ArrayDeque<>();
        Deque<Integer> states = new ArrayDeque<>();
        nodes.push(root);
        states.push(0);

        int firstDepth = -1;
        int lcaDepth = 0;

        while (!nodes.isEmpty()) {
            int depth = nodes.size() - 1;
            if (firstDepth != -1 && depth < lcaDepth) {
                lcaDepth = depth;
            }

            TreeNode node = nodes.peek();
            int state = states.pop();

            if (state == 0) {
                if (node.val == p || node.val == q) {
                    if (firstDepth == -1) {
                        firstDepth = depth;
                        lcaDepth = depth;
                    } else {
                        return firstDepth + depth - 2 * lcaDepth;
                    }
                }
                states.push(1);
                if (node.left != null) {
                    nodes.push(node.left);
                    states.push(0);
                }
            } else if (state == 1) {
                states.push(2);
                if (node.right != null) {
                    nodes.push(node.right);
                    states.push(0);
                }
            } else {
                nodes.pop();
            }
        }
        return 0;
    }
}
```

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    int findDistance(TreeNode* root, int p, int q) {
        if (p == q) {
            return 0;
        }

        vector<pair<TreeNode*, int>> stack;
        stack.push_back({root, 0});
        int firstDepth = -1;
        int lcaDepth = 0;

        while (!stack.empty()) {
            int depth = (int)stack.size() - 1;
            if (firstDepth != -1 && depth < lcaDepth) {
                lcaDepth = depth;
            }

            TreeNode* node = stack.back().first;
            int state = stack.back().second;

            if (state == 0) {
                if (node->val == p || node->val == q) {
                    if (firstDepth == -1) {
                        firstDepth = depth;
                        lcaDepth = depth;
                    } else {
                        return firstDepth + depth - 2 * lcaDepth;
                    }
                }
                stack.back().second = 1;
                if (node->left) {
                    stack.push_back({node->left, 0});
                }
            } else if (state == 1) {
                stack.back().second = 2;
                if (node->right) {
                    stack.push_back({node->right, 0});
                }
            } else {
                stack.pop_back();
            }
        }
        return 0;
    }
};
```

```javascript
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     constructor(val = 0, left = null, right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    /**
     * @param {TreeNode} root
     * @param {number} p
     * @param {number} q
     * @return {number}
     */
    findDistance(root, p, q) {
        if (p === q) {
            return 0;
        }

        const stack = [[root, 0]];
        let firstDepth = -1;
        let lcaDepth = 0;

        while (stack.length > 0) {
            const depth = stack.length - 1;
            if (firstDepth !== -1 && depth < lcaDepth) {
                lcaDepth = depth;
            }

            const top = stack[stack.length - 1];
            const node = top[0];
            const state = top[1];

            if (state === 0) {
                if (node.val === p || node.val === q) {
                    if (firstDepth === -1) {
                        firstDepth = depth;
                        lcaDepth = depth;
                    } else {
                        return firstDepth + depth - 2 * lcaDepth;
                    }
                }
                top[1] = 1;
                if (node.left) {
                    stack.push([node.left, 0]);
                }
            } else if (state === 1) {
                top[1] = 2;
                if (node.right) {
                    stack.push([node.right, 0]);
                }
            } else {
                stack.pop();
            }
        }
        return 0;
    }
}
```

```csharp
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     public int val;
 *     public TreeNode left;
 *     public TreeNode right;
 *     public TreeNode(int val=0, TreeNode left=null, TreeNode right=null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
public class Solution {
    public int FindDistance(TreeNode root, int p, int q) {
        if (p == q) {
            return 0;
        }

        var nodes = new Stack<TreeNode>();
        var states = new Stack<int>();
        nodes.Push(root);
        states.Push(0);

        int firstDepth = -1;
        int lcaDepth = 0;

        while (nodes.Count > 0) {
            int depth = nodes.Count - 1;
            if (firstDepth != -1 && depth < lcaDepth) {
                lcaDepth = depth;
            }

            TreeNode node = nodes.Peek();
            int state = states.Pop();

            if (state == 0) {
                if (node.val == p || node.val == q) {
                    if (firstDepth == -1) {
                        firstDepth = depth;
                        lcaDepth = depth;
                    } else {
                        return firstDepth + depth - 2 * lcaDepth;
                    }
                }
                states.Push(1);
                if (node.left != null) {
                    nodes.Push(node.left);
                    states.Push(0);
                }
            } else if (state == 1) {
                states.Push(2);
                if (node.right != null) {
                    nodes.Push(node.right);
                    states.Push(0);
                }
            } else {
                nodes.Pop();
            }
        }
        return 0;
    }
}
```

```go
/**
 * Definition for a binary tree node.
 * type TreeNode struct {
 *     Val int
 *     Left *TreeNode
 *     Right *TreeNode
 * }
 */
func findDistance(root *TreeNode, p int, q int) int {
    if p == q {
        return 0
    }

    type frame struct {
        node  *TreeNode
        state int
    }
    stack := []frame{{root, 0}}
    firstDepth := -1
    lcaDepth := 0

    for len(stack) > 0 {
        depth := len(stack) - 1
        if firstDepth != -1 && depth < lcaDepth {
            lcaDepth = depth
        }

        top := &stack[len(stack)-1]
        node := top.node

        if top.state == 0 {
            if node.Val == p || node.Val == q {
                if firstDepth == -1 {
                    firstDepth = depth
                    lcaDepth = depth
                } else {
                    return firstDepth + depth - 2*lcaDepth
                }
            }
            top.state = 1
            if node.Left != nil {
                stack = append(stack, frame{node.Left, 0})
            }
        } else if top.state == 1 {
            top.state = 2
            if node.Right != nil {
                stack = append(stack, frame{node.Right, 0})
            }
        } else {
            stack = stack[:len(stack)-1]
        }
    }
    return 0
}
```

```kotlin
/**
 * Definition for a binary tree node.
 * class TreeNode(var `val`: Int) {
 *     var left: TreeNode? = null
 *     var right: TreeNode? = null
 * }
 */
class Solution {
    fun findDistance(root: TreeNode?, p: Int, q: Int): Int {
        if (p == q) {
            return 0
        }

        val nodes = mutableListOf(root!!)
        val states = mutableListOf(0)
        var firstDepth = -1
        var lcaDepth = 0

        while (nodes.isNotEmpty()) {
            val depth = nodes.size - 1
            if (firstDepth != -1 && depth < lcaDepth) {
                lcaDepth = depth
            }

            val idx = nodes.lastIndex
            val node = nodes[idx]
            val state = states[idx]

            if (state == 0) {
                if (node.`val` == p || node.`val` == q) {
                    if (firstDepth == -1) {
                        firstDepth = depth
                        lcaDepth = depth
                    } else {
                        return firstDepth + depth - 2 * lcaDepth
                    }
                }
                states[idx] = 1
                node.left?.let {
                    nodes.add(it)
                    states.add(0)
                }
            } else if (state == 1) {
                states[idx] = 2
                node.right?.let {
                    nodes.add(it)
                    states.add(0)
                }
            } else {
                nodes.removeAt(idx)
                states.removeAt(idx)
            }
        }
        return 0
    }
}
```

```swift
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     var val: Int
 *     var left: TreeNode?
 *     var right: TreeNode?
 *     init(_ val: Int) {
 *         self.val = val
 *         self.left = nil
 *         self.right = nil
 *     }
 * }
 */
class Solution {
    func findDistance(_ root: TreeNode?, _ p: Int, _ q: Int) -> Int {
        if p == q {
            return 0
        }

        var nodes = [root!]
        var states = [0]
        var firstDepth = -1
        var lcaDepth = 0

        while !nodes.isEmpty {
            let depth = nodes.count - 1
            if firstDepth != -1 && depth < lcaDepth {
                lcaDepth = depth
            }

            let idx = nodes.count - 1
            let node = nodes[idx]
            let state = states[idx]

            if state == 0 {
                if node.val == p || node.val == q {
                    if firstDepth == -1 {
                        firstDepth = depth
                        lcaDepth = depth
                    } else {
                        return firstDepth + depth - 2 * lcaDepth
                    }
                }
                states[idx] = 1
                if let left = node.left {
                    nodes.append(left)
                    states.append(0)
                }
            } else if state == 1 {
                states[idx] = 2
                if let right = node.right {
                    nodes.append(right)
                    states.append(0)
                }
            } else {
                nodes.removeLast()
                states.removeLast()
            }
        }
        return 0
    }
}
```

```rust
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct TreeNode {
//     pub val: i32,
//     pub left: Option<Rc<RefCell<TreeNode>>>,
//     pub right: Option<Rc<RefCell<TreeNode>>>,
// }
//
// impl TreeNode {
//     #[inline]
//     pub fn new(val: i32) -> Self {
//         TreeNode {
//             val,
//             left: None,
//             right: None,
//         }
//     }
// }
use std::cell::RefCell;
use std::rc::Rc;

impl Solution {
    pub fn find_distance(root: Option<Rc<RefCell<TreeNode>>>, p: i32, q: i32) -> i32 {
        if p == q {
            return 0;
        }

        let mut stack: Vec<(Rc<RefCell<TreeNode>>, u8)> = vec![(root.unwrap(), 0)];
        let mut first_depth = -1;
        let mut lca_depth = 0;

        while !stack.is_empty() {
            let depth = (stack.len() - 1) as i32;
            if first_depth != -1 && depth < lca_depth {
                lca_depth = depth;
            }

            let (node, state) = {
                let top = stack.last_mut().unwrap();
                let st = top.1;
                top.1 += 1;
                (top.0.clone(), st)
            };

            if state == 0 {
                let val = node.borrow().val;
                if val == p || val == q {
                    if first_depth == -1 {
                        first_depth = depth;
                        lca_depth = depth;
                    } else {
                        return first_depth + depth - 2 * lca_depth;
                    }
                }
                if let Some(left) = node.borrow().left.clone() {
                    stack.push((left, 0));
                }
            } else if state == 1 {
                if let Some(right) = node.borrow().right.clone() {
                    stack.push((right, 0));
                }
            } else {
                stack.pop();
            }
        }
        0
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     constructor(val = 0, left = null, right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    /**
     * @param {TreeNode} root
     * @param {number} p
     * @param {number} q
     * @return {number}
     */
    findDistance(root: TreeNode | null, p: number, q: number): number {
        if (p === q) {
            return 0;
        }

        const stack: [TreeNode, number][] = [[root!, 0]];
        let firstDepth = -1;
        let lcaDepth = 0;

        while (stack.length > 0) {
            const depth = stack.length - 1;
            if (firstDepth !== -1 && depth < lcaDepth) {
                lcaDepth = depth;
            }

            const top = stack[stack.length - 1];
            const node = top[0];
            const state = top[1];

            if (state === 0) {
                if (node.val === p || node.val === q) {
                    if (firstDepth === -1) {
                        firstDepth = depth;
                        lcaDepth = depth;
                    } else {
                        return firstDepth + depth - 2 * lcaDepth;
                    }
                }
                top[1] = 1;
                if (node.left) {
                    stack.push([node.left, 0]);
                }
            } else if (state === 1) {
                top[1] = 2;
                if (node.right) {
                    stack.push([node.right, 0]);
                }
            } else {
                stack.pop();
            }
        }
        return 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(h)$

> Where $n$ is the number of nodes in the binary tree and $h$ is the height of the tree ($O(n)$ in the worst case for a skewed tree, $O(\log n)$ for a balanced tree).

---

## Common Pitfalls

### Forgetting the Case Where `p == q`

The problem explicitly allows `p` and `q` to refer to the same node, in which case the distance is `0`. Single-pass DFS approaches that wait to match two distinct visits will miss the second match unless `p == q` is handled immediately at the start.

### Hitting Recursion Depth Limits on Skewed Trees

With up to $10,000$ nodes, a degenerate chain-shaped tree has height $10,000$. Recursive DFS implementations can exceed the default recursion limit or stack size (for example, Python's default limit of $1,000$), so using an explicit stack avoids stack overflows.

### Using `0` as a Missing-Parent Sentinel

Node values satisfy `0 <= Node.val <= 10^9`, meaning `0` is a valid node value. Using `0` to mark that the root has no parent will terminate ancestor walks prematurely whenever a node has value `0`; use `-1` or an explicit key-existence check instead.
