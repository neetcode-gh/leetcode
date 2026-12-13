## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search Tree (BST) Properties** - Knowing that left subtrees hold strictly smaller values and right subtrees hold strictly larger values
- **Inorder Traversal** - Understanding that visiting left, root, right visits BST nodes in ascending sorted order
- **Iterative Tree Traversal** - Navigating trees with a stack or pointer loop without overflowing the call stack

---

## 1. Iterative Inorder Traversal

### Intuition

An inorder traversal visits nodes in strictly ascending order in a BST. By simulating inorder traversal iteratively with a stack, the very next node we visit after encountering `p` is guaranteed to be `p`'s inorder successor. Using an explicit stack instead of recursion also avoids call stack overflow on skewed trees with up to `10,000` nodes.

### Algorithm

1. Initialize an empty `stack`, pointer `curr = root`, and a boolean flag `found = false`.
2. While `curr` is not `null` or `stack` is not empty:
    - Push `curr` and all of its left descendants onto `stack`.
    - Pop the top node into `curr`.
    - If `found` is `true`, return `curr` immediately.
    - If `curr.val == p.val`, set `found = true`.
    - Move `curr` to `curr.right`.
3. If the traversal finishes without finding a node after `p`, return `null`.

::tabs-start

```python
class Solution:
    def inorderSuccessor(self, root: TreeNode, p: TreeNode) -> Optional[TreeNode]:
        stack = []
        curr = root
        found = False

        while curr or stack:
            while curr:
                stack.append(curr)
                curr = curr.left
            curr = stack.pop()
            if found:
                return curr
            if curr.val == p.val:
                found = True
            curr = curr.right

        return None
```

```java
class Solution {
    public TreeNode inorderSuccessor(TreeNode root, TreeNode p) {
        Deque<TreeNode> stack = new ArrayDeque<>();
        TreeNode curr = root;
        boolean found = false;

        while (curr != null || !stack.isEmpty()) {
            while (curr != null) {
                stack.push(curr);
                curr = curr.left;
            }
            curr = stack.pop();
            if (found) {
                return curr;
            }
            if (curr.val == p.val) {
                found = true;
            }
            curr = curr.right;
        }

        return null;
    }
}
```

```cpp
class Solution {
public:
    TreeNode* inorderSuccessor(TreeNode* root, TreeNode* p) {
        vector<TreeNode*> stack;
        TreeNode* curr = root;
        bool found = false;

        while (curr || !stack.empty()) {
            while (curr) {
                stack.push_back(curr);
                curr = curr->left;
            }
            curr = stack.back();
            stack.pop_back();
            if (found) {
                return curr;
            }
            if (curr->val == p->val) {
                found = true;
            }
            curr = curr->right;
        }

        return nullptr;
    }
};
```

```javascript
class Solution {
    /**
     * @param {TreeNode} root
     * @param {TreeNode} p
     * @return {TreeNode}
     */
    inorderSuccessor(root, p) {
        const stack = [];
        let curr = root;
        let found = false;

        while (curr !== null || stack.length > 0) {
            while (curr !== null) {
                stack.push(curr);
                curr = curr.left;
            }
            curr = stack.pop();
            if (found) {
                return curr;
            }
            if (curr.val === p.val) {
                found = true;
            }
            curr = curr.right;
        }

        return null;
    }
}
```

```csharp
public class Solution {
    public TreeNode InorderSuccessor(TreeNode root, TreeNode p) {
        var stack = new Stack<TreeNode>();
        TreeNode curr = root;
        bool found = false;

        while (curr != null || stack.Count > 0) {
            while (curr != null) {
                stack.Push(curr);
                curr = curr.left;
            }
            curr = stack.Pop();
            if (found) {
                return curr;
            }
            if (curr.val == p.val) {
                found = true;
            }
            curr = curr.right;
        }

        return null;
    }
}
```

```go
func inorderSuccessor(root *TreeNode, p *TreeNode) *TreeNode {
    stack := []*TreeNode{}
    curr := root
    found := false

    for curr != nil || len(stack) > 0 {
        for curr != nil {
            stack = append(stack, curr)
            curr = curr.Left
        }
        curr = stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        if found {
            return curr
        }
        if curr.Val == p.Val {
            found = true
        }
        curr = curr.Right
    }

    return nil
}
```

```kotlin
class Solution {
    fun inorderSuccessor(root: TreeNode?, p: TreeNode): TreeNode? {
        val stack = mutableListOf<TreeNode>()
        var curr = root
        var found = false

        while (curr != null || stack.isNotEmpty()) {
            while (curr != null) {
                stack.add(curr)
                curr = curr.left
            }
            curr = stack.removeAt(stack.lastIndex)
            if (found) {
                return curr
            }
            if (curr.`val` == p.`val`) {
                found = true
            }
            curr = curr.right
        }

        return null
    }
}
```

```swift
class Solution {
    func inorderSuccessor(_ root: TreeNode?, _ p: TreeNode?) -> TreeNode? {
        guard let p = p else { return nil }
        var stack = [TreeNode]()
        var curr = root
        var found = false

        while curr != nil || !stack.isEmpty {
            while let node = curr {
                stack.append(node)
                curr = node.left
            }
            let node = stack.removeLast()
            if found {
                return node
            }
            if node.val == p.val {
                found = true
            }
            curr = node.right
        }

        return nil
    }
}
```

```rust
impl Solution {
    pub fn inorder_successor(
        root: Option<Rc<RefCell<TreeNode>>>,
        p: Option<Rc<RefCell<TreeNode>>>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let target = p?.borrow().val;
        let mut stack = Vec::new();
        let mut curr = root;
        let mut found = false;

        while curr.is_some() || !stack.is_empty() {
            while let Some(node) = curr {
                curr = node.borrow().left.clone();
                stack.push(node);
            }
            let node = stack.pop().unwrap();
            if found {
                return Some(node);
            }
            if node.borrow().val == target {
                found = true;
            }
            curr = node.borrow().right.clone();
        }

        None
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode | null} root
     * @param {TreeNode} p
     * @return {TreeNode | null}
     */
    inorderSuccessor(root: TreeNode | null, p: TreeNode): TreeNode | null {
        const stack: TreeNode[] = [];
        let curr: TreeNode | null = root;
        let found = false;

        while (curr !== null || stack.length > 0) {
            while (curr !== null) {
                stack.push(curr);
                curr = curr.left;
            }
            curr = stack.pop()!;
            if (found) {
                return curr;
            }
            if (curr.val === p.val) {
                found = true;
            }
            curr = curr.right;
        }

        return null;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(h)$

> Where $n$ is the number of nodes in the tree and $h$ is the height of the tree ($h$ can be $O(n)$ in the worst case for a skewed tree).

---

## 2. BST Case Analysis (Right Subtree vs. Ancestor)

### Intuition

The inorder successor of `p` in a BST falls into two mutually exclusive cases. If `p` has a right child, the next node in sorted order is simply the leftmost node in `p`'s right subtree—no search from `root` is required. Otherwise, the successor must be the lowest ancestor of `p` for which `p` lies in its left subtree, which we find by walking from `root` down to `p` and remembering the last node where we branched left.

### Algorithm

1. If `p.right` is not `null`:
    - Start at `curr = p.right`.
    - While `curr.left` is not `null`, move `curr = curr.left`.
    - Return `curr`.
2. Otherwise (`p.right` is `null`):
    - Initialize `successor = null` and `curr = root`.
    - While `curr` is not `null` and `curr.val != p.val`:
        - If `curr.val > p.val`, update `successor = curr` and move `curr = curr.left`.
        - Else move `curr = curr.right`.
    - Return `successor`.

::tabs-start

```python
class Solution:
    def inorderSuccessor(self, root: TreeNode, p: TreeNode) -> Optional[TreeNode]:
        if p.right:
            curr = p.right
            while curr.left:
                curr = curr.left
            return curr

        successor = None
        curr = root
        while curr and curr.val != p.val:
            if curr.val > p.val:
                successor = curr
                curr = curr.left
            else:
                curr = curr.right

        return successor
```

```java
class Solution {
    public TreeNode inorderSuccessor(TreeNode root, TreeNode p) {
        if (p.right != null) {
            TreeNode curr = p.right;
            while (curr.left != null) {
                curr = curr.left;
            }
            return curr;
        }

        TreeNode successor = null;
        TreeNode curr = root;
        while (curr != null && curr.val != p.val) {
            if (curr.val > p.val) {
                successor = curr;
                curr = curr.left;
            } else {
                curr = curr.right;
            }
        }

        return successor;
    }
}
```

```cpp
class Solution {
public:
    TreeNode* inorderSuccessor(TreeNode* root, TreeNode* p) {
        if (p->right) {
            TreeNode* curr = p->right;
            while (curr->left) {
                curr = curr->left;
            }
            return curr;
        }

        TreeNode* successor = nullptr;
        TreeNode* curr = root;
        while (curr && curr->val != p->val) {
            if (curr->val > p->val) {
                successor = curr;
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }

        return successor;
    }
};
```

```javascript
class Solution {
    /**
     * @param {TreeNode} root
     * @param {TreeNode} p
     * @return {TreeNode}
     */
    inorderSuccessor(root, p) {
        if (p.right !== null) {
            let curr = p.right;
            while (curr.left !== null) {
                curr = curr.left;
            }
            return curr;
        }

        let successor = null;
        let curr = root;
        while (curr !== null && curr.val !== p.val) {
            if (curr.val > p.val) {
                successor = curr;
                curr = curr.left;
            } else {
                curr = curr.right;
            }
        }

        return successor;
    }
}
```

```csharp
public class Solution {
    public TreeNode InorderSuccessor(TreeNode root, TreeNode p) {
        TreeNode curr;
        if (p.right != null) {
            curr = p.right;
            while (curr.left != null) {
                curr = curr.left;
            }
            return curr;
        }

        TreeNode successor = null;
        curr = root;
        while (curr != null && curr.val != p.val) {
            if (curr.val > p.val) {
                successor = curr;
                curr = curr.left;
            } else {
                curr = curr.right;
            }
        }

        return successor;
    }
}
```

```go
func inorderSuccessor(root *TreeNode, p *TreeNode) *TreeNode {
    if p.Right != nil {
        curr := p.Right
        for curr.Left != nil {
            curr = curr.Left
        }
        return curr
    }

    var successor *TreeNode
    curr := root
    for curr != nil && curr.Val != p.Val {
        if curr.Val > p.Val {
            successor = curr
            curr = curr.Left
        } else {
            curr = curr.Right
        }
    }

    return successor
}
```

```kotlin
class Solution {
    fun inorderSuccessor(root: TreeNode?, p: TreeNode): TreeNode? {
        if (p.right != null) {
            var curr = p.right
            while (curr?.left != null) {
                curr = curr.left
            }
            return curr
        }

        var successor: TreeNode? = null
        var curr = root
        while (curr != null && curr.`val` != p.`val`) {
            if (curr.`val` > p.`val`) {
                successor = curr
                curr = curr.left
            } else {
                curr = curr.right
            }
        }

        return successor
    }
}
```

```swift
class Solution {
    func inorderSuccessor(_ root: TreeNode?, _ p: TreeNode?) -> TreeNode? {
        guard let p = p else { return nil }
        if var curr = p.right {
            while let left = curr.left {
                curr = left
            }
            return curr
        }

        var successor: TreeNode? = nil
        var curr = root
        while let node = curr, node.val != p.val {
            if node.val > p.val {
                successor = node
                curr = node.left
            } else {
                curr = node.right
            }
        }

        return successor
    }
}
```

```rust
impl Solution {
    pub fn inorder_successor(
        root: Option<Rc<RefCell<TreeNode>>>,
        p: Option<Rc<RefCell<TreeNode>>>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let p_node = p?;
        if let Some(mut curr) = p_node.borrow().right.clone() {
            loop {
                let next = curr.borrow().left.clone();
                match next {
                    Some(left) => curr = left,
                    None => return Some(curr),
                }
            }
        }

        let target = p_node.borrow().val;
        let mut curr = root;
        let mut successor = None;
        while let Some(node) = curr {
            let val = node.borrow().val;
            if val == target {
                break;
            } else if val > target {
                curr = node.borrow().left.clone();
                successor = Some(node);
            } else {
                curr = node.borrow().right.clone();
            }
        }

        successor
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode | null} root
     * @param {TreeNode} p
     * @return {TreeNode | null}
     */
    inorderSuccessor(root: TreeNode | null, p: TreeNode): TreeNode | null {
        if (p.right !== null) {
            let curr = p.right;
            while (curr.left !== null) {
                curr = curr.left;
            }
            return curr;
        }

        let successor: TreeNode | null = null;
        let curr: TreeNode | null = root;
        while (curr !== null && curr.val !== p.val) {
            if (curr.val > p.val) {
                successor = curr;
                curr = curr.left;
            } else {
                curr = curr.right;
            }
        }

        return successor;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(h)$
- Space complexity: $O(1)$

> Where $h$ is the height of the BST ($O(\log n)$ for a balanced BST and $O(n)$ in the worst case for a skewed tree).

---

## 3. BST Binary Search (Optimal)

### Intuition

Both cases from the previous approach can be unified into a single top-down binary search from `root`. Whenever the current node's value is strictly greater than `p.val`, it is a valid successor candidate, so we record it and search its left subtree for an even smaller value greater than `p.val`. Whenever the current node's value is less than or equal to `p.val` (including when we land on `p` itself), we discard the left subtree and move right—which naturally enters `p.right` and walks down its leftmost spine if `p.right` exists.

### Algorithm

1. Initialize `successor = null` and `curr = root`.
2. While `curr` is not `null`:
    - If `curr.val > p.val`:
        - Record `successor = curr`.
        - Move `curr = curr.left`.
    - Else (`curr.val <= p.val`):
        - Move `curr = curr.right`.
3. Return `successor`.

::tabs-start

```python
class Solution:
    def inorderSuccessor(self, root: TreeNode, p: TreeNode) -> Optional[TreeNode]:
        successor = None
        curr = root

        while curr:
            if curr.val > p.val:
                successor = curr
                curr = curr.left
            else:
                curr = curr.right

        return successor
```

```java
class Solution {
    public TreeNode inorderSuccessor(TreeNode root, TreeNode p) {
        TreeNode successor = null;
        TreeNode curr = root;

        while (curr != null) {
            if (curr.val > p.val) {
                successor = curr;
                curr = curr.left;
            } else {
                curr = curr.right;
            }
        }

        return successor;
    }
}
```

```cpp
class Solution {
public:
    TreeNode* inorderSuccessor(TreeNode* root, TreeNode* p) {
        TreeNode* successor = nullptr;
        TreeNode* curr = root;

        while (curr) {
            if (curr->val > p->val) {
                successor = curr;
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }

        return successor;
    }
};
```

```javascript
class Solution {
    /**
     * @param {TreeNode} root
     * @param {TreeNode} p
     * @return {TreeNode}
     */
    inorderSuccessor(root, p) {
        let successor = null;
        let curr = root;

        while (curr !== null) {
            if (curr.val > p.val) {
                successor = curr;
                curr = curr.left;
            } else {
                curr = curr.right;
            }
        }

        return successor;
    }
}
```

```csharp
public class Solution {
    public TreeNode InorderSuccessor(TreeNode root, TreeNode p) {
        TreeNode successor = null;
        TreeNode curr = root;

        while (curr != null) {
            if (curr.val > p.val) {
                successor = curr;
                curr = curr.left;
            } else {
                curr = curr.right;
            }
        }

        return successor;
    }
}
```

```go
func inorderSuccessor(root *TreeNode, p *TreeNode) *TreeNode {
    var successor *TreeNode
    curr := root

    for curr != nil {
        if curr.Val > p.Val {
            successor = curr
            curr = curr.Left
        } else {
            curr = curr.Right
        }
    }

    return successor
}
```

```kotlin
class Solution {
    fun inorderSuccessor(root: TreeNode?, p: TreeNode): TreeNode? {
        var successor: TreeNode? = null
        var curr = root

        while (curr != null) {
            if (curr.`val` > p.`val`) {
                successor = curr
                curr = curr.left
            } else {
                curr = curr.right
            }
        }

        return successor
    }
}
```

```swift
class Solution {
    func inorderSuccessor(_ root: TreeNode?, _ p: TreeNode?) -> TreeNode? {
        guard let p = p else { return nil }
        var successor: TreeNode? = nil
        var curr = root

        while let node = curr {
            if node.val > p.val {
                successor = node
                curr = node.left
            } else {
                curr = node.right
            }
        }

        return successor
    }
}
```

```rust
impl Solution {
    pub fn inorder_successor(
        root: Option<Rc<RefCell<TreeNode>>>,
        p: Option<Rc<RefCell<TreeNode>>>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let target = p?.borrow().val;
        let mut curr = root;
        let mut successor = None;

        while let Some(node) = curr {
            if node.borrow().val > target {
                curr = node.borrow().left.clone();
                successor = Some(node);
            } else {
                curr = node.borrow().right.clone();
            }
        }

        successor
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode | null} root
     * @param {TreeNode} p
     * @return {TreeNode | null}
     */
    inorderSuccessor(root: TreeNode | null, p: TreeNode): TreeNode | null {
        let successor: TreeNode | null = null;
        let curr: TreeNode | null = root;

        while (curr !== null) {
            if (curr.val > p.val) {
                successor = curr;
                curr = curr.left;
            } else {
                curr = curr.right;
            }
        }

        return successor;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(h)$
- Space complexity: $O(1)$

> Where $h$ is the height of the BST ($O(\log n)$ for a balanced BST and $O(n)$ in the worst case for a skewed tree).

---

## Common Pitfalls

### Stopping Early When Finding `p` in the Unified Search

In the unified BST binary search, breaking out of the loop as soon as `curr.val == p.val` will miss the true successor whenever `p` has a right subtree. Letting the `curr.val <= p.val` branch move to `curr.right` ensures the loop enters `p.right` and finds its leftmost node automatically.

### Returning `p.right` Instead of Its Leftmost Descendant

When `p` has a right child, `p.right` itself is only the successor if it has no left child. Always walk as far left as possible from `p.right` to find the minimum value strictly greater than `p.val`.

### Using Recursion on Skewed BSTs

A BST with up to `10,000` nodes can degenerate into a linked list of depth `10,000`, which triggers a stack overflow in recursive implementations under default recursion limits. Prefer iterative loops or an explicit stack to handle worst-case tree heights safely.
