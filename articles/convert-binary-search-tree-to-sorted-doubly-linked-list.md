## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search Tree (BST) Inorder Traversal** - Visiting BST nodes in strictly ascending order
- **Circular Doubly-Linked Lists** - Linking `left` (predecessor) and `right` (successor) pointers, including closing the loop between head and tail
- **Tree Rotations** - Right-rotating nodes in place to flatten a BST without extra memory

---

## 1. Recursive Inorder Traversal (DFS)

### Intuition

An inorder traversal (`left -> node -> right`) of a Binary Search Tree visits every node in sorted ascending order. As we visit each node, we can rewire its pointers in place to extend a doubly-linked list by tracking two pointers: `first` (the smallest node, recorded once) and `last` (the most recently visited node). After the traversal finishes, we connect `last` and `first` to make the doubly-linked list circular.

### Algorithm

1. If `root` is `null`, return `null`.
2. Initialize `first = null` and `last = null`.
3. Define a recursive `dfs(node)` function:
   - If `node` is `null`, return.
   - Recursively traverse `node.left`.
   - If `last` is not `null`, link `last.right = node` and `node.left = last`; otherwise, set `first = node`.
   - Update `last = node`.
   - Recursively traverse `node.right`.
4. Call `dfs(root)`.
5. Close the circular list by setting `last.right = first` and `first.left = last`.
6. Return `first`.

::tabs-start

```python
class Solution:
    def treeToDoublyList(self, root: 'Optional[Node]') -> 'Optional[Node]':
        if not root:
            return None

        first = last = None

        def dfs(node: 'Optional[Node]') -> None:
            nonlocal first, last
            if not node:
                return
            dfs(node.left)
            if last:
                last.right = node
                node.left = last
            else:
                first = node
            last = node
            dfs(node.right)

        dfs(root)
        last.right = first
        first.left = last
        return first
```

```java
class Solution {
    private Node first;
    private Node last;

    public Node treeToDoublyList(Node root) {
        if (root == null) return null;

        first = null;
        last = null;
        dfs(root);

        last.right = first;
        first.left = last;
        return first;
    }

    private void dfs(Node node) {
        if (node == null) return;
        dfs(node.left);
        if (last != null) {
            last.right = node;
            node.left = last;
        } else {
            first = node;
        }
        last = node;
        dfs(node.right);
    }
}
```

```cpp
class Solution {
private:
    Node* first = nullptr;
    Node* last = nullptr;

    void dfs(Node* node) {
        if (!node) return;
        dfs(node->left);
        if (last) {
            last->right = node;
            node->left = last;
        } else {
            first = node;
        }
        last = node;
        dfs(node->right);
    }

public:
    Node* treeToDoublyList(Node* root) {
        if (!root) return nullptr;

        first = nullptr;
        last = nullptr;
        dfs(root);

        last->right = first;
        first->left = last;
        return first;
    }
};
```

```javascript
class Solution {
    /**
     * @param {_Node} root
     * @return {_Node}
     */
    treeToDoublyList(root) {
        if (!root) return null;

        let first = null;
        let last = null;

        const dfs = (node) => {
            if (!node) return;
            dfs(node.left);
            if (last) {
                last.right = node;
                node.left = last;
            } else {
                first = node;
            }
            last = node;
            dfs(node.right);
        };

        dfs(root);
        last.right = first;
        first.left = last;
        return first;
    }
}
```

```csharp
public class Solution {
    private Node first;
    private Node last;

    public Node treeToDoublyList(Node root) {
        if (root == null) return null;

        first = null;
        last = null;
        Dfs(root);

        last.right = first;
        first.left = last;
        return first;
    }

    private void Dfs(Node node) {
        if (node == null) return;
        Dfs(node.left);
        if (last != null) {
            last.right = node;
            node.left = last;
        } else {
            first = node;
        }
        last = node;
        Dfs(node.right);
    }
}
```

```go
func treeToDoublyList(root *Node) *Node {
    if root == nil {
        return nil
    }

    var first, last *Node
    var dfs func(node *Node)
    dfs = func(node *Node) {
        if node == nil {
            return
        }
        dfs(node.Left)
        if last != nil {
            last.Right = node
            node.Left = last
        } else {
            first = node
        }
        last = node
        dfs(node.Right)
    }

    dfs(root)
    last.Right = first
    first.Left = last
    return first
}
```

```kotlin
class Solution {
    fun treeToDoublyList(root: Node?): Node? {
        if (root == null) return null

        var first: Node? = null
        var last: Node? = null

        fun dfs(node: Node?) {
            if (node == null) return
            dfs(node.left)
            if (last != null) {
                last!!.right = node
                node.left = last
            } else {
                first = node
            }
            last = node
            dfs(node.right)
        }

        dfs(root)
        last!!.right = first
        first!!.left = last
        return first
    }
}
```

```swift
class Solution {
    func treeToDoublyList(_ root: Node?) -> Node? {
        guard let root = root else { return nil }

        var first: Node? = nil
        var last: Node? = nil

        func dfs(_ node: Node?) {
            guard let node = node else { return }
            dfs(node.left)
            if let prev = last {
                prev.right = node
                node.left = prev
            } else {
                first = node
            }
            last = node
            dfs(node.right)
        }

        dfs(root)
        last?.right = first
        first?.left = last
        return first
    }
}
```

```rust
impl Solution {
    pub fn tree_to_doubly_list(root: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        root.as_ref()?;

        let mut first: Option<Rc<RefCell<Node>>> = None;
        let mut last: Option<Rc<RefCell<Node>>> = None;

        Self::dfs(root, &mut first, &mut last);

        if let (Some(f), Some(l)) = (&first, &last) {
            l.borrow_mut().right = Some(Rc::clone(f));
            f.borrow_mut().left = Some(Rc::clone(l));
        }

        first
    }

    fn dfs(
        node: Option<Rc<RefCell<Node>>>,
        first: &mut Option<Rc<RefCell<Node>>>,
        last: &mut Option<Rc<RefCell<Node>>>,
    ) {
        let Some(curr) = node else { return };
        let left = curr.borrow().left.clone();
        let right = curr.borrow().right.clone();

        Self::dfs(left, first, last);

        if let Some(prev) = last {
            prev.borrow_mut().right = Some(Rc::clone(&curr));
            curr.borrow_mut().left = Some(Rc::clone(prev));
        } else {
            *first = Some(Rc::clone(&curr));
        }
        *last = Some(curr);

        Self::dfs(right, first, last);
    }
}
```

```typescript
class Solution {
    /**
     * @param {_Node} root
     * @return {_Node}
     */
    treeToDoublyList(root: _Node | null): _Node | null {
        if (!root) return null;

        let first: _Node | null = null;
        let last: _Node | null = null;

        const dfs = (node: _Node | null): void => {
            if (!node) return;
            dfs(node.left);
            if (last) {
                last.right = node;
                node.left = last;
            } else {
                first = node;
            }
            last = node;
            dfs(node.right);
        };

        dfs(root);
        last!.right = first;
        first!.left = last;
        return first;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(h)$

> Where $n$ is the number of nodes in the BST and $h$ is the height of the tree ($O(\log n)$ for a balanced tree, $O(n)$ in the worst case for a skewed tree).

---

## 2. Iterative Inorder Traversal (Stack)

### Intuition

We can perform the exact same inorder linking iteratively using an explicit stack instead of recursion. This eliminates recursion call-stack overhead and avoids stack overflow on deeply skewed BSTs while preserving the same $O(n)$ time complexity.

### Algorithm

1. If `root` is `null`, return `null`.
2. Initialize an empty `stack`, `curr = root`, `first = null`, and `last = null`.
3. While `curr` is not `null` or `stack` is not empty:
   - Push `curr` and all its left descendants onto `stack`.
   - Pop the top node into `curr`.
   - If `last` is not `null`, link `last.right = curr` and `curr.left = last`; otherwise, set `first = curr`.
   - Update `last = curr` and move `curr = curr.right`.
4. Connect `last.right = first` and `first.left = last`, then return `first`.

::tabs-start

```python
class Solution:
    def treeToDoublyList(self, root: 'Optional[Node]') -> 'Optional[Node]':
        if not root:
            return None

        stack = []
        curr = root
        first = last = None

        while curr or stack:
            while curr:
                stack.append(curr)
                curr = curr.left
            curr = stack.pop()
            if last:
                last.right = curr
                curr.left = last
            else:
                first = curr
            last = curr
            curr = curr.right

        last.right = first
        first.left = last
        return first
```

```java
class Solution {
    public Node treeToDoublyList(Node root) {
        if (root == null) return null;

        Deque<Node> stack = new ArrayDeque<>();
        Node curr = root;
        Node first = null;
        Node last = null;

        while (curr != null || !stack.isEmpty()) {
            while (curr != null) {
                stack.push(curr);
                curr = curr.left;
            }
            curr = stack.pop();
            if (last != null) {
                last.right = curr;
                curr.left = last;
            } else {
                first = curr;
            }
            last = curr;
            curr = curr.right;
        }

        last.right = first;
        first.left = last;
        return first;
    }
}
```

```cpp
class Solution {
public:
    Node* treeToDoublyList(Node* root) {
        if (!root) return nullptr;

        stack<Node*> st;
        Node* curr = root;
        Node* first = nullptr;
        Node* last = nullptr;

        while (curr || !st.empty()) {
            while (curr) {
                st.push(curr);
                curr = curr->left;
            }
            curr = st.top();
            st.pop();
            if (last) {
                last->right = curr;
                curr->left = last;
            } else {
                first = curr;
            }
            last = curr;
            curr = curr->right;
        }

        last->right = first;
        first->left = last;
        return first;
    }
};
```

```javascript
class Solution {
    /**
     * @param {_Node} root
     * @return {_Node}
     */
    treeToDoublyList(root) {
        if (!root) return null;

        const stack = [];
        let curr = root;
        let first = null;
        let last = null;

        while (curr || stack.length > 0) {
            while (curr) {
                stack.push(curr);
                curr = curr.left;
            }
            curr = stack.pop();
            if (last) {
                last.right = curr;
                curr.left = last;
            } else {
                first = curr;
            }
            last = curr;
            curr = curr.right;
        }

        last.right = first;
        first.left = last;
        return first;
    }
}
```

```csharp
public class Solution {
    public Node treeToDoublyList(Node root) {
        if (root == null) return null;

        Stack<Node> stack = new Stack<Node>();
        Node curr = root;
        Node first = null;
        Node last = null;

        while (curr != null || stack.Count > 0) {
            while (curr != null) {
                stack.Push(curr);
                curr = curr.left;
            }
            curr = stack.Pop();
            if (last != null) {
                last.right = curr;
                curr.left = last;
            } else {
                first = curr;
            }
            last = curr;
            curr = curr.right;
        }

        last.right = first;
        first.left = last;
        return first;
    }
}
```

```go
func treeToDoublyList(root *Node) *Node {
    if root == nil {
        return nil
    }

    stack := []*Node{}
    curr := root
    var first, last *Node

    for curr != nil || len(stack) > 0 {
        for curr != nil {
            stack = append(stack, curr)
            curr = curr.Left
        }
        curr = stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        if last != nil {
            last.Right = curr
            curr.Left = last
        } else {
            first = curr
        }
        last = curr
        curr = curr.Right
    }

    last.Right = first
    first.Left = last
    return first
}
```

```kotlin
class Solution {
    fun treeToDoublyList(root: Node?): Node? {
        if (root == null) return null

        val stack = ArrayDeque<Node>()
        var curr: Node? = root
        var first: Node? = null
        var last: Node? = null

        while (curr != null || stack.isNotEmpty()) {
            while (curr != null) {
                stack.addLast(curr)
                curr = curr.left
            }
            curr = stack.removeLast()
            if (last != null) {
                last.right = curr
                curr.left = last
            } else {
                first = curr
            }
            last = curr
            curr = curr.right
        }

        last!!.right = first
        first!!.left = last
        return first
    }
}
```

```swift
class Solution {
    func treeToDoublyList(_ root: Node?) -> Node? {
        guard let root = root else { return nil }

        var stack = [Node]()
        var curr: Node? = root
        var first: Node? = nil
        var last: Node? = nil

        while curr != nil || !stack.isEmpty {
            while let c = curr {
                stack.append(c)
                curr = c.left
            }
            let c = stack.removeLast()
            if let prev = last {
                prev.right = c
                c.left = prev
            } else {
                first = c
            }
            last = c
            curr = c.right
        }

        last?.right = first
        first?.left = last
        return first
    }
}
```

```rust
impl Solution {
    pub fn tree_to_doubly_list(root: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        root.as_ref()?;

        let mut stack: Vec<Rc<RefCell<Node>>> = Vec::new();
        let mut curr = root;
        let mut first: Option<Rc<RefCell<Node>>> = None;
        let mut last: Option<Rc<RefCell<Node>>> = None;

        while curr.is_some() || !stack.is_empty() {
            while let Some(c) = curr {
                let left = c.borrow().left.clone();
                stack.push(c);
                curr = left;
            }
            let c = stack.pop().unwrap();
            let right = c.borrow().right.clone();
            if let Some(ref prev) = last {
                prev.borrow_mut().right = Some(Rc::clone(&c));
                c.borrow_mut().left = Some(Rc::clone(prev));
            } else {
                first = Some(Rc::clone(&c));
            }
            last = Some(c);
            curr = right;
        }

        if let (Some(f), Some(l)) = (&first, &last) {
            l.borrow_mut().right = Some(Rc::clone(f));
            f.borrow_mut().left = Some(Rc::clone(l));
        }

        first
    }
}
```

```typescript
class Solution {
    /**
     * @param {_Node} root
     * @return {_Node}
     */
    treeToDoublyList(root: _Node | null): _Node | null {
        if (!root) return null;

        const stack: _Node[] = [];
        let curr: _Node | null = root;
        let first: _Node | null = null;
        let last: _Node | null = null;

        while (curr || stack.length > 0) {
            while (curr) {
                stack.push(curr);
                curr = curr.left;
            }
            curr = stack.pop()!;
            if (last) {
                last.right = curr;
                curr.left = last;
            } else {
                first = curr;
            }
            last = curr;
            curr = curr.right;
        }

        last!.right = first;
        first!.left = last;
        return first;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(h)$

> Where $n$ is the number of nodes in the BST and $h$ is the height of the tree ($O(\log n)$ for a balanced tree, $O(n)$ in the worst case).

---

## 3. In-Place Tree Rotation (Constant Space)

### Intuition

To eliminate the $O(h)$ stack entirely, we can flatten the BST into a right-skewed chain using in-place right rotations (as in the Day-Stout-Warren vine construction). Whenever `curr` has a left child `left`, right-rotating `left` above `curr` preserves the BST inorder sequence and moves `left` onto the main right spine. Once `curr.left` is `null`, `curr` is the next node in sorted order: `prev.right` already points to `curr`, so we simply set `curr.left = prev` and step to `curr.right`. Every node enters the right spine at most once, guaranteeing $O(n)$ total operations and $O(1)$ auxiliary space.

### Algorithm

1. If `root` is `null`, return `null`.
2. Initialize `first = null`, `prev = null`, and `curr = root`.
3. While `curr` is not `null`:
   - If `curr.left` is not `null`, perform a right rotation:
     - Let `left = curr.left`.
     - Set `curr.left = left.right` and `left.right = curr`.
     - If `prev` is not `null`, update `prev.right = left`.
     - Set `curr = left`.
   - Else (`curr` has no left child, so it is the next smallest unvisited node):
     - If `prev` is not `null`, set `curr.left = prev`; otherwise, set `first = curr`.
     - Advance `prev = curr` and `curr = curr.right`.
4. Close the circular list with `first.left = prev` and `prev.right = first`, then return `first`.

::tabs-start

```python
class Solution:
    def treeToDoublyList(self, root: 'Optional[Node]') -> 'Optional[Node]':
        if not root:
            return None

        first = prev = None
        curr = root

        while curr:
            if curr.left:
                left = curr.left
                curr.left = left.right
                left.right = curr
                if prev:
                    prev.right = left
                curr = left
            else:
                if prev:
                    curr.left = prev
                else:
                    first = curr
                prev = curr
                curr = curr.right

        first.left = prev
        prev.right = first
        return first
```

```java
class Solution {
    public Node treeToDoublyList(Node root) {
        if (root == null) return null;

        Node first = null;
        Node prev = null;
        Node curr = root;

        while (curr != null) {
            if (curr.left != null) {
                Node left = curr.left;
                curr.left = left.right;
                left.right = curr;
                if (prev != null) {
                    prev.right = left;
                }
                curr = left;
            } else {
                if (prev != null) {
                    curr.left = prev;
                } else {
                    first = curr;
                }
                prev = curr;
                curr = curr.right;
            }
        }

        first.left = prev;
        prev.right = first;
        return first;
    }
}
```

```cpp
class Solution {
public:
    Node* treeToDoublyList(Node* root) {
        if (!root) return nullptr;

        Node* first = nullptr;
        Node* prev = nullptr;
        Node* curr = root;

        while (curr) {
            if (curr->left) {
                Node* left = curr->left;
                curr->left = left->right;
                left->right = curr;
                if (prev) {
                    prev->right = left;
                }
                curr = left;
            } else {
                if (prev) {
                    curr->left = prev;
                } else {
                    first = curr;
                }
                prev = curr;
                curr = curr->right;
            }
        }

        first->left = prev;
        prev->right = first;
        return first;
    }
};
```

```javascript
class Solution {
    /**
     * @param {_Node} root
     * @return {_Node}
     */
    treeToDoublyList(root) {
        if (!root) return null;

        let first = null;
        let prev = null;
        let curr = root;

        while (curr) {
            if (curr.left) {
                const left = curr.left;
                curr.left = left.right;
                left.right = curr;
                if (prev) {
                    prev.right = left;
                }
                curr = left;
            } else {
                if (prev) {
                    curr.left = prev;
                } else {
                    first = curr;
                }
                prev = curr;
                curr = curr.right;
            }
        }

        first.left = prev;
        prev.right = first;
        return first;
    }
}
```

```csharp
public class Solution {
    public Node treeToDoublyList(Node root) {
        if (root == null) return null;

        Node first = null;
        Node prev = null;
        Node curr = root;

        while (curr != null) {
            if (curr.left != null) {
                Node left = curr.left;
                curr.left = left.right;
                left.right = curr;
                if (prev != null) {
                    prev.right = left;
                }
                curr = left;
            } else {
                if (prev != null) {
                    curr.left = prev;
                } else {
                    first = curr;
                }
                prev = curr;
                curr = curr.right;
            }
        }

        first.left = prev;
        prev.right = first;
        return first;
    }
}
```

```go
func treeToDoublyList(root *Node) *Node {
    if root == nil {
        return nil
    }

    var first, prev *Node
    curr := root

    for curr != nil {
        if curr.Left != nil {
            left := curr.Left
            curr.Left = left.Right
            left.Right = curr
            if prev != nil {
                prev.Right = left
            }
            curr = left
        } else {
            if prev != nil {
                curr.Left = prev
            } else {
                first = curr
            }
            prev = curr
            curr = curr.Right
        }
    }

    first.Left = prev
    prev.Right = first
    return first
}
```

```kotlin
class Solution {
    fun treeToDoublyList(root: Node?): Node? {
        if (root == null) return null

        var first: Node? = null
        var prev: Node? = null
        var curr: Node? = root

        while (curr != null) {
            if (curr.left != null) {
                val left = curr.left!!
                curr.left = left.right
                left.right = curr
                if (prev != null) {
                    prev.right = left
                }
                curr = left
            } else {
                if (prev != null) {
                    curr.left = prev
                } else {
                    first = curr
                }
                prev = curr
                curr = curr.right
            }
        }

        first!!.left = prev
        prev!!.right = first
        return first
    }
}
```

```swift
class Solution {
    func treeToDoublyList(_ root: Node?) -> Node? {
        guard let root = root else { return nil }

        var first: Node? = nil
        var prev: Node? = nil
        var curr: Node? = root

        while let c = curr {
            if let left = c.left {
                c.left = left.right
                left.right = c
                prev?.right = left
                curr = left
            } else {
                if let p = prev {
                    c.left = p
                } else {
                    first = c
                }
                prev = c
                curr = c.right
            }
        }

        first?.left = prev
        prev?.right = first
        return first
    }
}
```

```rust
impl Solution {
    pub fn tree_to_doubly_list(root: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        root.as_ref()?;

        let mut first: Option<Rc<RefCell<Node>>> = None;
        let mut prev: Option<Rc<RefCell<Node>>> = None;
        let mut curr = root;

        while let Some(c) = curr {
            let left_opt = c.borrow().left.clone();
            if let Some(left) = left_opt {
                let left_right = left.borrow_mut().right.take();
                c.borrow_mut().left = left_right;
                left.borrow_mut().right = Some(Rc::clone(&c));
                if let Some(ref p) = prev {
                    p.borrow_mut().right = Some(Rc::clone(&left));
                }
                curr = Some(left);
            } else {
                if let Some(ref p) = prev {
                    c.borrow_mut().left = Some(Rc::clone(p));
                } else {
                    first = Some(Rc::clone(&c));
                }
                let next = c.borrow().right.clone();
                prev = Some(c);
                curr = next;
            }
        }

        if let (Some(f), Some(p)) = (&first, &prev) {
            f.borrow_mut().left = Some(Rc::clone(p));
            p.borrow_mut().right = Some(Rc::clone(f));
        }

        first
    }
}
```

```typescript
class Solution {
    /**
     * @param {_Node} root
     * @return {_Node}
     */
    treeToDoublyList(root: _Node | null): _Node | null {
        if (!root) return null;

        let first: _Node | null = null;
        let prev: _Node | null = null;
        let curr: _Node | null = root;

        while (curr) {
            if (curr.left) {
                const left = curr.left;
                curr.left = left.right;
                left.right = curr;
                if (prev) {
                    prev.right = left;
                }
                curr = left;
            } else {
                if (prev) {
                    curr.left = prev;
                } else {
                    first = curr;
                }
                prev = curr;
                curr = curr.right;
            }
        }

        first!.left = prev;
        prev!.right = first;
        return first;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the number of nodes in the BST. Each right rotation moves one node onto the right spine at most once, so the loop executes at most $2n - 1$ iterations using only constant extra pointers.

---

## Common Pitfalls

### Forgetting to Handle an Empty Tree or Single-Node Tree

When `root` is `null`, attempting to close the circular list (`last.right = first`) will cause a null pointer exception unless you return `null` early. For a single-node tree, `first` and `last` both refer to `root`, so closing the loop correctly sets `root.left = root` and `root.right = root`.

### Forgetting to Close the Circular Links

Linking adjacent nodes during inorder traversal produces a standard linear doubly-linked list, where `first.left` and `last.right` remain `null`. You must connect `last.right = first` and `first.left = last` after traversal so the list is circular in both directions.
