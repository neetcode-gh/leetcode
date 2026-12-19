## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Tree Structure** - Nodes with `left` and `right` pointers that can be rewired in place
- **Preorder Traversal** - Visiting a node, then its left subtree, then its right subtree
- **Recursion** - Visiting subtrees and, in the second approach, processing nodes in a reversed order
- **Linked Lists** - Understanding that the result is a list that uses `right` as the next pointer

---

## 1. Preorder List

### Intuition

The result has to list the nodes in preorder, so the most direct idea is to compute that preorder first and then wire the nodes up in that order.

We do a normal preorder traversal and store the node objects (not just their values) in an array. Once every node is stored, no information is lost by changing pointers, so we walk the array and for each node clear `left` and point `right` to the next node in the array.

This ignores the follow-up about extra space, but it is easy to get right.

### Algorithm

1. Traverse the tree in preorder (node, left, right) and append each node to a list `nodes`.
2. For each index `i` from `0` to `len(nodes) - 2`:
    - Set `nodes[i].left = null`.
    - Set `nodes[i].right = nodes[i + 1]`.
3. The last node is a leaf in preorder, so it already has no children and needs no change.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def flatten(self, root: Optional[TreeNode]) -> None:
        """
        Do not return anything, modify root in-place instead.
        """
        nodes = []

        def dfs(node):
            if not node:
                return
            nodes.append(node)
            dfs(node.left)
            dfs(node.right)

        dfs(root)
        for i in range(len(nodes) - 1):
            nodes[i].left = None
            nodes[i].right = nodes[i + 1]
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
    public void flatten(TreeNode root) {
        List<TreeNode> nodes = new ArrayList<>();
        dfs(root, nodes);
        for (int i = 0; i < nodes.size() - 1; i++) {
            nodes.get(i).left = null;
            nodes.get(i).right = nodes.get(i + 1);
        }
    }

    private void dfs(TreeNode node, List<TreeNode> nodes) {
        if (node == null) {
            return;
        }
        nodes.add(node);
        dfs(node.left, nodes);
        dfs(node.right, nodes);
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
    void flatten(TreeNode* root) {
        vector<TreeNode*> nodes;
        dfs(root, nodes);
        for (int i = 0; i + 1 < (int)nodes.size(); i++) {
            nodes[i]->left = nullptr;
            nodes[i]->right = nodes[i + 1];
        }
    }

private:
    void dfs(TreeNode* node, vector<TreeNode*>& nodes) {
        if (!node) {
            return;
        }
        nodes.push_back(node);
        dfs(node->left, nodes);
        dfs(node->right, nodes);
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
     * @return {void} Do not return anything, modify root in-place instead.
     */
    flatten(root) {
        const nodes = [];

        const dfs = node => {
            if (node === null) {
                return;
            }
            nodes.push(node);
            dfs(node.left);
            dfs(node.right);
        };

        dfs(root);
        for (let i = 0; i < nodes.length - 1; i++) {
            nodes[i].left = null;
            nodes[i].right = nodes[i + 1];
        }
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
    public void Flatten(TreeNode root) {
        var nodes = new List<TreeNode>();
        Dfs(root, nodes);
        for (int i = 0; i < nodes.Count - 1; i++) {
            nodes[i].left = null;
            nodes[i].right = nodes[i + 1];
        }
    }

    private void Dfs(TreeNode node, List<TreeNode> nodes) {
        if (node == null) {
            return;
        }
        nodes.Add(node);
        Dfs(node.left, nodes);
        Dfs(node.right, nodes);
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

func flatten(root *TreeNode) {
    var nodes []*TreeNode

    var dfs func(node *TreeNode)
    dfs = func(node *TreeNode) {
        if node == nil {
            return
        }
        nodes = append(nodes, node)
        dfs(node.Left)
        dfs(node.Right)
    }

    dfs(root)
    for i := 0; i+1 < len(nodes); i++ {
        nodes[i].Left = nil
        nodes[i].Right = nodes[i+1]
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
    fun flatten(root: TreeNode?): Unit {
        val nodes = ArrayList<TreeNode>()

        fun dfs(node: TreeNode?) {
            if (node == null) {
                return
            }
            nodes.add(node)
            dfs(node.left)
            dfs(node.right)
        }

        dfs(root)
        for (i in 0 until nodes.size - 1) {
            nodes[i].left = null
            nodes[i].right = nodes[i + 1]
        }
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
    func flatten(_ root: TreeNode?) {
        var nodes: [TreeNode] = []

        func dfs(_ node: TreeNode?) {
            guard let node = node else {
                return
            }
            nodes.append(node)
            dfs(node.left)
            dfs(node.right)
        }

        dfs(root)
        if nodes.count < 2 {
            return
        }
        for i in 0..<(nodes.count - 1) {
            nodes[i].left = nil
            nodes[i].right = nodes[i + 1]
        }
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

use std::rc::Rc;
use std::cell::RefCell;

impl Solution {
    pub fn flatten(root: &mut Option<Rc<RefCell<TreeNode>>>) {
        let mut nodes = Vec::new();
        Self::dfs(root, &mut nodes);
        for i in 0..nodes.len().saturating_sub(1) {
            let mut node = nodes[i].borrow_mut();
            node.left = None;
            node.right = Some(Rc::clone(&nodes[i + 1]));
        }
    }

    fn dfs(node: &Option<Rc<RefCell<TreeNode>>>, nodes: &mut Vec<Rc<RefCell<TreeNode>>>) {
        if let Some(n) = node {
            nodes.push(Rc::clone(n));
            let n = n.borrow();
            Self::dfs(&n.left, nodes);
            Self::dfs(&n.right, nodes);
        }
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
     * @param {TreeNode} root
     * @return {void} Do not return anything, modify root in-place instead.
     */
    flatten(root: TreeNode | null): void {
        const nodes: TreeNode[] = [];

        const dfs = (node: TreeNode | null): void => {
            if (node === null) {
                return;
            }
            nodes.push(node);
            dfs(node.left);
            dfs(node.right);
        };

        dfs(root);
        for (let i = 0; i < nodes.length - 1; i++) {
            nodes[i].left = null;
            nodes[i].right = nodes[i + 1];
        }
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree.

---

## 2. Reverse Preorder

### Intuition

We can avoid the extra list by building the linked list from the back. The last node in preorder is the leaf reached by always following the right child when there is one and the left child otherwise, and every node's `right` pointer must end up at the node that follows it in preorder.

If we visit the nodes in the exact reverse of preorder (right subtree, then left subtree, then the node), then when we reach a node, the node that should come after it has just been processed. Keep a pointer `prev` to the most recently processed node. For the current node, set `right = prev`, `left = null`, and then move `prev` to the current node.

Since we always read the child pointers before changing them (we recurse into `right` and `left` first), nothing gets lost.

### Algorithm

1. Keep a variable `prev = null`.
2. Define `dfs(node)`:
    - If `node` is empty, return.
    - Call `dfs(node.right)`, then `dfs(node.left)`.
    - Set `node.right = prev` and `node.left = null`.
    - Set `prev = node`.
3. Call `dfs(root)`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def flatten(self, root: Optional[TreeNode]) -> None:
        """
        Do not return anything, modify root in-place instead.
        """
        prev = None

        def dfs(node):
            nonlocal prev
            if not node:
                return
            dfs(node.right)
            dfs(node.left)
            node.right = prev
            node.left = None
            prev = node

        dfs(root)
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
    private TreeNode prev;

    public void flatten(TreeNode root) {
        prev = null;
        dfs(root);
    }

    private void dfs(TreeNode node) {
        if (node == null) {
            return;
        }
        dfs(node.right);
        dfs(node.left);
        node.right = prev;
        node.left = null;
        prev = node;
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
    void flatten(TreeNode* root) {
        prev = nullptr;
        dfs(root);
    }

private:
    TreeNode* prev = nullptr;

    void dfs(TreeNode* node) {
        if (!node) {
            return;
        }
        dfs(node->right);
        dfs(node->left);
        node->right = prev;
        node->left = nullptr;
        prev = node;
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
     * @return {void} Do not return anything, modify root in-place instead.
     */
    flatten(root) {
        let prev = null;

        const dfs = node => {
            if (node === null) {
                return;
            }
            dfs(node.right);
            dfs(node.left);
            node.right = prev;
            node.left = null;
            prev = node;
        };

        dfs(root);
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
    private TreeNode prev;

    public void Flatten(TreeNode root) {
        prev = null;
        Dfs(root);
    }

    private void Dfs(TreeNode node) {
        if (node == null) {
            return;
        }
        Dfs(node.right);
        Dfs(node.left);
        node.right = prev;
        node.left = null;
        prev = node;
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

func flatten(root *TreeNode) {
    var prev *TreeNode

    var dfs func(node *TreeNode)
    dfs = func(node *TreeNode) {
        if node == nil {
            return
        }
        dfs(node.Right)
        dfs(node.Left)
        node.Right = prev
        node.Left = nil
        prev = node
    }

    dfs(root)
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
    private var prev: TreeNode? = null

    fun flatten(root: TreeNode?): Unit {
        prev = null
        dfs(root)
    }

    private fun dfs(node: TreeNode?) {
        if (node == null) {
            return
        }
        dfs(node.right)
        dfs(node.left)
        node.right = prev
        node.left = null
        prev = node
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
    private var prev: TreeNode? = nil

    func flatten(_ root: TreeNode?) {
        prev = nil
        dfs(root)
    }

    private func dfs(_ node: TreeNode?) {
        guard let node = node else {
            return
        }
        dfs(node.right)
        dfs(node.left)
        node.right = prev
        node.left = nil
        prev = node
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

use std::rc::Rc;
use std::cell::RefCell;

impl Solution {
    pub fn flatten(root: &mut Option<Rc<RefCell<TreeNode>>>) {
        let mut prev = None;
        Self::dfs(root, &mut prev);
    }

    fn dfs(node: &Option<Rc<RefCell<TreeNode>>>, prev: &mut Option<Rc<RefCell<TreeNode>>>) {
        if let Some(n) = node {
            let (left, right) = {
                let b = n.borrow();
                (b.left.clone(), b.right.clone())
            };
            Self::dfs(&right, prev);
            Self::dfs(&left, prev);
            let mut b = n.borrow_mut();
            b.right = prev.take();
            b.left = None;
            *prev = Some(Rc::clone(n));
        }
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
     * @param {TreeNode} root
     * @return {void} Do not return anything, modify root in-place instead.
     */
    flatten(root: TreeNode | null): void {
        let prev: TreeNode | null = null;

        const dfs = (node: TreeNode | null): void => {
            if (node === null) {
                return;
            }
            dfs(node.right);
            dfs(node.left);
            node.right = prev;
            node.left = null;
            prev = node;
        };

        dfs(root);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree. The space is the recursion stack, which is $O(h)$ for a tree of height $h$ and $O(n)$ in the worst case.

---

## 3. Iterative with Predecessor Linking

### Intuition

To use only constant extra space, we need to avoid both a list and a recursion stack. Process the tree from the top, one node at a time, and rewire as we go.

Suppose we are at a node `current` that has a left subtree. In preorder the entire left subtree comes right after `current`, and then `current`'s old right subtree comes after all of it. Walk right from `current.left` as far as possible and call the node we stop at `tail`. It has no right child, so the old right subtree can hang there. If `tail` still has a left child, that child is not lost: when the walk later reaches `tail`, the same step moves `tail`'s left subtree in between `tail` and the old right subtree, so the old right subtree still ends up after the whole left subtree.

We then hang the old right subtree off `tail.right`, move the left subtree to `current.right`, and set `current.left` to null. Now `current` is correctly followed by the start of its left subtree, and we step to `current.right` and repeat. Each node is rewired exactly when we reach it, so after the loop the whole tree is a right-leaning list.

### Algorithm

1. Set `current = root`.
2. While `current` is not empty:
    - If `current.left` exists:
        - Find `tail`, the rightmost node of `current.left`.
        - Set `tail.right = current.right`.
        - Set `current.right = current.left` and `current.left = null`.
    - Move to `current = current.right`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def flatten(self, root: Optional[TreeNode]) -> None:
        """
        Do not return anything, modify root in-place instead.
        """
        current = root
        while current:
            if current.left:
                tail = current.left
                while tail.right:
                    tail = tail.right
                tail.right = current.right
                current.right = current.left
                current.left = None
            current = current.right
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
    public void flatten(TreeNode root) {
        TreeNode current = root;
        while (current != null) {
            if (current.left != null) {
                TreeNode tail = current.left;
                while (tail.right != null) {
                    tail = tail.right;
                }
                tail.right = current.right;
                current.right = current.left;
                current.left = null;
            }
            current = current.right;
        }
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
    void flatten(TreeNode* root) {
        TreeNode* current = root;
        while (current) {
            if (current->left) {
                TreeNode* tail = current->left;
                while (tail->right) {
                    tail = tail->right;
                }
                tail->right = current->right;
                current->right = current->left;
                current->left = nullptr;
            }
            current = current->right;
        }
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
     * @return {void} Do not return anything, modify root in-place instead.
     */
    flatten(root) {
        let current = root;
        while (current !== null) {
            if (current.left !== null) {
                let tail = current.left;
                while (tail.right !== null) {
                    tail = tail.right;
                }
                tail.right = current.right;
                current.right = current.left;
                current.left = null;
            }
            current = current.right;
        }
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
    public void Flatten(TreeNode root) {
        TreeNode current = root;
        while (current != null) {
            if (current.left != null) {
                TreeNode tail = current.left;
                while (tail.right != null) {
                    tail = tail.right;
                }
                tail.right = current.right;
                current.right = current.left;
                current.left = null;
            }
            current = current.right;
        }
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

func flatten(root *TreeNode) {
    current := root
    for current != nil {
        if current.Left != nil {
            tail := current.Left
            for tail.Right != nil {
                tail = tail.Right
            }
            tail.Right = current.Right
            current.Right = current.Left
            current.Left = nil
        }
        current = current.Right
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
    fun flatten(root: TreeNode?): Unit {
        var current = root
        while (current != null) {
            if (current.left != null) {
                var tail = current.left!!
                while (tail.right != null) {
                    tail = tail.right!!
                }
                tail.right = current.right
                current.right = current.left
                current.left = null
            }
            current = current.right
        }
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
    func flatten(_ root: TreeNode?) {
        var current = root
        while let node = current {
            if let left = node.left {
                var tail = left
                while let next = tail.right {
                    tail = next
                }
                tail.right = node.right
                node.right = left
                node.left = nil
            }
            current = node.right
        }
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

use std::rc::Rc;
use std::cell::RefCell;

impl Solution {
    pub fn flatten(root: &mut Option<Rc<RefCell<TreeNode>>>) {
        let mut current = root.clone();
        while let Some(node) = current {
            let left = node.borrow().left.clone();
            if let Some(left) = left {
                let mut tail = Rc::clone(&left);
                loop {
                    let next = tail.borrow().right.clone();
                    match next {
                        Some(n) => tail = n,
                        None => break,
                    }
                }
                let old_right = node.borrow_mut().right.take();
                tail.borrow_mut().right = old_right;
                let mut b = node.borrow_mut();
                b.right = Some(left);
                b.left = None;
            }
            current = node.borrow().right.clone();
        }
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
     * @param {TreeNode} root
     * @return {void} Do not return anything, modify root in-place instead.
     */
    flatten(root: TreeNode | null): void {
        let current = root;
        while (current !== null) {
            if (current.left !== null) {
                let tail: TreeNode = current.left;
                while (tail.right !== null) {
                    tail = tail.right;
                }
                tail.right = current.right;
                current.right = current.left;
                current.left = null;
            }
            current = current.right;
        }
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the number of nodes in the tree. Each node is on at most one rightmost-path walk, so the total work stays linear.

---

## Common Pitfalls

### Losing the Right Subtree

When you move `current.left` into `current.right`, the old right subtree is overwritten unless you save it first. Attach it to the end of the left subtree (`tail.right = current.right`) before reassigning `current.right`.

### Forgetting to Set `left` to Null

The flattened list must have no left pointers. If you only rewire `right`, the original left children remain and the output is still a tree. Clear `current.left` every time you move it.

### Changing Pointers Before Reading Them

In the recursive approaches, process the children before modifying a node's pointers. Setting `node.right = prev` first and then recursing on `node.right` would walk into the list you just built instead of the original subtree.

### Not Handling an Empty Tree

The tree can have zero nodes, so `root` may be null. Every approach must guard against this, as the traversal helpers do with an empty-node check and the loop does with `while current`.
