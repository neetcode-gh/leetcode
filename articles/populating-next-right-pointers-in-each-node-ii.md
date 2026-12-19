## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Tree Structure** - Each node has `left`, `right` and `next` pointers, and the tree can be missing children anywhere
- **Breadth-First Search (BFS)** - Level-order traversal with a queue groups nodes by depth
- **Linked List Traversal** - Walking a chain of `next` pointers and appending with a dummy head and a tail pointer

---

## 1. Breadth First Search

### Intuition

Nodes on the same level are exactly the nodes a level-order traversal visits together. If we process the tree one level at a time, then every node except the last one in a level should point to the node that comes right after it in that level.

It does not matter which parents are missing a child, because the queue only contains nodes that really exist. Whatever follows a node in the level is its right neighbor.

### Algorithm

1. If `root` is `null`, return `null`.
2. Put `root` in a queue.
3. While the queue is not empty:
    - Let `size` be the number of nodes currently in the queue; these are exactly one level.
    - Remove `size` nodes one by one. For the node at position `i`:
        - If `i < size - 1`, set its `next` to the node now at the front of the queue.
        - Add its `left` and `right` children to the queue if they exist.
4. Return `root`.

::tabs-start

```python
"""
# Definition for a Node.
class Node:
    def __init__(self, val: int = 0, left: 'Node' = None, right: 'Node' = None, next: 'Node' = None):
        self.val = val
        self.left = left
        self.right = right
        self.next = next
"""
class Solution:
    def connect(self, root: 'Optional[Node]') -> 'Optional[Node]':
        if not root:
            return None

        q = deque([root])
        while q:
            size = len(q)
            for i in range(size):
                node = q.popleft()
                if i < size - 1:
                    node.next = q[0]
                if node.left:
                    q.append(node.left)
                if node.right:
                    q.append(node.right)

        return root
```

```java
/*
// Definition for a Node.
class Node {
    public int val;
    public Node left;
    public Node right;
    public Node next;

    public Node() {}
    
    public Node(int _val) {
        val = _val;
    }

    public Node(int _val, Node _left, Node _right, Node _next) {
        val = _val;
        left = _left;
        right = _right;
        next = _next;
    }
}
*/
public class Solution {
    public Node connect(Node root) {
        if (root == null) {
            return null;
        }

        Queue<Node> q = new LinkedList<>();
        q.add(root);

        while (!q.isEmpty()) {
            int size = q.size();
            for (int i = 0; i < size; i++) {
                Node node = q.poll();
                if (i < size - 1) {
                    node.next = q.peek();
                }
                if (node.left != null) {
                    q.add(node.left);
                }
                if (node.right != null) {
                    q.add(node.right);
                }
            }
        }

        return root;
    }
}
```

```cpp
/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;

    Node() : val(0), left(NULL), right(NULL), next(NULL) {}

    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}

    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};
*/
class Solution {
public:
    Node* connect(Node* root) {
        if (!root) {
            return nullptr;
        }

        queue<Node*> q;
        q.push(root);

        while (!q.empty()) {
            int size = q.size();
            for (int i = 0; i < size; i++) {
                Node* node = q.front();
                q.pop();
                if (i < size - 1) {
                    node->next = q.front();
                }
                if (node->left) {
                    q.push(node->left);
                }
                if (node->right) {
                    q.push(node->right);
                }
            }
        }

        return root;
    }
};
```

```javascript
/**
 * Definition for a binary tree node.
 * class Node {
 *     constructor(val = 0, left = null, right = null, next = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *         this.next = next;
 *     }
 * }
 */
class Solution {
    /**
     * @param {Node} root
     * @return {Node}
     */
    connect(root) {
        if (!root) {
            return null;
        }

        let level = [root];
        while (level.length > 0) {
            const nextLevel = [];
            for (let i = 0; i < level.length; i++) {
                const node = level[i];
                if (i < level.length - 1) {
                    node.next = level[i + 1];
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

        return root;
    }
}
```

```csharp
/*
// Definition for a Node.
public class Node {
    public int val;
    public Node left;
    public Node right;
    public Node next;

    public Node() {}

    public Node(int _val) {
        val = _val;
    }

    public Node(int _val, Node _left, Node _right, Node _next) {
        val = _val;
        left = _left;
        right = _right;
        next = _next;
    }
}
*/
public class Solution {
    public Node Connect(Node root) {
        if (root == null) {
            return null;
        }

        Queue<Node> q = new Queue<Node>();
        q.Enqueue(root);

        while (q.Count > 0) {
            int size = q.Count;
            for (int i = 0; i < size; i++) {
                Node node = q.Dequeue();
                if (i < size - 1) {
                    node.next = q.Peek();
                }
                if (node.left != null) {
                    q.Enqueue(node.left);
                }
                if (node.right != null) {
                    q.Enqueue(node.right);
                }
            }
        }

        return root;
    }
}
```

```go
/**
 * Definition for a Node.
 * type Node struct {
 *     Val int
 *     Left *Node
 *     Right *Node
 *     Next *Node
 * }
 */
func connect(root *Node) *Node {
    if root == nil {
        return nil
    }

    q := []*Node{root}
    for len(q) > 0 {
        size := len(q)
        for i := 0; i < size; i++ {
            node := q[0]
            q = q[1:]
            if i < size-1 {
                node.Next = q[0]
            }
            if node.Left != nil {
                q = append(q, node.Left)
            }
            if node.Right != nil {
                q = append(q, node.Right)
            }
        }
    }

    return root
}
```

```kotlin
/*
// Definition for a Node.
class Node(var `val`: Int) {
    var left: Node? = null
    var right: Node? = null
    var next: Node? = null
}
*/
class Solution {
    fun connect(root: Node?): Node? {
        if (root == null) {
            return null
        }

        val q: Queue<Node> = LinkedList()
        q.offer(root)

        while (q.isNotEmpty()) {
            val size = q.size
            for (i in 0 until size) {
                val node = q.poll()
                if (i < size - 1) {
                    node.next = q.peek()
                }
                node.left?.let { q.offer(it) }
                node.right?.let { q.offer(it) }
            }
        }

        return root
    }
}
```

```swift
/**
 * Definition for a Node.
 * class Node {
 *     var val: Int
 *     var left: Node?
 *     var right: Node?
 *     var next: Node?
 *     init(_ val: Int) {
 *         self.val = val
 *         self.left = nil
 *         self.right = nil
 *         self.next = nil
 *     }
 * }
 */
class Solution {
    func connect(_ root: Node?) -> Node? {
        guard let root = root else { return nil }

        var level = [root]
        while !level.isEmpty {
            var nextLevel = [Node]()
            for i in 0..<level.count {
                let node = level[i]
                if i < level.count - 1 {
                    node.next = level[i + 1]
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

        return root
    }
}
```

```rust
// Definition for a Node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct Node {
//     pub val: i32,
//     pub left: Option<Rc<RefCell<Node>>>,
//     pub right: Option<Rc<RefCell<Node>>>,
//     pub next: Option<Rc<RefCell<Node>>>,
// }
//
// impl Node {
//     #[inline]
//     pub fn new(val: i32) -> Self {
//         Node {
//             val,
//             left: None,
//             right: None,
//             next: None,
//         }
//     }
// }
impl Solution {
    pub fn connect(root: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        let start = match &root {
            Some(node) => node.clone(),
            None => return None,
        };

        let mut q = VecDeque::new();
        q.push_back(start);
        while !q.is_empty() {
            let size = q.len();
            for i in 0..size {
                let node = q.pop_front().unwrap();
                if i < size - 1 {
                    node.borrow_mut().next = q.front().cloned();
                }
                let n = node.borrow();
                if let Some(left) = &n.left {
                    q.push_back(left.clone());
                }
                if let Some(right) = &n.right {
                    q.push_back(right.clone());
                }
            }
        }

        root
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * class Node {
 *     val: number;
 *     left: Node | null;
 *     right: Node | null;
 *     next: Node | null;
 *     constructor(val = 0, left: Node | null = null, right: Node | null = null, next: Node | null = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *         this.next = next;
 *     }
 * }
 */
class Solution {
    /**
     * @param {Node} root
     * @return {Node}
     */
    connect(root: Node | null): Node | null {
        if (!root) {
            return null;
        }

        let level: Node[] = [root];
        while (level.length > 0) {
            const nextLevel: Node[] = [];
            for (let i = 0; i < level.length; i++) {
                const node = level[i];
                if (i < level.length - 1) {
                    node.next = level[i + 1];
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

        return root;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree. The queue can hold a whole level, which may contain about $n / 2$ nodes.

---

## 2. Level by Level Using Next Pointers (Optimal)

### Intuition

Once a level has been connected with `next` pointers, that level is itself a linked list, so we can walk it from left to right without a queue. While walking level `d`, we build the `next` chain for level `d + 1` by appending each child we meet to a tail pointer.

Because a node may have only one child or none, we cannot just link `left` to `right` and jump to the next parent. Appending every existing child to the tail handles all shapes. A dummy node in front of the next level gives us its head without special cases.

### Algorithm

1. Set `head = root`, the first node of the current level.
2. While `head` is not `null`:
    - Create a `dummy` node and set `tail = dummy`.
    - Walk `current` from `head` along the `next` pointers of this level:
        - If `current.left` exists, set `tail.next = current.left` and move `tail` to it.
        - If `current.right` exists, do the same with it.
    - The first node of the next level is `dummy.next`; set `head` to it.
3. Return `root`.

::tabs-start

```python
"""
# Definition for a Node.
class Node:
    def __init__(self, val: int = 0, left: 'Node' = None, right: 'Node' = None, next: 'Node' = None):
        self.val = val
        self.left = left
        self.right = right
        self.next = next
"""
class Solution:
    def connect(self, root: 'Optional[Node]') -> 'Optional[Node]':
        head = root
        while head:
            dummy = Node(0)
            tail = dummy
            current = head
            while current:
                if current.left:
                    tail.next = current.left
                    tail = tail.next
                if current.right:
                    tail.next = current.right
                    tail = tail.next
                current = current.next
            head = dummy.next
        return root
```

```java
/*
// Definition for a Node.
class Node {
    public int val;
    public Node left;
    public Node right;
    public Node next;

    public Node() {}
    
    public Node(int _val) {
        val = _val;
    }

    public Node(int _val, Node _left, Node _right, Node _next) {
        val = _val;
        left = _left;
        right = _right;
        next = _next;
    }
}
*/
public class Solution {
    public Node connect(Node root) {
        Node head = root;
        while (head != null) {
            Node dummy = new Node(0);
            Node tail = dummy;
            for (Node current = head; current != null; current = current.next) {
                if (current.left != null) {
                    tail.next = current.left;
                    tail = tail.next;
                }
                if (current.right != null) {
                    tail.next = current.right;
                    tail = tail.next;
                }
            }
            head = dummy.next;
        }
        return root;
    }
}
```

```cpp
/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;

    Node() : val(0), left(NULL), right(NULL), next(NULL) {}

    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}

    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};
*/
class Solution {
public:
    Node* connect(Node* root) {
        Node* head = root;
        while (head != nullptr) {
            Node dummy(0);
            Node* tail = &dummy;
            for (Node* current = head; current != nullptr; current = current->next) {
                if (current->left != nullptr) {
                    tail->next = current->left;
                    tail = tail->next;
                }
                if (current->right != nullptr) {
                    tail->next = current->right;
                    tail = tail->next;
                }
            }
            head = dummy.next;
        }
        return root;
    }
};
```

```javascript
/**
 * Definition for a binary tree node.
 * class Node {
 *     constructor(val = 0, left = null, right = null, next = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *         this.next = next;
 *     }
 * }
 */
class Solution {
    /**
     * @param {Node} root
     * @return {Node}
     */
    connect(root) {
        let head = root;
        while (head !== null) {
            const dummy = new Node(0);
            let tail = dummy;
            for (let current = head; current !== null; current = current.next) {
                if (current.left !== null) {
                    tail.next = current.left;
                    tail = tail.next;
                }
                if (current.right !== null) {
                    tail.next = current.right;
                    tail = tail.next;
                }
            }
            head = dummy.next;
        }
        return root;
    }
}
```

```csharp
/*
// Definition for a Node.
public class Node {
    public int val;
    public Node left;
    public Node right;
    public Node next;

    public Node() {}

    public Node(int _val) {
        val = _val;
    }

    public Node(int _val, Node _left, Node _right, Node _next) {
        val = _val;
        left = _left;
        right = _right;
        next = _next;
    }
}
*/
public class Solution {
    public Node Connect(Node root) {
        Node head = root;
        while (head != null) {
            Node dummy = new Node(0);
            Node tail = dummy;
            for (Node current = head; current != null; current = current.next) {
                if (current.left != null) {
                    tail.next = current.left;
                    tail = tail.next;
                }
                if (current.right != null) {
                    tail.next = current.right;
                    tail = tail.next;
                }
            }
            head = dummy.next;
        }
        return root;
    }
}
```

```go
/**
 * Definition for a Node.
 * type Node struct {
 *     Val int
 *     Left *Node
 *     Right *Node
 *     Next *Node
 * }
 */
func connect(root *Node) *Node {
    head := root
    for head != nil {
        dummy := &Node{}
        tail := dummy
        for current := head; current != nil; current = current.Next {
            if current.Left != nil {
                tail.Next = current.Left
                tail = tail.Next
            }
            if current.Right != nil {
                tail.Next = current.Right
                tail = tail.Next
            }
        }
        head = dummy.Next
    }
    return root
}
```

```kotlin
/*
// Definition for a Node.
class Node(var `val`: Int) {
    var left: Node? = null
    var right: Node? = null
    var next: Node? = null
}
*/
class Solution {
    fun connect(root: Node?): Node? {
        var head = root
        while (head != null) {
            val dummy = Node(0)
            var tail = dummy
            var current: Node? = head
            while (current != null) {
                current.left?.let {
                    tail.next = it
                    tail = it
                }
                current.right?.let {
                    tail.next = it
                    tail = it
                }
                current = current.next
            }
            head = dummy.next
        }
        return root
    }
}
```

```swift
/**
 * Definition for a Node.
 * class Node {
 *     var val: Int
 *     var left: Node?
 *     var right: Node?
 *     var next: Node?
 *     init(_ val: Int) {
 *         self.val = val
 *         self.left = nil
 *         self.right = nil
 *         self.next = nil
 *     }
 * }
 */
class Solution {
    func connect(_ root: Node?) -> Node? {
        var head = root
        while let levelHead = head {
            let dummy = Node(0)
            var tail = dummy
            var current: Node? = levelHead
            while let node = current {
                if let left = node.left {
                    tail.next = left
                    tail = left
                }
                if let right = node.right {
                    tail.next = right
                    tail = right
                }
                current = node.next
            }
            head = dummy.next
        }
        return root
    }
}
```

```rust
// Definition for a Node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct Node {
//     pub val: i32,
//     pub left: Option<Rc<RefCell<Node>>>,
//     pub right: Option<Rc<RefCell<Node>>>,
//     pub next: Option<Rc<RefCell<Node>>>,
// }
//
// impl Node {
//     #[inline]
//     pub fn new(val: i32) -> Self {
//         Node {
//             val,
//             left: None,
//             right: None,
//             next: None,
//         }
//     }
// }
impl Solution {
    pub fn connect(root: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        let mut head = root.clone();
        while let Some(level_head) = head {
            let dummy = Rc::new(RefCell::new(Node::new(0)));
            let mut tail = dummy.clone();
            let mut current = Some(level_head);
            while let Some(node) = current {
                let (left, right) = {
                    let node_ref = node.borrow();
                    (node_ref.left.clone(), node_ref.right.clone())
                };
                if let Some(left) = left {
                    tail.borrow_mut().next = Some(left.clone());
                    tail = left;
                }
                if let Some(right) = right {
                    tail.borrow_mut().next = Some(right.clone());
                    tail = right;
                }
                current = node.borrow().next.clone();
            }
            head = dummy.borrow_mut().next.take();
        }
        root
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * class Node {
 *     val: number;
 *     left: Node | null;
 *     right: Node | null;
 *     next: Node | null;
 *     constructor(val = 0, left: Node | null = null, right: Node | null = null, next: Node | null = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *         this.next = next;
 *     }
 * }
 */
class Solution {
    /**
     * @param {Node} root
     * @return {Node}
     */
    connect(root: Node | null): Node | null {
        let head = root;
        while (head !== null) {
            const dummy = new Node(0);
            let tail: Node = dummy;
            for (
                let current: Node | null = head;
                current !== null;
                current = current.next
            ) {
                if (current.left !== null) {
                    tail.next = current.left;
                    tail = current.left;
                }
                if (current.right !== null) {
                    tail.next = current.right;
                    tail = current.right;
                }
            }
            head = dummy.next;
        }
        return root;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the number of nodes in the tree. Only a constant number of pointers are used, since the `next` pointers we create double as the queue.

---

## Common Pitfalls

### Assuming Every Node Has Two Children

Linking `node.left.next = node.right` only works for perfect trees. Here a node may have just one child or none, so a child's neighbor can belong to a different parent further along the level.

### Connecting Across Levels

The last node of a level must keep `next = null`. When using a queue, only link a node to the front of the queue while there are still nodes of the same level left to process; otherwise it would point to the first node of the next level.

### Losing the Head of the Next Level

While appending children, you need to remember where the next level starts. Without a dummy node, forgetting to record the first child you attach (or skipping levels whose first node has no children) leaves you without a starting point for the next iteration.
