## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Tree Traversal** - Preorder DFS and level-order BFS on binary trees
- **Queue and Stack Data Structures** - Using explicit stacks and queues to avoid recursion depth limits
- **Node Reference Equality** - Comparing tree node identities and returning existing tree node references

---

## 1. Iterative Preorder DFS

### Intuition

In a standard left-to-right preorder traversal (visit node, then left subtree, then right subtree), all nodes at any fixed depth $d$ are visited strictly from left to right. For any two nodes $a$ and $b$ at the same depth with $a$ to the left of $b$, $a$ lies in the left subtree of their lowest common ancestor while $b$ lies in its right subtree, so preorder always visits $a$ before $b$.

Therefore, once we encounter the target node `u` and record its depth `targetDepth`, the very next node visited at depth `targetDepth` must be the nearest node to the right of `u`. We also never need to descend past `targetDepth` after finding `u`. Using an explicit stack avoids call-stack overflow on skewed trees with up to $10^5$ nodes.

### Algorithm

1. If `root` is `null`, return `null`.
2. Initialize an explicit stack with `(root, 0)` and set `targetDepth = -1`.
3. While the stack is not empty, pop `(node, depth)`:
   - If `node` is `u`, set `targetDepth = depth` and continue (skipping `u`'s children).
   - Else if `depth == targetDepth`, return `node`.
   - If `targetDepth == -1` or `depth < targetDepth`, push `(node.right, depth + 1)` and then `(node.left, depth + 1)` for non-null children (so the left child is popped first).
4. If the stack empties without finding another node at `targetDepth`, return `null`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def findNearestRightNode(self, root: TreeNode, u: TreeNode) -> Optional[TreeNode]:
        if not root:
            return None

        stack = [(root, 0)]
        target_depth = -1

        while stack:
            node, depth = stack.pop()
            if node is u:
                target_depth = depth
                continue
            if depth == target_depth:
                return node

            if target_depth == -1 or depth < target_depth:
                if node.right:
                    stack.append((node.right, depth + 1))
                if node.left:
                    stack.append((node.left, depth + 1))

        return None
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
    public TreeNode findNearestRightNode(TreeNode root, TreeNode u) {
        if (root == null) {
            return null;
        }

        Deque<TreeNode> nodes = new ArrayDeque<>();
        Deque<Integer> depths = new ArrayDeque<>();
        nodes.push(root);
        depths.push(0);
        int targetDepth = -1;

        while (!nodes.isEmpty()) {
            TreeNode node = nodes.pop();
            int depth = depths.pop();

            if (node == u) {
                targetDepth = depth;
                continue;
            }
            if (depth == targetDepth) {
                return node;
            }

            if (targetDepth == -1 || depth < targetDepth) {
                if (node.right != null) {
                    nodes.push(node.right);
                    depths.push(depth + 1);
                }
                if (node.left != null) {
                    nodes.push(node.left);
                    depths.push(depth + 1);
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
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* findNearestRightNode(TreeNode* root, TreeNode* u) {
        if (!root) {
            return nullptr;
        }

        vector<pair<TreeNode*, int>> stack{{root, 0}};
        int targetDepth = -1;

        while (!stack.empty()) {
            auto [node, depth] = stack.back();
            stack.pop_back();

            if (node == u) {
                targetDepth = depth;
                continue;
            }
            if (depth == targetDepth) {
                return node;
            }

            if (targetDepth == -1 || depth < targetDepth) {
                if (node->right) {
                    stack.push_back({node->right, depth + 1});
                }
                if (node->left) {
                    stack.push_back({node->left, depth + 1});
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
     * @param {TreeNode} u
     * @return {TreeNode}
     */
    findNearestRightNode(root, u) {
        if (!root) {
            return null;
        }

        const stack = [[root, 0]];
        let targetDepth = -1;

        while (stack.length > 0) {
            const [node, depth] = stack.pop();
            if (node === u) {
                targetDepth = depth;
                continue;
            }
            if (depth === targetDepth) {
                return node;
            }

            if (targetDepth === -1 || depth < targetDepth) {
                if (node.right) {
                    stack.push([node.right, depth + 1]);
                }
                if (node.left) {
                    stack.push([node.left, depth + 1]);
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
 *     public TreeNode(int val = 0, TreeNode left = null, TreeNode right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
public class Solution {
    public TreeNode FindNearestRightNode(TreeNode root, TreeNode u) {
        if (root == null) {
            return null;
        }

        var stack = new Stack<(TreeNode node, int depth)>();
        stack.Push((root, 0));
        int targetDepth = -1;

        while (stack.Count > 0) {
            var (node, depth) = stack.Pop();
            if (object.ReferenceEquals(node, u)) {
                targetDepth = depth;
                continue;
            }
            if (depth == targetDepth) {
                return node;
            }

            if (targetDepth == -1 || depth < targetDepth) {
                if (node.right != null) {
                    stack.Push((node.right, depth + 1));
                }
                if (node.left != null) {
                    stack.Push((node.left, depth + 1));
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
 *     Val   int
 *     Left  *TreeNode
 *     Right *TreeNode
 * }
 */
func findNearestRightNode(root *TreeNode, u *TreeNode) *TreeNode {
    if root == nil {
        return nil
    }

    type frame struct {
        node  *TreeNode
        depth int
    }

    stack := []frame{{root, 0}}
    targetDepth := -1

    for len(stack) > 0 {
        top := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        node, depth := top.node, top.depth

        if node == u {
            targetDepth = depth
            continue
        }
        if depth == targetDepth {
            return node
        }

        if targetDepth == -1 || depth < targetDepth {
            if node.Right != nil {
                stack = append(stack, frame{node.Right, depth + 1})
            }
            if node.Left != nil {
                stack = append(stack, frame{node.Left, depth + 1})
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
    fun findNearestRightNode(root: TreeNode?, u: TreeNode): TreeNode? {
        if (root == null) {
            return null
        }

        val stack = ArrayDeque<Pair<TreeNode, Int>>()
        stack.addLast(Pair(root, 0))
        var targetDepth = -1

        while (stack.isNotEmpty()) {
            val (node, depth) = stack.removeLast()
            if (node === u) {
                targetDepth = depth
                continue
            }
            if (depth == targetDepth) {
                return node
            }

            if (targetDepth == -1 || depth < targetDepth) {
                node.right?.let { stack.addLast(Pair(it, depth + 1)) }
                node.left?.let { stack.addLast(Pair(it, depth + 1)) }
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
    func findNearestRightNode(_ root: TreeNode?, _ u: TreeNode?) -> TreeNode? {
        guard let root = root else {
            return nil
        }

        var stack: [(TreeNode, Int)] = [(root, 0)]
        var targetDepth = -1

        while let (node, depth) = stack.popLast() {
            if node === u {
                targetDepth = depth
                continue
            }
            if depth == targetDepth {
                return node
            }

            if targetDepth == -1 || depth < targetDepth {
                if let right = node.right {
                    stack.append((right, depth + 1))
                }
                if let left = node.left {
                    stack.append((left, depth + 1))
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
    pub fn find_nearest_right_node(
        root: Option<Rc<RefCell<TreeNode>>>,
        u: Option<Rc<RefCell<TreeNode>>>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let root = root?;
        let target = u?;
        let mut stack = vec![(root, 0i32)];
        let mut target_depth = -1i32;

        while let Some((node, depth)) = stack.pop() {
            if Rc::ptr_eq(&node, &target) {
                target_depth = depth;
                continue;
            }
            if depth == target_depth {
                return Some(node);
            }

            if target_depth == -1 || depth < target_depth {
                let n = node.borrow();
                if let Some(right) = &n.right {
                    stack.push((right.clone(), depth + 1));
                }
                if let Some(left) = &n.left {
                    stack.push((left.clone(), depth + 1));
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
 * class TreeNode {
 *     val: number;
 *     left: TreeNode | null;
 *     right: TreeNode | null;
 *     constructor(val = 0, left: TreeNode | null = null, right: TreeNode | null = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    /**
     * @param {TreeNode | null} root
     * @param {TreeNode} u
     * @return {TreeNode | null}
     */
    findNearestRightNode(root: TreeNode | null, u: TreeNode): TreeNode | null {
        if (!root) {
            return null;
        }

        const stack: [TreeNode, number][] = [[root, 0]];
        let targetDepth = -1;

        while (stack.length > 0) {
            const [node, depth] = stack.pop()!;
            if (node === u) {
                targetDepth = depth;
                continue;
            }
            if (depth === targetDepth) {
                return node;
            }

            if (targetDepth === -1 || depth < targetDepth) {
                if (node.right) {
                    stack.push([node.right, depth + 1]);
                }
                if (node.left) {
                    stack.push([node.left, depth + 1]);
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

> Where $n$ is the number of nodes in the tree and $h$ is the height of the tree ($O(\log n)$ for a balanced tree, $O(n)$ in the worst case for a skewed tree).

---

## 2. Breadth-First Search (BFS)

### Intuition

Level-order traversal (BFS) visits nodes depth by depth from left to right, which directly matches the problem statement. While processing a single level of known width, the nodes of that level sit consecutively at the front of the queue.

The moment we dequeue `u`, the answer is immediately known: if there is still another node left in the current level, that next node at the front of the queue is the nearest right node; otherwise `u` is the last node on its level and we return `null`. Unlike DFS, BFS never explores any level deeper than `u` or any nodes further to the right of `u`'s neighbor.

### Algorithm

1. If `root` is `null`, return `null`.
2. Initialize a queue containing `root`.
3. While the queue is not empty:
   - Record the number of nodes `width` on the current level.
   - Loop `i` from `0` to `width - 1`:
     - Dequeue `node`.
     - If `node` is `u`, return the next element in the queue if `i + 1 < width`, otherwise return `null`.
     - Enqueue `node.left` and `node.right` if they are non-null.
4. Return `null`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def findNearestRightNode(self, root: TreeNode, u: TreeNode) -> Optional[TreeNode]:
        if not root:
            return None

        queue = deque([root])
        while queue:
            width = len(queue)
            for i in range(width):
                node = queue.popleft()
                if node is u:
                    return queue[0] if i + 1 < width else None
                if node.left:
                    queue.append(node.left)
                if node.right:
                    queue.append(node.right)

        return None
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
    public TreeNode findNearestRightNode(TreeNode root, TreeNode u) {
        if (root == null) {
            return null;
        }

        Queue<TreeNode> queue = new ArrayDeque<>();
        queue.offer(root);

        while (!queue.isEmpty()) {
            int width = queue.size();
            for (int i = 0; i < width; i++) {
                TreeNode node = queue.poll();
                if (node == u) {
                    return i + 1 < width ? queue.peek() : null;
                }
                if (node.left != null) {
                    queue.offer(node.left);
                }
                if (node.right != null) {
                    queue.offer(node.right);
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
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* findNearestRightNode(TreeNode* root, TreeNode* u) {
        if (!root) {
            return nullptr;
        }

        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            int width = q.size();
            for (int i = 0; i < width; i++) {
                TreeNode* node = q.front();
                q.pop();
                if (node == u) {
                    return i + 1 < width ? q.front() : nullptr;
                }
                if (node->left) {
                    q.push(node->left);
                }
                if (node->right) {
                    q.push(node->right);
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
     * @param {TreeNode} u
     * @return {TreeNode}
     */
    findNearestRightNode(root, u) {
        if (!root) {
            return null;
        }

        let level = [root];
        while (level.length > 0) {
            const nextLevel = [];
            for (let i = 0; i < level.length; i++) {
                const node = level[i];
                if (node === u) {
                    return i + 1 < level.length ? level[i + 1] : null;
                }
                if (node.left) {
                    nextLevel.push(node.left);
                }
                if (node.right) {
                    nextLevel.push(node.right);
                }
            }
            level = nextLevel;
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
 *     public TreeNode(int val = 0, TreeNode left = null, TreeNode right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
public class Solution {
    public TreeNode FindNearestRightNode(TreeNode root, TreeNode u) {
        if (root == null) {
            return null;
        }

        var queue = new Queue<TreeNode>();
        queue.Enqueue(root);

        while (queue.Count > 0) {
            int width = queue.Count;
            for (int i = 0; i < width; i++) {
                TreeNode node = queue.Dequeue();
                if (object.ReferenceEquals(node, u)) {
                    return i + 1 < width ? queue.Peek() : null;
                }
                if (node.left != null) {
                    queue.Enqueue(node.left);
                }
                if (node.right != null) {
                    queue.Enqueue(node.right);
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
 *     Val   int
 *     Left  *TreeNode
 *     Right *TreeNode
 * }
 */
func findNearestRightNode(root *TreeNode, u *TreeNode) *TreeNode {
    if root == nil {
        return nil
    }

    level := []*TreeNode{root}
    for len(level) > 0 {
        nextLevel := make([]*TreeNode, 0)
        for i, node := range level {
            if node == u {
                if i+1 < len(level) {
                    return level[i+1]
                }
                return nil
            }
            if node.Left != nil {
                nextLevel = append(nextLevel, node.Left)
            }
            if node.Right != nil {
                nextLevel = append(nextLevel, node.Right)
            }
        }
        level = nextLevel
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
    fun findNearestRightNode(root: TreeNode?, u: TreeNode): TreeNode? {
        if (root == null) {
            return null
        }

        val queue = ArrayDeque<TreeNode>()
        queue.addLast(root)

        while (queue.isNotEmpty()) {
            val width = queue.size
            for (i in 0 until width) {
                val node = queue.removeFirst()
                if (node === u) {
                    return if (i + 1 < width) queue.first() else null
                }
                node.left?.let { queue.addLast(it) }
                node.right?.let { queue.addLast(it) }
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
    func findNearestRightNode(_ root: TreeNode?, _ u: TreeNode?) -> TreeNode? {
        guard let root = root else {
            return nil
        }

        var level = [root]
        while !level.isEmpty {
            var nextLevel: [TreeNode] = []
            for i in 0..<level.count {
                let node = level[i]
                if node === u {
                    return i + 1 < level.count ? level[i + 1] : nil
                }
                if let left = node.left {
                    nextLevel.append(left)
                }
                if let right = node.right {
                    nextLevel.append(right)
                }
            }
            level = nextLevel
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
    pub fn find_nearest_right_node(
        root: Option<Rc<RefCell<TreeNode>>>,
        u: Option<Rc<RefCell<TreeNode>>>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let root = root?;
        let target = u?;
        let mut queue = VecDeque::new();
        queue.push_back(root);

        while !queue.is_empty() {
            let width = queue.len();
            for i in 0..width {
                let node = queue.pop_front().unwrap();
                if Rc::ptr_eq(&node, &target) {
                    return if i + 1 < width {
                        queue.front().cloned()
                    } else {
                        None
                    };
                }
                let n = node.borrow();
                if let Some(left) = &n.left {
                    queue.push_back(left.clone());
                }
                if let Some(right) = &n.right {
                    queue.push_back(right.clone());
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
 * class TreeNode {
 *     val: number;
 *     left: TreeNode | null;
 *     right: TreeNode | null;
 *     constructor(val = 0, left: TreeNode | null = null, right: TreeNode | null = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
class Solution {
    /**
     * @param {TreeNode | null} root
     * @param {TreeNode} u
     * @return {TreeNode | null}
     */
    findNearestRightNode(root: TreeNode | null, u: TreeNode): TreeNode | null {
        if (!root) {
            return null;
        }

        let level: TreeNode[] = [root];
        while (level.length > 0) {
            const nextLevel: TreeNode[] = [];
            for (let i = 0; i < level.length; i++) {
                const node = level[i];
                if (node === u) {
                    return i + 1 < level.length ? level[i + 1] : null;
                }
                if (node.left) {
                    nextLevel.push(node.left);
                }
                if (node.right) {
                    nextLevel.push(node.right);
                }
            }
            level = nextLevel;
        }

        return null;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(w)$

> Where $n$ is the number of nodes in the tree and $w$ is the maximum width of any level in the tree ($O(n)$ in the worst case for a complete binary tree, and $O(1)$ for a skewed tree).

---

## Common Pitfalls

### Forgetting Level Boundaries in BFS

If you simply dequeue `u` and return the next node in the queue without tracking the current level's width, you will erroneously return the leftmost node of the *next* level whenever `u` is the rightmost node on its own level. Always capture `width = queue.size` before processing each level and return `null` when `i == width - 1`.

### Using Recursive DFS on Deep Trees

With up to $10^5$ nodes, a single-chain skewed tree has depth $10^5$, which triggers a stack overflow or recursion error in most languages. Using iterative BFS or an explicit stack for DFS avoids call-stack exhaustion completely.

### Returning a New Node Instead of the Original Reference

The problem requires returning the existing `TreeNode` reference from the input tree, not allocating `new TreeNode(val)` with the same value. Always return the reference retrieved from the queue or stack directly.
