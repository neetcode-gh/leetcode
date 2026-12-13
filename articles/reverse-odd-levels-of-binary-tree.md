## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Perfect Binary Trees** - Trees where every internal node has two children and all leaves share the same depth
- **Breadth-First Search (Level-Order Traversal)** - Visiting and processing all nodes at a given depth before moving to the next level
- **Depth-First Search (Symmetric Traversal)** - Recursively traversing mirror-image node pairs across the left and right subtrees

---

## 1. Breadth-First Search (Level-Order Traversal)

### Intuition

To reverse the node values at every odd-numbered level without changing parent-child links, the most direct approach is to collect all nodes at each level from left to right using Breadth-First Search (BFS).

Whenever the current `level` is odd (`level % 2 == 1`), we use two pointers starting at the two ends of the level's node list and swap their `.val` fields inward until the pointers meet. Then we advance to the next level by collecting the children of all nodes in left-to-right order.

### Algorithm

1. If `root` is null, return `root`.
2. Initialize `nodes = [root]` and `level = 0`.
3. While `nodes` is not empty:
    - If `level % 2 == 1`, run two pointers `i = 0` and `j = len(nodes) - 1`: while `i < j`, swap `nodes[i].val` and `nodes[j].val`, then increment `i` and decrement `j`.
    - Build `next` by appending `node.left` and `node.right` (when non-null) for each `node` in `nodes`.
    - Set `nodes = next` and increment `level`.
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
    def reverseOddLevels(self, root: Optional[TreeNode]) -> Optional[TreeNode]:
        if not root:
            return root

        nodes = [root]
        level = 0
        while nodes:
            if level % 2 == 1:
                l, r = 0, len(nodes) - 1
                while l < r:
                    nodes[l].val, nodes[r].val = nodes[r].val, nodes[l].val
                    l += 1
                    r -= 1

            nxt = []
            for node in nodes:
                if node.left:
                    nxt.append(node.left)
                if node.right:
                    nxt.append(node.right)
            nodes = nxt
            level += 1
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
class Solution {
    public TreeNode reverseOddLevels(TreeNode root) {
        if (root == null) {
            return null;
        }

        List<TreeNode> nodes = new ArrayList<>();
        nodes.add(root);
        int level = 0;

        while (!nodes.isEmpty()) {
            if (level % 2 == 1) {
                for (int l = 0, r = nodes.size() - 1; l < r; l++, r--) {
                    int tmp = nodes.get(l).val;
                    nodes.get(l).val = nodes.get(r).val;
                    nodes.get(r).val = tmp;
                }
            }

            List<TreeNode> next = new ArrayList<>();
            for (TreeNode node : nodes) {
                if (node.left != null) {
                    next.add(node.left);
                }
                if (node.right != null) {
                    next.add(node.right);
                }
            }
            nodes = next;
            level++;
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
    TreeNode* reverseOddLevels(TreeNode* root) {
        if (!root) {
            return nullptr;
        }

        vector<TreeNode*> nodes = {root};
        int level = 0;

        while (!nodes.empty()) {
            if (level % 2 == 1) {
                for (int l = 0, r = (int)nodes.size() - 1; l < r; l++, r--) {
                    swap(nodes[l]->val, nodes[r]->val);
                }
            }

            vector<TreeNode*> next;
            for (TreeNode* node : nodes) {
                if (node->left) {
                    next.push_back(node->left);
                }
                if (node->right) {
                    next.push_back(node->right);
                }
            }
            nodes = std::move(next);
            level++;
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
    reverseOddLevels(root) {
        if (!root) {
            return root;
        }

        let nodes = [root];
        let level = 0;

        while (nodes.length > 0) {
            if (level % 2 === 1) {
                for (let l = 0, r = nodes.length - 1; l < r; l++, r--) {
                    const tmp = nodes[l].val;
                    nodes[l].val = nodes[r].val;
                    nodes[r].val = tmp;
                }
            }

            const next = [];
            for (const node of nodes) {
                if (node.left) next.push(node.left);
                if (node.right) next.push(node.right);
            }
            nodes = next;
            level++;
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
    public TreeNode ReverseOddLevels(TreeNode root) {
        if (root == null) {
            return null;
        }

        var nodes = new List<TreeNode> { root };
        int level = 0;

        while (nodes.Count > 0) {
            if (level % 2 == 1) {
                for (int l = 0, r = nodes.Count - 1; l < r; l++, r--) {
                    int tmp = nodes[l].val;
                    nodes[l].val = nodes[r].val;
                    nodes[r].val = tmp;
                }
            }

            var next = new List<TreeNode>();
            foreach (TreeNode node in nodes) {
                if (node.left != null) {
                    next.Add(node.left);
                }
                if (node.right != null) {
                    next.Add(node.right);
                }
            }
            nodes = next;
            level++;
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
func reverseOddLevels(root *TreeNode) *TreeNode {
    if root == nil {
        return nil
    }

    nodes := []*TreeNode{root}
    level := 0

    for len(nodes) > 0 {
        if level%2 == 1 {
            for l, r := 0, len(nodes)-1; l < r; l, r = l+1, r-1 {
                nodes[l].Val, nodes[r].Val = nodes[r].Val, nodes[l].Val
            }
        }

        next := []*TreeNode{}
        for _, node := range nodes {
            if node.Left != nil {
                next = append(next, node.Left)
            }
            if node.Right != nil {
                next = append(next, node.Right)
            }
        }
        nodes = next
        level++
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
    fun reverseOddLevels(root: TreeNode?): TreeNode? {
        if (root == null) {
            return null
        }

        var nodes = listOf(root)
        var level = 0

        while (nodes.isNotEmpty()) {
            if (level % 2 == 1) {
                var l = 0
                var r = nodes.size - 1
                while (l < r) {
                    val tmp = nodes[l].`val`
                    nodes[l].`val` = nodes[r].`val`
                    nodes[r].`val` = tmp
                    l++
                    r--
                }
            }

            val next = mutableListOf<TreeNode>()
            for (node in nodes) {
                node.left?.let { next.add(it) }
                node.right?.let { next.add(it) }
            }
            nodes = next
            level++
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
    func reverseOddLevels(_ root: TreeNode?) -> TreeNode? {
        guard let root = root else {
            return nil
        }

        var nodes = [root]
        var level = 0

        while !nodes.isEmpty {
            if level % 2 == 1 {
                var l = 0
                var r = nodes.count - 1
                while l < r {
                    let tmp = nodes[l].val
                    nodes[l].val = nodes[r].val
                    nodes[r].val = tmp
                    l += 1
                    r -= 1
                }
            }

            var next = [TreeNode]()
            for node in nodes {
                if let left = node.left {
                    next.append(left)
                }
                if let right = node.right {
                    next.append(right)
                }
            }
            nodes = next
            level += 1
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
    pub fn reverse_odd_levels(
        root: Option<Rc<RefCell<TreeNode>>>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let Some(root_node) = root.clone() else {
            return None;
        };

        let mut nodes = vec![root_node];
        let mut level = 0;

        while !nodes.is_empty() {
            if level % 2 == 1 {
                let mut l = 0;
                let mut r = nodes.len() - 1;
                while l < r {
                    std::mem::swap(&mut nodes[l].borrow_mut().val, &mut nodes[r].borrow_mut().val);
                    l += 1;
                    r -= 1;
                }
            }

            let mut next = Vec::new();
            for node in nodes {
                let nb = node.borrow();
                if let Some(left) = nb.left.clone() {
                    next.push(left);
                }
                if let Some(right) = nb.right.clone() {
                    next.push(right);
                }
            }
            nodes = next;
            level += 1;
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
    reverseOddLevels(root: TreeNode | null): TreeNode {
        if (!root) {
            return root!;
        }

        let nodes: TreeNode[] = [root];
        let level = 0;

        while (nodes.length > 0) {
            if (level % 2 === 1) {
                for (let l = 0, r = nodes.length - 1; l < r; l++, r--) {
                    const tmp = nodes[l].val;
                    nodes[l].val = nodes[r].val;
                    nodes[r].val = tmp;
                }
            }

            const next: TreeNode[] = [];
            for (const node of nodes) {
                if (node.left) next.push(node.left);
                if (node.right) next.push(node.right);
            }
            nodes = next;
            level++;
        }
        return root;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the binary tree. The bottom level of a perfect binary tree holds $(n + 1) / 2$ nodes.

---

## 2. Depth-First Search (Symmetric Mirror Pairing)

### Intuition

BFS requires storing up to half of the tree in memory at the deepest level. Because the tree is guaranteed to be a **perfect** binary tree, every node on the left half of a level has a unique mirror counterpart on the right half of that same level.

If we start a Depth-First Search (DFS) with the mirror pair `(root.left, root.right)` at `level = 1`, then for any mirror pair `(left, right)`:
- Their outer children `(left.left, right.right)` are mirror counterparts on `level + 1`.
- Their inner children `(left.right, right.left)` are mirror counterparts on `level + 1`.

Whenever `level` is odd, we simply swap `left.val` and `right.val`. Because each pair is visited once and recursion depth equals the height of the perfect binary tree, space drops from $O(n)$ to $O(\log n)$.

### Algorithm

1. If `root` is null, return `root`.
2. Define a recursive helper `dfs(left, right, level)`:
    - If `left` is null or `right` is null, return.
    - If `level % 2 == 1`, swap `left.val` and `right.val`.
    - Call `dfs(left.left, right.right, level + 1)`.
    - Call `dfs(left.right, right.left, level + 1)`.
3. Invoke `dfs(root.left, root.right, 1)` and return `root`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def reverseOddLevels(self, root: Optional[TreeNode]) -> Optional[TreeNode]:
        if not root:
            return root

        def dfs(left: Optional[TreeNode], right: Optional[TreeNode], level: int) -> None:
            if not left or not right:
                return
            if level % 2 == 1:
                left.val, right.val = right.val, left.val
            dfs(left.left, right.right, level + 1)
            dfs(left.right, right.left, level + 1)

        dfs(root.left, root.right, 1)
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
class Solution {
    public TreeNode reverseOddLevels(TreeNode root) {
        if (root == null) {
            return null;
        }
        dfs(root.left, root.right, 1);
        return root;
    }

    private void dfs(TreeNode left, TreeNode right, int level) {
        if (left == null || right == null) {
            return;
        }
        if (level % 2 == 1) {
            int tmp = left.val;
            left.val = right.val;
            right.val = tmp;
        }
        dfs(left.left, right.right, level + 1);
        dfs(left.right, right.left, level + 1);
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
    TreeNode* reverseOddLevels(TreeNode* root) {
        if (!root) {
            return nullptr;
        }
        dfs(root->left, root->right, 1);
        return root;
    }

private:
    void dfs(TreeNode* left, TreeNode* right, int level) {
        if (!left || !right) {
            return;
        }
        if (level % 2 == 1) {
            swap(left->val, right->val);
        }
        dfs(left->left, right->right, level + 1);
        dfs(left->right, right->left, level + 1);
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
    reverseOddLevels(root) {
        if (!root) {
            return root;
        }

        const dfs = (left, right, level) => {
            if (!left || !right) {
                return;
            }
            if (level % 2 === 1) {
                const tmp = left.val;
                left.val = right.val;
                right.val = tmp;
            }
            dfs(left.left, right.right, level + 1);
            dfs(left.right, right.left, level + 1);
        };

        dfs(root.left, root.right, 1);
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
    public TreeNode ReverseOddLevels(TreeNode root) {
        if (root == null) {
            return null;
        }
        Dfs(root.left, root.right, 1);
        return root;
    }

    private void Dfs(TreeNode left, TreeNode right, int level) {
        if (left == null || right == null) {
            return;
        }
        if (level % 2 == 1) {
            int tmp = left.val;
            left.val = right.val;
            right.val = tmp;
        }
        Dfs(left.left, right.right, level + 1);
        Dfs(left.right, right.left, level + 1);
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
func reverseOddLevels(root *TreeNode) *TreeNode {
    if root == nil {
        return nil
    }

    var dfs func(left, right *TreeNode, level int)
    dfs = func(left, right *TreeNode, level int) {
        if left == nil || right == nil {
            return
        }
        if level%2 == 1 {
            left.Val, right.Val = right.Val, left.Val
        }
        dfs(left.Left, right.Right, level+1)
        dfs(left.Right, right.Left, level+1)
    }

    dfs(root.Left, root.Right, 1)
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
    fun reverseOddLevels(root: TreeNode?): TreeNode? {
        if (root == null) {
            return null
        }

        fun dfs(left: TreeNode?, right: TreeNode?, level: Int) {
            if (left == null || right == null) {
                return
            }
            if (level % 2 == 1) {
                val tmp = left.`val`
                left.`val` = right.`val`
                right.`val` = tmp
            }
            dfs(left.left, right.right, level + 1)
            dfs(left.right, right.left, level + 1)
        }

        dfs(root.left, root.right, 1)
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
    func reverseOddLevels(_ root: TreeNode?) -> TreeNode? {
        guard let root = root else {
            return nil
        }

        func dfs(_ left: TreeNode?, _ right: TreeNode?, _ level: Int) {
            guard let l = left, let r = right else {
                return
            }
            if level % 2 == 1 {
                let tmp = l.val
                l.val = r.val
                r.val = tmp
            }
            dfs(l.left, r.right, level + 1)
            dfs(l.right, r.left, level + 1)
        }

        dfs(root.left, root.right, 1)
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
    pub fn reverse_odd_levels(
        root: Option<Rc<RefCell<TreeNode>>>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        if let Some(ref root_node) = root {
            let (left, right) = {
                let rb = root_node.borrow();
                (rb.left.clone(), rb.right.clone())
            };
            Self::dfs(left, right, 1);
        }
        root
    }

    fn dfs(
        left: Option<Rc<RefCell<TreeNode>>>,
        right: Option<Rc<RefCell<TreeNode>>>,
        level: i32,
    ) {
        let (Some(l), Some(r)) = (left, right) else {
            return;
        };
        if level % 2 == 1 {
            std::mem::swap(&mut l.borrow_mut().val, &mut r.borrow_mut().val);
        }
        let (ll, lr) = {
            let lb = l.borrow();
            (lb.left.clone(), lb.right.clone())
        };
        let (rl, rr) = {
            let rb = r.borrow();
            (rb.left.clone(), rb.right.clone())
        };
        Self::dfs(ll, rr, level + 1);
        Self::dfs(lr, rl, level + 1);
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
    reverseOddLevels(root: TreeNode | null): TreeNode {
        if (!root) {
            return root!;
        }

        const dfs = (
            left: TreeNode | null,
            right: TreeNode | null,
            level: number,
        ): void => {
            if (!left || !right) {
                return;
            }
            if (level % 2 === 1) {
                const tmp = left.val;
                left.val = right.val;
                right.val = tmp;
            }
            dfs(left.left, right.right, level + 1);
            dfs(left.right, right.left, level + 1);
        };

        dfs(root.left, root.right, 1);
        return root;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(\log n)$

> Where $n$ is the number of nodes in the binary tree. Since the tree is perfect, its height is $\log_2(n + 1)$, which bounds the DFS recursion stack.

---

## Common Pitfalls

### Pairing Siblings Instead of Mirror Nodes in DFS

Calling `dfs(node.left, node.right)` independently on each subtree only swaps adjacent siblings rather than reversing the entire level. At level 3 and deeper, you must pair outer children `(left.left, right.right)` and inner children `(left.right, right.left)` across the whole tree.

### Swapping Subtree Pointers Instead of Node Values

The problem asks to reverse only the values at odd levels while leaving even levels in their original order. Swapping `node.left` and `node.right` pointers also moves all descendant subtrees beneath them, which scrambles the order of subsequent even levels.

### Off-by-One Level Parity

The root sits at level `0` (even), so its direct children are at level `1` (odd). Starting the DFS pair `(root.left, root.right)` at `level = 0` instead of `level = 1` will mistakenly reverse even levels and leave odd levels untouched.
