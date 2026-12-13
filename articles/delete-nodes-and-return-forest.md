## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Tree Traversals** - Visiting nodes iteratively using BFS queues and DFS stacks
- **Hash Sets** - Checking whether a node value should be deleted in $O(1)$ time
- **Pointer Manipulation** - Disconnecting deleted child nodes from their surviving parents without losing references to subtrees

---

## 1. Breadth First Search (Top-Down)

### Intuition

A surviving node becomes the root of a tree in the resulting forest if and only if it has no surviving parent—meaning either it is the original `root` or its parent is deleted. At the same time, every surviving parent must sever any edge pointing to a deleted child so the returned trees contain no deleted nodes.

Using BFS with a hash set for `to_delete`, we process the tree level by level. Before detaching a deleted child from its parent, we always enqueue that child so its own subtree is still visited and any surviving grandchildren are promoted to new roots.

### Algorithm

1. If `root` is `null`, return an empty list.
2. Insert all values from `to_delete` into a hash set `deleted`.
3. Initialize `forest = []` and a queue containing `root`. If `root.val` is not in `deleted`, add `root` to `forest`.
4. While the queue is not empty, dequeue `node` and let `nodeDeleted = (node.val in deleted)`:
   - If `node.left` is not `null`:
     - Enqueue `node.left`.
     - If `node.left.val` is in `deleted`, set `node.left = null`.
     - Else if `nodeDeleted` is `true`, add `node.left` to `forest`.
   - If `node.right` is not `null`:
     - Enqueue `node.right`.
     - If `node.right.val` is in `deleted`, set `node.right = null`.
     - Else if `nodeDeleted` is `true`, add `node.right` to `forest`.
5. Return `forest`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def delNodes(self, root: Optional[TreeNode], to_delete: List[int]) -> List[TreeNode]:
        if not root:
            return []

        deleted = set(to_delete)
        forest = []
        if root.val not in deleted:
            forest.append(root)

        queue = deque([root])
        while queue:
            node = queue.popleft()
            node_deleted = node.val in deleted

            if node.left:
                queue.append(node.left)
                if node.left.val in deleted:
                    node.left = None
                elif node_deleted:
                    forest.append(node.left)

            if node.right:
                queue.append(node.right)
                if node.right.val in deleted:
                    node.right = None
                elif node_deleted:
                    forest.append(node.right)

        return forest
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
    public List<TreeNode> delNodes(TreeNode root, int[] to_delete) {
        List<TreeNode> forest = new ArrayList<>();
        if (root == null) {
            return forest;
        }

        Set<Integer> deleted = new HashSet<>();
        for (int val : to_delete) {
            deleted.add(val);
        }

        if (!deleted.contains(root.val)) {
            forest.add(root);
        }

        Queue<TreeNode> queue = new ArrayDeque<>();
        queue.offer(root);

        while (!queue.isEmpty()) {
            TreeNode node = queue.poll();
            boolean nodeDeleted = deleted.contains(node.val);

            if (node.left != null) {
                queue.offer(node.left);
                if (deleted.contains(node.left.val)) {
                    node.left = null;
                } else if (nodeDeleted) {
                    forest.add(node.left);
                }
            }

            if (node.right != null) {
                queue.offer(node.right);
                if (deleted.contains(node.right.val)) {
                    node.right = null;
                } else if (nodeDeleted) {
                    forest.add(node.right);
                }
            }
        }

        return forest;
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
    vector<TreeNode*> delNodes(TreeNode* root, vector<int>& to_delete) {
        vector<TreeNode*> forest;
        if (!root) {
            return forest;
        }

        unordered_set<int> deleted(to_delete.begin(), to_delete.end());
        if (!deleted.count(root->val)) {
            forest.push_back(root);
        }

        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            TreeNode* node = q.front();
            q.pop();
            bool nodeDeleted = deleted.count(node->val);

            if (node->left) {
                q.push(node->left);
                if (deleted.count(node->left->val)) {
                    node->left = nullptr;
                } else if (nodeDeleted) {
                    forest.push_back(node->left);
                }
            }

            if (node->right) {
                q.push(node->right);
                if (deleted.count(node->right->val)) {
                    node->right = nullptr;
                } else if (nodeDeleted) {
                    forest.push_back(node->right);
                }
            }
        }

        return forest;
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
     * @param {number[]} to_delete
     * @return {TreeNode[]}
     */
    delNodes(root, to_delete) {
        if (!root) {
            return [];
        }

        const deleted = new Set(to_delete);
        const forest = [];
        if (!deleted.has(root.val)) {
            forest.push(root);
        }

        const queue = [root];
        let head = 0;
        while (head < queue.length) {
            const node = queue[head++];
            const nodeDeleted = deleted.has(node.val);

            if (node.left) {
                queue.push(node.left);
                if (deleted.has(node.left.val)) {
                    node.left = null;
                } else if (nodeDeleted) {
                    forest.push(node.left);
                }
            }

            if (node.right) {
                queue.push(node.right);
                if (deleted.has(node.right.val)) {
                    node.right = null;
                } else if (nodeDeleted) {
                    forest.push(node.right);
                }
            }
        }

        return forest;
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
    public IList<TreeNode> DelNodes(TreeNode root, int[] to_delete) {
        List<TreeNode> forest = new List<TreeNode>();
        if (root == null) {
            return forest;
        }

        HashSet<int> deleted = new HashSet<int>(to_delete);
        if (!deleted.Contains(root.val)) {
            forest.Add(root);
        }

        Queue<TreeNode> queue = new Queue<TreeNode>();
        queue.Enqueue(root);

        while (queue.Count > 0) {
            TreeNode node = queue.Dequeue();
            bool nodeDeleted = deleted.Contains(node.val);

            if (node.left != null) {
                queue.Enqueue(node.left);
                if (deleted.Contains(node.left.val)) {
                    node.left = null;
                } else if (nodeDeleted) {
                    forest.Add(node.left);
                }
            }

            if (node.right != null) {
                queue.Enqueue(node.right);
                if (deleted.Contains(node.right.val)) {
                    node.right = null;
                } else if (nodeDeleted) {
                    forest.Add(node.right);
                }
            }
        }

        return forest;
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
func delNodes(root *TreeNode, to_delete []int) []*TreeNode {
    if root == nil {
        return []*TreeNode{}
    }

    deleted := make(map[int]bool, len(to_delete))
    for _, val := range to_delete {
        deleted[val] = true
    }

    forest := []*TreeNode{}
    if !deleted[root.Val] {
        forest = append(forest, root)
    }

    queue := []*TreeNode{root}
    for head := 0; head < len(queue); head++ {
        node := queue[head]
        nodeDeleted := deleted[node.Val]

        if node.Left != nil {
            queue = append(queue, node.Left)
            if deleted[node.Left.Val] {
                node.Left = nil
            } else if nodeDeleted {
                forest = append(forest, node.Left)
            }
        }

        if node.Right != nil {
            queue = append(queue, node.Right)
            if deleted[node.Right.Val] {
                node.Right = nil
            } else if nodeDeleted {
                forest = append(forest, node.Right)
            }
        }
    }

    return forest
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
    fun delNodes(root: TreeNode?, to_delete: IntArray): List<TreeNode> {
        val forest = ArrayList<TreeNode>()
        if (root == null) {
            return forest
        }

        val deleted = HashSet<Int>(to_delete.size)
        for (v in to_delete) {
            deleted.add(v)
        }

        if (root.`val` !in deleted) {
            forest.add(root)
        }

        val queue = ArrayDeque<TreeNode>()
        queue.add(root)

        while (queue.isNotEmpty()) {
            val node = queue.removeFirst()
            val nodeDeleted = node.`val` in deleted

            node.left?.let { left ->
                queue.add(left)
                if (left.`val` in deleted) {
                    node.left = null
                } else if (nodeDeleted) {
                    forest.add(left)
                }
            }

            node.right?.let { right ->
                queue.add(right)
                if (right.`val` in deleted) {
                    node.right = null
                } else if (nodeDeleted) {
                    forest.add(right)
                }
            }
        }

        return forest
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
    func delNodes(_ root: TreeNode?, _ to_delete: [Int]) -> [TreeNode?] {
        guard let root = root else {
            return []
        }

        let deleted = Set(to_delete)
        var forest = [TreeNode?]()
        if !deleted.contains(root.val) {
            forest.append(root)
        }

        var queue = [root]
        var head = 0
        while head < queue.count {
            let node = queue[head]
            head += 1
            let nodeDeleted = deleted.contains(node.val)

            if let left = node.left {
                queue.append(left)
                if deleted.contains(left.val) {
                    node.left = nil
                } else if nodeDeleted {
                    forest.append(left)
                }
            }

            if let right = node.right {
                queue.append(right)
                if deleted.contains(right.val) {
                    node.right = nil
                } else if nodeDeleted {
                    forest.append(right)
                }
            }
        }

        return forest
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
    pub fn del_nodes(
        root: Option<Rc<RefCell<TreeNode>>>,
        to_delete: Vec<i32>,
    ) -> Vec<Option<Rc<RefCell<TreeNode>>>> {
        let Some(root) = root else {
            return vec![];
        };

        let deleted: HashSet<i32> = to_delete.into_iter().collect();
        let mut forest = Vec::new();
        if !deleted.contains(&root.borrow().val) {
            forest.push(Some(root.clone()));
        }

        let mut queue = VecDeque::new();
        queue.push_back(root);

        while let Some(node) = queue.pop_front() {
            let mut n = node.borrow_mut();
            let node_deleted = deleted.contains(&n.val);

            if let Some(left) = n.left.clone() {
                let left_deleted = deleted.contains(&left.borrow().val);
                queue.push_back(left.clone());
                if left_deleted {
                    n.left = None;
                } else if node_deleted {
                    forest.push(Some(left));
                }
            }

            if let Some(right) = n.right.clone() {
                let right_deleted = deleted.contains(&right.borrow().val);
                queue.push_back(right.clone());
                if right_deleted {
                    n.right = None;
                } else if node_deleted {
                    forest.push(Some(right));
                }
            }
        }

        forest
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
     * @param {number[]} to_delete
     * @return {TreeNode[]}
     */
    delNodes(root: TreeNode | null, to_delete: number[]): TreeNode[] {
        if (!root) {
            return [];
        }

        const deleted = new Set<number>(to_delete);
        const forest: TreeNode[] = [];
        if (!deleted.has(root.val)) {
            forest.push(root);
        }

        const queue: TreeNode[] = [root];
        let head = 0;
        while (head < queue.length) {
            const node = queue[head++];
            const nodeDeleted = deleted.has(node.val);

            if (node.left) {
                queue.push(node.left);
                if (deleted.has(node.left.val)) {
                    node.left = null;
                } else if (nodeDeleted) {
                    forest.push(node.left);
                }
            }

            if (node.right) {
                queue.push(node.right);
                if (deleted.has(node.right.val)) {
                    node.right = null;
                } else if (nodeDeleted) {
                    forest.push(node.right);
                }
            }
        }

        return forest;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(w + m)$ for the BFS queue and hash set, which is $O(n + m)$ in the worst case.

> Where $n$ is the number of nodes in the tree, $w$ is the maximum width of the tree, and $m$ is the length of `to_delete`.

---

## 2. Iterative Depth First Search (Top-Down)

### Intuition

Instead of a level-order queue, we can perform an explicit stack-based DFS while passing a boolean flag `isRoot` alongside each node. The flag indicates whether the node has no surviving parent (`true` for the original `root` and for any child of a deleted node).

When popping `(node, isRoot)`, we add `node` to `forest` whenever `isRoot` is `true` and `node` itself is not deleted. Before severing a deleted child's pointer, we push the child onto the stack with `isRoot = isDeleted`, ensuring every node is visited and avoiding recursion-depth limits on deep skewed trees.

### Algorithm

1. If `root` is `null`, return an empty list.
2. Put all values from `to_delete` into a hash set `deleted`.
3. Initialize `forest = []` and `stack = [(root, true)]`.
4. While `stack` is not empty:
   - Pop `(node, isRoot)`.
   - Set `isDeleted = (node.val in deleted)`.
   - If `isRoot` and not `isDeleted`, add `node` to `forest`.
   - If `node.left` is not `null`:
     - Push `(node.left, isDeleted)` onto `stack`.
     - If `node.left.val` is in `deleted`, set `node.left = null`.
   - If `node.right` is not `null`:
     - Push `(node.right, isDeleted)` onto `stack`.
     - If `node.right.val` is in `deleted`, set `node.right = null`.
5. Return `forest`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def delNodes(self, root: Optional[TreeNode], to_delete: List[int]) -> List[TreeNode]:
        if not root:
            return []

        deleted = set(to_delete)
        forest = []
        stack = [(root, True)]

        while stack:
            node, is_root = stack.pop()
            is_deleted = node.val in deleted
            if is_root and not is_deleted:
                forest.append(node)

            if node.left:
                stack.append((node.left, is_deleted))
                if node.left.val in deleted:
                    node.left = None

            if node.right:
                stack.append((node.right, is_deleted))
                if node.right.val in deleted:
                    node.right = None

        return forest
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
    public List<TreeNode> delNodes(TreeNode root, int[] to_delete) {
        List<TreeNode> forest = new ArrayList<>();
        if (root == null) {
            return forest;
        }

        Set<Integer> deleted = new HashSet<>();
        for (int val : to_delete) {
            deleted.add(val);
        }

        Deque<TreeNode> nodeStack = new ArrayDeque<>();
        Deque<Boolean> rootStack = new ArrayDeque<>();
        nodeStack.push(root);
        rootStack.push(true);

        while (!nodeStack.isEmpty()) {
            TreeNode node = nodeStack.pop();
            boolean isRoot = rootStack.pop();
            boolean isDeleted = deleted.contains(node.val);

            if (isRoot && !isDeleted) {
                forest.add(node);
            }

            if (node.left != null) {
                nodeStack.push(node.left);
                rootStack.push(isDeleted);
                if (deleted.contains(node.left.val)) {
                    node.left = null;
                }
            }

            if (node.right != null) {
                nodeStack.push(node.right);
                rootStack.push(isDeleted);
                if (deleted.contains(node.right.val)) {
                    node.right = null;
                }
            }
        }

        return forest;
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
    vector<TreeNode*> delNodes(TreeNode* root, vector<int>& to_delete) {
        vector<TreeNode*> forest;
        if (!root) {
            return forest;
        }

        unordered_set<int> deleted(to_delete.begin(), to_delete.end());
        vector<pair<TreeNode*, bool>> st = {{root, true}};

        while (!st.empty()) {
            auto [node, isRoot] = st.back();
            st.pop_back();
            bool isDeleted = deleted.count(node->val);

            if (isRoot && !isDeleted) {
                forest.push_back(node);
            }

            if (node->left) {
                st.push_back({node->left, isDeleted});
                if (deleted.count(node->left->val)) {
                    node->left = nullptr;
                }
            }

            if (node->right) {
                st.push_back({node->right, isDeleted});
                if (deleted.count(node->right->val)) {
                    node->right = nullptr;
                }
            }
        }

        return forest;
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
     * @param {number[]} to_delete
     * @return {TreeNode[]}
     */
    delNodes(root, to_delete) {
        if (!root) {
            return [];
        }

        const deleted = new Set(to_delete);
        const forest = [];
        const stack = [[root, true]];

        while (stack.length > 0) {
            const [node, isRoot] = stack.pop();
            const isDeleted = deleted.has(node.val);

            if (isRoot && !isDeleted) {
                forest.push(node);
            }

            if (node.left) {
                stack.push([node.left, isDeleted]);
                if (deleted.has(node.left.val)) {
                    node.left = null;
                }
            }

            if (node.right) {
                stack.push([node.right, isDeleted]);
                if (deleted.has(node.right.val)) {
                    node.right = null;
                }
            }
        }

        return forest;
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
    public IList<TreeNode> DelNodes(TreeNode root, int[] to_delete) {
        List<TreeNode> forest = new List<TreeNode>();
        if (root == null) {
            return forest;
        }

        HashSet<int> deleted = new HashSet<int>(to_delete);
        Stack<(TreeNode node, bool isRoot)> stack = new Stack<(TreeNode, bool)>();
        stack.Push((root, true));

        while (stack.Count > 0) {
            var (node, isRoot) = stack.Pop();
            bool isDeleted = deleted.Contains(node.val);

            if (isRoot && !isDeleted) {
                forest.Add(node);
            }

            if (node.left != null) {
                stack.Push((node.left, isDeleted));
                if (deleted.Contains(node.left.val)) {
                    node.left = null;
                }
            }

            if (node.right != null) {
                stack.Push((node.right, isDeleted));
                if (deleted.Contains(node.right.val)) {
                    node.right = null;
                }
            }
        }

        return forest;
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
func delNodes(root *TreeNode, to_delete []int) []*TreeNode {
    if root == nil {
        return []*TreeNode{}
    }

    deleted := make(map[int]bool, len(to_delete))
    for _, val := range to_delete {
        deleted[val] = true
    }

    type item struct {
        node   *TreeNode
        isRoot bool
    }

    forest := []*TreeNode{}
    stack := []item{{root, true}}

    for len(stack) > 0 {
        top := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        node := top.node
        isDeleted := deleted[node.Val]

        if top.isRoot && !isDeleted {
            forest = append(forest, node)
        }

        if node.Left != nil {
            stack = append(stack, item{node.Left, isDeleted})
            if deleted[node.Left.Val] {
                node.Left = nil
            }
        }

        if node.Right != nil {
            stack = append(stack, item{node.Right, isDeleted})
            if deleted[node.Right.Val] {
                node.Right = nil
            }
        }
    }

    return forest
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
    fun delNodes(root: TreeNode?, to_delete: IntArray): List<TreeNode> {
        val forest = ArrayList<TreeNode>()
        if (root == null) {
            return forest
        }

        val deleted = HashSet<Int>(to_delete.size)
        for (v in to_delete) {
            deleted.add(v)
        }

        val stack = ArrayDeque<Pair<TreeNode, Boolean>>()
        stack.addLast(Pair(root, true))

        while (stack.isNotEmpty()) {
            val (node, isRoot) = stack.removeLast()
            val isDeleted = node.`val` in deleted

            if (isRoot && !isDeleted) {
                forest.add(node)
            }

            node.left?.let { left ->
                stack.addLast(Pair(left, isDeleted))
                if (left.`val` in deleted) {
                    node.left = null
                }
            }

            node.right?.let { right ->
                stack.addLast(Pair(right, isDeleted))
                if (right.`val` in deleted) {
                    node.right = null
                }
            }
        }

        return forest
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
    func delNodes(_ root: TreeNode?, _ to_delete: [Int]) -> [TreeNode?] {
        guard let root = root else {
            return []
        }

        let deleted = Set(to_delete)
        var forest = [TreeNode?]()
        var stack: [(TreeNode, Bool)] = [(root, true)]

        while let (node, isRoot) = stack.popLast() {
            let isDeleted = deleted.contains(node.val)
            if isRoot && !isDeleted {
                forest.append(node)
            }

            if let left = node.left {
                stack.append((left, isDeleted))
                if deleted.contains(left.val) {
                    node.left = nil
                }
            }

            if let right = node.right {
                stack.append((right, isDeleted))
                if deleted.contains(right.val) {
                    node.right = nil
                }
            }
        }

        return forest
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
    pub fn del_nodes(
        root: Option<Rc<RefCell<TreeNode>>>,
        to_delete: Vec<i32>,
    ) -> Vec<Option<Rc<RefCell<TreeNode>>>> {
        let Some(root) = root else {
            return vec![];
        };

        let deleted: HashSet<i32> = to_delete.into_iter().collect();
        let mut forest = Vec::new();
        let mut stack = vec![(root, true)];

        while let Some((node, is_root)) = stack.pop() {
            let mut n = node.borrow_mut();
            let is_deleted = deleted.contains(&n.val);

            if is_root && !is_deleted {
                forest.push(Some(node.clone()));
            }

            if let Some(left) = n.left.clone() {
                let del_left = deleted.contains(&left.borrow().val);
                stack.push((left, is_deleted));
                if del_left {
                    n.left = None;
                }
            }

            if let Some(right) = n.right.clone() {
                let del_right = deleted.contains(&right.borrow().val);
                stack.push((right, is_deleted));
                if del_right {
                    n.right = None;
                }
            }
        }

        forest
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
     * @param {number[]} to_delete
     * @return {TreeNode[]}
     */
    delNodes(root: TreeNode | null, to_delete: number[]): TreeNode[] {
        if (!root) {
            return [];
        }

        const deleted = new Set<number>(to_delete);
        const forest: TreeNode[] = [];
        const stack: [TreeNode, boolean][] = [[root, true]];

        while (stack.length > 0) {
            const [node, isRoot] = stack.pop()!;
            const isDeleted = deleted.has(node.val);

            if (isRoot && !isDeleted) {
                forest.push(node);
            }

            if (node.left) {
                stack.push([node.left, isDeleted]);
                if (deleted.has(node.left.val)) {
                    node.left = null;
                }
            }

            if (node.right) {
                stack.push([node.right, isDeleted]);
                if (deleted.has(node.right.val)) {
                    node.right = null;
                }
            }
        }

        return forest;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(h + m)$ for the explicit stack and hash set, which is $O(n + m)$ in the worst case.

> Where $n$ is the number of nodes in the tree, $h$ is the height of the tree, and $m$ is the length of `to_delete`.

---

## 3. Iterative Post-Order Traversal (Bottom-Up)

### Intuition

Another natural way to prune a tree is bottom-up: clean up a node's left and right subtrees first, and only then decide what to do with the node itself. Once both children have been processed, if a child is in `deleted`, we set that child pointer to `null`. Then, if the current node itself is in `deleted`, any non-null children remaining are guaranteed to be surviving, fully pruned roots that can be added directly to `forest`.

To run this bottom-up pass iteratively without risking stack overflow on skewed trees, we collect all nodes in top-down order into an array `order` and iterate through `order` in reverse. After the loop finishes, we add the original `root` if it was not deleted.

### Algorithm

1. If `root` is `null`, return an empty list.
2. Put all values from `to_delete` into a hash set `deleted`.
3. Traverse top-down into an array `order` containing every node in the tree (every parent appears before its children).
4. Initialize `forest = []`. Iterate `node` through `order` in reverse:
   - If `node.left` is not `null` and `node.left.val` is in `deleted`, set `node.left = null`.
   - If `node.right` is not `null` and `node.right.val` is in `deleted`, set `node.right = null`.
   - If `node.val` is in `deleted`:
     - If `node.left` is not `null`, add `node.left` to `forest`.
     - If `node.right` is not `null`, add `node.right` to `forest`.
5. If `root.val` is not in `deleted`, add `root` to `forest`.
6. Return `forest`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def delNodes(self, root: Optional[TreeNode], to_delete: List[int]) -> List[TreeNode]:
        if not root:
            return []

        deleted = set(to_delete)
        order = [root]
        i = 0
        while i < len(order):
            node = order[i]
            if node.left:
                order.append(node.left)
            if node.right:
                order.append(node.right)
            i += 1

        forest = []
        for node in reversed(order):
            if node.left and node.left.val in deleted:
                node.left = None
            if node.right and node.right.val in deleted:
                node.right = None

            if node.val in deleted:
                if node.left:
                    forest.append(node.left)
                if node.right:
                    forest.append(node.right)

        if root.val not in deleted:
            forest.append(root)

        return forest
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
    public List<TreeNode> delNodes(TreeNode root, int[] to_delete) {
        List<TreeNode> forest = new ArrayList<>();
        if (root == null) {
            return forest;
        }

        Set<Integer> deleted = new HashSet<>();
        for (int val : to_delete) {
            deleted.add(val);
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

        for (int i = order.size() - 1; i >= 0; i--) {
            TreeNode node = order.get(i);
            if (node.left != null && deleted.contains(node.left.val)) {
                node.left = null;
            }
            if (node.right != null && deleted.contains(node.right.val)) {
                node.right = null;
            }

            if (deleted.contains(node.val)) {
                if (node.left != null) {
                    forest.add(node.left);
                }
                if (node.right != null) {
                    forest.add(node.right);
                }
            }
        }

        if (!deleted.contains(root.val)) {
            forest.add(root);
        }

        return forest;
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
    vector<TreeNode*> delNodes(TreeNode* root, vector<int>& to_delete) {
        vector<TreeNode*> forest;
        if (!root) {
            return forest;
        }

        unordered_set<int> deleted(to_delete.begin(), to_delete.end());
        vector<TreeNode*> order = {root};
        for (int i = 0; i < (int)order.size(); i++) {
            TreeNode* node = order[i];
            if (node->left) {
                order.push_back(node->left);
            }
            if (node->right) {
                order.push_back(node->right);
            }
        }

        for (int i = (int)order.size() - 1; i >= 0; i--) {
            TreeNode* node = order[i];
            if (node->left && deleted.count(node->left->val)) {
                node->left = nullptr;
            }
            if (node->right && deleted.count(node->right->val)) {
                node->right = nullptr;
            }

            if (deleted.count(node->val)) {
                if (node->left) {
                    forest.push_back(node->left);
                }
                if (node->right) {
                    forest.push_back(node->right);
                }
            }
        }

        if (!deleted.count(root->val)) {
            forest.push_back(root);
        }

        return forest;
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
     * @param {number[]} to_delete
     * @return {TreeNode[]}
     */
    delNodes(root, to_delete) {
        if (!root) {
            return [];
        }

        const deleted = new Set(to_delete);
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

        const forest = [];
        for (let i = order.length - 1; i >= 0; i--) {
            const node = order[i];
            if (node.left && deleted.has(node.left.val)) {
                node.left = null;
            }
            if (node.right && deleted.has(node.right.val)) {
                node.right = null;
            }

            if (deleted.has(node.val)) {
                if (node.left) {
                    forest.push(node.left);
                }
                if (node.right) {
                    forest.push(node.right);
                }
            }
        }

        if (!deleted.has(root.val)) {
            forest.push(root);
        }

        return forest;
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
    public IList<TreeNode> DelNodes(TreeNode root, int[] to_delete) {
        List<TreeNode> forest = new List<TreeNode>();
        if (root == null) {
            return forest;
        }

        HashSet<int> deleted = new HashSet<int>(to_delete);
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

        for (int i = order.Count - 1; i >= 0; i--) {
            TreeNode node = order[i];
            if (node.left != null && deleted.Contains(node.left.val)) {
                node.left = null;
            }
            if (node.right != null && deleted.Contains(node.right.val)) {
                node.right = null;
            }

            if (deleted.Contains(node.val)) {
                if (node.left != null) {
                    forest.Add(node.left);
                }
                if (node.right != null) {
                    forest.Add(node.right);
                }
            }
        }

        if (!deleted.Contains(root.val)) {
            forest.Add(root);
        }

        return forest;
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
func delNodes(root *TreeNode, to_delete []int) []*TreeNode {
    if root == nil {
        return []*TreeNode{}
    }

    deleted := make(map[int]bool, len(to_delete))
    for _, val := range to_delete {
        deleted[val] = true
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

    forest := []*TreeNode{}
    for i := len(order) - 1; i >= 0; i-- {
        node := order[i]
        if node.Left != nil && deleted[node.Left.Val] {
            node.Left = nil
        }
        if node.Right != nil && deleted[node.Right.Val] {
            node.Right = nil
        }

        if deleted[node.Val] {
            if node.Left != nil {
                forest = append(forest, node.Left)
            }
            if node.Right != nil {
                forest = append(forest, node.Right)
            }
        }
    }

    if !deleted[root.Val] {
        forest = append(forest, root)
    }

    return forest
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
    fun delNodes(root: TreeNode?, to_delete: IntArray): List<TreeNode> {
        val forest = ArrayList<TreeNode>()
        if (root == null) {
            return forest
        }

        val deleted = HashSet<Int>(to_delete.size)
        for (v in to_delete) {
            deleted.add(v)
        }

        val order = ArrayList<TreeNode>()
        order.add(root)
        var idx = 0
        while (idx < order.size) {
            val node = order[idx]
            node.left?.let { order.add(it) }
            node.right?.let { order.add(it) }
            idx++
        }

        for (i in order.size - 1 downTo 0) {
            val node = order[i]
            if (node.left != null && node.left!!.`val` in deleted) {
                node.left = null
            }
            if (node.right != null && node.right!!.`val` in deleted) {
                node.right = null
            }

            if (node.`val` in deleted) {
                node.left?.let { forest.add(it) }
                node.right?.let { forest.add(it) }
            }
        }

        if (root.`val` !in deleted) {
            forest.add(root)
        }

        return forest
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
    func delNodes(_ root: TreeNode?, _ to_delete: [Int]) -> [TreeNode?] {
        guard let root = root else {
            return []
        }

        let deleted = Set(to_delete)
        var order = [root]
        var i = 0
        while i < order.count {
            let node = order[i]
            if let left = node.left {
                order.append(left)
            }
            if let right = node.right {
                order.append(right)
            }
            i += 1
        }

        var forest = [TreeNode?]()
        for node in order.reversed() {
            if let left = node.left, deleted.contains(left.val) {
                node.left = nil
            }
            if let right = node.right, deleted.contains(right.val) {
                node.right = nil
            }

            if deleted.contains(node.val) {
                if let left = node.left {
                    forest.append(left)
                }
                if let right = node.right {
                    forest.append(right)
                }
            }
        }

        if !deleted.contains(root.val) {
            forest.append(root)
        }

        return forest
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
    pub fn del_nodes(
        root: Option<Rc<RefCell<TreeNode>>>,
        to_delete: Vec<i32>,
    ) -> Vec<Option<Rc<RefCell<TreeNode>>>> {
        let Some(root) = root else {
            return vec![];
        };

        let deleted: HashSet<i32> = to_delete.into_iter().collect();
        let root_ref = root.clone();
        let mut order = vec![root];
        let mut i = 0;
        while i < order.len() {
            let (left, right) = {
                let n = order[i].borrow();
                (n.left.clone(), n.right.clone())
            };
            if let Some(child) = left {
                order.push(child);
            }
            if let Some(child) = right {
                order.push(child);
            }
            i += 1;
        }

        let mut forest = Vec::new();
        for node in order.into_iter().rev() {
            let mut n = node.borrow_mut();
            let del_left = n.left.as_ref().map_or(false, |c| deleted.contains(&c.borrow().val));
            if del_left {
                n.left = None;
            }
            let del_right = n.right.as_ref().map_or(false, |c| deleted.contains(&c.borrow().val));
            if del_right {
                n.right = None;
            }

            if deleted.contains(&n.val) {
                if let Some(left) = n.left.take() {
                    forest.push(Some(left));
                }
                if let Some(right) = n.right.take() {
                    forest.push(Some(right));
                }
            }
        }

        if !deleted.contains(&root_ref.borrow().val) {
            forest.push(Some(root_ref));
        }

        forest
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
     * @param {number[]} to_delete
     * @return {TreeNode[]}
     */
    delNodes(root: TreeNode | null, to_delete: number[]): TreeNode[] {
        if (!root) {
            return [];
        }

        const deleted = new Set<number>(to_delete);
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

        const forest: TreeNode[] = [];
        for (let i = order.length - 1; i >= 0; i--) {
            const node = order[i];
            if (node.left && deleted.has(node.left.val)) {
                node.left = null;
            }
            if (node.right && deleted.has(node.right.val)) {
                node.right = null;
            }

            if (deleted.has(node.val)) {
                if (node.left) {
                    forest.push(node.left);
                }
                if (node.right) {
                    forest.push(node.right);
                }
            }
        }

        if (!deleted.has(root.val)) {
            forest.push(root);
        }

        return forest;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(n + m)$

> Where $n$ is the number of nodes in the tree and $m$ is the length of `to_delete`.

---

## Common Pitfalls

### Severing a Deleted Child Before Pushing It to the Queue or Stack

When deleting a node whose parent survives, setting `node.left = null` before enqueueing or pushing `node.left` drops the entire subtree underneath the deleted child. Always push the child for traversal first, then null out the parent's pointer.

### Promoting a Deleted Child as a New Root

When two consecutive nodes along a path are both in `to_delete`, the child of the upper deleted node must not be added to `forest`. Always verify that a promoted child is not itself in `deleted` (either by checking `!deleted.contains(child.val)` or by nulling out deleted children first in a bottom-up pass).

### Hitting Recursion Limits or Forgetting Empty Trees

A single-branch tree of `1000` nodes can exceed Python's default recursion limit of `1000`, so iterative traversals are safer than recursion. Additionally, `root` may be `null`, so always return an empty list immediately when `root` is `null`.
