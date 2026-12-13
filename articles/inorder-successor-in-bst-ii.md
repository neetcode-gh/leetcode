## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search Tree (BST) Properties** - Knowing that an inorder traversal visits nodes in strictly ascending order
- **Parent Pointers in Trees** - Navigating upward from a node to its ancestors without starting from the root
- **Iterative Tree Traversal** - Using a stack or pointer chasing to traverse trees without recursion

---

## 1. Walk to Root and Inorder Traversal

### Intuition

Since we are not given the `root` of the BST, we can first climb upward via `parent` pointers until we reach the root (the unique node with `parent == null`). Once we have the root, an inorder traversal visits every node in strictly ascending order. The first node visited immediately after the target `node` is its inorder successor.

### Algorithm

1. If `node` is `null`, return `null`.
2. Climb up from `node` using `parent` pointers until `root.parent` is `null`.
3. Perform an iterative inorder traversal starting from `root` using an explicit stack, keeping a boolean flag `found = false`.
4. When popping a node `curr` from the stack:
   - If `found` is `true`, return `curr` immediately.
   - If `curr` is the target `node`, set `found = true`.
   - Advance to `curr.right`.
5. If the traversal finishes without finding a node after `node`, return `null`.

::tabs-start

```python
class Solution:
    def inorderSuccessor(self, node: 'Node') -> 'Optional[Node]':
        if not node:
            return None

        root = node
        while root.parent:
            root = root.parent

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
            if curr is node:
                found = True
            curr = curr.right

        return None
```

```java
class Solution {
    public Node inorderSuccessor(Node node) {
        if (node == null) return null;

        Node root = node;
        while (root.parent != null) {
            root = root.parent;
        }

        Deque<Node> stack = new ArrayDeque<>();
        Node curr = root;
        boolean found = false;

        while (curr != null || !stack.isEmpty()) {
            while (curr != null) {
                stack.push(curr);
                curr = curr.left;
            }
            curr = stack.pop();
            if (found) return curr;
            if (curr == node) found = true;
            curr = curr.right;
        }

        return null;
    }
}
```

```cpp
class Solution {
public:
    Node* inorderSuccessor(Node* node) {
        if (!node) return nullptr;

        Node* root = node;
        while (root->parent) {
            root = root->parent;
        }

        stack<Node*> st;
        Node* curr = root;
        bool found = false;

        while (curr || !st.empty()) {
            while (curr) {
                st.push(curr);
                curr = curr->left;
            }
            curr = st.top();
            st.pop();
            if (found) return curr;
            if (curr == node) found = true;
            curr = curr->right;
        }

        return nullptr;
    }
};
```

```javascript
class Solution {
    /**
     * @param {_Node} node
     * @return {_Node}
     */
    inorderSuccessor(node) {
        if (!node) return null;

        let root = node;
        while (root.parent) {
            root = root.parent;
        }

        const stack = [];
        let curr = root;
        let found = false;

        while (curr || stack.length > 0) {
            while (curr) {
                stack.push(curr);
                curr = curr.left;
            }
            curr = stack.pop();
            if (found) return curr;
            if (curr === node) found = true;
            curr = curr.right;
        }

        return null;
    }
}
```

```csharp
public class Solution {
    public Node InorderSuccessor(Node node) {
        if (node == null) return null;

        Node root = node;
        while (root.parent != null) {
            root = root.parent;
        }

        Stack<Node> stack = new Stack<Node>();
        Node curr = root;
        bool found = false;

        while (curr != null || stack.Count > 0) {
            while (curr != null) {
                stack.Push(curr);
                curr = curr.left;
            }
            curr = stack.Pop();
            if (found) return curr;
            if (curr == node) found = true;
            curr = curr.right;
        }

        return null;
    }
}
```

```go
func inorderSuccessor(node *Node) *Node {
    if node == nil {
        return nil
    }

    root := node
    for root.Parent != nil {
        root = root.Parent
    }

    stack := []*Node{}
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
        if curr == node {
            found = true
        }
        curr = curr.Right
    }

    return nil
}
```

```kotlin
class Solution {
    fun inorderSuccessor(node: Node?): Node? {
        if (node == null) return null

        var root: Node = node
        while (root.parent != null) {
            root = root.parent!!
        }

        val stack = ArrayDeque<Node>()
        var curr: Node? = root
        var found = false

        while (curr != null || stack.isNotEmpty()) {
            while (curr != null) {
                stack.addLast(curr)
                curr = curr.left
            }
            curr = stack.removeLast()
            if (found) return curr
            if (curr === node) found = true
            curr = curr.right
        }

        return null
    }
}
```

```swift
class Solution {
    func inorderSuccessor(_ node: Node?) -> Node? {
        guard let target = node else { return nil }

        var root = target
        while let parent = root.parent {
            root = parent
        }

        var stack = [Node]()
        var curr: Node? = root
        var found = false

        while curr != nil || !stack.isEmpty {
            while let c = curr {
                stack.append(c)
                curr = c.left
            }
            let c = stack.removeLast()
            if found { return c }
            if c === target { found = true }
            curr = c.right
        }

        return nil
    }
}
```

```rust
impl Solution {
    pub fn inorder_successor(node: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        let target = node?;

        let mut root = Rc::clone(&target);
        loop {
            let parent = root.borrow().parent.as_ref().and_then(|w| w.upgrade());
            match parent {
                Some(p) => root = p,
                None => break,
            }
        }

        let mut stack: Vec<Rc<RefCell<Node>>> = Vec::new();
        let mut curr = Some(root);
        let mut found = false;

        while curr.is_some() || !stack.is_empty() {
            while let Some(c) = curr {
                let left = c.borrow().left.clone();
                stack.push(c);
                curr = left;
            }
            let c = stack.pop().unwrap();
            if found {
                return Some(c);
            }
            if Rc::ptr_eq(&c, &target) {
                found = true;
            }
            curr = c.borrow().right.clone();
        }

        None
    }
}
```

```typescript
class Solution {
    /**
     * @param {_Node} node
     * @return {_Node}
     */
    inorderSuccessor(node: _Node | null): _Node | null {
        if (!node) return null;

        let root: _Node = node;
        while (root.parent) {
            root = root.parent;
        }

        const stack: _Node[] = [];
        let curr: _Node | null = root;
        let found = false;

        while (curr || stack.length > 0) {
            while (curr) {
                stack.push(curr);
                curr = curr.left;
            }
            curr = stack.pop()!;
            if (found) return curr;
            if (curr === node) found = true;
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

> Where $n$ is the number of nodes in the BST and $h$ is the height of the tree ($O(\log n)$ for a balanced tree, $O(n)$ in the worst case).

---

## 2. Walk to Root and BST Search

### Intuition

Instead of traversing the entire tree, we can exploit the BST ordering property. After climbing to `root`, we search downward for the smallest node whose value is strictly greater than `node.val`. Whenever we encounter a node with `curr.val > node.val`, it is a valid candidate for the successor, so we record it and continue searching its left subtree for an even smaller valid candidate; otherwise we move right.

### Algorithm

1. If `node` is `null`, return `null`.
2. Climb up from `node` via `parent` pointers until reaching `root`.
3. Initialize `successor = null` and `curr = root`.
4. While `curr` is not `null`:
   - If `curr.val > node.val`, update `successor = curr` and move `curr = curr.left`.
   - Otherwise, move `curr = curr.right`.
5. Return `successor`.

::tabs-start

```python
class Solution:
    def inorderSuccessor(self, node: 'Node') -> 'Optional[Node]':
        if not node:
            return None

        root = node
        while root.parent:
            root = root.parent

        successor = None
        curr = root
        while curr:
            if curr.val > node.val:
                successor = curr
                curr = curr.left
            else:
                curr = curr.right

        return successor
```

```java
class Solution {
    public Node inorderSuccessor(Node node) {
        if (node == null) return null;

        Node root = node;
        while (root.parent != null) {
            root = root.parent;
        }

        Node successor = null;
        Node curr = root;
        while (curr != null) {
            if (curr.val > node.val) {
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
    Node* inorderSuccessor(Node* node) {
        if (!node) return nullptr;

        Node* root = node;
        while (root->parent) {
            root = root->parent;
        }

        Node* successor = nullptr;
        Node* curr = root;
        while (curr) {
            if (curr->val > node->val) {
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
     * @param {_Node} node
     * @return {_Node}
     */
    inorderSuccessor(node) {
        if (!node) return null;

        let root = node;
        while (root.parent) {
            root = root.parent;
        }

        let successor = null;
        let curr = root;
        while (curr) {
            if (curr.val > node.val) {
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
    public Node InorderSuccessor(Node node) {
        if (node == null) return null;

        Node root = node;
        while (root.parent != null) {
            root = root.parent;
        }

        Node successor = null;
        Node curr = root;
        while (curr != null) {
            if (curr.val > node.val) {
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
func inorderSuccessor(node *Node) *Node {
    if node == nil {
        return nil
    }

    root := node
    for root.Parent != nil {
        root = root.Parent
    }

    var successor *Node
    curr := root
    for curr != nil {
        if curr.Val > node.Val {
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
    fun inorderSuccessor(node: Node?): Node? {
        if (node == null) return null

        var root: Node = node
        while (root.parent != null) {
            root = root.parent!!
        }

        var successor: Node? = null
        var curr: Node? = root
        while (curr != null) {
            if (curr.`val` > node.`val`) {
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
    func inorderSuccessor(_ node: Node?) -> Node? {
        guard let target = node else { return nil }

        var root = target
        while let parent = root.parent {
            root = parent
        }

        var successor: Node? = nil
        var curr: Node? = root
        while let c = curr {
            if c.val > target.val {
                successor = c
                curr = c.left
            } else {
                curr = c.right
            }
        }

        return successor
    }
}
```

```rust
impl Solution {
    pub fn inorder_successor(node: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        let target = node?;
        let target_val = target.borrow().val;

        let mut root = Rc::clone(&target);
        loop {
            let parent = root.borrow().parent.as_ref().and_then(|w| w.upgrade());
            match parent {
                Some(p) => root = p,
                None => break,
            }
        }

        let mut successor = None;
        let mut curr = Some(root);
        while let Some(c) = curr {
            let next = if c.borrow().val > target_val {
                successor = Some(Rc::clone(&c));
                c.borrow().left.clone()
            } else {
                c.borrow().right.clone()
            };
            curr = next;
        }

        successor
    }
}
```

```typescript
class Solution {
    /**
     * @param {_Node} node
     * @return {_Node}
     */
    inorderSuccessor(node: _Node | null): _Node | null {
        if (!node) return null;

        let root: _Node = node;
        while (root.parent) {
            root = root.parent;
        }

        let successor: _Node | null = null;
        let curr: _Node | null = root;
        while (curr) {
            if (curr.val > node.val) {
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

> Where $h$ is the height of the BST ($O(\log n)$ for a balanced tree, $O(n)$ in the worst case).

---

## 3. Direct Subtree and Parent Traversal (Optimal)

### Intuition

We do not need to climb all the way to the root or inspect any node values at all, which directly satisfies the follow-up constraint. There are only two cases for where the inorder successor of `node` can reside:

- If `node` has a right child, the successor is the **leftmost** node in its right subtree.
- Otherwise, `node` has no right subtree, so its successor must be the lowest ancestor for which `node` lies in the ancestor's **left** subtree. Walking upward while the current node is the right child of its parent stops right at that ancestor (or `null` if `node` is the maximum node in the tree).

### Algorithm

1. If `node` is `null`, return `null`.
2. If `node.right` is not `null`:
   - Move `node = node.right`.
   - While `node.left` is not `null`, move `node = node.left`.
   - Return `node`.
3. Otherwise (`node.right` is `null`):
   - While `node.parent` is not `null` and `node` is equal to `node.parent.right`, move `node = node.parent`.
   - Return `node.parent`.

::tabs-start

```python
class Solution:
    def inorderSuccessor(self, node: 'Node') -> 'Optional[Node]':
        if not node:
            return None

        if node.right:
            node = node.right
            while node.left:
                node = node.left
            return node

        while node.parent and node is node.parent.right:
            node = node.parent
        return node.parent
```

```java
class Solution {
    public Node inorderSuccessor(Node node) {
        if (node == null) return null;

        if (node.right != null) {
            node = node.right;
            while (node.left != null) {
                node = node.left;
            }
            return node;
        }

        while (node.parent != null && node == node.parent.right) {
            node = node.parent;
        }
        return node.parent;
    }
}
```

```cpp
class Solution {
public:
    Node* inorderSuccessor(Node* node) {
        if (!node) return nullptr;

        if (node->right) {
            node = node->right;
            while (node->left) {
                node = node->left;
            }
            return node;
        }

        while (node->parent && node == node->parent->right) {
            node = node->parent;
        }
        return node->parent;
    }
};
```

```javascript
class Solution {
    /**
     * @param {_Node} node
     * @return {_Node}
     */
    inorderSuccessor(node) {
        if (!node) return null;

        if (node.right) {
            node = node.right;
            while (node.left) {
                node = node.left;
            }
            return node;
        }

        while (node.parent && node === node.parent.right) {
            node = node.parent;
        }
        return node.parent;
    }
}
```

```csharp
public class Solution {
    public Node InorderSuccessor(Node node) {
        if (node == null) return null;

        if (node.right != null) {
            node = node.right;
            while (node.left != null) {
                node = node.left;
            }
            return node;
        }

        while (node.parent != null && node == node.parent.right) {
            node = node.parent;
        }
        return node.parent;
    }
}
```

```go
func inorderSuccessor(node *Node) *Node {
    if node == nil {
        return nil
    }

    if node.Right != nil {
        node = node.Right
        for node.Left != nil {
            node = node.Left
        }
        return node
    }

    for node.Parent != nil && node == node.Parent.Right {
        node = node.Parent
    }
    return node.Parent
}
```

```kotlin
class Solution {
    fun inorderSuccessor(node: Node?): Node? {
        var curr = node ?: return null

        if (curr.right != null) {
            curr = curr.right!!
            while (curr.left != null) {
                curr = curr.left!!
            }
            return curr
        }

        while (curr.parent != null && curr === curr.parent?.right) {
            curr = curr.parent!!
        }
        return curr.parent
    }
}
```

```swift
class Solution {
    func inorderSuccessor(_ node: Node?) -> Node? {
        guard var curr = node else { return nil }

        if var right = curr.right {
            while let left = right.left {
                right = left
            }
            return right
        }

        while let parent = curr.parent, curr === parent.right {
            curr = parent
        }
        return curr.parent
    }
}
```

```rust
impl Solution {
    pub fn inorder_successor(node: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        let mut curr = node?;

        if let Some(mut right) = curr.borrow().right.clone() {
            loop {
                let left = right.borrow().left.clone();
                match left {
                    Some(l) => right = l,
                    None => return Some(right),
                }
            }
        }

        loop {
            let parent = curr.borrow().parent.as_ref().and_then(|w| w.upgrade());
            match parent {
                Some(p) => {
                    let is_right_child = p
                        .borrow()
                        .right
                        .as_ref()
                        .map_or(false, |r| Rc::ptr_eq(r, &curr));
                    if is_right_child {
                        curr = p;
                    } else {
                        return Some(p);
                    }
                }
                None => return None,
            }
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {_Node} node
     * @return {_Node}
     */
    inorderSuccessor(node: _Node | null): _Node | null {
        if (!node) return null;

        if (node.right) {
            node = node.right;
            while (node.left) {
                node = node.left;
            }
            return node;
        }

        while (node.parent && node === node.parent.right) {
            node = node.parent;
        }
        return node.parent;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(h)$
- Space complexity: $O(1)$

> Where $h$ is the height of the BST ($O(\log n)$ for a balanced tree, $O(n)$ in the worst case).

---

## Common Pitfalls

### Returning `node.right` Directly Instead of Its Leftmost Descendant

When `node.right` exists, it is tempting to return `node.right` immediately, which fails whenever `node.right` has a left subtree. You must keep following `left` pointers from `node.right` until `left` is `null` to find the smallest node greater than `node`.

### Only Checking the Immediate Parent When `node.right` Is `null`

If `node` is a right child of its parent, that immediate parent has a smaller value than `node` and cannot be the successor. You must continue climbing up `parent` pointers as long as `node == node.parent.right`, stopping only when `node` becomes a left child or you reach the root (whose `parent` is `null`).
