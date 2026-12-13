## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Tree Pointer Manipulation** - Rewiring `left` and `right` child references in place without losing subtrees or creating cycles
- **Recursion on Trees** - Returning the deepest leftmost node as the new root while rewiring pointers as recursion unwinds
- **Iterative Linked-List Reversal** - Tracking previous pointers to reverse a chain of nodes in $O(1)$ extra space

---

## 1. Recursion (Depth-First Search)

### Intuition

Because every right child is guaranteed to be a leaf with a left sibling, the tree's structure is essentially a left-leaning spine where each node along the spine may have a single leaf on its right. When turned upside down, the deepest node on the left spine becomes the new root. Recursively flipping `root.left` returns that `newRoot`, and as the recursion unwinds at each node `root`, we attach `root.right` as `root.left.left`, attach `root` as `root.left.right`, and clear `root.left` and `root.right` so no stale pointers or cycles remain.

### Algorithm

1. Base case: if `root` is `null` or `root.left` is `null`, return `root`.
2. Recursively compute `newRoot = upsideDownBinaryTree(root.left)`.
3. Rewire pointers for the current level:
   - Set `root.left.left = root.right`.
   - Set `root.left.right = root`.
   - Set `root.left = null` and `root.right = null`.
4. Return `newRoot`.

::tabs-start

```python
class Solution:
    def upsideDownBinaryTree(self, root: Optional[TreeNode]) -> Optional[TreeNode]:
        if not root or not root.left:
            return root

        new_root = self.upsideDownBinaryTree(root.left)
        root.left.left = root.right
        root.left.right = root
        root.left = None
        root.right = None
        return new_root
```

```java
class Solution {
    public TreeNode upsideDownBinaryTree(TreeNode root) {
        if (root == null || root.left == null) {
            return root;
        }

        TreeNode newRoot = upsideDownBinaryTree(root.left);
        root.left.left = root.right;
        root.left.right = root;
        root.left = null;
        root.right = null;
        return newRoot;
    }
}
```

```cpp
class Solution {
public:
    TreeNode* upsideDownBinaryTree(TreeNode* root) {
        if (!root || !root->left) {
            return root;
        }

        TreeNode* newRoot = upsideDownBinaryTree(root->left);
        root->left->left = root->right;
        root->left->right = root;
        root->left = nullptr;
        root->right = nullptr;
        return newRoot;
    }
};
```

```javascript
class Solution {
    /**
     * @param {TreeNode} root
     * @return {TreeNode}
     */
    upsideDownBinaryTree(root) {
        if (!root || !root.left) {
            return root;
        }

        const newRoot = this.upsideDownBinaryTree(root.left);
        root.left.left = root.right;
        root.left.right = root;
        root.left = null;
        root.right = null;
        return newRoot;
    }
}
```

```csharp
public class Solution {
    public TreeNode UpsideDownBinaryTree(TreeNode root) {
        if (root == null || root.left == null) {
            return root;
        }

        TreeNode newRoot = UpsideDownBinaryTree(root.left);
        root.left.left = root.right;
        root.left.right = root;
        root.left = null;
        root.right = null;
        return newRoot;
    }
}
```

```go
func upsideDownBinaryTree(root *TreeNode) *TreeNode {
    if root == nil || root.Left == nil {
        return root
    }

    newRoot := upsideDownBinaryTree(root.Left)
    root.Left.Left = root.Right
    root.Left.Right = root
    root.Left = nil
    root.Right = nil
    return newRoot
}
```

```kotlin
class Solution {
    fun upsideDownBinaryTree(root: TreeNode?): TreeNode? {
        if (root == null || root.left == null) {
            return root
        }

        val newRoot = upsideDownBinaryTree(root.left)
        root.left!!.left = root.right
        root.left!!.right = root
        root.left = null
        root.right = null
        return newRoot
    }
}
```

```swift
class Solution {
    func upsideDownBinaryTree(_ root: TreeNode?) -> TreeNode? {
        guard let root = root, let left = root.left else {
            return root
        }

        let newRoot = upsideDownBinaryTree(left)
        left.left = root.right
        left.right = root
        root.left = nil
        root.right = nil
        return newRoot
    }
}
```

```rust
impl Solution {
    pub fn upside_down_binary_tree(
        root: Option<Rc<RefCell<TreeNode>>>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let root_rc = root?;
        let left_opt = root_rc.borrow().left.clone();
        let Some(left_rc) = left_opt else {
            return Some(root_rc);
        };

        let new_root = Self::upside_down_binary_tree(Some(Rc::clone(&left_rc)));
        let right_opt = root_rc.borrow_mut().right.take();
        root_rc.borrow_mut().left = None;
        left_rc.borrow_mut().left = right_opt;
        left_rc.borrow_mut().right = Some(root_rc);
        new_root
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode} root
     * @return {TreeNode}
     */
    upsideDownBinaryTree(root: TreeNode | null): TreeNode | null {
        if (!root || !root.left) {
            return root;
        }

        const newRoot = this.upsideDownBinaryTree(root.left);
        root.left.left = root.right;
        root.left.right = root;
        root.left = null;
        root.right = null;
        return newRoot;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(h)$
- Space complexity: $O(h)$

> Where $h$ is the height of the tree (at most $n$, the number of nodes). Only nodes along the left spine are visited, and the recursion stack depth is $h$.

---

## 2. Iterative (Constant Space)

### Intuition

Just like reversing a singly-linked list iteratively, we can walk down the left spine from top to bottom and flip pointers as we go. At each node `curr`, its new left child should be the previous node's original right child (`prevRight`), and its new right child should be the previous node itself (`prev`). Saving `curr.left` and `curr.right` before overwriting them lets us advance down the spine in $O(1)$ space.

### Algorithm

1. Initialize `curr = root`, `prev = null`, and `prevRight = null`.
2. While `curr` is not `null`:
   - Save `next = curr.left` and `right = curr.right`.
   - Rewire `curr.left = prevRight` and `curr.right = prev`.
   - Advance `prev = curr`, `prevRight = right`, and `curr = next`.
3. Return `prev`, which now points to the original leftmost node (the new root).

::tabs-start

```python
class Solution:
    def upsideDownBinaryTree(self, root: Optional[TreeNode]) -> Optional[TreeNode]:
        curr, prev, prev_right = root, None, None

        while curr:
            next_node = curr.left
            right = curr.right

            curr.left = prev_right
            curr.right = prev

            prev = curr
            prev_right = right
            curr = next_node

        return prev
```

```java
class Solution {
    public TreeNode upsideDownBinaryTree(TreeNode root) {
        TreeNode curr = root;
        TreeNode prev = null;
        TreeNode prevRight = null;

        while (curr != null) {
            TreeNode next = curr.left;
            TreeNode right = curr.right;

            curr.left = prevRight;
            curr.right = prev;

            prev = curr;
            prevRight = right;
            curr = next;
        }

        return prev;
    }
}
```

```cpp
class Solution {
public:
    TreeNode* upsideDownBinaryTree(TreeNode* root) {
        TreeNode* curr = root;
        TreeNode* prev = nullptr;
        TreeNode* prevRight = nullptr;

        while (curr != nullptr) {
            TreeNode* next = curr->left;
            TreeNode* right = curr->right;

            curr->left = prevRight;
            curr->right = prev;

            prev = curr;
            prevRight = right;
            curr = next;
        }

        return prev;
    }
};
```

```javascript
class Solution {
    /**
     * @param {TreeNode} root
     * @return {TreeNode}
     */
    upsideDownBinaryTree(root) {
        let curr = root;
        let prev = null;
        let prevRight = null;

        while (curr !== null) {
            const next = curr.left;
            const right = curr.right;

            curr.left = prevRight;
            curr.right = prev;

            prev = curr;
            prevRight = right;
            curr = next;
        }

        return prev;
    }
}
```

```csharp
public class Solution {
    public TreeNode UpsideDownBinaryTree(TreeNode root) {
        TreeNode curr = root;
        TreeNode prev = null;
        TreeNode prevRight = null;

        while (curr != null) {
            TreeNode nextNode = curr.left;
            TreeNode right = curr.right;

            curr.left = prevRight;
            curr.right = prev;

            prev = curr;
            prevRight = right;
            curr = nextNode;
        }

        return prev;
    }
}
```

```go
func upsideDownBinaryTree(root *TreeNode) *TreeNode {
    var prev, prevRight *TreeNode
    curr := root

    for curr != nil {
        next := curr.Left
        right := curr.Right

        curr.Left = prevRight
        curr.Right = prev

        prev = curr
        prevRight = right
        curr = next
    }

    return prev
}
```

```kotlin
class Solution {
    fun upsideDownBinaryTree(root: TreeNode?): TreeNode? {
        var curr = root
        var prev: TreeNode? = null
        var prevRight: TreeNode? = null

        while (curr != null) {
            val next = curr.left
            val right = curr.right

            curr.left = prevRight
            curr.right = prev

            prev = curr
            prevRight = right
            curr = next
        }

        return prev
    }
}
```

```swift
class Solution {
    func upsideDownBinaryTree(_ root: TreeNode?) -> TreeNode? {
        var curr = root
        var prev: TreeNode? = nil
        var prevRight: TreeNode? = nil

        while let node = curr {
            let next = node.left
            let right = node.right

            node.left = prevRight
            node.right = prev

            prev = node
            prevRight = right
            curr = next
        }

        return prev
    }
}
```

```rust
impl Solution {
    pub fn upside_down_binary_tree(
        root: Option<Rc<RefCell<TreeNode>>>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let mut curr = root;
        let mut prev = None;
        let mut prev_right = None;

        while let Some(node) = curr {
            let next = node.borrow_mut().left.take();
            let right = node.borrow_mut().right.take();

            node.borrow_mut().left = prev_right;
            node.borrow_mut().right = prev;

            prev = Some(node);
            prev_right = right;
            curr = next;
        }

        prev
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode} root
     * @return {TreeNode}
     */
    upsideDownBinaryTree(root: TreeNode | null): TreeNode | null {
        let curr = root;
        let prev: TreeNode | null = null;
        let prevRight: TreeNode | null = null;

        while (curr !== null) {
            const next = curr.left;
            const right = curr.right;

            curr.left = prevRight;
            curr.right = prev;

            prev = curr;
            prevRight = right;
            curr = next;
        }

        return prev;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(h)$
- Space complexity: $O(1)$

> Where $h$ is the height of the tree (at most $n$, the number of nodes). We traverse only the left spine using three constant pointers.

---

## Common Pitfalls

### Forgetting to Clear Old Child Pointers in the Recursive Solution

After setting `root.left.left = root.right` and `root.left.right = root`, leaving `root.left` and `root.right` intact creates a cycle between `root` and `root.left` (and keeps duplicate references to `root.right`). Always set `root.left = null` and `root.right = null` at every recursive frame.

### Overwriting `curr.right` Before Saving It in the Iterative Solution

In the iterative approach, `curr.right` becomes the next node's `left` child (`prevRight`). If you overwrite `curr.right = prev` before saving the original `curr.right`, you lose the right sibling leaf for the next level.
