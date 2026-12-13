## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Trees** - Navigating node references and understanding ancestor-descendant relationships
- **Breadth First Search (BFS)** - Traversing a tree level by level to record parent pointers or reverse-order node lists
- **Iterative Postorder DFS** - Aggregating subtree results bottom-up with an explicit stack to handle deep trees safely
- **Hash Maps & Hash Sets** - Tracking parent pointers and finding the first common ancestor along two root-to-node paths

---

## 1. Parent Pointers (BFS + Hash Set)

### Intuition

Unlike the standard Lowest Common Ancestor problem, either `p` or `q` may not exist in the tree, so we cannot short-circuit as soon as we see one target without verifying the other is present too. Using BFS, we can record each node's parent until both `p` and `q` have been discovered (or the entire tree is exhausted). If either target is missing from the `parent` map, we immediately return `null`; otherwise, we trace `p`'s ancestors into a set and climb upward from `q` until we hit the first node in that set.

### Algorithm

1. If `root`, `p`, or `q` is `null`, return `null`.
2. Initialize a `parent` map with `parent[root] = null` and a queue containing `root`.
3. Run BFS while the queue is non-empty and at least one of `p` or `q` is not yet in `parent`:
   - Pop `node` from the queue.
   - For each non-null child (`node.left`, `node.right`), set `parent[child] = node` and enqueue `child`.
4. If either `p` or `q` is not in `parent`, return `null`.
5. Walk upward from `p` to `root` using `parent`, inserting every visited node into a set `ancestors`.
6. Walk upward from `q` to `root` using `parent`; return the first node present in `ancestors`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, x):
#         self.val = x
#         self.left = None
#         self.right = None

class Solution:
    def lowestCommonAncestor(self, root: 'TreeNode', p: 'TreeNode', q: 'TreeNode') -> Optional['TreeNode']:
        if not root or not p or not q:
            return None

        parent = {root: None}
        queue = deque([root])

        while (p not in parent or q not in parent) and queue:
            node = queue.popleft()
            if node.left:
                parent[node.left] = node
                queue.append(node.left)
            if node.right:
                parent[node.right] = node
                queue.append(node.right)

        if p not in parent or q not in parent:
            return None

        ancestors = set()
        curr = p
        while curr:
            ancestors.add(curr)
            curr = parent[curr]

        curr = q
        while curr not in ancestors:
            curr = parent[curr]

        return curr
```

```java
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     int val;
 *     TreeNode left;
 *     TreeNode right;
 *     TreeNode(int x) { val = x; }
 * }
 */
class Solution {
    public TreeNode lowestCommonAncestor(TreeNode root, TreeNode p, TreeNode q) {
        if (root == null || p == null || q == null) {
            return null;
        }

        Map<TreeNode, TreeNode> parent = new HashMap<>();
        Deque<TreeNode> queue = new ArrayDeque<>();
        parent.put(root, null);
        queue.offer(root);

        while ((!parent.containsKey(p) || !parent.containsKey(q)) && !queue.isEmpty()) {
            TreeNode node = queue.poll();
            if (node.left != null) {
                parent.put(node.left, node);
                queue.offer(node.left);
            }
            if (node.right != null) {
                parent.put(node.right, node);
                queue.offer(node.right);
            }
        }

        if (!parent.containsKey(p) || !parent.containsKey(q)) {
            return null;
        }

        Set<TreeNode> ancestors = new HashSet<>();
        TreeNode curr = p;
        while (curr != null) {
            ancestors.add(curr);
            curr = parent.get(curr);
        }

        curr = q;
        while (!ancestors.contains(curr)) {
            curr = parent.get(curr);
        }

        return curr;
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
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        if (!root || !p || !q) {
            return nullptr;
        }

        unordered_map<TreeNode*, TreeNode*> parent;
        queue<TreeNode*> que;
        parent[root] = nullptr;
        que.push(root);

        while ((!parent.count(p) || !parent.count(q)) && !que.empty()) {
            TreeNode* node = que.front();
            que.pop();
            if (node->left) {
                parent[node->left] = node;
                que.push(node->left);
            }
            if (node->right) {
                parent[node->right] = node;
                que.push(node->right);
            }
        }

        if (!parent.count(p) || !parent.count(q)) {
            return nullptr;
        }

        unordered_set<TreeNode*> ancestors;
        TreeNode* curr = p;
        while (curr) {
            ancestors.insert(curr);
            curr = parent[curr];
        }

        curr = q;
        while (!ancestors.count(curr)) {
            curr = parent[curr];
        }

        return curr;
    }
};
```

```javascript
/**
 * Definition for a binary tree node.
 * function TreeNode(val) {
 *     this.val = val;
 *     this.left = this.right = null;
 * }
 */
class Solution {
    /**
     * @param {TreeNode} root
     * @param {TreeNode} p
     * @param {TreeNode} q
     * @return {TreeNode}
     */
    lowestCommonAncestor(root, p, q) {
        if (!root || !p || !q) {
            return null;
        }

        const parent = new Map();
        parent.set(root, null);
        const queue = [root];
        let head = 0;

        while ((!parent.has(p) || !parent.has(q)) && head < queue.length) {
            const node = queue[head++];
            if (node.left) {
                parent.set(node.left, node);
                queue.push(node.left);
            }
            if (node.right) {
                parent.set(node.right, node);
                queue.push(node.right);
            }
        }

        if (!parent.has(p) || !parent.has(q)) {
            return null;
        }

        const ancestors = new Set();
        let curr = p;
        while (curr) {
            ancestors.add(curr);
            curr = parent.get(curr);
        }

        curr = q;
        while (!ancestors.has(curr)) {
            curr = parent.get(curr);
        }

        return curr;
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
 *     public TreeNode(int x) { val = x; }
 * }
 */
public class Solution {
    public TreeNode LowestCommonAncestor(TreeNode root, TreeNode p, TreeNode q) {
        if (root == null || p == null || q == null) {
            return null;
        }

        Dictionary<TreeNode, TreeNode> parent = new Dictionary<TreeNode, TreeNode>();
        Queue<TreeNode> queue = new Queue<TreeNode>();
        parent[root] = null;
        queue.Enqueue(root);

        while ((!parent.ContainsKey(p) || !parent.ContainsKey(q)) && queue.Count > 0) {
            TreeNode node = queue.Dequeue();
            if (node.left != null) {
                parent[node.left] = node;
                queue.Enqueue(node.left);
            }
            if (node.right != null) {
                parent[node.right] = node;
                queue.Enqueue(node.right);
            }
        }

        if (!parent.ContainsKey(p) || !parent.ContainsKey(q)) {
            return null;
        }

        HashSet<TreeNode> ancestors = new HashSet<TreeNode>();
        TreeNode curr = p;
        while (curr != null) {
            ancestors.Add(curr);
            curr = parent[curr];
        }

        curr = q;
        while (!ancestors.Contains(curr)) {
            curr = parent[curr];
        }

        return curr;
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
func lowestCommonAncestor(root, p, q *TreeNode) *TreeNode {
    if root == nil || p == nil || q == nil {
        return nil
    }

    parent := map[*TreeNode]*TreeNode{root: nil}
    queue := []*TreeNode{root}

    for i := 0; i < len(queue); i++ {
        _, hasP := parent[p]
        _, hasQ := parent[q]
        if hasP && hasQ {
            break
        }
        node := queue[i]
        if node.Left != nil {
            parent[node.Left] = node
            queue = append(queue, node.Left)
        }
        if node.Right != nil {
            parent[node.Right] = node
            queue = append(queue, node.Right)
        }
    }

    if _, hasP := parent[p]; !hasP {
        return nil
    }
    if _, hasQ := parent[q]; !hasQ {
        return nil
    }

    ancestors := map[*TreeNode]bool{}
    for curr := p; curr != nil; curr = parent[curr] {
        ancestors[curr] = true
    }

    curr := q
    for !ancestors[curr] {
        curr = parent[curr]
    }

    return curr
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
    fun lowestCommonAncestor(root: TreeNode?, p: TreeNode?, q: TreeNode?): TreeNode? {
        if (root == null || p == null || q == null) {
            return null
        }

        val parent = HashMap<TreeNode, TreeNode?>()
        val queue = mutableListOf(root)
        var head = 0
        parent[root] = null

        while ((!parent.containsKey(p) || !parent.containsKey(q)) && head < queue.size) {
            val node = queue[head++]
            node.left?.let {
                parent[it] = node
                queue.add(it)
            }
            node.right?.let {
                parent[it] = node
                queue.add(it)
            }
        }

        if (!parent.containsKey(p) || !parent.containsKey(q)) {
            return null
        }

        val ancestors = HashSet<TreeNode>()
        var curr: TreeNode? = p
        while (curr != null) {
            ancestors.add(curr)
            curr = parent[curr]
        }

        curr = q
        while (curr != null && curr !in ancestors) {
            curr = parent[curr]
        }

        return curr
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
    func lowestCommonAncestor(_ root: TreeNode?, _ p: TreeNode?, _ q: TreeNode?) -> TreeNode? {
        guard let root = root, let p = p, let q = q else {
            return nil
        }

        let pId = ObjectIdentifier(p)
        let qId = ObjectIdentifier(q)
        var parent: [ObjectIdentifier: TreeNode?] = [ObjectIdentifier(root): nil]
        var queue = [root]
        var head = 0

        while (parent[pId] == nil || parent[qId] == nil) && head < queue.count {
            let node = queue[head]
            head += 1
            if let left = node.left {
                parent[ObjectIdentifier(left)] = node
                queue.append(left)
            }
            if let right = node.right {
                parent[ObjectIdentifier(right)] = node
                queue.append(right)
            }
        }

        if parent[pId] == nil || parent[qId] == nil {
            return nil
        }

        var ancestors = Set<ObjectIdentifier>()
        var curr: TreeNode? = p
        while let node = curr {
            ancestors.insert(ObjectIdentifier(node))
            curr = parent[ObjectIdentifier(node)] ?? nil
        }

        curr = q
        while let node = curr, !ancestors.contains(ObjectIdentifier(node)) {
            curr = parent[ObjectIdentifier(node)] ?? nil
        }

        return curr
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

impl Solution {
    pub fn lowest_common_ancestor(
        root: Option<Rc<RefCell<TreeNode>>>,
        p: Option<Rc<RefCell<TreeNode>>>,
        q: Option<Rc<RefCell<TreeNode>>>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let (root, p, q) = match (root, p, q) {
            (Some(r), Some(p), Some(q)) => (r, p, q),
            _ => return None,
        };

        let p_ptr = Rc::as_ptr(&p);
        let q_ptr = Rc::as_ptr(&q);
        let mut parent: HashMap<*const RefCell<TreeNode>, Option<Rc<RefCell<TreeNode>>>> =
            HashMap::new();
        parent.insert(Rc::as_ptr(&root), None);

        let mut queue = VecDeque::new();
        queue.push_back(root.clone());

        while (!parent.contains_key(&p_ptr) || !parent.contains_key(&q_ptr)) && !queue.is_empty() {
            let node = queue.pop_front().unwrap();
            let (left, right) = {
                let n = node.borrow();
                (n.left.clone(), n.right.clone())
            };
            if let Some(l) = left {
                parent.insert(Rc::as_ptr(&l), Some(node.clone()));
                queue.push_back(l);
            }
            if let Some(r) = right {
                parent.insert(Rc::as_ptr(&r), Some(node.clone()));
                queue.push_back(r);
            }
        }

        if !parent.contains_key(&p_ptr) || !parent.contains_key(&q_ptr) {
            return None;
        }

        let mut ancestors: HashSet<*const RefCell<TreeNode>> = HashSet::new();
        let mut curr = Some(p);
        while let Some(node) = curr {
            let ptr = Rc::as_ptr(&node);
            ancestors.insert(ptr);
            curr = parent[&ptr].clone();
        }

        let mut curr = Some(q);
        while let Some(node) = curr {
            let ptr = Rc::as_ptr(&node);
            if ancestors.contains(&ptr) {
                return Some(node);
            }
            curr = parent[&ptr].clone();
        }

        None
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * function TreeNode(val) {
 *     this.val = val;
 *     this.left = this.right = null;
 * }
 */
class Solution {
    /**
     * @param {TreeNode} root
     * @param {TreeNode} p
     * @param {TreeNode} q
     * @return {TreeNode}
     */
    lowestCommonAncestor(
        root: TreeNode | null,
        p: TreeNode | null,
        q: TreeNode | null,
    ): TreeNode | null {
        if (!root || !p || !q) {
            return null;
        }

        const parent = new Map<TreeNode, TreeNode | null>();
        parent.set(root, null);
        const queue: TreeNode[] = [root];
        let head = 0;

        while ((!parent.has(p) || !parent.has(q)) && head < queue.length) {
            const node = queue[head++];
            if (node.left) {
                parent.set(node.left, node);
                queue.push(node.left);
            }
            if (node.right) {
                parent.set(node.right, node);
                queue.push(node.right);
            }
        }

        if (!parent.has(p) || !parent.has(q)) {
            return null;
        }

        const ancestors = new Set<TreeNode>();
        let curr: TreeNode | null = p;
        while (curr) {
            ancestors.add(curr);
            curr = parent.get(curr) ?? null;
        }

        curr = q;
        while (curr && !ancestors.has(curr)) {
            curr = parent.get(curr) ?? null;
        }

        return curr;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the binary tree.

---

## 2. Reverse Level-Order Traversal (Bottom-Up Counting)

### Intuition

Instead of building parent pointers and tracing paths upward, we can count how many of `{p, q}` exist in each node's subtree from the bottom up. First, collect all nodes in level order so that every parent precedes its children. Walking that list in reverse guarantees both children are processed before their parent; the very first node whose subtree count reaches `2` is guaranteed to be the lowest common ancestor, and if no node ever reaches `2`, at least one target is absent from the tree.

### Algorithm

1. If `root`, `p`, or `q` is `null`, return `null`.
2. Perform BFS starting from `root` to collect every node in an array `order`.
3. Create a map `counts` storing the number of targets (`0` or `1`) found in each processed node's subtree.
4. Iterate through `order` in reverse:
   - Start `count = 1` if `node === p` or `node === q`, else `0`.
   - Add `counts[node.left]` (if `node.left` exists) and `counts[node.right]` (if `node.right` exists).
   - If `count == 2`, return `node` immediately.
   - Store `counts[node] = count`.
5. If the loop completes without returning, return `null`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, x):
#         self.val = x
#         self.left = None
#         self.right = None

class Solution:
    def lowestCommonAncestor(self, root: 'TreeNode', p: 'TreeNode', q: 'TreeNode') -> Optional['TreeNode']:
        if not root or not p or not q:
            return None

        order = [root]
        for node in order:
            if node.left:
                order.append(node.left)
            if node.right:
                order.append(node.right)

        counts = {}
        for node in reversed(order):
            count = int(node is p or node is q)
            if node.left:
                count += counts[node.left]
            if node.right:
                count += counts[node.right]
            if count == 2:
                return node
            counts[node] = count

        return None
```

```java
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     int val;
 *     TreeNode left;
 *     TreeNode right;
 *     TreeNode(int x) { val = x; }
 * }
 */
class Solution {
    public TreeNode lowestCommonAncestor(TreeNode root, TreeNode p, TreeNode q) {
        if (root == null || p == null || q == null) {
            return null;
        }

        List<TreeNode> order = new ArrayList<>();
        order.add(root);
        for (int i = 0; i < order.size(); i++) {
            TreeNode node = order.get(i);
            if (node.left != null) {
                order.add(node.left);
            }
            if (node.right != null) {
                order.add(node.right);
            }
        }

        Map<TreeNode, Integer> counts = new HashMap<>();
        for (int i = order.size() - 1; i >= 0; i--) {
            TreeNode node = order.get(i);
            int count = (node == p || node == q) ? 1 : 0;
            if (node.left != null) {
                count += counts.get(node.left);
            }
            if (node.right != null) {
                count += counts.get(node.right);
            }
            if (count == 2) {
                return node;
            }
            counts.put(node, count);
        }

        return null;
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
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        if (!root || !p || !q) {
            return nullptr;
        }

        vector<TreeNode*> order{root};
        for (size_t i = 0; i < order.size(); i++) {
            TreeNode* node = order[i];
            if (node->left) {
                order.push_back(node->left);
            }
            if (node->right) {
                order.push_back(node->right);
            }
        }

        unordered_map<TreeNode*, int> counts;
        counts.reserve(order.size());
        for (int i = (int)order.size() - 1; i >= 0; i--) {
            TreeNode* node = order[i];
            int count = (node == p || node == q) ? 1 : 0;
            if (node->left) {
                count += counts[node->left];
            }
            if (node->right) {
                count += counts[node->right];
            }
            if (count == 2) {
                return node;
            }
            counts[node] = count;
        }

        return nullptr;
    }
};
```

```javascript
/**
 * Definition for a binary tree node.
 * function TreeNode(val) {
 *     this.val = val;
 *     this.left = this.right = null;
 * }
 */
class Solution {
    /**
     * @param {TreeNode} root
     * @param {TreeNode} p
     * @param {TreeNode} q
     * @return {TreeNode}
     */
    lowestCommonAncestor(root, p, q) {
        if (!root || !p || !q) {
            return null;
        }

        const order = [root];
        for (let i = 0; i < order.length; i++) {
            const node = order[i];
            if (node.left) {
                order.push(node.left);
            }
            if (node.right) {
                order.push(node.right);
            }
        }

        const counts = new Map();
        for (let i = order.length - 1; i >= 0; i--) {
            const node = order[i];
            let count = node === p || node === q ? 1 : 0;
            if (node.left) {
                count += counts.get(node.left);
            }
            if (node.right) {
                count += counts.get(node.right);
            }
            if (count === 2) {
                return node;
            }
            counts.set(node, count);
        }

        return null;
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
 *     public TreeNode(int x) { val = x; }
 * }
 */
public class Solution {
    public TreeNode LowestCommonAncestor(TreeNode root, TreeNode p, TreeNode q) {
        if (root == null || p == null || q == null) {
            return null;
        }

        List<TreeNode> order = new List<TreeNode> { root };
        for (int i = 0; i < order.Count; i++) {
            TreeNode node = order[i];
            if (node.left != null) {
                order.Add(node.left);
            }
            if (node.right != null) {
                order.Add(node.right);
            }
        }

        Dictionary<TreeNode, int> counts = new Dictionary<TreeNode, int>();
        for (int i = order.Count - 1; i >= 0; i--) {
            TreeNode node = order[i];
            int count = (node == p || node == q) ? 1 : 0;
            if (node.left != null) {
                count += counts[node.left];
            }
            if (node.right != null) {
                count += counts[node.right];
            }
            if (count == 2) {
                return node;
            }
            counts[node] = count;
        }

        return null;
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
func lowestCommonAncestor(root, p, q *TreeNode) *TreeNode {
    if root == nil || p == nil || q == nil {
        return nil
    }

    order := []*TreeNode{root}
    for i := 0; i < len(order); i++ {
        node := order[i]
        if node.Left != nil {
            order = append(order, node.Left)
        }
        if node.Right != nil {
            order = append(order, node.Right)
        }
    }

    counts := make(map[*TreeNode]int, len(order))
    for i := len(order) - 1; i >= 0; i-- {
        node := order[i]
        count := 0
        if node == p || node == q {
            count = 1
        }
        if node.Left != nil {
            count += counts[node.Left]
        }
        if node.Right != nil {
            count += counts[node.Right]
        }
        if count == 2 {
            return node
        }
        counts[node] = count
    }

    return nil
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
    fun lowestCommonAncestor(root: TreeNode?, p: TreeNode?, q: TreeNode?): TreeNode? {
        if (root == null || p == null || q == null) {
            return null
        }

        val order = mutableListOf(root)
        var i = 0
        while (i < order.size) {
            val node = order[i++]
            node.left?.let { order.add(it) }
            node.right?.let { order.add(it) }
        }

        val counts = HashMap<TreeNode, Int>()
        for (node in order.asReversed()) {
            var count = if (node === p || node === q) 1 else 0
            node.left?.let { count += counts[it]!! }
            node.right?.let { count += counts[it]!! }
            if (count == 2) {
                return node
            }
            counts[node] = count
        }

        return null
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
    func lowestCommonAncestor(_ root: TreeNode?, _ p: TreeNode?, _ q: TreeNode?) -> TreeNode? {
        guard let root = root, let p = p, let q = q else {
            return nil
        }

        var order = [root]
        var i = 0
        while i < order.count {
            let node = order[i]
            i += 1
            if let left = node.left {
                order.append(left)
            }
            if let right = node.right {
                order.append(right)
            }
        }

        var counts = [ObjectIdentifier: Int]()
        for node in order.reversed() {
            var count = (node === p || node === q) ? 1 : 0
            if let left = node.left {
                count += counts[ObjectIdentifier(left)]!
            }
            if let right = node.right {
                count += counts[ObjectIdentifier(right)]!
            }
            if count == 2 {
                return node
            }
            counts[ObjectIdentifier(node)] = count
        }

        return nil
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

impl Solution {
    pub fn lowest_common_ancestor(
        root: Option<Rc<RefCell<TreeNode>>>,
        p: Option<Rc<RefCell<TreeNode>>>,
        q: Option<Rc<RefCell<TreeNode>>>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let (root, p, q) = match (root, p, q) {
            (Some(r), Some(p), Some(q)) => (r, p, q),
            _ => return None,
        };

        let mut order = vec![root];
        let mut i = 0;
        while i < order.len() {
            let (left, right) = {
                let n = order[i].borrow();
                (n.left.clone(), n.right.clone())
            };
            if let Some(l) = left {
                order.push(l);
            }
            if let Some(r) = right {
                order.push(r);
            }
            i += 1;
        }

        let mut counts: HashMap<*const RefCell<TreeNode>, i32> = HashMap::new();
        for node in order.iter().rev() {
            let n = node.borrow();
            let mut count = i32::from(Rc::ptr_eq(node, &p) || Rc::ptr_eq(node, &q));
            if let Some(l) = &n.left {
                count += counts[&Rc::as_ptr(l)];
            }
            if let Some(r) = &n.right {
                count += counts[&Rc::as_ptr(r)];
            }
            if count == 2 {
                return Some(node.clone());
            }
            counts.insert(Rc::as_ptr(node), count);
        }

        None
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * function TreeNode(val) {
 *     this.val = val;
 *     this.left = this.right = null;
 * }
 */
class Solution {
    /**
     * @param {TreeNode} root
     * @param {TreeNode} p
     * @param {TreeNode} q
     * @return {TreeNode}
     */
    lowestCommonAncestor(
        root: TreeNode | null,
        p: TreeNode | null,
        q: TreeNode | null,
    ): TreeNode | null {
        if (!root || !p || !q) {
            return null;
        }

        const order: TreeNode[] = [root];
        for (let i = 0; i < order.length; i++) {
            const node = order[i];
            if (node.left) {
                order.push(node.left);
            }
            if (node.right) {
                order.push(node.right);
            }
        }

        const counts = new Map<TreeNode, number>();
        for (let i = order.length - 1; i >= 0; i--) {
            const node = order[i];
            let count = node === p || node === q ? 1 : 0;
            if (node.left) {
                count += counts.get(node.left)!;
            }
            if (node.right) {
                count += counts.get(node.right)!;
            }
            if (count === 2) {
                return node;
            }
            counts.set(node, count);
        }

        return null;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the binary tree.

---

## 3. Iterative Postorder DFS (Explicit Stack)

### Intuition

To solve the follow-up in a single traversal while reducing extra space from $O(n)$ to $O(h)$ — and still staying safe on skewed trees of depth $10^4$ — we can run an iterative postorder DFS with two explicit stacks: a traversal stack of `(node, visited)` pairs and a `counts` stack holding how many targets (`0` or `1`) each completed subtree contains. In postorder traversal, every proper descendant of the LCA finishes before the LCA itself, so the very first node whose combined count `leftCount + rightCount + (node == p || node == q)` equals `2` is guaranteed to be the LCA.

### Algorithm

1. If `root`, `p`, or `q` is `null`, return `null`.
2. Initialize a traversal stack with `(root, false)` and an empty integer stack `counts`.
3. While the traversal stack is non-empty, pop `(node, visited)`:
   - If `visited` is `false`:
     - Push `(node, true)`.
     - If `node.right` exists, push `(node.right, false)`.
     - If `node.left` exists, push `(node.left, false)`.
   - If `visited` is `true`:
     - Pop `rightCount` from `counts` if `node.right` exists (else `0`).
     - Pop `leftCount` from `counts` if `node.left` exists (else `0`).
     - Compute `total = leftCount + rightCount + (1 if node == p or node == q else 0)`.
     - If `total == 2`, return `node` immediately.
     - Push `total` onto `counts`.
4. If the stack empties without finding a node with `total == 2`, return `null`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, x):
#         self.val = x
#         self.left = None
#         self.right = None

class Solution:
    def lowestCommonAncestor(self, root: 'TreeNode', p: 'TreeNode', q: 'TreeNode') -> Optional['TreeNode']:
        if not root or not p or not q:
            return None

        stack = [(root, False)]
        counts = []

        while stack:
            node, visited = stack.pop()
            if visited:
                right_count = counts.pop() if node.right else 0
                left_count = counts.pop() if node.left else 0
                total = left_count + right_count + int(node is p or node is q)
                if total == 2:
                    return node
                counts.append(total)
            else:
                stack.append((node, True))
                if node.right:
                    stack.append((node.right, False))
                if node.left:
                    stack.append((node.left, False))

        return None
```

```java
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     int val;
 *     TreeNode left;
 *     TreeNode right;
 *     TreeNode(int x) { val = x; }
 * }
 */
class Solution {
    public TreeNode lowestCommonAncestor(TreeNode root, TreeNode p, TreeNode q) {
        if (root == null || p == null || q == null) {
            return null;
        }

        Deque<TreeNode> nodeStack = new ArrayDeque<>();
        Deque<Boolean> visitedStack = new ArrayDeque<>();
        Deque<Integer> counts = new ArrayDeque<>();
        nodeStack.push(root);
        visitedStack.push(false);

        while (!nodeStack.isEmpty()) {
            TreeNode node = nodeStack.pop();
            boolean visited = visitedStack.pop();
            if (visited) {
                int rightCount = node.right != null ? counts.pop() : 0;
                int leftCount = node.left != null ? counts.pop() : 0;
                int total = leftCount + rightCount + ((node == p || node == q) ? 1 : 0);
                if (total == 2) {
                    return node;
                }
                counts.push(total);
            } else {
                nodeStack.push(node);
                visitedStack.push(true);
                if (node.right != null) {
                    nodeStack.push(node.right);
                    visitedStack.push(false);
                }
                if (node.left != null) {
                    nodeStack.push(node.left);
                    visitedStack.push(false);
                }
            }
        }

        return null;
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
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        if (!root || !p || !q) {
            return nullptr;
        }

        vector<pair<TreeNode*, bool>> stack;
        vector<int> counts;
        stack.push_back({root, false});

        while (!stack.empty()) {
            auto [node, visited] = stack.back();
            stack.pop_back();
            if (visited) {
                int rightCount = 0;
                if (node->right) {
                    rightCount = counts.back();
                    counts.pop_back();
                }
                int leftCount = 0;
                if (node->left) {
                    leftCount = counts.back();
                    counts.pop_back();
                }
                int total = leftCount + rightCount + ((node == p || node == q) ? 1 : 0);
                if (total == 2) {
                    return node;
                }
                counts.push_back(total);
            } else {
                stack.push_back({node, true});
                if (node->right) {
                    stack.push_back({node->right, false});
                }
                if (node->left) {
                    stack.push_back({node->left, false});
                }
            }
        }

        return nullptr;
    }
};
```

```javascript
/**
 * Definition for a binary tree node.
 * function TreeNode(val) {
 *     this.val = val;
 *     this.left = this.right = null;
 * }
 */
class Solution {
    /**
     * @param {TreeNode} root
     * @param {TreeNode} p
     * @param {TreeNode} q
     * @return {TreeNode}
     */
    lowestCommonAncestor(root, p, q) {
        if (!root || !p || !q) {
            return null;
        }

        const stack = [[root, false]];
        const counts = [];

        while (stack.length > 0) {
            const [node, visited] = stack.pop();
            if (visited) {
                const rightCount = node.right ? counts.pop() : 0;
                const leftCount = node.left ? counts.pop() : 0;
                const total = leftCount + rightCount + (node === p || node === q ? 1 : 0);
                if (total === 2) {
                    return node;
                }
                counts.push(total);
            } else {
                stack.push([node, true]);
                if (node.right) {
                    stack.push([node.right, false]);
                }
                if (node.left) {
                    stack.push([node.left, false]);
                }
            }
        }

        return null;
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
 *     public TreeNode(int x) { val = x; }
 * }
 */
public class Solution {
    public TreeNode LowestCommonAncestor(TreeNode root, TreeNode p, TreeNode q) {
        if (root == null || p == null || q == null) {
            return null;
        }

        Stack<(TreeNode node, bool visited)> stack = new Stack<(TreeNode, bool)>();
        Stack<int> counts = new Stack<int>();
        stack.Push((root, false));

        while (stack.Count > 0) {
            var (node, visited) = stack.Pop();
            if (visited) {
                int rightCount = node.right != null ? counts.Pop() : 0;
                int leftCount = node.left != null ? counts.Pop() : 0;
                int total = leftCount + rightCount + ((node == p || node == q) ? 1 : 0);
                if (total == 2) {
                    return node;
                }
                counts.Push(total);
            } else {
                stack.Push((node, true));
                if (node.right != null) {
                    stack.Push((node.right, false));
                }
                if (node.left != null) {
                    stack.Push((node.left, false));
                }
            }
        }

        return null;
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
func lowestCommonAncestor(root, p, q *TreeNode) *TreeNode {
    if root == nil || p == nil || q == nil {
        return nil
    }

    type frame struct {
        node    *TreeNode
        visited bool
    }

    stack := []frame{{node: root, visited: false}}
    var counts []int

    for len(stack) > 0 {
        top := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        node := top.node

        if top.visited {
            rightCount, leftCount := 0, 0
            if node.Right != nil {
                rightCount = counts[len(counts)-1]
                counts = counts[:len(counts)-1]
            }
            if node.Left != nil {
                leftCount = counts[len(counts)-1]
                counts = counts[:len(counts)-1]
            }
            total := leftCount + rightCount
            if node == p || node == q {
                total++
            }
            if total == 2 {
                return node
            }
            counts = append(counts, total)
        } else {
            stack = append(stack, frame{node: node, visited: true})
            if node.Right != nil {
                stack = append(stack, frame{node: node.Right, visited: false})
            }
            if node.Left != nil {
                stack = append(stack, frame{node: node.Left, visited: false})
            }
        }
    }

    return nil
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
    fun lowestCommonAncestor(root: TreeNode?, p: TreeNode?, q: TreeNode?): TreeNode? {
        if (root == null || p == null || q == null) {
            return null
        }

        val stack = mutableListOf(Pair(root, false))
        val counts = mutableListOf<Int>()

        while (stack.isNotEmpty()) {
            val (node, visited) = stack.removeAt(stack.lastIndex)
            if (visited) {
                val rightCount = if (node.right != null) counts.removeAt(counts.lastIndex) else 0
                val leftCount = if (node.left != null) counts.removeAt(counts.lastIndex) else 0
                val total = leftCount + rightCount + if (node === p || node === q) 1 else 0
                if (total == 2) {
                    return node
                }
                counts.add(total)
            } else {
                stack.add(Pair(node, true))
                node.right?.let { stack.add(Pair(it, false)) }
                node.left?.let { stack.add(Pair(it, false)) }
            }
        }

        return null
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
    func lowestCommonAncestor(_ root: TreeNode?, _ p: TreeNode?, _ q: TreeNode?) -> TreeNode? {
        guard let root = root, let p = p, let q = q else {
            return nil
        }

        var stack: [(TreeNode, Bool)] = [(root, false)]
        var counts: [Int] = []

        while let (node, visited) = stack.popLast() {
            if visited {
                let rightCount = node.right != nil ? counts.removeLast() : 0
                let leftCount = node.left != nil ? counts.removeLast() : 0
                let total = leftCount + rightCount + ((node === p || node === q) ? 1 : 0)
                if total == 2 {
                    return node
                }
                counts.append(total)
            } else {
                stack.append((node, true))
                if let right = node.right {
                    stack.append((right, false))
                }
                if let left = node.left {
                    stack.append((left, false))
                }
            }
        }

        return nil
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

impl Solution {
    pub fn lowest_common_ancestor(
        root: Option<Rc<RefCell<TreeNode>>>,
        p: Option<Rc<RefCell<TreeNode>>>,
        q: Option<Rc<RefCell<TreeNode>>>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let (root, p, q) = match (root, p, q) {
            (Some(r), Some(p), Some(q)) => (r, p, q),
            _ => return None,
        };

        let mut stack: Vec<(Rc<RefCell<TreeNode>>, bool)> = vec![(root, false)];
        let mut counts: Vec<i32> = Vec::new();

        while let Some((node, visited)) = stack.pop() {
            if visited {
                let (has_left, has_right) = {
                    let n = node.borrow();
                    (n.left.is_some(), n.right.is_some())
                };
                let right_count = if has_right { counts.pop().unwrap() } else { 0 };
                let left_count = if has_left { counts.pop().unwrap() } else { 0 };
                let total =
                    left_count + right_count + i32::from(Rc::ptr_eq(&node, &p) || Rc::ptr_eq(&node, &q));
                if total == 2 {
                    return Some(node);
                }
                counts.push(total);
            } else {
                let (left, right) = {
                    let n = node.borrow();
                    (n.left.clone(), n.right.clone())
                };
                stack.push((node, true));
                if let Some(r) = right {
                    stack.push((r, false));
                }
                if let Some(l) = left {
                    stack.push((l, false));
                }
            }
        }

        None
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * function TreeNode(val) {
 *     this.val = val;
 *     this.left = this.right = null;
 * }
 */
class Solution {
    /**
     * @param {TreeNode} root
     * @param {TreeNode} p
     * @param {TreeNode} q
     * @return {TreeNode}
     */
    lowestCommonAncestor(
        root: TreeNode | null,
        p: TreeNode | null,
        q: TreeNode | null,
    ): TreeNode | null {
        if (!root || !p || !q) {
            return null;
        }

        const stack: [TreeNode, boolean][] = [[root, false]];
        const counts: number[] = [];

        while (stack.length > 0) {
            const [node, visited] = stack.pop()!;
            if (visited) {
                const rightCount = node.right ? counts.pop()! : 0;
                const leftCount = node.left ? counts.pop()! : 0;
                const total = leftCount + rightCount + (node === p || node === q ? 1 : 0);
                if (total === 2) {
                    return node;
                }
                counts.push(total);
            } else {
                stack.push([node, true]);
                if (node.right) {
                    stack.push([node.right, false]);
                }
                if (node.left) {
                    stack.push([node.left, false]);
                }
            }
        }

        return null;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(h)$

> Where $n$ is the number of nodes in the binary tree and $h$ is the height of the tree ($O(\log n)$ for a balanced tree, $O(n)$ in the worst case for a skewed tree).

---

## Common Pitfalls

### Early Returning Upon Finding `p` or `q`

In standard LCA (where both `p` and `q` are guaranteed to exist), returning `node` immediately when `node == p || node == q` works because if the other target is in `node`'s subtree, `node` is the LCA anyway. Here, returning early skips searching `node`'s descendants and can mistakenly return `p` even when `q` is not in the tree at all.

### Comparing Node Values Instead of Node References

Even though values in the tree are distinct, the problem explicitly asks you to match the given node references `p` and `q` and return the existing node from the tree. Comparing references (`is`, `===`, `==`, `Rc::ptr_eq`) guarantees you never falsely match a detached node that happens to share a value.

### Exceeding Recursion Limits on Deep Skewed Trees

With up to $10^4$ nodes, a degenerate chain tree has depth $10^4$, which exceeds Python's default recursion limit and risks stack overflow in other runtimes. Using an iterative BFS or explicit-stack postorder DFS avoids call-stack exhaustion completely.
