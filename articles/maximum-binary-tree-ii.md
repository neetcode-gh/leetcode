## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Trees** - Rewiring child pointers to insert a node into an existing tree
- **Recursion** - Solving a problem on the right subtree with the same rule used at the root
- **Maximum Tree Construction** - The largest value becomes the root, with earlier elements on its left and later ones on its right

---

## 1. Recursion

### Intuition

The new value is appended at the end of the original array, so it sits to the right of everything already in the tree. In a maximum tree, the right subtree of a node holds the elements that come after it, which means `val` always belongs somewhere along the right spine.

Compare `val` with the current root. If `val` is bigger (or the tree is empty), then `val` is the largest value of this whole part of the array: it becomes the new root, and the entire existing tree, which comes before it, becomes its left child. If `val` is smaller, the root stays the maximum, and `val` is simply part of the elements after the root, so we solve the same problem on the right subtree.

### Algorithm

1. If `root` is null or `root.val < val`:
    - Create a new node with value `val`.
    - Set its left child to `root` and return it.
2. Otherwise, set `root.right` to the result of inserting `val` into `root.right`.
3. Return `root`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right

class Solution:
    def insertIntoMaxTree(self, root: Optional[TreeNode], val: int) -> Optional[TreeNode]:
        if not root or root.val < val:
            node = TreeNode(val)
            node.left = root
            return node

        root.right = self.insertIntoMaxTree(root.right, val)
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
    public TreeNode insertIntoMaxTree(TreeNode root, int val) {
        if (root == null || root.val < val) {
            TreeNode node = new TreeNode(val);
            node.left = root;
            return node;
        }

        root.right = insertIntoMaxTree(root.right, val);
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
    TreeNode* insertIntoMaxTree(TreeNode* root, int val) {
        if (!root || root->val < val) {
            TreeNode* node = new TreeNode(val);
            node->left = root;
            return node;
        }

        root->right = insertIntoMaxTree(root->right, val);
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
     * @param {number} val
     * @return {TreeNode}
     */
    insertIntoMaxTree(root, val) {
        if (!root || root.val < val) {
            const node = new TreeNode(val);
            node.left = root;
            return node;
        }

        root.right = this.insertIntoMaxTree(root.right, val);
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
    public TreeNode InsertIntoMaxTree(TreeNode root, int val) {
        if (root == null || root.val < val) {
            TreeNode node = new TreeNode(val);
            node.left = root;
            return node;
        }

        root.right = InsertIntoMaxTree(root.right, val);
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
func insertIntoMaxTree(root *TreeNode, val int) *TreeNode {
    if root == nil || root.Val < val {
        return &TreeNode{Val: val, Left: root}
    }

    root.Right = insertIntoMaxTree(root.Right, val)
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
    fun insertIntoMaxTree(root: TreeNode?, `val`: Int): TreeNode? {
        if (root == null || root.`val` < `val`) {
            val node = TreeNode(`val`)
            node.left = root
            return node
        }

        root.right = insertIntoMaxTree(root.right, `val`)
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
 *     convenience init(_ val: Int, _ left: TreeNode?, _ right: TreeNode?) {
 *         self.init(val)
 *         self.left = left
 *         self.right = right
 *     }
 * }
 */
class Solution {
    func insertIntoMaxTree(_ root: TreeNode?, _ val: Int) -> TreeNode? {
        guard let root = root, root.val > val else {
            let node = TreeNode(val)
            node.left = root
            return node
        }

        root.right = insertIntoMaxTree(root.right, val)
        return root
    }
}
```

```rust
impl Solution {
    pub fn insert_into_max_tree(root: Option<Rc<RefCell<TreeNode>>>, val: i32) -> Option<Rc<RefCell<TreeNode>>> {
        match root {
            Some(node) if node.borrow().val > val => {
                let right = node.borrow_mut().right.take();
                node.borrow_mut().right = Self::insert_into_max_tree(right, val);
                Some(node)
            }
            other => {
                let mut new_node = TreeNode::new(val);
                new_node.left = other;
                Some(Rc::new(RefCell::new(new_node)))
            }
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode} root
     * @param {number} val
     * @return {TreeNode}
     */
    insertIntoMaxTree(root: TreeNode | null, val: number): TreeNode | null {
        if (!root || root.val < val) {
            const node = new TreeNode(val);
            node.left = root;
            return node;
        }

        root.right = this.insertIntoMaxTree(root.right, val);
        return root;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree. The recursion only follows the right spine, which can hold all $n$ nodes.

---

## 2. Iteration

### Intuition

The recursion only ever walks down right children and rewires one pointer at the end, so a loop can do the same job without a call stack.

Walk down the right spine for as long as the next right child is larger than `val`. Stop at the last node that is still larger. The subtree hanging off its right side (all smaller than `val`) comes before `val` in the array, so it becomes the new node's left child, and the new node takes its place as that node's right child. If the root itself is smaller than `val`, the new node simply becomes the new root with the old tree on its left.

### Algorithm

1. Create a new node with value `val`.
2. If `root` is null or `root.val < val`, set the new node's left child to `root` and return the new node.
3. Set `current = root`. While `current.right` exists and `current.right.val > val`, move `current` to `current.right`.
4. Set the new node's left child to `current.right`, then set `current.right` to the new node.
5. Return `root`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right

class Solution:
    def insertIntoMaxTree(self, root: Optional[TreeNode], val: int) -> Optional[TreeNode]:
        node = TreeNode(val)
        if root is None or root.val < val:
            node.left = root
            return node

        current = root
        while current.right is not None and current.right.val > val:
            current = current.right

        node.left = current.right
        current.right = node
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
    public TreeNode insertIntoMaxTree(TreeNode root, int val) {
        TreeNode node = new TreeNode(val);
        if (root == null || root.val < val) {
            node.left = root;
            return node;
        }

        TreeNode current = root;
        while (current.right != null && current.right.val > val) {
            current = current.right;
        }

        node.left = current.right;
        current.right = node;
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
    TreeNode* insertIntoMaxTree(TreeNode* root, int val) {
        TreeNode* node = new TreeNode(val);
        if (!root || root->val < val) {
            node->left = root;
            return node;
        }

        TreeNode* current = root;
        while (current->right && current->right->val > val) {
            current = current->right;
        }

        node->left = current->right;
        current->right = node;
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
     * @param {number} val
     * @return {TreeNode}
     */
    insertIntoMaxTree(root, val) {
        const node = new TreeNode(val);
        if (!root || root.val < val) {
            node.left = root;
            return node;
        }

        let current = root;
        while (current.right && current.right.val > val) {
            current = current.right;
        }

        node.left = current.right;
        current.right = node;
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
    public TreeNode InsertIntoMaxTree(TreeNode root, int val) {
        TreeNode node = new TreeNode(val);
        if (root == null || root.val < val) {
            node.left = root;
            return node;
        }

        TreeNode current = root;
        while (current.right != null && current.right.val > val) {
            current = current.right;
        }

        node.left = current.right;
        current.right = node;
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
func insertIntoMaxTree(root *TreeNode, val int) *TreeNode {
    node := &TreeNode{Val: val}
    if root == nil || root.Val < val {
        node.Left = root
        return node
    }

    current := root
    for current.Right != nil && current.Right.Val > val {
        current = current.Right
    }

    node.Left = current.Right
    current.Right = node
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
    fun insertIntoMaxTree(root: TreeNode?, `val`: Int): TreeNode? {
        val node = TreeNode(`val`)
        if (root == null || root.`val` < `val`) {
            node.left = root
            return node
        }

        var current: TreeNode = root
        while (current.right != null && current.right!!.`val` > `val`) {
            current = current.right!!
        }

        node.left = current.right
        current.right = node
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
 *     convenience init(_ val: Int, _ left: TreeNode?, _ right: TreeNode?) {
 *         self.init(val)
 *         self.left = left
 *         self.right = right
 *     }
 * }
 */
class Solution {
    func insertIntoMaxTree(_ root: TreeNode?, _ val: Int) -> TreeNode? {
        let node = TreeNode(val)
        guard let root = root, root.val > val else {
            node.left = root
            return node
        }

        var current = root
        while let next = current.right, next.val > val {
            current = next
        }

        node.left = current.right
        current.right = node
        return root
    }
}
```

```rust
impl Solution {
    pub fn insert_into_max_tree(root: Option<Rc<RefCell<TreeNode>>>, val: i32) -> Option<Rc<RefCell<TreeNode>>> {
        let node = Rc::new(RefCell::new(TreeNode::new(val)));
        let root_node = match root {
            None => return Some(node),
            Some(r) => r,
        };

        if root_node.borrow().val < val {
            node.borrow_mut().left = Some(root_node);
            return Some(node);
        }

        let mut current = root_node.clone();
        loop {
            let next = current.borrow().right.clone();
            match next {
                Some(n) if n.borrow().val > val => current = n,
                other => {
                    node.borrow_mut().left = other;
                    current.borrow_mut().right = Some(node);
                    break;
                }
            }
        }

        Some(root_node)
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode} root
     * @param {number} val
     * @return {TreeNode}
     */
    insertIntoMaxTree(root: TreeNode | null, val: number): TreeNode | null {
        const node = new TreeNode(val);
        if (!root || root.val < val) {
            node.left = root;
            return node;
        }

        let current: TreeNode = root;
        while (current.right && current.right.val > val) {
            current = current.right;
        }

        node.left = current.right;
        current.right = node;
        return root;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the number of nodes in the tree.

---

## Common Pitfalls

### Putting the New Node on the Wrong Side

The new value is appended to the end of the array, so it can never be placed to the left of an existing node's value. When `val` is the new maximum, the old tree goes in its **left** child, never its right.

### Dropping the Smaller Subtree

When `val` lands in the middle of the right spine, the subtree that used to hang there must not be discarded. In Example 1, inserting `5` into `[9,1,7,null,null,3,2]` replaces `7`'s right child `2` with the new node, and `2` must become the new node's left child, giving `[9,1,7,null,null,3,5,null,null,2]`.

### Using the Wrong Comparison

Values are distinct, so ties do not occur, but the direction of the comparison matters: keep descending while the child is **greater** than `val`, and stop when it is smaller. Reversing it attaches `val` above larger nodes and breaks the maximum-tree property.
