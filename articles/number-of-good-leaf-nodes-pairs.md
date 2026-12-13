## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Trees & Tree Traversals** - Traversing trees iteratively to avoid recursion depth limits on skewed trees
- **Breadth First Search (BFS)** - Exploring shortest paths in an unweighted graph up to a bounded distance
- **Prefix Sums** - Reducing nested range-sum loops from $O(d^2)$ to $O(d)$

---

## 1. Graph Conversion + BFS

### Intuition

The shortest path between any two leaves in a binary tree can travel upward through ancestors before going back down into another subtree. If we convert the binary tree into an undirected graph by assigning each node an integer ID and storing bidirectional edges between parents and children, finding all leaves within `distance` edges of a given leaf becomes a standard BFS capped at depth `distance`.

Because a tree has no cycles, our BFS does not even need a visited set—tracking the immediate `parent` of each queued node prevents backtracking along the edge we just used. Running this bounded BFS from every leaf counts each valid unordered pair twice (once from each endpoint), so we divide the final count by `2`.

### Algorithm

1. If `root` is `null`, return `0`.
2. Traverse the tree iteratively using an array `nodes`, assigning each node a sequential ID `0..n - 1`. While expanding each node `u`, add undirected edges between `u` and its non-null children in `adj`, and mark `isLeaf[u] = true` if `u` has no children.
3. Initialize `pairs = 0`.
4. For each leaf ID `start`:
   - Start a BFS queue with `(start, -1, 0)` representing `(currentNode, parentNode, dist)`.
   - While the queue is not empty, dequeue `(u, parent, dist)`. If `dist == distance`, continue.
   - For each neighbor `v` in `adj[u]`:
     - If `v == parent`, skip it.
     - If `isLeaf[v]`, increment `pairs` (since `dist + 1 <= distance`).
     - Otherwise, if `dist + 1 < distance`, enqueue `(v, u, dist + 1)`.
5. Return `pairs / 2`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def countPairs(self, root: Optional[TreeNode], distance: int) -> int:
        if not root:
            return 0

        nodes = [root]
        adj = [[]]
        is_leaf = [False]
        leaves = []

        u = 0
        while u < len(nodes):
            node = nodes[u]
            has_child = False
            for child in (node.left, node.right):
                if child:
                    has_child = True
                    v = len(nodes)
                    nodes.append(child)
                    adj.append([u])
                    is_leaf.append(False)
                    adj[u].append(v)
            if not has_child:
                is_leaf[u] = True
                leaves.append(u)
            u += 1

        pairs = 0
        for start in leaves:
            queue = deque([(start, -1, 0)])
            while queue:
                curr, parent, dist = queue.popleft()
                if dist == distance:
                    continue
                for nxt in adj[curr]:
                    if nxt == parent:
                        continue
                    if is_leaf[nxt]:
                        pairs += 1
                    elif dist + 1 < distance:
                        queue.append((nxt, curr, dist + 1))

        return pairs // 2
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
public class Solution {
    public int countPairs(TreeNode root, int distance) {
        if (root == null) {
            return 0;
        }

        List<TreeNode> nodes = new ArrayList<>();
        List<List<Integer>> adj = new ArrayList<>();
        List<Boolean> isLeaf = new ArrayList<>();
        List<Integer> leaves = new ArrayList<>();

        nodes.add(root);
        adj.add(new ArrayList<>());
        isLeaf.add(false);

        for (int u = 0; u < nodes.size(); u++) {
            TreeNode node = nodes.get(u);
            boolean hasChild = false;
            if (node.left != null) {
                hasChild = true;
                int v = nodes.size();
                nodes.add(node.left);
                adj.add(new ArrayList<>(Collections.singletonList(u)));
                isLeaf.add(false);
                adj.get(u).add(v);
            }
            if (node.right != null) {
                hasChild = true;
                int v = nodes.size();
                nodes.add(node.right);
                adj.add(new ArrayList<>(Collections.singletonList(u)));
                isLeaf.add(false);
                adj.get(u).add(v);
            }
            if (!hasChild) {
                isLeaf.set(u, true);
                leaves.add(u);
            }
        }

        int pairs = 0;
        ArrayDeque<int[]> queue = new ArrayDeque<>();
        for (int start : leaves) {
            queue.add(new int[]{start, -1, 0});
            while (!queue.isEmpty()) {
                int[] state = queue.poll();
                int curr = state[0], parent = state[1], dist = state[2];
                if (dist == distance) {
                    continue;
                }
                for (int nxt : adj.get(curr)) {
                    if (nxt == parent) {
                        continue;
                    }
                    if (isLeaf.get(nxt)) {
                        pairs++;
                    } else if (dist + 1 < distance) {
                        queue.add(new int[]{nxt, curr, dist + 1});
                    }
                }
            }
        }

        return pairs / 2;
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
    int countPairs(TreeNode* root, int distance) {
        if (!root) {
            return 0;
        }

        vector<TreeNode*> nodes = {root};
        vector<vector<int>> adj(1);
        vector<bool> isLeaf = {false};
        vector<int> leaves;

        for (int u = 0; u < (int)nodes.size(); u++) {
            TreeNode* node = nodes[u];
            bool hasChild = false;
            for (TreeNode* child : {node->left, node->right}) {
                if (child) {
                    hasChild = true;
                    int v = nodes.size();
                    nodes.push_back(child);
                    adj.push_back({u});
                    isLeaf.push_back(false);
                    adj[u].push_back(v);
                }
            }
            if (!hasChild) {
                isLeaf[u] = true;
                leaves.push_back(u);
            }
        }

        int pairs = 0;
        queue<tuple<int, int, int>> q;
        for (int start : leaves) {
            q.push({start, -1, 0});
            while (!q.empty()) {
                auto [curr, parent, dist] = q.front();
                q.pop();
                if (dist == distance) {
                    continue;
                }
                for (int nxt : adj[curr]) {
                    if (nxt == parent) {
                        continue;
                    }
                    if (isLeaf[nxt]) {
                        pairs++;
                    } else if (dist + 1 < distance) {
                        q.push({nxt, curr, dist + 1});
                    }
                }
            }
        }

        return pairs / 2;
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
     * @param {number} distance
     * @return {number}
     */
    countPairs(root, distance) {
        if (!root) {
            return 0;
        }

        const nodes = [root];
        const adj = [[]];
        const isLeaf = [false];
        const leaves = [];

        for (let u = 0; u < nodes.length; u++) {
            const node = nodes[u];
            let hasChild = false;
            for (const child of [node.left, node.right]) {
                if (child) {
                    hasChild = true;
                    const v = nodes.length;
                    nodes.push(child);
                    adj.push([u]);
                    isLeaf.push(false);
                    adj[u].push(v);
                }
            }
            if (!hasChild) {
                isLeaf[u] = true;
                leaves.push(u);
            }
        }

        let pairs = 0;
        for (const start of leaves) {
            const queue = [[start, -1, 0]];
            let head = 0;
            while (head < queue.length) {
                const [curr, parent, dist] = queue[head++];
                if (dist === distance) {
                    continue;
                }
                for (const nxt of adj[curr]) {
                    if (nxt === parent) {
                        continue;
                    }
                    if (isLeaf[nxt]) {
                        pairs++;
                    } else if (dist + 1 < distance) {
                        queue.push([nxt, curr, dist + 1]);
                    }
                }
            }
        }

        return Math.floor(pairs / 2);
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
    public int CountPairs(TreeNode root, int distance) {
        if (root == null) {
            return 0;
        }

        List<TreeNode> nodes = new List<TreeNode> { root };
        List<List<int>> adj = new List<List<int>> { new List<int>() };
        List<bool> isLeaf = new List<bool> { false };
        List<int> leaves = new List<int>();

        for (int u = 0; u < nodes.Count; u++) {
            TreeNode node = nodes[u];
            bool hasChild = false;
            if (node.left != null) {
                hasChild = true;
                int v = nodes.Count;
                nodes.Add(node.left);
                adj.Add(new List<int> { u });
                isLeaf.Add(false);
                adj[u].Add(v);
            }
            if (node.right != null) {
                hasChild = true;
                int v = nodes.Count;
                nodes.Add(node.right);
                adj.Add(new List<int> { u });
                isLeaf.Add(false);
                adj[u].Add(v);
            }
            if (!hasChild) {
                isLeaf[u] = true;
                leaves.Add(u);
            }
        }

        int pairs = 0;
        Queue<(int curr, int parent, int dist)> queue = new Queue<(int, int, int)>();
        foreach (int start in leaves) {
            queue.Enqueue((start, -1, 0));
            while (queue.Count > 0) {
                var (curr, parent, dist) = queue.Dequeue();
                if (dist == distance) {
                    continue;
                }
                foreach (int nxt in adj[curr]) {
                    if (nxt == parent) {
                        continue;
                    }
                    if (isLeaf[nxt]) {
                        pairs++;
                    } else if (dist + 1 < distance) {
                        queue.Enqueue((nxt, curr, dist + 1));
                    }
                }
            }
        }

        return pairs / 2;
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
func countPairs(root *TreeNode, distance int) int {
    if root == nil {
        return 0
    }

    nodes := []*TreeNode{root}
    adj := [][]int{{}}
    isLeaf := []bool{false}
    leaves := []int{}

    for u := 0; u < len(nodes); u++ {
        node := nodes[u]
        hasChild := false
        for _, child := range []*TreeNode{node.Left, node.Right} {
            if child != nil {
                hasChild = true
                v := len(nodes)
                nodes = append(nodes, child)
                adj = append(adj, []int{u})
                isLeaf = append(isLeaf, false)
                adj[u] = append(adj[u], v)
            }
        }
        if !hasChild {
            isLeaf[u] = true
            leaves = append(leaves, u)
        }
    }

    type state struct {
        curr, parent, dist int
    }

    pairs := 0
    for _, start := range leaves {
        queue := []state{{start, -1, 0}}
        for head := 0; head < len(queue); head++ {
            s := queue[head]
            if s.dist == distance {
                continue
            }
            for _, nxt := range adj[s.curr] {
                if nxt == s.parent {
                    continue
                }
                if isLeaf[nxt] {
                    pairs++
                } else if s.dist+1 < distance {
                    queue = append(queue, state{nxt, s.curr, s.dist + 1})
                }
            }
        }
    }

    return pairs / 2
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
    fun countPairs(root: TreeNode?, distance: Int): Int {
        if (root == null) {
            return 0
        }

        val nodes = ArrayList<TreeNode>()
        val adj = ArrayList<ArrayList<Int>>()
        val isLeaf = ArrayList<Boolean>()
        val leaves = ArrayList<Int>()

        nodes.add(root)
        adj.add(ArrayList())
        isLeaf.add(false)

        var u = 0
        while (u < nodes.size) {
            val node = nodes[u]
            var hasChild = false
            for (child in listOf(node.left, node.right)) {
                if (child != null) {
                    hasChild = true
                    val v = nodes.size
                    nodes.add(child)
                    val list = ArrayList<Int>()
                    list.add(u)
                    adj.add(list)
                    isLeaf.add(false)
                    adj[u].add(v)
                }
            }
            if (!hasChild) {
                isLeaf[u] = true
                leaves.add(u)
            }
            u++
        }

        var pairs = 0
        val queue = ArrayDeque<IntArray>()
        for (start in leaves) {
            queue.add(intArrayOf(start, -1, 0))
            while (queue.isNotEmpty()) {
                val state = queue.removeFirst()
                val curr = state[0]
                val parent = state[1]
                val dist = state[2]
                if (dist == distance) {
                    continue
                }
                for (nxt in adj[curr]) {
                    if (nxt == parent) {
                        continue
                    }
                    if (isLeaf[nxt]) {
                        pairs++
                    } else if (dist + 1 < distance) {
                        queue.add(intArrayOf(nxt, curr, dist + 1))
                    }
                }
            }
        }

        return pairs / 2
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
    func countPairs(_ root: TreeNode?, _ distance: Int) -> Int {
        guard let root = root else {
            return 0
        }

        var nodes = [root]
        var adj: [[Int]] = [[]]
        var isLeaf = [false]
        var leaves = [Int]()

        var u = 0
        while u < nodes.count {
            let node = nodes[u]
            var hasChild = false
            for child in [node.left, node.right] {
                if let child = child {
                    hasChild = true
                    let v = nodes.count
                    nodes.append(child)
                    adj.append([u])
                    isLeaf.append(false)
                    adj[u].append(v)
                }
            }
            if !hasChild {
                isLeaf[u] = true
                leaves.append(u)
            }
            u += 1
        }

        var pairs = 0
        for start in leaves {
            var queue = [(start, -1, 0)]
            var head = 0
            while head < queue.count {
                let (curr, parent, dist) = queue[head]
                head += 1
                if dist == distance {
                    continue
                }
                for nxt in adj[curr] {
                    if nxt == parent {
                        continue
                    }
                    if isLeaf[nxt] {
                        pairs += 1
                    } else if dist + 1 < distance {
                        queue.append((nxt, curr, dist + 1))
                    }
                }
            }
        }

        return pairs / 2
    }
}
```

```rust
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct TreeNode {
//   pub val: i32,
//   pub left: Option<Rc<RefCell<TreeNode>>>,
//   pub right: Option<Rc<RefCell<TreeNode>>>,
// }
impl Solution {
    pub fn count_pairs(root: Option<Rc<RefCell<TreeNode>>>, distance: i32) -> i32 {
        let Some(root) = root else {
            return 0;
        };

        let mut nodes = vec![root];
        let mut adj: Vec<Vec<usize>> = vec![vec![]];
        let mut is_leaf = vec![false];
        let mut leaves = vec![];

        let mut u = 0;
        while u < nodes.len() {
            let (left, right) = {
                let node = nodes[u].borrow();
                (node.left.clone(), node.right.clone())
            };
            let mut has_child = false;
            if let Some(child) = left {
                has_child = true;
                let v = nodes.len();
                nodes.push(child);
                adj.push(vec![u]);
                is_leaf.push(false);
                adj[u].push(v);
            }
            if let Some(child) = right {
                has_child = true;
                let v = nodes.len();
                nodes.push(child);
                adj.push(vec![u]);
                is_leaf.push(false);
                adj[u].push(v);
            }
            if !has_child {
                is_leaf[u] = true;
                leaves.push(u);
            }
            u += 1;
        }

        let mut pairs = 0;
        let mut queue = VecDeque::new();
        for &start in &leaves {
            queue.push_back((start, usize::MAX, 0));
            while let Some((curr, parent, dist)) = queue.pop_front() {
                if dist == distance {
                    continue;
                }
                for &nxt in &adj[curr] {
                    if nxt == parent {
                        continue;
                    }
                    if is_leaf[nxt] {
                        pairs += 1;
                    } else if dist + 1 < distance {
                        queue.push_back((nxt, curr, dist + 1));
                    }
                }
            }
        }

        pairs / 2
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     val: number
 *     left: TreeNode | null
 *     right: TreeNode | null
 *     constructor(val?: number, left?: TreeNode | null, right?: TreeNode | null) {
 *         this.val = (val===undefined ? 0 : val)
 *         this.left = (left===undefined ? null : left)
 *         this.right = (right===undefined ? null : right)
 *     }
 * }
 */
class Solution {
    /**
     * @param {TreeNode | null} root
     * @param {number} distance
     * @return {number}
     */
    countPairs(root: TreeNode | null, distance: number): number {
        if (!root) {
            return 0;
        }

        const nodes: TreeNode[] = [root];
        const adj: number[][] = [[]];
        const isLeaf: boolean[] = [false];
        const leaves: number[] = [];

        for (let u = 0; u < nodes.length; u++) {
            const node = nodes[u];
            let hasChild = false;
            for (const child of [node.left, node.right]) {
                if (child) {
                    hasChild = true;
                    const v = nodes.length;
                    nodes.push(child);
                    adj.push([u]);
                    isLeaf.push(false);
                    adj[u].push(v);
                }
            }
            if (!hasChild) {
                isLeaf[u] = true;
                leaves.push(u);
            }
        }

        let pairs = 0;
        for (const start of leaves) {
            const queue: [number, number, number][] = [[start, -1, 0]];
            let head = 0;
            while (head < queue.length) {
                const [curr, parent, dist] = queue[head++];
                if (dist === distance) {
                    continue;
                }
                for (const nxt of adj[curr]) {
                    if (nxt === parent) {
                        continue;
                    }
                    if (isLeaf[nxt]) {
                        pairs++;
                    } else if (dist + 1 < distance) {
                        queue.push([nxt, curr, dist + 1]);
                    }
                }
            }
        }

        return Math.floor(pairs / 2);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree.

---

## 2. Iterative Post-Order (Distance Frequency Array)

### Intuition

Every pair of leaves meets at a unique lowest common ancestor (LCA). Because `distance` is at most `10`, instead of tracking individual leaves, each node `u` only needs a frequency array `counts[u]` of length `distance + 1`, where `counts[u][k]` is the number of leaves in `u`'s subtree at distance `k` from `u`.

Collecting all nodes in BFS order and iterating in reverse guarantees that every child is processed before its parent without risking recursion-depth overflow on skewed trees. When merging a child `c` into its parent `u`, a leaf at distance `i` from `u` (from previously merged children) and a leaf at distance `j` from `c` are separated by `i + j + 1` edges, so we add `counts[u][i] * counts[c][j]` whenever `i + j + 1 <= distance`, and then shift `counts[c]` up by one into `counts[u]`.

### Algorithm

1. If `root` is `null`, return `0`.
2. Collect all nodes in BFS order in `nodes`, storing each node's child IDs in `children[u]`.
3. Create `counts` of size `n x (distance + 1)` filled with zeros, and initialize `pairs = 0`.
4. Iterate `u` from `n - 1` down to `0`:
   - If `children[u]` is empty, set `counts[u][0] = 1`.
   - For each child ID `c` in `children[u]`:
     - For `i` from `0` to `distance` and `j` from `0` to `distance - i - 1`:
       - Add `counts[u][i] * counts[c][j]` to `pairs`.
     - For `j` from `0` to `distance - 1`:
       - Add `counts[c][j]` to `counts[u][j + 1]`.
5. Return `pairs`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def countPairs(self, root: Optional[TreeNode], distance: int) -> int:
        if not root:
            return 0

        nodes = [root]
        children = []
        u = 0
        while u < len(nodes):
            node = nodes[u]
            ids = []
            for child in (node.left, node.right):
                if child:
                    ids.append(len(nodes))
                    nodes.append(child)
            children.append(ids)
            u += 1

        n = len(nodes)
        counts = [[0] * (distance + 1) for _ in range(n)]
        pairs = 0

        for u in range(n - 1, -1, -1):
            if not children[u]:
                counts[u][0] = 1
            for c in children[u]:
                for i in range(distance + 1):
                    for j in range(distance - i):
                        pairs += counts[u][i] * counts[c][j]
                for j in range(distance):
                    counts[u][j + 1] += counts[c][j]

        return pairs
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
public class Solution {
    public int countPairs(TreeNode root, int distance) {
        if (root == null) {
            return 0;
        }

        List<TreeNode> nodes = new ArrayList<>();
        List<int[]> children = new ArrayList<>();
        nodes.add(root);

        for (int u = 0; u < nodes.size(); u++) {
            TreeNode node = nodes.get(u);
            int leftId = -1, rightId = -1;
            if (node.left != null) {
                leftId = nodes.size();
                nodes.add(node.left);
            }
            if (node.right != null) {
                rightId = nodes.size();
                nodes.add(node.right);
            }
            children.add(new int[]{leftId, rightId});
        }

        int n = nodes.size();
        int[][] counts = new int[n][distance + 1];
        int pairs = 0;

        for (int u = n - 1; u >= 0; u--) {
            int[] kids = children.get(u);
            if (kids[0] == -1 && kids[1] == -1) {
                counts[u][0] = 1;
                continue;
            }
            for (int c : kids) {
                if (c == -1) {
                    continue;
                }
                for (int i = 0; i <= distance; i++) {
                    for (int j = 0; j < distance - i; j++) {
                        pairs += counts[u][i] * counts[c][j];
                    }
                }
                for (int j = 0; j < distance; j++) {
                    counts[u][j + 1] += counts[c][j];
                }
            }
        }

        return pairs;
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
    int countPairs(TreeNode* root, int distance) {
        if (!root) {
            return 0;
        }

        vector<TreeNode*> nodes = {root};
        vector<vector<int>> children;
        for (int u = 0; u < (int)nodes.size(); u++) {
            TreeNode* node = nodes[u];
            vector<int> ids;
            for (TreeNode* child : {node->left, node->right}) {
                if (child) {
                    ids.push_back(nodes.size());
                    nodes.push_back(child);
                }
            }
            children.push_back(ids);
        }

        int n = nodes.size();
        vector<vector<int>> counts(n, vector<int>(distance + 1, 0));
        int pairs = 0;

        for (int u = n - 1; u >= 0; u--) {
            if (children[u].empty()) {
                counts[u][0] = 1;
            }
            for (int c : children[u]) {
                for (int i = 0; i <= distance; i++) {
                    for (int j = 0; j < distance - i; j++) {
                        pairs += counts[u][i] * counts[c][j];
                    }
                }
                for (int j = 0; j < distance; j++) {
                    counts[u][j + 1] += counts[c][j];
                }
            }
        }

        return pairs;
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
     * @param {number} distance
     * @return {number}
     */
    countPairs(root, distance) {
        if (!root) {
            return 0;
        }

        const nodes = [root];
        const children = [];
        for (let u = 0; u < nodes.length; u++) {
            const node = nodes[u];
            const ids = [];
            for (const child of [node.left, node.right]) {
                if (child) {
                    ids.push(nodes.length);
                    nodes.push(child);
                }
            }
            children.push(ids);
        }

        const n = nodes.length;
        const counts = Array.from({ length: n }, () =>
            new Array(distance + 1).fill(0),
        );
        let pairs = 0;

        for (let u = n - 1; u >= 0; u--) {
            if (children[u].length === 0) {
                counts[u][0] = 1;
            }
            for (const c of children[u]) {
                for (let i = 0; i <= distance; i++) {
                    for (let j = 0; j < distance - i; j++) {
                        pairs += counts[u][i] * counts[c][j];
                    }
                }
                for (let j = 0; j < distance; j++) {
                    counts[u][j + 1] += counts[c][j];
                }
            }
        }

        return pairs;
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
    public int CountPairs(TreeNode root, int distance) {
        if (root == null) {
            return 0;
        }

        List<TreeNode> nodes = new List<TreeNode> { root };
        List<List<int>> children = new List<List<int>>();

        for (int u = 0; u < nodes.Count; u++) {
            TreeNode node = nodes[u];
            List<int> ids = new List<int>();
            if (node.left != null) {
                ids.Add(nodes.Count);
                nodes.Add(node.left);
            }
            if (node.right != null) {
                ids.Add(nodes.Count);
                nodes.Add(node.right);
            }
            children.Add(ids);
        }

        int n = nodes.Count;
        int[][] counts = new int[n][];
        for (int u = 0; u < n; u++) {
            counts[u] = new int[distance + 1];
        }
        int pairs = 0;

        for (int u = n - 1; u >= 0; u--) {
            if (children[u].Count == 0) {
                counts[u][0] = 1;
            }
            foreach (int c in children[u]) {
                for (int i = 0; i <= distance; i++) {
                    for (int j = 0; j < distance - i; j++) {
                        pairs += counts[u][i] * counts[c][j];
                    }
                }
                for (int j = 0; j < distance; j++) {
                    counts[u][j + 1] += counts[c][j];
                }
            }
        }

        return pairs;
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
func countPairs(root *TreeNode, distance int) int {
    if root == nil {
        return 0
    }

    nodes := []*TreeNode{root}
    children := [][]int{}
    for u := 0; u < len(nodes); u++ {
        node := nodes[u]
        ids := []int{}
        for _, child := range []*TreeNode{node.Left, node.Right} {
            if child != nil {
                ids = append(ids, len(nodes))
                nodes = append(nodes, child)
            }
        }
        children = append(children, ids)
    }

    n := len(nodes)
    counts := make([][]int, n)
    for u := 0; u < n; u++ {
        counts[u] = make([]int, distance+1)
    }
    pairs := 0

    for u := n - 1; u >= 0; u-- {
        if len(children[u]) == 0 {
            counts[u][0] = 1
        }
        for _, c := range children[u] {
            for i := 0; i <= distance; i++ {
                for j := 0; j < distance-i; j++ {
                    pairs += counts[u][i] * counts[c][j]
                }
            }
            for j := 0; j < distance; j++ {
                counts[u][j+1] += counts[c][j]
            }
        }
    }

    return pairs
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
    fun countPairs(root: TreeNode?, distance: Int): Int {
        if (root == null) {
            return 0
        }

        val nodes = ArrayList<TreeNode>()
        val children = ArrayList<List<Int>>()
        nodes.add(root)

        var u = 0
        while (u < nodes.size) {
            val node = nodes[u]
            val ids = ArrayList<Int>(2)
            node.left?.let {
                ids.add(nodes.size)
                nodes.add(it)
            }
            node.right?.let {
                ids.add(nodes.size)
                nodes.add(it)
            }
            children.add(ids)
            u++
        }

        val n = nodes.size
        val counts = Array(n) { IntArray(distance + 1) }
        var pairs = 0

        for (idx in n - 1 downTo 0) {
            if (children[idx].isEmpty()) {
                counts[idx][0] = 1
            }
            for (c in children[idx]) {
                for (i in 0..distance) {
                    for (j in 0 until distance - i) {
                        pairs += counts[idx][i] * counts[c][j]
                    }
                }
                for (j in 0 until distance) {
                    counts[idx][j + 1] += counts[c][j]
                }
            }
        }

        return pairs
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
    func countPairs(_ root: TreeNode?, _ distance: Int) -> Int {
        guard let root = root else {
            return 0
        }

        var nodes = [root]
        var children = [[Int]]()
        var u = 0
        while u < nodes.count {
            let node = nodes[u]
            var ids = [Int]()
            for child in [node.left, node.right] {
                if let child = child {
                    ids.append(nodes.count)
                    nodes.append(child)
                }
            }
            children.append(ids)
            u += 1
        }

        let n = nodes.count
        var counts = Array(repeating: Array(repeating: 0, count: distance + 1), count: n)
        var pairs = 0

        for idx in (0..<n).reversed() {
            if children[idx].isEmpty {
                counts[idx][0] = 1
            }
            for c in children[idx] {
                for i in 0...distance {
                    for j in 0..<(distance - i) {
                        pairs += counts[idx][i] * counts[c][j]
                    }
                }
                for j in 0..<distance {
                    counts[idx][j + 1] += counts[c][j]
                }
            }
        }

        return pairs
    }
}
```

```rust
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct TreeNode {
//   pub val: i32,
//   pub left: Option<Rc<RefCell<TreeNode>>>,
//   pub right: Option<Rc<RefCell<TreeNode>>>,
// }
impl Solution {
    pub fn count_pairs(root: Option<Rc<RefCell<TreeNode>>>, distance: i32) -> i32 {
        let Some(root) = root else {
            return 0;
        };

        let distance = distance as usize;
        let mut nodes = vec![root];
        let mut children = vec![];
        let mut u = 0;
        while u < nodes.len() {
            let (left, right) = {
                let node = nodes[u].borrow();
                (node.left.clone(), node.right.clone())
            };
            let mut ids = vec![];
            if let Some(child) = left {
                ids.push(nodes.len());
                nodes.push(child);
            }
            if let Some(child) = right {
                ids.push(nodes.len());
                nodes.push(child);
            }
            children.push(ids);
            u += 1;
        }

        let n = nodes.len();
        let mut counts = vec![vec![0; distance + 1]; n];
        let mut pairs = 0;

        for u in (0..n).rev() {
            if children[u].is_empty() {
                counts[u][0] = 1;
            }
            for &c in &children[u] {
                for i in 0..=distance {
                    for j in 0..distance - i {
                        pairs += counts[u][i] * counts[c][j];
                    }
                }
                for j in 0..distance {
                    counts[u][j + 1] += counts[c][j];
                }
            }
        }

        pairs
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     val: number
 *     left: TreeNode | null
 *     right: TreeNode | null
 *     constructor(val?: number, left?: TreeNode | null, right?: TreeNode | null) {
 *         this.val = (val===undefined ? 0 : val)
 *         this.left = (left===undefined ? null : left)
 *         this.right = (right===undefined ? null : right)
 *     }
 * }
 */
class Solution {
    /**
     * @param {TreeNode | null} root
     * @param {number} distance
     * @return {number}
     */
    countPairs(root: TreeNode | null, distance: number): number {
        if (!root) {
            return 0;
        }

        const nodes: TreeNode[] = [root];
        const children: number[][] = [];
        for (let u = 0; u < nodes.length; u++) {
            const node = nodes[u];
            const ids: number[] = [];
            for (const child of [node.left, node.right]) {
                if (child) {
                    ids.push(nodes.length);
                    nodes.push(child);
                }
            }
            children.push(ids);
        }

        const n = nodes.length;
        const counts: number[][] = Array.from({ length: n }, () =>
            new Array(distance + 1).fill(0),
        );
        let pairs = 0;

        for (let u = n - 1; u >= 0; u--) {
            if (children[u].length === 0) {
                counts[u][0] = 1;
            }
            for (const c of children[u]) {
                for (let i = 0; i <= distance; i++) {
                    for (let j = 0; j < distance - i; j++) {
                        pairs += counts[u][i] * counts[c][j];
                    }
                }
                for (let j = 0; j < distance; j++) {
                    counts[u][j + 1] += counts[c][j];
                }
            }
        }

        return pairs;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot d^2)$
- Space complexity: $O(n \cdot d)$

> Where $n$ is the number of nodes in the tree and $d$ is the given `distance`.

---

## 3. Iterative Post-Order (Prefix Sum Optimization)

### Intuition

In the previous approach, merging a child `c` into `u` took $O(d^2)$ time because we evaluated $\sum_{i + j + 1 \le d} \text{counts}[u][i] \cdot \text{counts}[c][j]$ with a nested loop. Notice that for a fixed distance `j = distance - 1 - i` in child `c`, it pairs with every leaf in `counts[u]` at distance `0` through `i`.

By maintaining a single running prefix sum `prefix = counts[u][0] + ... + counts[u][i]` as `i` advances from `0` to `distance - 1`, we can add `prefix * counts[c][distance - 1 - i]` in one linear pass. This drops the merge cost per edge from $O(d^2)$ to $O(d)$.

### Algorithm

1. If `root` is `null`, return `0`.
2. Collect all nodes in BFS order in `nodes`, recording each node's child IDs in `children[u]`.
3. Create `counts` of size `n x (distance + 1)` filled with zeros, and initialize `pairs = 0`.
4. Iterate `u` from `n - 1` down to `0`:
   - If `children[u]` is empty, set `counts[u][0] = 1`.
   - For each child ID `c` in `children[u]`:
     - Maintain `prefix = 0`. For `i` from `0` to `distance - 1`:
       - Add `counts[u][i]` to `prefix`.
       - Add `prefix * counts[c][distance - 1 - i]` to `pairs`.
     - For `j` from `0` to `distance - 1`:
       - Add `counts[c][j]` to `counts[u][j + 1]`.
5. Return `pairs`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def countPairs(self, root: Optional[TreeNode], distance: int) -> int:
        if not root:
            return 0

        nodes = [root]
        children = []
        u = 0
        while u < len(nodes):
            node = nodes[u]
            ids = []
            for child in (node.left, node.right):
                if child:
                    ids.append(len(nodes))
                    nodes.append(child)
            children.append(ids)
            u += 1

        n = len(nodes)
        counts = [[0] * (distance + 1) for _ in range(n)]
        pairs = 0

        for u in range(n - 1, -1, -1):
            if not children[u]:
                counts[u][0] = 1
            for c in children[u]:
                prefix = 0
                for i in range(distance):
                    prefix += counts[u][i]
                    pairs += prefix * counts[c][distance - 1 - i]
                for j in range(distance):
                    counts[u][j + 1] += counts[c][j]

        return pairs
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
public class Solution {
    public int countPairs(TreeNode root, int distance) {
        if (root == null) {
            return 0;
        }

        List<TreeNode> nodes = new ArrayList<>();
        List<int[]> children = new ArrayList<>();
        nodes.add(root);

        for (int u = 0; u < nodes.size(); u++) {
            TreeNode node = nodes.get(u);
            int leftId = -1, rightId = -1;
            if (node.left != null) {
                leftId = nodes.size();
                nodes.add(node.left);
            }
            if (node.right != null) {
                rightId = nodes.size();
                nodes.add(node.right);
            }
            children.add(new int[]{leftId, rightId});
        }

        int n = nodes.size();
        int[][] counts = new int[n][distance + 1];
        int pairs = 0;

        for (int u = n - 1; u >= 0; u--) {
            int[] kids = children.get(u);
            if (kids[0] == -1 && kids[1] == -1) {
                counts[u][0] = 1;
                continue;
            }
            for (int c : kids) {
                if (c == -1) {
                    continue;
                }
                int prefix = 0;
                for (int i = 0; i < distance; i++) {
                    prefix += counts[u][i];
                    pairs += prefix * counts[c][distance - 1 - i];
                }
                for (int j = 0; j < distance; j++) {
                    counts[u][j + 1] += counts[c][j];
                }
            }
        }

        return pairs;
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
    int countPairs(TreeNode* root, int distance) {
        if (!root) {
            return 0;
        }

        vector<TreeNode*> nodes = {root};
        vector<vector<int>> children;
        for (int u = 0; u < (int)nodes.size(); u++) {
            TreeNode* node = nodes[u];
            vector<int> ids;
            for (TreeNode* child : {node->left, node->right}) {
                if (child) {
                    ids.push_back(nodes.size());
                    nodes.push_back(child);
                }
            }
            children.push_back(ids);
        }

        int n = nodes.size();
        vector<vector<int>> counts(n, vector<int>(distance + 1, 0));
        int pairs = 0;

        for (int u = n - 1; u >= 0; u--) {
            if (children[u].empty()) {
                counts[u][0] = 1;
            }
            for (int c : children[u]) {
                int prefix = 0;
                for (int i = 0; i < distance; i++) {
                    prefix += counts[u][i];
                    pairs += prefix * counts[c][distance - 1 - i];
                }
                for (int j = 0; j < distance; j++) {
                    counts[u][j + 1] += counts[c][j];
                }
            }
        }

        return pairs;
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
     * @param {number} distance
     * @return {number}
     */
    countPairs(root, distance) {
        if (!root) {
            return 0;
        }

        const nodes = [root];
        const children = [];
        for (let u = 0; u < nodes.length; u++) {
            const node = nodes[u];
            const ids = [];
            for (const child of [node.left, node.right]) {
                if (child) {
                    ids.push(nodes.length);
                    nodes.push(child);
                }
            }
            children.push(ids);
        }

        const n = nodes.length;
        const counts = Array.from({ length: n }, () =>
            new Array(distance + 1).fill(0),
        );
        let pairs = 0;

        for (let u = n - 1; u >= 0; u--) {
            if (children[u].length === 0) {
                counts[u][0] = 1;
            }
            for (const c of children[u]) {
                let prefix = 0;
                for (let i = 0; i < distance; i++) {
                    prefix += counts[u][i];
                    pairs += prefix * counts[c][distance - 1 - i];
                }
                for (let j = 0; j < distance; j++) {
                    counts[u][j + 1] += counts[c][j];
                }
            }
        }

        return pairs;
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
    public int CountPairs(TreeNode root, int distance) {
        if (root == null) {
            return 0;
        }

        List<TreeNode> nodes = new List<TreeNode> { root };
        List<List<int>> children = new List<List<int>>();

        for (int u = 0; u < nodes.Count; u++) {
            TreeNode node = nodes[u];
            List<int> ids = new List<int>();
            if (node.left != null) {
                ids.Add(nodes.Count);
                nodes.Add(node.left);
            }
            if (node.right != null) {
                ids.Add(nodes.Count);
                nodes.Add(node.right);
            }
            children.Add(ids);
        }

        int n = nodes.Count;
        int[][] counts = new int[n][];
        for (int u = 0; u < n; u++) {
            counts[u] = new int[distance + 1];
        }
        int pairs = 0;

        for (int u = n - 1; u >= 0; u--) {
            if (children[u].Count == 0) {
                counts[u][0] = 1;
            }
            foreach (int c in children[u]) {
                int prefix = 0;
                for (int i = 0; i < distance; i++) {
                    prefix += counts[u][i];
                    pairs += prefix * counts[c][distance - 1 - i];
                }
                for (int j = 0; j < distance; j++) {
                    counts[u][j + 1] += counts[c][j];
                }
            }
        }

        return pairs;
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
func countPairs(root *TreeNode, distance int) int {
    if root == nil {
        return 0
    }

    nodes := []*TreeNode{root}
    children := [][]int{}
    for u := 0; u < len(nodes); u++ {
        node := nodes[u]
        ids := []int{}
        for _, child := range []*TreeNode{node.Left, node.Right} {
            if child != nil {
                ids = append(ids, len(nodes))
                nodes = append(nodes, child)
            }
        }
        children = append(children, ids)
    }

    n := len(nodes)
    counts := make([][]int, n)
    for u := 0; u < n; u++ {
        counts[u] = make([]int, distance+1)
    }
    pairs := 0

    for u := n - 1; u >= 0; u-- {
        if len(children[u]) == 0 {
            counts[u][0] = 1
        }
        for _, c := range children[u] {
            prefix := 0
            for i := 0; i < distance; i++ {
                prefix += counts[u][i]
                pairs += prefix * counts[c][distance-1-i]
            }
            for j := 0; j < distance; j++ {
                counts[u][j+1] += counts[c][j]
            }
        }
    }

    return pairs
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
    fun countPairs(root: TreeNode?, distance: Int): Int {
        if (root == null) {
            return 0
        }

        val nodes = ArrayList<TreeNode>()
        val children = ArrayList<List<Int>>()
        nodes.add(root)

        var u = 0
        while (u < nodes.size) {
            val node = nodes[u]
            val ids = ArrayList<Int>(2)
            node.left?.let {
                ids.add(nodes.size)
                nodes.add(it)
            }
            node.right?.let {
                ids.add(nodes.size)
                nodes.add(it)
            }
            children.add(ids)
            u++
        }

        val n = nodes.size
        val counts = Array(n) { IntArray(distance + 1) }
        var pairs = 0

        for (idx in n - 1 downTo 0) {
            if (children[idx].isEmpty()) {
                counts[idx][0] = 1
            }
            for (c in children[idx]) {
                var prefix = 0
                for (i in 0 until distance) {
                    prefix += counts[idx][i]
                    pairs += prefix * counts[c][distance - 1 - i]
                }
                for (j in 0 until distance) {
                    counts[idx][j + 1] += counts[c][j]
                }
            }
        }

        return pairs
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
    func countPairs(_ root: TreeNode?, _ distance: Int) -> Int {
        guard let root = root else {
            return 0
        }

        var nodes = [root]
        var children = [[Int]]()
        var u = 0
        while u < nodes.count {
            let node = nodes[u]
            var ids = [Int]()
            for child in [node.left, node.right] {
                if let child = child {
                    ids.append(nodes.count)
                    nodes.append(child)
                }
            }
            children.append(ids)
            u += 1
        }

        let n = nodes.count
        var counts = Array(repeating: Array(repeating: 0, count: distance + 1), count: n)
        var pairs = 0

        for idx in (0..<n).reversed() {
            if children[idx].isEmpty {
                counts[idx][0] = 1
            }
            for c in children[idx] {
                var prefix = 0
                for i in 0..<distance {
                    prefix += counts[idx][i]
                    pairs += prefix * counts[c][distance - 1 - i]
                }
                for j in 0..<distance {
                    counts[idx][j + 1] += counts[c][j]
                }
            }
        }

        return pairs
    }
}
```

```rust
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct TreeNode {
//   pub val: i32,
//   pub left: Option<Rc<RefCell<TreeNode>>>,
//   pub right: Option<Rc<RefCell<TreeNode>>>,
// }
impl Solution {
    pub fn count_pairs(root: Option<Rc<RefCell<TreeNode>>>, distance: i32) -> i32 {
        let Some(root) = root else {
            return 0;
        };

        let distance = distance as usize;
        let mut nodes = vec![root];
        let mut children = vec![];
        let mut u = 0;
        while u < nodes.len() {
            let (left, right) = {
                let node = nodes[u].borrow();
                (node.left.clone(), node.right.clone())
            };
            let mut ids = vec![];
            if let Some(child) = left {
                ids.push(nodes.len());
                nodes.push(child);
            }
            if let Some(child) = right {
                ids.push(nodes.len());
                nodes.push(child);
            }
            children.push(ids);
            u += 1;
        }

        let n = nodes.len();
        let mut counts = vec![vec![0; distance + 1]; n];
        let mut pairs = 0;

        for u in (0..n).rev() {
            if children[u].is_empty() {
                counts[u][0] = 1;
            }
            for &c in &children[u] {
                let mut prefix = 0;
                for i in 0..distance {
                    prefix += counts[u][i];
                    pairs += prefix * counts[c][distance - 1 - i];
                }
                for j in 0..distance {
                    counts[u][j + 1] += counts[c][j];
                }
            }
        }

        pairs
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     val: number
 *     left: TreeNode | null
 *     right: TreeNode | null
 *     constructor(val?: number, left?: TreeNode | null, right?: TreeNode | null) {
 *         this.val = (val===undefined ? 0 : val)
 *         this.left = (left===undefined ? null : left)
 *         this.right = (right===undefined ? null : right)
 *     }
 * }
 */
class Solution {
    /**
     * @param {TreeNode | null} root
     * @param {number} distance
     * @return {number}
     */
    countPairs(root: TreeNode | null, distance: number): number {
        if (!root) {
            return 0;
        }

        const nodes: TreeNode[] = [root];
        const children: number[][] = [];
        for (let u = 0; u < nodes.length; u++) {
            const node = nodes[u];
            const ids: number[] = [];
            for (const child of [node.left, node.right]) {
                if (child) {
                    ids.push(nodes.length);
                    nodes.push(child);
                }
            }
            children.push(ids);
        }

        const n = nodes.length;
        const counts: number[][] = Array.from({ length: n }, () =>
            new Array(distance + 1).fill(0),
        );
        let pairs = 0;

        for (let u = n - 1; u >= 0; u--) {
            if (children[u].length === 0) {
                counts[u][0] = 1;
            }
            for (const c of children[u]) {
                let prefix = 0;
                for (let i = 0; i < distance; i++) {
                    prefix += counts[u][i];
                    pairs += prefix * counts[c][distance - 1 - i];
                }
                for (let j = 0; j < distance; j++) {
                    counts[u][j + 1] += counts[c][j];
                }
            }
        }

        return pairs;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot d)$
- Space complexity: $O(n \cdot d)$

> Where $n$ is the number of nodes in the tree and $d$ is the given `distance`.

---

## Common Pitfalls

### Keying Nodes by Value Instead of Identity

Node values are not guaranteed to be unique (`1 <= Node.val <= 100` for up to `1024` nodes). Using `node.val` as a hash map key in a graph or distance table merges distinct nodes together; always index nodes by unique sequential IDs or object references.

### Hitting Recursion Depth Limits on Skewed Trees

A skewed tree with `1024` nodes has depth `1024`, which exceeds Python's default recursion limit of `1000`. Collecting nodes iteratively in BFS order and processing them in reverse achieves bottom-up post-order evaluation with zero recursion stack overhead.

### Off-by-One Errors in Edge Distances

When merging a child `c` into its parent `u`, the edge between `u` and `c` contributes `1` to the path length. A leaf at distance `i` from `u` and a leaf at distance `j` from `c` are `i + j + 1` edges apart, so only pairs satisfying `i + j + 1 <= distance` (equivalently `i + j < distance`) should be counted.
