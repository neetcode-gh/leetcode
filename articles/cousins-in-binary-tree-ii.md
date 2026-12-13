## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Trees** - Navigating parent-child relationships and updating node values in place
- **Breadth-First Search (BFS)** - Computing per-level sums across a tree
- **Depth-First Search (DFS)** - Traversing a tree while tracking node depth

---

## 1. Two-Pass BFS

### Intuition

Two nodes are cousins if they are at the same depth and have different parents. That means for any node at depth `d`, the sum of its cousins' original values is simply the total sum of all nodes at depth `d` minus the sum of itself and its sibling (the children of its parent).

Because we can compute a child's new value from its parent, we can split the work into two BFS passes. The first pass computes `levelSums[d]` for every depth `d`. The second pass sets `root.val = 0` and updates every node's children to `levelSums[depth + 1] - siblingSum`, using the children's original values before overwriting them.

### Algorithm

1. If `root` is `null`, return `null`.
2. **Pass 1 (Level Sums):** Run BFS from `root`, summing the node values at each depth and appending each sum to `levelSums`.
3. **Pass 2 (Replace Values):**
   - Set `root.val = 0` and start a second BFS from `root` with `depth = 0`.
   - For each node at the current `depth`:
     - Compute `siblingSum = (node.left ? node.left.val : 0) + (node.right ? node.right.val : 0)`.
     - If `node.left` exists, set `node.left.val = levelSums[depth + 1] - siblingSum` and enqueue `node.left`.
     - If `node.right` exists, set `node.right.val = levelSums[depth + 1] - siblingSum` and enqueue `node.right`.
   - Increment `depth` after each level.
4. Return `root`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def replaceValueInTree(self, root: Optional[TreeNode]) -> Optional[TreeNode]:
        if not root:
            return None

        level_sums = []
        q = deque([root])
        while q:
            level_sum = 0
            for _ in range(len(q)):
                node = q.popleft()
                level_sum += node.val
                if node.left:
                    q.append(node.left)
                if node.right:
                    q.append(node.right)
            level_sums.append(level_sum)

        root.val = 0
        q.append(root)
        depth = 0
        while q:
            for _ in range(len(q)):
                node = q.popleft()
                sibling_sum = (node.left.val if node.left else 0) + (
                    node.right.val if node.right else 0
                )
                if node.left:
                    node.left.val = level_sums[depth + 1] - sibling_sum
                    q.append(node.left)
                if node.right:
                    node.right.val = level_sums[depth + 1] - sibling_sum
                    q.append(node.right)
            depth += 1

        return root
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
    public TreeNode replaceValueInTree(TreeNode root) {
        if (root == null) {
            return null;
        }

        List<Integer> levelSums = new ArrayList<>();
        Queue<TreeNode> q = new ArrayDeque<>();
        q.offer(root);

        while (!q.isEmpty()) {
            int size = q.size();
            int levelSum = 0;
            for (int i = 0; i < size; i++) {
                TreeNode node = q.poll();
                levelSum += node.val;
                if (node.left != null) {
                    q.offer(node.left);
                }
                if (node.right != null) {
                    q.offer(node.right);
                }
            }
            levelSums.add(levelSum);
        }

        root.val = 0;
        q.offer(root);
        int depth = 0;

        while (!q.isEmpty()) {
            int size = q.size();
            for (int i = 0; i < size; i++) {
                TreeNode node = q.poll();
                int siblingSum = (node.left != null ? node.left.val : 0)
                        + (node.right != null ? node.right.val : 0);
                if (node.left != null) {
                    node.left.val = levelSums.get(depth + 1) - siblingSum;
                    q.offer(node.left);
                }
                if (node.right != null) {
                    node.right.val = levelSums.get(depth + 1) - siblingSum;
                    q.offer(node.right);
                }
            }
            depth++;
        }

        return root;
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
    TreeNode* replaceValueInTree(TreeNode* root) {
        if (!root) {
            return nullptr;
        }

        vector<int> levelSums;
        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            int size = q.size();
            int levelSum = 0;
            for (int i = 0; i < size; i++) {
                TreeNode* node = q.front();
                q.pop();
                levelSum += node->val;
                if (node->left) {
                    q.push(node->left);
                }
                if (node->right) {
                    q.push(node->right);
                }
            }
            levelSums.push_back(levelSum);
        }

        root->val = 0;
        q.push(root);
        int depth = 0;

        while (!q.empty()) {
            int size = q.size();
            for (int i = 0; i < size; i++) {
                TreeNode* node = q.front();
                q.pop();
                int siblingSum = (node->left ? node->left->val : 0) +
                                 (node->right ? node->right->val : 0);
                if (node->left) {
                    node->left->val = levelSums[depth + 1] - siblingSum;
                    q.push(node->left);
                }
                if (node->right) {
                    node->right->val = levelSums[depth + 1] - siblingSum;
                    q.push(node->right);
                }
            }
            depth++;
        }

        return root;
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
     * @return {TreeNode}
     */
    replaceValueInTree(root) {
        if (!root) {
            return null;
        }

        const levelSums = [];
        let level = [root];
        while (level.length > 0) {
            let levelSum = 0;
            const next = [];
            for (const node of level) {
                levelSum += node.val;
                if (node.left) {
                    next.push(node.left);
                }
                if (node.right) {
                    next.push(node.right);
                }
            }
            levelSums.push(levelSum);
            level = next;
        }

        root.val = 0;
        level = [root];
        let depth = 0;
        while (level.length > 0) {
            const next = [];
            for (const node of level) {
                const siblingSum =
                    (node.left ? node.left.val : 0) +
                    (node.right ? node.right.val : 0);
                if (node.left) {
                    node.left.val = levelSums[depth + 1] - siblingSum;
                    next.push(node.left);
                }
                if (node.right) {
                    node.right.val = levelSums[depth + 1] - siblingSum;
                    next.push(node.right);
                }
            }
            level = next;
            depth++;
        }

        return root;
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
    public TreeNode ReplaceValueInTree(TreeNode root) {
        if (root == null) {
            return null;
        }

        List<int> levelSums = new List<int>();
        Queue<TreeNode> q = new Queue<TreeNode>();
        q.Enqueue(root);

        while (q.Count > 0) {
            int size = q.Count;
            int levelSum = 0;
            for (int i = 0; i < size; i++) {
                TreeNode node = q.Dequeue();
                levelSum += node.val;
                if (node.left != null) {
                    q.Enqueue(node.left);
                }
                if (node.right != null) {
                    q.Enqueue(node.right);
                }
            }
            levelSums.Add(levelSum);
        }

        root.val = 0;
        q.Enqueue(root);
        int depth = 0;

        while (q.Count > 0) {
            int size = q.Count;
            for (int i = 0; i < size; i++) {
                TreeNode node = q.Dequeue();
                int siblingSum = (node.left != null ? node.left.val : 0) +
                                 (node.right != null ? node.right.val : 0);
                if (node.left != null) {
                    node.left.val = levelSums[depth + 1] - siblingSum;
                    q.Enqueue(node.left);
                }
                if (node.right != null) {
                    node.right.val = levelSums[depth + 1] - siblingSum;
                    q.Enqueue(node.right);
                }
            }
            depth++;
        }

        return root;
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
func replaceValueInTree(root *TreeNode) *TreeNode {
    if root == nil {
        return nil
    }

    levelSums := []int{}
    level := []*TreeNode{root}
    for len(level) > 0 {
        levelSum := 0
        next := []*TreeNode{}
        for _, node := range level {
            levelSum += node.Val
            if node.Left != nil {
                next = append(next, node.Left)
            }
            if node.Right != nil {
                next = append(next, node.Right)
            }
        }
        levelSums = append(levelSums, levelSum)
        level = next
    }

    root.Val = 0
    level = []*TreeNode{root}
    depth := 0
    for len(level) > 0 {
        next := []*TreeNode{}
        for _, node := range level {
            siblingSum := 0
            if node.Left != nil {
                siblingSum += node.Left.Val
            }
            if node.Right != nil {
                siblingSum += node.Right.Val
            }
            if node.Left != nil {
                node.Left.Val = levelSums[depth+1] - siblingSum
                next = append(next, node.Left)
            }
            if node.Right != nil {
                node.Right.Val = levelSums[depth+1] - siblingSum
                next = append(next, node.Right)
            }
        }
        level = next
        depth++
    }

    return root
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
    fun replaceValueInTree(root: TreeNode?): TreeNode? {
        if (root == null) {
            return null
        }

        val levelSums = mutableListOf<Int>()
        var level = listOf(root)
        while (level.isNotEmpty()) {
            var levelSum = 0
            val next = mutableListOf<TreeNode>()
            for (node in level) {
                levelSum += node.`val`
                node.left?.let { next.add(it) }
                node.right?.let { next.add(it) }
            }
            levelSums.add(levelSum)
            level = next
        }

        root.`val` = 0
        level = listOf(root)
        var depth = 0
        while (level.isNotEmpty()) {
            val next = mutableListOf<TreeNode>()
            for (node in level) {
                val siblingSum = (node.left?.`val` ?: 0) + (node.right?.`val` ?: 0)
                node.left?.let {
                    it.`val` = levelSums[depth + 1] - siblingSum
                    next.add(it)
                }
                node.right?.let {
                    it.`val` = levelSums[depth + 1] - siblingSum
                    next.add(it)
                }
            }
            level = next
            depth++
        }

        return root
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
    func replaceValueInTree(_ root: TreeNode?) -> TreeNode? {
        guard let root = root else {
            return nil
        }

        var levelSums = [Int]()
        var level = [root]
        while !level.isEmpty {
            var levelSum = 0
            var next = [TreeNode]()
            for node in level {
                levelSum += node.val
                if let left = node.left {
                    next.append(left)
                }
                if let right = node.right {
                    next.append(right)
                }
            }
            levelSums.append(levelSum)
            level = next
        }

        root.val = 0
        level = [root]
        var depth = 0
        while !level.isEmpty {
            var next = [TreeNode]()
            for node in level {
                let siblingSum = (node.left?.val ?? 0) + (node.right?.val ?? 0)
                if let left = node.left {
                    left.val = levelSums[depth + 1] - siblingSum
                    next.append(left)
                }
                if let right = node.right {
                    right.val = levelSums[depth + 1] - siblingSum
                    next.append(right)
                }
            }
            level = next
            depth += 1
        }

        return root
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
use std::cell::RefCell;
use std::rc::Rc;

impl Solution {
    pub fn replace_value_in_tree(
        root: Option<Rc<RefCell<TreeNode>>>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let Some(root_rc) = root.clone() else {
            return None;
        };

        let mut level_sums = Vec::new();
        let mut level = vec![root_rc.clone()];
        while !level.is_empty() {
            let mut level_sum = 0;
            let mut next = Vec::new();
            for node in level {
                let n = node.borrow();
                level_sum += n.val;
                if let Some(left) = n.left.clone() {
                    next.push(left);
                }
                if let Some(right) = n.right.clone() {
                    next.push(right);
                }
            }
            level_sums.push(level_sum);
            level = next;
        }

        root_rc.borrow_mut().val = 0;
        level = vec![root_rc];
        let mut depth = 0;
        while !level.is_empty() {
            let mut next = Vec::new();
            for node in level {
                let n = node.borrow();
                let mut sibling_sum = 0;
                if let Some(ref left) = n.left {
                    sibling_sum += left.borrow().val;
                }
                if let Some(ref right) = n.right {
                    sibling_sum += right.borrow().val;
                }
                if let Some(left) = n.left.clone() {
                    left.borrow_mut().val = level_sums[depth + 1] - sibling_sum;
                    next.push(left);
                }
                if let Some(right) = n.right.clone() {
                    right.borrow_mut().val = level_sums[depth + 1] - sibling_sum;
                    next.push(right);
                }
            }
            level = next;
            depth += 1;
        }

        root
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
     * @return {TreeNode}
     */
    replaceValueInTree(root: TreeNode | null): TreeNode {
        if (!root) {
            return root;
        }

        const levelSums: number[] = [];
        let level: TreeNode[] = [root];
        while (level.length > 0) {
            let levelSum = 0;
            const next: TreeNode[] = [];
            for (const node of level) {
                levelSum += node.val;
                if (node.left) {
                    next.push(node.left);
                }
                if (node.right) {
                    next.push(node.right);
                }
            }
            levelSums.push(levelSum);
            level = next;
        }

        root.val = 0;
        level = [root];
        let depth = 0;
        while (level.length > 0) {
            const next: TreeNode[] = [];
            for (const node of level) {
                const siblingSum =
                    (node.left ? node.left.val : 0) +
                    (node.right ? node.right.val : 0);
                if (node.left) {
                    node.left.val = levelSums[depth + 1] - siblingSum;
                    next.push(node.left);
                }
                if (node.right) {
                    node.right.val = levelSums[depth + 1] - siblingSum;
                    next.push(node.right);
                }
            }
            level = next;
            depth++;
        }

        return root;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the binary tree. The BFS queue holds up to $O(w)$ nodes and `levelSums` stores $O(h)$ entries.

---

## 2. Two-Pass Iterative DFS

### Intuition

Instead of storing an entire level in a queue (which uses up to $O(n)$ memory on wide, balanced trees), we can perform both passes with an explicit-stack depth-first search. Because a stack only tracks nodes along the current root-to-leaf path, both the stack and `levelSums` use $O(h)$ space—only $O(\log n)$ for balanced trees—while remaining completely safe from recursion stack overflow on skewed trees of up to $10^5$ nodes.

### Algorithm

1. If `root` is `null`, return `null`.
2. **Pass 1 (Compute Level Sums):**
   - Push `(root, 0)` onto a stack.
   - While the stack is non-empty, pop `(node, depth)`. If `depth == levelSums.length`, append `0` to `levelSums`. Add `node.val` to `levelSums[depth]` and push any non-null children with `depth + 1`.
3. **Pass 2 (Update Children):**
   - Set `root.val = 0` and push `(root, 0)` onto the stack.
   - While the stack is non-empty, pop `(node, depth)`. Compute `siblingSum` of `node`'s children.
   - Update each non-null child's `val` to `levelSums[depth + 1] - siblingSum` and push `(child, depth + 1)` onto the stack.
4. Return `root`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def replaceValueInTree(self, root: Optional[TreeNode]) -> Optional[TreeNode]:
        if not root:
            return None

        level_sums = []
        stack = [(root, 0)]
        while stack:
            node, depth = stack.pop()
            if depth == len(level_sums):
                level_sums.append(0)
            level_sums[depth] += node.val
            if node.left:
                stack.append((node.left, depth + 1))
            if node.right:
                stack.append((node.right, depth + 1))

        root.val = 0
        stack = [(root, 0)]
        while stack:
            node, depth = stack.pop()
            sibling_sum = (node.left.val if node.left else 0) + (
                node.right.val if node.right else 0
            )
            if node.left:
                node.left.val = level_sums[depth + 1] - sibling_sum
                stack.append((node.left, depth + 1))
            if node.right:
                node.right.val = level_sums[depth + 1] - sibling_sum
                stack.append((node.right, depth + 1))

        return root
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
    public TreeNode replaceValueInTree(TreeNode root) {
        if (root == null) {
            return null;
        }

        List<Integer> levelSums = new ArrayList<>();
        Deque<TreeNode> nodes = new ArrayDeque<>();
        Deque<Integer> depths = new ArrayDeque<>();
        nodes.push(root);
        depths.push(0);

        while (!nodes.isEmpty()) {
            TreeNode node = nodes.pop();
            int depth = depths.pop();
            if (depth == levelSums.size()) {
                levelSums.add(0);
            }
            levelSums.set(depth, levelSums.get(depth) + node.val);
            if (node.left != null) {
                nodes.push(node.left);
                depths.push(depth + 1);
            }
            if (node.right != null) {
                nodes.push(node.right);
                depths.push(depth + 1);
            }
        }

        root.val = 0;
        nodes.push(root);
        depths.push(0);

        while (!nodes.isEmpty()) {
            TreeNode node = nodes.pop();
            int depth = depths.pop();
            int siblingSum = (node.left != null ? node.left.val : 0)
                    + (node.right != null ? node.right.val : 0);
            if (node.left != null) {
                node.left.val = levelSums.get(depth + 1) - siblingSum;
                nodes.push(node.left);
                depths.push(depth + 1);
            }
            if (node.right != null) {
                node.right.val = levelSums.get(depth + 1) - siblingSum;
                nodes.push(node.right);
                depths.push(depth + 1);
            }
        }

        return root;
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
    TreeNode* replaceValueInTree(TreeNode* root) {
        if (!root) {
            return nullptr;
        }

        vector<int> levelSums;
        vector<pair<TreeNode*, int>> st;
        st.push_back({root, 0});

        while (!st.empty()) {
            auto [node, depth] = st.back();
            st.pop_back();
            if (depth == (int)levelSums.size()) {
                levelSums.push_back(0);
            }
            levelSums[depth] += node->val;
            if (node->left) {
                st.push_back({node->left, depth + 1});
            }
            if (node->right) {
                st.push_back({node->right, depth + 1});
            }
        }

        root->val = 0;
        st.push_back({root, 0});

        while (!st.empty()) {
            auto [node, depth] = st.back();
            st.pop_back();
            int siblingSum = (node->left ? node->left->val : 0) +
                             (node->right ? node->right->val : 0);
            if (node->left) {
                node->left->val = levelSums[depth + 1] - siblingSum;
                st.push_back({node->left, depth + 1});
            }
            if (node->right) {
                node->right->val = levelSums[depth + 1] - siblingSum;
                st.push_back({node->right, depth + 1});
            }
        }

        return root;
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
     * @return {TreeNode}
     */
    replaceValueInTree(root) {
        if (!root) {
            return null;
        }

        const levelSums = [];
        const stack = [[root, 0]];
        while (stack.length > 0) {
            const [node, depth] = stack.pop();
            if (depth === levelSums.length) {
                levelSums.push(0);
            }
            levelSums[depth] += node.val;
            if (node.left) {
                stack.push([node.left, depth + 1]);
            }
            if (node.right) {
                stack.push([node.right, depth + 1]);
            }
        }

        root.val = 0;
        stack.push([root, 0]);
        while (stack.length > 0) {
            const [node, depth] = stack.pop();
            const siblingSum =
                (node.left ? node.left.val : 0) +
                (node.right ? node.right.val : 0);
            if (node.left) {
                node.left.val = levelSums[depth + 1] - siblingSum;
                stack.push([node.left, depth + 1]);
            }
            if (node.right) {
                node.right.val = levelSums[depth + 1] - siblingSum;
                stack.push([node.right, depth + 1]);
            }
        }

        return root;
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
    public TreeNode ReplaceValueInTree(TreeNode root) {
        if (root == null) {
            return null;
        }

        List<int> levelSums = new List<int>();
        Stack<(TreeNode node, int depth)> stack = new Stack<(TreeNode, int)>();
        stack.Push((root, 0));

        while (stack.Count > 0) {
            var (node, depth) = stack.Pop();
            if (depth == levelSums.Count) {
                levelSums.Add(0);
            }
            levelSums[depth] += node.val;
            if (node.left != null) {
                stack.Push((node.left, depth + 1));
            }
            if (node.right != null) {
                stack.Push((node.right, depth + 1));
            }
        }

        root.val = 0;
        stack.Push((root, 0));

        while (stack.Count > 0) {
            var (node, depth) = stack.Pop();
            int siblingSum = (node.left != null ? node.left.val : 0) +
                             (node.right != null ? node.right.val : 0);
            if (node.left != null) {
                node.left.val = levelSums[depth + 1] - siblingSum;
                stack.Push((node.left, depth + 1));
            }
            if (node.right != null) {
                node.right.val = levelSums[depth + 1] - siblingSum;
                stack.Push((node.right, depth + 1));
            }
        }

        return root;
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
func replaceValueInTree(root *TreeNode) *TreeNode {
    if root == nil {
        return nil
    }

    type frame struct {
        node  *TreeNode
        depth int
    }

    levelSums := []int{}
    stack := []frame{{root, 0}}

    for len(stack) > 0 {
        top := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        node, depth := top.node, top.depth
        if depth == len(levelSums) {
            levelSums = append(levelSums, 0)
        }
        levelSums[depth] += node.Val
        if node.Left != nil {
            stack = append(stack, frame{node.Left, depth + 1})
        }
        if node.Right != nil {
            stack = append(stack, frame{node.Right, depth + 1})
        }
    }

    root.Val = 0
    stack = append(stack, frame{root, 0})

    for len(stack) > 0 {
        top := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        node, depth := top.node, top.depth
        siblingSum := 0
        if node.Left != nil {
            siblingSum += node.Left.Val
        }
        if node.Right != nil {
            siblingSum += node.Right.Val
        }
        if node.Left != nil {
            node.Left.Val = levelSums[depth+1] - siblingSum
            stack = append(stack, frame{node.Left, depth + 1})
        }
        if node.Right != nil {
            node.Right.Val = levelSums[depth+1] - siblingSum
            stack = append(stack, frame{node.Right, depth + 1})
        }
    }

    return root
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
    fun replaceValueInTree(root: TreeNode?): TreeNode? {
        if (root == null) {
            return null
        }

        val levelSums = mutableListOf<Int>()
        val stack = ArrayDeque<Pair<TreeNode, Int>>()
        stack.addLast(Pair(root, 0))

        while (stack.isNotEmpty()) {
            val (node, depth) = stack.removeLast()
            if (depth == levelSums.size) {
                levelSums.add(0)
            }
            levelSums[depth] += node.`val`
            node.left?.let { stack.addLast(Pair(it, depth + 1)) }
            node.right?.let { stack.addLast(Pair(it, depth + 1)) }
        }

        root.`val` = 0
        stack.addLast(Pair(root, 0))

        while (stack.isNotEmpty()) {
            val (node, depth) = stack.removeLast()
            val siblingSum = (node.left?.`val` ?: 0) + (node.right?.`val` ?: 0)
            node.left?.let {
                it.`val` = levelSums[depth + 1] - siblingSum
                stack.addLast(Pair(it, depth + 1))
            }
            node.right?.let {
                it.`val` = levelSums[depth + 1] - siblingSum
                stack.addLast(Pair(it, depth + 1))
            }
        }

        return root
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
    func replaceValueInTree(_ root: TreeNode?) -> TreeNode? {
        guard let root = root else {
            return nil
        }

        var levelSums = [Int]()
        var stack: [(TreeNode, Int)] = [(root, 0)]

        while !stack.isEmpty {
            let (node, depth) = stack.removeLast()
            if depth == levelSums.count {
                levelSums.append(0)
            }
            levelSums[depth] += node.val
            if let left = node.left {
                stack.append((left, depth + 1))
            }
            if let right = node.right {
                stack.append((right, depth + 1))
            }
        }

        root.val = 0
        stack.append((root, 0))

        while !stack.isEmpty {
            let (node, depth) = stack.removeLast()
            let siblingSum = (node.left?.val ?? 0) + (node.right?.val ?? 0)
            if let left = node.left {
                left.val = levelSums[depth + 1] - siblingSum
                stack.append((left, depth + 1))
            }
            if let right = node.right {
                right.val = levelSums[depth + 1] - siblingSum
                stack.append((right, depth + 1))
            }
        }

        return root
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
use std::cell::RefCell;
use std::rc::Rc;

impl Solution {
    pub fn replace_value_in_tree(
        root: Option<Rc<RefCell<TreeNode>>>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let Some(root_rc) = root.clone() else {
            return None;
        };

        let mut level_sums = Vec::new();
        let mut stack = vec![(root_rc.clone(), 0usize)];

        while let Some((node, depth)) = stack.pop() {
            let n = node.borrow();
            if depth == level_sums.len() {
                level_sums.push(0);
            }
            level_sums[depth] += n.val;
            if let Some(left) = n.left.clone() {
                stack.push((left, depth + 1));
            }
            if let Some(right) = n.right.clone() {
                stack.push((right, depth + 1));
            }
        }

        root_rc.borrow_mut().val = 0;
        stack.push((root_rc, 0));

        while let Some((node, depth)) = stack.pop() {
            let n = node.borrow();
            let mut sibling_sum = 0;
            if let Some(ref left) = n.left {
                sibling_sum += left.borrow().val;
            }
            if let Some(ref right) = n.right {
                sibling_sum += right.borrow().val;
            }
            if let Some(left) = n.left.clone() {
                left.borrow_mut().val = level_sums[depth + 1] - sibling_sum;
                stack.push((left, depth + 1));
            }
            if let Some(right) = n.right.clone() {
                right.borrow_mut().val = level_sums[depth + 1] - sibling_sum;
                stack.push((right, depth + 1));
            }
        }

        root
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
     * @return {TreeNode}
     */
    replaceValueInTree(root: TreeNode | null): TreeNode {
        if (!root) {
            return root;
        }

        const levelSums: number[] = [];
        const stack: [TreeNode, number][] = [[root, 0]];
        while (stack.length > 0) {
            const [node, depth] = stack.pop()!;
            if (depth === levelSums.length) {
                levelSums.push(0);
            }
            levelSums[depth] += node.val;
            if (node.left) {
                stack.push([node.left, depth + 1]);
            }
            if (node.right) {
                stack.push([node.right, depth + 1]);
            }
        }

        root.val = 0;
        stack.push([root, 0]);
        while (stack.length > 0) {
            const [node, depth] = stack.pop()!;
            const siblingSum =
                (node.left ? node.left.val : 0) +
                (node.right ? node.right.val : 0);
            if (node.left) {
                node.left.val = levelSums[depth + 1] - siblingSum;
                stack.push([node.left, depth + 1]);
            }
            if (node.right) {
                node.right.val = levelSums[depth + 1] - siblingSum;
                stack.push([node.right, depth + 1]);
            }
        }

        return root;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(h)$

> Where $n$ is the number of nodes and $h$ is the height of the binary tree ($O(\log n)$ for a balanced tree, $O(n)$ in the worst case for a skewed tree).

---

## 3. One-Pass BFS (In-Place Sibling Sum)

### Intuition

We can eliminate both the second traversal and the `levelSums` array by storing each node's `siblingSum` temporarily inside the node itself when its parent enqueues it.

When we process a level, we already know `currLevelSum` (starting with `root.val` for level `0`). For every node popped at this level, its stored `node.val` is currently its `siblingSum`, so we immediately finalize its cousin sum as `node.val = currLevelSum - node.val`. Then we compute the `siblingSum` of its children, add it to `nextLevelSum`, temporarily write `siblingSum` into each child, and enqueue the children. When the next level is processed, `currLevelSum` equals `nextLevelSum`, and every child is finalized in one touch.

### Algorithm

1. If `root` is `null`, return `null`.
2. Initialize a BFS queue with `root` and `currLevelSum = root.val`.
3. While the queue is non-empty:
   - Set `nextLevelSum = 0` and loop over all nodes currently in the queue:
     - Dequeue `node` and finalize `node.val = currLevelSum - node.val`.
     - Compute `siblingSum = (node.left ? node.left.val : 0) + (node.right ? node.right.val : 0)`.
     - Add `siblingSum` to `nextLevelSum`.
     - If `node.left` exists, set `node.left.val = siblingSum` and enqueue `node.left`.
     - If `node.right` exists, set `node.right.val = siblingSum` and enqueue `node.right`.
   - Set `currLevelSum = nextLevelSum`.
4. Return `root`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def replaceValueInTree(self, root: Optional[TreeNode]) -> Optional[TreeNode]:
        if not root:
            return None

        q = deque([root])
        curr_level_sum = root.val

        while q:
            next_level_sum = 0
            for _ in range(len(q)):
                node = q.popleft()
                node.val = curr_level_sum - node.val

                sibling_sum = (node.left.val if node.left else 0) + (
                    node.right.val if node.right else 0
                )
                next_level_sum += sibling_sum

                if node.left:
                    node.left.val = sibling_sum
                    q.append(node.left)
                if node.right:
                    node.right.val = sibling_sum
                    q.append(node.right)

            curr_level_sum = next_level_sum

        return root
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
    public TreeNode replaceValueInTree(TreeNode root) {
        if (root == null) {
            return null;
        }

        Queue<TreeNode> q = new ArrayDeque<>();
        q.offer(root);
        int currLevelSum = root.val;

        while (!q.isEmpty()) {
            int size = q.size();
            int nextLevelSum = 0;

            for (int i = 0; i < size; i++) {
                TreeNode node = q.poll();
                node.val = currLevelSum - node.val;

                int siblingSum = (node.left != null ? node.left.val : 0)
                        + (node.right != null ? node.right.val : 0);
                nextLevelSum += siblingSum;

                if (node.left != null) {
                    node.left.val = siblingSum;
                    q.offer(node.left);
                }
                if (node.right != null) {
                    node.right.val = siblingSum;
                    q.offer(node.right);
                }
            }

            currLevelSum = nextLevelSum;
        }

        return root;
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
    TreeNode* replaceValueInTree(TreeNode* root) {
        if (!root) {
            return nullptr;
        }

        queue<TreeNode*> q;
        q.push(root);
        int currLevelSum = root->val;

        while (!q.empty()) {
            int size = q.size();
            int nextLevelSum = 0;

            for (int i = 0; i < size; i++) {
                TreeNode* node = q.front();
                q.pop();
                node->val = currLevelSum - node->val;

                int siblingSum = (node->left ? node->left->val : 0) +
                                 (node->right ? node->right->val : 0);
                nextLevelSum += siblingSum;

                if (node->left) {
                    node->left->val = siblingSum;
                    q.push(node->left);
                }
                if (node->right) {
                    node->right->val = siblingSum;
                    q.push(node->right);
                }
            }

            currLevelSum = nextLevelSum;
        }

        return root;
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
     * @return {TreeNode}
     */
    replaceValueInTree(root) {
        if (!root) {
            return null;
        }

        let level = [root];
        let currLevelSum = root.val;

        while (level.length > 0) {
            let nextLevelSum = 0;
            const next = [];

            for (const node of level) {
                node.val = currLevelSum - node.val;

                const siblingSum =
                    (node.left ? node.left.val : 0) +
                    (node.right ? node.right.val : 0);
                nextLevelSum += siblingSum;

                if (node.left) {
                    node.left.val = siblingSum;
                    next.push(node.left);
                }
                if (node.right) {
                    node.right.val = siblingSum;
                    next.push(node.right);
                }
            }

            currLevelSum = nextLevelSum;
            level = next;
        }

        return root;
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
    public TreeNode ReplaceValueInTree(TreeNode root) {
        if (root == null) {
            return null;
        }

        Queue<TreeNode> q = new Queue<TreeNode>();
        q.Enqueue(root);
        int currLevelSum = root.val;

        while (q.Count > 0) {
            int size = q.Count;
            int nextLevelSum = 0;

            for (int i = 0; i < size; i++) {
                TreeNode node = q.Dequeue();
                node.val = currLevelSum - node.val;

                int siblingSum = (node.left != null ? node.left.val : 0) +
                                 (node.right != null ? node.right.val : 0);
                nextLevelSum += siblingSum;

                if (node.left != null) {
                    node.left.val = siblingSum;
                    q.Enqueue(node.left);
                }
                if (node.right != null) {
                    node.right.val = siblingSum;
                    q.Enqueue(node.right);
                }
            }

            currLevelSum = nextLevelSum;
        }

        return root;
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
func replaceValueInTree(root *TreeNode) *TreeNode {
    if root == nil {
        return nil
    }

    level := []*TreeNode{root}
    currLevelSum := root.Val

    for len(level) > 0 {
        nextLevelSum := 0
        next := []*TreeNode{}

        for _, node := range level {
            node.Val = currLevelSum - node.Val

            siblingSum := 0
            if node.Left != nil {
                siblingSum += node.Left.Val
            }
            if node.Right != nil {
                siblingSum += node.Right.Val
            }
            nextLevelSum += siblingSum

            if node.Left != nil {
                node.Left.Val = siblingSum
                next = append(next, node.Left)
            }
            if node.Right != nil {
                node.Right.Val = siblingSum
                next = append(next, node.Right)
            }
        }

        currLevelSum = nextLevelSum
        level = next
    }

    return root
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
    fun replaceValueInTree(root: TreeNode?): TreeNode? {
        if (root == null) {
            return null
        }

        var level = listOf(root)
        var currLevelSum = root.`val`

        while (level.isNotEmpty()) {
            var nextLevelSum = 0
            val next = mutableListOf<TreeNode>()

            for (node in level) {
                node.`val` = currLevelSum - node.`val`

                val siblingSum = (node.left?.`val` ?: 0) + (node.right?.`val` ?: 0)
                nextLevelSum += siblingSum

                node.left?.let {
                    it.`val` = siblingSum
                    next.add(it)
                }
                node.right?.let {
                    it.`val` = siblingSum
                    next.add(it)
                }
            }

            currLevelSum = nextLevelSum
            level = next
        }

        return root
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
    func replaceValueInTree(_ root: TreeNode?) -> TreeNode? {
        guard let root = root else {
            return nil
        }

        var level = [root]
        var currLevelSum = root.val

        while !level.isEmpty {
            var nextLevelSum = 0
            var next = [TreeNode]()

            for node in level {
                node.val = currLevelSum - node.val

                let siblingSum = (node.left?.val ?? 0) + (node.right?.val ?? 0)
                nextLevelSum += siblingSum

                if let left = node.left {
                    left.val = siblingSum
                    next.append(left)
                }
                if let right = node.right {
                    right.val = siblingSum
                    next.append(right)
                }
            }

            currLevelSum = nextLevelSum
            level = next
        }

        return root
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
use std::cell::RefCell;
use std::rc::Rc;

impl Solution {
    pub fn replace_value_in_tree(
        root: Option<Rc<RefCell<TreeNode>>>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let Some(root_rc) = root.clone() else {
            return None;
        };

        let mut curr_level_sum = root_rc.borrow().val;
        let mut level = vec![root_rc];

        while !level.is_empty() {
            let mut next_level_sum = 0;
            let mut next = Vec::new();

            for node in level {
                let mut n = node.borrow_mut();
                n.val = curr_level_sum - n.val;

                let mut sibling_sum = 0;
                if let Some(ref left) = n.left {
                    sibling_sum += left.borrow().val;
                }
                if let Some(ref right) = n.right {
                    sibling_sum += right.borrow().val;
                }
                next_level_sum += sibling_sum;

                if let Some(left) = n.left.clone() {
                    left.borrow_mut().val = sibling_sum;
                    next.push(left);
                }
                if let Some(right) = n.right.clone() {
                    right.borrow_mut().val = sibling_sum;
                    next.push(right);
                }
            }

            curr_level_sum = next_level_sum;
            level = next;
        }

        root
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
     * @return {TreeNode}
     */
    replaceValueInTree(root: TreeNode | null): TreeNode {
        if (!root) {
            return root;
        }

        let level: TreeNode[] = [root];
        let currLevelSum = root.val;

        while (level.length > 0) {
            let nextLevelSum = 0;
            const next: TreeNode[] = [];

            for (const node of level) {
                node.val = currLevelSum - node.val;

                const siblingSum =
                    (node.left ? node.left.val : 0) +
                    (node.right ? node.right.val : 0);
                nextLevelSum += siblingSum;

                if (node.left) {
                    node.left.val = siblingSum;
                    next.push(node.left);
                }
                if (node.right) {
                    node.right.val = siblingSum;
                    next.push(node.right);
                }
            }

            currLevelSum = nextLevelSum;
            level = next;
        }

        return root;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(w)$

> Where $n$ is the number of nodes and $w$ is the maximum width of the binary tree (at most $O(n)$).

---

## Common Pitfalls

### Overwriting `node.left.val` Before Computing `siblingSum`

If you replace `node.left.val` before reading it for `node.right`, then `node.right` will subtract the already-modified value instead of its sibling's original value. Always compute `siblingSum` from both children's original values before mutating either child.

### Forgetting That a Node Is Not Its Own Cousin

Subtracting only the sibling's value leaves the node's own original value included in the result. Each child must subtract the combined `siblingSum` of both itself and its sibling from the level sum.

### Using Recursive DFS Without Considering Tree Depth

With up to $10^5$ nodes, a completely skewed tree has depth $10^5$, which can trigger a stack overflow in languages with modest recursion limits (such as Python's default limit of `1000`). Using iterative BFS or an explicit stack for DFS avoids stack overflow completely.
