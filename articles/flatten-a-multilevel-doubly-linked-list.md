## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Doubly Linked Lists** - Every splice has to fix both the `next` and the `prev` pointers
- **Recursion** - Each child list is a smaller copy of the same flattening problem
- **Stacks** - The iterative approach replaces the call stack with an explicit stack

---

## 1. Recursion (DFS)

### Intuition

A node with a child list must be followed by the whole flattened child list, and only then by its old `next`. A child list can have children of its own, so the same job repeats on a smaller list. That calls for recursion.

Let a helper flatten a list and return its **tail**. While walking a list, when we meet a node with a child, we flatten the child list first and get back its tail. Then we splice the child list in between the node and its old `next`: the node points to the child head, and the child tail points to the old `next`. Returning the tail is what lets the caller reconnect the rest of the list without walking it again.

### Algorithm

1. If the list is empty, return it as is. Otherwise call `dfs(head)` and return `head`.
2. In `dfs(head)`, walk a pointer `cur` along the list and remember the last node visited as `tail`.
3. For each `cur`, save `next = cur.next` first.
4. If `cur` has a child:
    - Flatten it with `childTail = dfs(cur.child)`.
    - Set `cur.next = cur.child` and `cur.child.prev = cur`.
    - Set `childTail.next = next`, and if `next` exists set `next.prev = childTail`.
    - Clear `cur.child` and set `tail = childTail`.
5. Otherwise set `tail = cur`.
6. Move to `next` and repeat. When the walk ends, return `tail`.

::tabs-start

```python
"""
# Definition for a Node.
class Node:
    def __init__(self, val, prev=None, next=None, child=None):
        self.val = val
        self.prev = prev
        self.next = next
        self.child = child
"""

class Solution:
    def flatten(self, head: 'Optional[Node]') -> 'Optional[Node]':
        self.dfs(head)
        return head

    def dfs(self, head: 'Optional[Node]') -> 'Optional[Node]':
        cur = head
        tail = None
        while cur:
            nxt = cur.next
            if cur.child:
                child_tail = self.dfs(cur.child)
                cur.next = cur.child
                cur.child.prev = cur
                child_tail.next = nxt
                if nxt:
                    nxt.prev = child_tail
                cur.child = None
                tail = child_tail
            else:
                tail = cur
            cur = nxt
        return tail
```

```java
/*
// Definition for a Node.
class Node {
    public int val;
    public Node prev;
    public Node next;
    public Node child;
};
*/

class Solution {
    public Node flatten(Node head) {
        dfs(head);
        return head;
    }

    private Node dfs(Node head) {
        Node cur = head;
        Node tail = null;
        while (cur != null) {
            Node next = cur.next;
            if (cur.child != null) {
                Node childTail = dfs(cur.child);
                cur.next = cur.child;
                cur.child.prev = cur;
                childTail.next = next;
                if (next != null) {
                    next.prev = childTail;
                }
                cur.child = null;
                tail = childTail;
            } else {
                tail = cur;
            }
            cur = next;
        }
        return tail;
    }
}
```

```cpp
/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* prev;
    Node* next;
    Node* child;
};
*/

class Solution {
public:
    Node* flatten(Node* head) {
        dfs(head);
        return head;
    }

private:
    Node* dfs(Node* head) {
        Node* cur = head;
        Node* tail = nullptr;
        while (cur) {
            Node* next = cur->next;
            if (cur->child) {
                Node* childTail = dfs(cur->child);
                cur->next = cur->child;
                cur->child->prev = cur;
                childTail->next = next;
                if (next) {
                    next->prev = childTail;
                }
                cur->child = nullptr;
                tail = childTail;
            } else {
                tail = cur;
            }
            cur = next;
        }
        return tail;
    }
};
```

```javascript
/**
 * // Definition for a Node.
 * class Node {
 *     constructor(val, prev = null, next = null, child = null) {
 *         this.val = val;
 *         this.prev = prev;
 *         this.next = next;
 *         this.child = child;
 *     }
 * }
 */

class Solution {
    /**
     * @param {Node} head
     * @return {Node}
     */
    flatten(head) {
        this.dfs(head);
        return head;
    }

    /**
     * @param {Node} head
     * @return {Node}
     */
    dfs(head) {
        let cur = head;
        let tail = null;
        while (cur !== null) {
            const next = cur.next;
            if (cur.child !== null) {
                const childTail = this.dfs(cur.child);
                cur.next = cur.child;
                cur.child.prev = cur;
                childTail.next = next;
                if (next !== null) {
                    next.prev = childTail;
                }
                cur.child = null;
                tail = childTail;
            } else {
                tail = cur;
            }
            cur = next;
        }
        return tail;
    }
}
```

```csharp
/*
// Definition for a Node.
public class Node {
    public int val;
    public Node prev;
    public Node next;
    public Node child;
}
*/

public class Solution {
    public Node Flatten(Node head) {
        Dfs(head);
        return head;
    }

    private Node Dfs(Node head) {
        Node cur = head;
        Node tail = null;
        while (cur != null) {
            Node next = cur.next;
            if (cur.child != null) {
                Node childTail = Dfs(cur.child);
                cur.next = cur.child;
                cur.child.prev = cur;
                childTail.next = next;
                if (next != null) {
                    next.prev = childTail;
                }
                cur.child = null;
                tail = childTail;
            } else {
                tail = cur;
            }
            cur = next;
        }
        return tail;
    }
}
```

```go
/**
 * Definition for a Node.
 * type Node struct {
 *     Val int
 *     Prev *Node
 *     Next *Node
 *     Child *Node
 * }
 */

func flatten(head *Node) *Node {
    dfs(head)
    return head
}

func dfs(head *Node) *Node {
    cur := head
    var tail *Node
    for cur != nil {
        next := cur.Next
        if cur.Child != nil {
            childTail := dfs(cur.Child)
            cur.Next = cur.Child
            cur.Child.Prev = cur
            childTail.Next = next
            if next != nil {
                next.Prev = childTail
            }
            cur.Child = nil
            tail = childTail
        } else {
            tail = cur
        }
        cur = next
    }
    return tail
}
```

```kotlin
/**
 * Definition for a Node.
 * class Node(var `val`: Int) {
 *     var prev: Node? = null
 *     var next: Node? = null
 *     var child: Node? = null
 * }
 */

class Solution {
    fun flatten(head: Node?): Node? {
        dfs(head)
        return head
    }

    private fun dfs(head: Node?): Node? {
        var cur = head
        var tail: Node? = null
        while (cur != null) {
            val next = cur.next
            val child = cur.child
            if (child != null) {
                val childTail = dfs(child)!!
                cur.next = child
                child.prev = cur
                childTail.next = next
                next?.prev = childTail
                cur.child = null
                tail = childTail
            } else {
                tail = cur
            }
            cur = next
        }
        return tail
    }
}
```

```swift
/**
 * Definition for a Node.
 * public class Node {
 *     public var val: Int
 *     public var prev: Node?
 *     public var next: Node?
 *     public var child: Node?
 *     public init(_ val: Int) {
 *         self.val = val
 *         self.prev = nil
 *         self.next = nil
 *         self.child = nil
 *     }
 * }
 */

class Solution {
    func flatten(_ head: Node?) -> Node? {
        dfs(head)
        return head
    }

    @discardableResult
    private func dfs(_ head: Node?) -> Node? {
        var cur = head
        var tail: Node? = nil
        while let node = cur {
            let next = node.next
            if let child = node.child {
                let childTail = dfs(child)!
                node.next = child
                child.prev = node
                childTail.next = next
                next?.prev = childTail
                node.child = nil
                tail = childTail
            } else {
                tail = node
            }
            cur = next
        }
        return tail
    }
}
```

```rust
// Definition for a Node.
// pub struct Node {
//     pub val: i32,
//     pub prev: Option<Rc<RefCell<Node>>>,
//     pub next: Option<Rc<RefCell<Node>>>,
//     pub child: Option<Rc<RefCell<Node>>>,
// }
//
// impl Node {
//     #[inline]
//     pub fn new(val: i32) -> Self {
//         Node {
//             val,
//             prev: None,
//             next: None,
//             child: None,
//         }
//     }
// }

use std::rc::Rc;
use std::cell::RefCell;

impl Solution {
    pub fn flatten(head: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        Self::dfs(head.clone());
        head
    }

    fn dfs(head: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        let mut cur = head;
        let mut tail = None;
        while let Some(node) = cur {
            let next = node.borrow().next.clone();
            let child = node.borrow_mut().child.take();
            if let Some(child) = child {
                let child_tail = Self::dfs(Some(child.clone())).unwrap();
                node.borrow_mut().next = Some(child.clone());
                child.borrow_mut().prev = Some(node.clone());
                child_tail.borrow_mut().next = next.clone();
                if let Some(next) = &next {
                    next.borrow_mut().prev = Some(child_tail.clone());
                }
                tail = Some(child_tail);
            } else {
                tail = Some(node.clone());
            }
            cur = next;
        }
        tail
    }
}
```

```typescript
/**
 * // Definition for a Node.
 * class Node {
 *     val: number;
 *     prev: Node | null;
 *     next: Node | null;
 *     child: Node | null;
 *     constructor(val: number, prev: Node | null = null, next: Node | null = null, child: Node | null = null) {
 *         this.val = val;
 *         this.prev = prev;
 *         this.next = next;
 *         this.child = child;
 *     }
 * }
 */

class Solution {
    /**
     * @param {Node} head
     * @return {Node}
     */
    flatten(head: Node | null): Node | null {
        this.dfs(head);
        return head;
    }

    /**
     * @param {Node} head
     * @return {Node}
     */
    dfs(head: Node | null): Node | null {
        let cur = head;
        let tail: Node | null = null;
        while (cur !== null) {
            const next: Node | null = cur.next;
            if (cur.child !== null) {
                const childTail = this.dfs(cur.child)!;
                cur.next = cur.child;
                cur.child.prev = cur;
                childTail.next = next;
                if (next !== null) {
                    next.prev = childTail;
                }
                cur.child = null;
                tail = childTail;
            } else {
                tail = cur;
            }
            cur = next;
        }
        return tail;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the total number of nodes. The space is the recursion stack, which is as deep as the number of nested child levels.

---

## 2. Stack (Iterative DFS)

### Intuition

The flattened order is a preorder walk: visit a node, then everything in its child list, then everything after it on its own level. We can produce that order without recursion by using our own stack.

Pop a node, link it after the previously placed node, then push its `next` first and its `child` second. Because the stack is last-in first-out, the child is popped before the `next`, which is exactly the order we want. Rewiring the pointers as nodes come off the stack builds the flat list as we go.

### Algorithm

1. If `head` is null, return it. Otherwise push `head` on a stack and set `prev` to null.
2. While the stack is not empty:
    - Pop `cur`. If `prev` exists, set `prev.next = cur` and `cur.prev = prev`.
    - If `cur.next` exists, push it.
    - If `cur.child` exists, push it and set `cur.child` to null.
    - Set `prev = cur`.
3. Return `head`. The last node popped already has no `next`, so the list ends correctly.

::tabs-start

```python
"""
# Definition for a Node.
class Node:
    def __init__(self, val, prev=None, next=None, child=None):
        self.val = val
        self.prev = prev
        self.next = next
        self.child = child
"""

class Solution:
    def flatten(self, head: 'Optional[Node]') -> 'Optional[Node]':
        if not head:
            return head

        stack = [head]
        prev = None
        while stack:
            cur = stack.pop()
            if prev:
                prev.next = cur
                cur.prev = prev
            if cur.next:
                stack.append(cur.next)
            if cur.child:
                stack.append(cur.child)
                cur.child = None
            prev = cur
        return head
```

```java
/*
// Definition for a Node.
class Node {
    public int val;
    public Node prev;
    public Node next;
    public Node child;
};
*/

class Solution {
    public Node flatten(Node head) {
        if (head == null) {
            return head;
        }

        Deque<Node> stack = new ArrayDeque<>();
        stack.push(head);
        Node prev = null;
        while (!stack.isEmpty()) {
            Node cur = stack.pop();
            if (prev != null) {
                prev.next = cur;
                cur.prev = prev;
            }
            if (cur.next != null) {
                stack.push(cur.next);
            }
            if (cur.child != null) {
                stack.push(cur.child);
                cur.child = null;
            }
            prev = cur;
        }
        return head;
    }
}
```

```cpp
/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* prev;
    Node* next;
    Node* child;
};
*/

class Solution {
public:
    Node* flatten(Node* head) {
        if (!head) return head;

        stack<Node*> stk;
        stk.push(head);
        Node* prev = nullptr;
        while (!stk.empty()) {
            Node* cur = stk.top();
            stk.pop();
            if (prev) {
                prev->next = cur;
                cur->prev = prev;
            }
            if (cur->next) stk.push(cur->next);
            if (cur->child) {
                stk.push(cur->child);
                cur->child = nullptr;
            }
            prev = cur;
        }
        return head;
    }
};
```

```javascript
/**
 * // Definition for a Node.
 * class Node {
 *     constructor(val, prev = null, next = null, child = null) {
 *         this.val = val;
 *         this.prev = prev;
 *         this.next = next;
 *         this.child = child;
 *     }
 * }
 */

class Solution {
    /**
     * @param {Node} head
     * @return {Node}
     */
    flatten(head) {
        if (head === null) {
            return head;
        }

        const stack = [head];
        let prev = null;
        while (stack.length > 0) {
            const cur = stack.pop();
            if (prev !== null) {
                prev.next = cur;
                cur.prev = prev;
            }
            if (cur.next !== null) {
                stack.push(cur.next);
            }
            if (cur.child !== null) {
                stack.push(cur.child);
                cur.child = null;
            }
            prev = cur;
        }
        return head;
    }
}
```

```csharp
/*
// Definition for a Node.
public class Node {
    public int val;
    public Node prev;
    public Node next;
    public Node child;
}
*/

public class Solution {
    public Node Flatten(Node head) {
        if (head == null) {
            return head;
        }

        Stack<Node> stack = new Stack<Node>();
        stack.Push(head);
        Node prev = null;
        while (stack.Count > 0) {
            Node cur = stack.Pop();
            if (prev != null) {
                prev.next = cur;
                cur.prev = prev;
            }
            if (cur.next != null) {
                stack.Push(cur.next);
            }
            if (cur.child != null) {
                stack.Push(cur.child);
                cur.child = null;
            }
            prev = cur;
        }
        return head;
    }
}
```

```go
/**
 * Definition for a Node.
 * type Node struct {
 *     Val int
 *     Prev *Node
 *     Next *Node
 *     Child *Node
 * }
 */

func flatten(head *Node) *Node {
    if head == nil {
        return head
    }

    stack := []*Node{head}
    var prev *Node
    for len(stack) > 0 {
        cur := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        if prev != nil {
            prev.Next = cur
            cur.Prev = prev
        }
        if cur.Next != nil {
            stack = append(stack, cur.Next)
        }
        if cur.Child != nil {
            stack = append(stack, cur.Child)
            cur.Child = nil
        }
        prev = cur
    }
    return head
}
```

```kotlin
/**
 * Definition for a Node.
 * class Node(var `val`: Int) {
 *     var prev: Node? = null
 *     var next: Node? = null
 *     var child: Node? = null
 * }
 */

class Solution {
    fun flatten(head: Node?): Node? {
        if (head == null) return head

        val stack = ArrayDeque<Node>()
        stack.addLast(head)
        var prev: Node? = null
        while (stack.isNotEmpty()) {
            val cur = stack.removeLast()
            if (prev != null) {
                prev.next = cur
                cur.prev = prev
            }
            cur.next?.let { stack.addLast(it) }
            cur.child?.let {
                stack.addLast(it)
                cur.child = null
            }
            prev = cur
        }
        return head
    }
}
```

```swift
/**
 * Definition for a Node.
 * public class Node {
 *     public var val: Int
 *     public var prev: Node?
 *     public var next: Node?
 *     public var child: Node?
 *     public init(_ val: Int) {
 *         self.val = val
 *         self.prev = nil
 *         self.next = nil
 *         self.child = nil
 *     }
 * }
 */

class Solution {
    func flatten(_ head: Node?) -> Node? {
        guard let head = head else {
            return nil
        }

        var stack: [Node] = [head]
        var prev: Node? = nil
        while let cur = stack.popLast() {
            if let p = prev {
                p.next = cur
                cur.prev = p
            }
            if let next = cur.next {
                stack.append(next)
            }
            if let child = cur.child {
                stack.append(child)
                cur.child = nil
            }
            prev = cur
        }
        return head
    }
}
```

```rust
// Definition for a Node.
// pub struct Node {
//     pub val: i32,
//     pub prev: Option<Rc<RefCell<Node>>>,
//     pub next: Option<Rc<RefCell<Node>>>,
//     pub child: Option<Rc<RefCell<Node>>>,
// }
//
// impl Node {
//     #[inline]
//     pub fn new(val: i32) -> Self {
//         Node {
//             val,
//             prev: None,
//             next: None,
//             child: None,
//         }
//     }
// }

use std::rc::Rc;
use std::cell::RefCell;

impl Solution {
    pub fn flatten(head: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        let mut stack: Vec<Rc<RefCell<Node>>> = Vec::new();
        if let Some(h) = head.clone() {
            stack.push(h);
        }
        let mut prev: Option<Rc<RefCell<Node>>> = None;
        while let Some(cur) = stack.pop() {
            if let Some(p) = &prev {
                p.borrow_mut().next = Some(cur.clone());
                cur.borrow_mut().prev = Some(p.clone());
            }
            let next = cur.borrow().next.clone();
            if let Some(next) = next {
                stack.push(next);
            }
            let child = cur.borrow_mut().child.take();
            if let Some(child) = child {
                stack.push(child);
            }
            prev = Some(cur);
        }
        head
    }
}
```

```typescript
/**
 * // Definition for a Node.
 * class Node {
 *     val: number;
 *     prev: Node | null;
 *     next: Node | null;
 *     child: Node | null;
 *     constructor(val: number, prev: Node | null = null, next: Node | null = null, child: Node | null = null) {
 *         this.val = val;
 *         this.prev = prev;
 *         this.next = next;
 *         this.child = child;
 *     }
 * }
 */

class Solution {
    /**
     * @param {Node} head
     * @return {Node}
     */
    flatten(head: Node | null): Node | null {
        if (head === null) {
            return head;
        }

        const stack: Node[] = [head];
        let prev: Node | null = null;
        while (stack.length > 0) {
            const cur = stack.pop()!;
            if (prev !== null) {
                prev.next = cur;
                cur.prev = prev;
            }
            if (cur.next !== null) {
                stack.push(cur.next);
            }
            if (cur.child !== null) {
                stack.push(cur.child);
                cur.child = null;
            }
            prev = cur;
        }
        return head;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the total number of nodes.

---

## 3. Splice In Place

### Intuition

We do not need a stack if we process nodes left to right and flatten as we go. Walk down the list; whenever the current node has a child list, splice that whole list in right after the current node. The inserted nodes are now part of the main level, so the walk will reach them next, and any children they have will get spliced in when the walk gets to them.

To splice, we need the tail of the child list (its last node on that level) so we can connect it to the old `next`. We find it by following `next` pointers. Each level is scanned for its tail only once, when its parent is spliced in, so the total work stays linear and no extra memory is used.

### Algorithm

1. Start with `node = head`.
2. While `node` is not null:
    - If `node` has a child, find `tail` by following `next` from the child until the end.
    - Set `tail.next = node.next`, and if `node.next` exists set `node.next.prev = tail`.
    - Set `node.next = child` and `child.prev = node`, then set `node.child = null`.
    - Move on with `node = node.next`.
3. Return `head`.

::tabs-start

```python
"""
# Definition for a Node.
class Node:
    def __init__(self, val, prev=None, next=None, child=None):
        self.val = val
        self.prev = prev
        self.next = next
        self.child = child
"""

class Solution:
    def flatten(self, head: 'Optional[Node]') -> 'Optional[Node]':
        node = head
        while node:
            if node.child:
                child = node.child
                tail = child
                while tail.next:
                    tail = tail.next
                tail.next = node.next
                if node.next:
                    node.next.prev = tail
                node.next = child
                child.prev = node
                node.child = None
            node = node.next
        return head
```

```java
/*
// Definition for a Node.
class Node {
    public int val;
    public Node prev;
    public Node next;
    public Node child;
};
*/

class Solution {
    public Node flatten(Node head) {
        Node node = head;
        while (node != null) {
            if (node.child != null) {
                Node child = node.child;
                Node tail = child;
                while (tail.next != null) {
                    tail = tail.next;
                }
                tail.next = node.next;
                if (node.next != null) {
                    node.next.prev = tail;
                }
                node.next = child;
                child.prev = node;
                node.child = null;
            }
            node = node.next;
        }
        return head;
    }
}
```

```cpp
/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* prev;
    Node* next;
    Node* child;
};
*/

class Solution {
public:
    Node* flatten(Node* head) {
        Node* node = head;
        while (node != nullptr) {
            if (node->child != nullptr) {
                Node* child = node->child;
                Node* tail = child;
                while (tail->next != nullptr) {
                    tail = tail->next;
                }
                tail->next = node->next;
                if (node->next != nullptr) {
                    node->next->prev = tail;
                }
                node->next = child;
                child->prev = node;
                node->child = nullptr;
            }
            node = node->next;
        }
        return head;
    }
};
```

```javascript
/**
 * // Definition for a Node.
 * class Node {
 *     constructor(val, prev = null, next = null, child = null) {
 *         this.val = val;
 *         this.prev = prev;
 *         this.next = next;
 *         this.child = child;
 *     }
 * }
 */

class Solution {
    /**
     * @param {Node} head
     * @return {Node}
     */
    flatten(head) {
        let node = head;
        while (node !== null) {
            if (node.child !== null) {
                const child = node.child;
                let tail = child;
                while (tail.next !== null) {
                    tail = tail.next;
                }
                tail.next = node.next;
                if (node.next !== null) {
                    node.next.prev = tail;
                }
                node.next = child;
                child.prev = node;
                node.child = null;
            }
            node = node.next;
        }
        return head;
    }
}
```

```csharp
/*
// Definition for a Node.
public class Node {
    public int val;
    public Node prev;
    public Node next;
    public Node child;
}
*/

public class Solution {
    public Node Flatten(Node head) {
        Node node = head;
        while (node != null) {
            if (node.child != null) {
                Node child = node.child;
                Node tail = child;
                while (tail.next != null) {
                    tail = tail.next;
                }
                tail.next = node.next;
                if (node.next != null) {
                    node.next.prev = tail;
                }
                node.next = child;
                child.prev = node;
                node.child = null;
            }
            node = node.next;
        }
        return head;
    }
}
```

```go
/**
 * Definition for a Node.
 * type Node struct {
 *     Val int
 *     Prev *Node
 *     Next *Node
 *     Child *Node
 * }
 */

func flatten(head *Node) *Node {
    for node := head; node != nil; node = node.Next {
        if node.Child == nil {
            continue
        }
        child := node.Child
        tail := child
        for tail.Next != nil {
            tail = tail.Next
        }
        tail.Next = node.Next
        if node.Next != nil {
            node.Next.Prev = tail
        }
        node.Next = child
        child.Prev = node
        node.Child = nil
    }
    return head
}
```

```kotlin
/**
 * Definition for a Node.
 * class Node(var `val`: Int) {
 *     var prev: Node? = null
 *     var next: Node? = null
 *     var child: Node? = null
 * }
 */

class Solution {
    fun flatten(head: Node?): Node? {
        var node = head
        while (node != null) {
            val child = node.child
            if (child != null) {
                var tail: Node = child
                while (tail.next != null) {
                    tail = tail.next!!
                }
                tail.next = node.next
                node.next?.prev = tail
                node.next = child
                child.prev = node
                node.child = null
            }
            node = node.next
        }
        return head
    }
}
```

```swift
/**
 * Definition for a Node.
 * public class Node {
 *     public var val: Int
 *     public var prev: Node?
 *     public var next: Node?
 *     public var child: Node?
 *     public init(_ val: Int) {
 *         self.val = val
 *         self.prev = nil
 *         self.next = nil
 *         self.child = nil
 *     }
 * }
 */

class Solution {
    func flatten(_ head: Node?) -> Node? {
        var node = head
        while let current = node {
            if let child = current.child {
                var tail = child
                while let next = tail.next {
                    tail = next
                }
                tail.next = current.next
                current.next?.prev = tail
                current.next = child
                child.prev = current
                current.child = nil
            }
            node = current.next
        }
        return head
    }
}
```

```rust
// Definition for a Node.
// pub struct Node {
//     pub val: i32,
//     pub prev: Option<Rc<RefCell<Node>>>,
//     pub next: Option<Rc<RefCell<Node>>>,
//     pub child: Option<Rc<RefCell<Node>>>,
// }
//
// impl Node {
//     #[inline]
//     pub fn new(val: i32) -> Self {
//         Node {
//             val,
//             prev: None,
//             next: None,
//             child: None,
//         }
//     }
// }

use std::rc::Rc;
use std::cell::RefCell;

impl Solution {
    pub fn flatten(head: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        let mut node = head.clone();
        while let Some(current) = node {
            let child = current.borrow_mut().child.take();
            if let Some(child) = child {
                let mut tail = child.clone();
                loop {
                    let next = tail.borrow().next.clone();
                    match next {
                        Some(next) => tail = next,
                        None => break,
                    }
                }
                let after = current.borrow_mut().next.take();
                if let Some(after) = &after {
                    after.borrow_mut().prev = Some(tail.clone());
                }
                tail.borrow_mut().next = after;
                child.borrow_mut().prev = Some(current.clone());
                current.borrow_mut().next = Some(child);
            }
            node = current.borrow().next.clone();
        }
        head
    }
}
```

```typescript
/**
 * // Definition for a Node.
 * class Node {
 *     val: number;
 *     prev: Node | null;
 *     next: Node | null;
 *     child: Node | null;
 *     constructor(val: number, prev: Node | null = null, next: Node | null = null, child: Node | null = null) {
 *         this.val = val;
 *         this.prev = prev;
 *         this.next = next;
 *         this.child = child;
 *     }
 * }
 */

class Solution {
    /**
     * @param {Node} head
     * @return {Node}
     */
    flatten(head: Node | null): Node | null {
        let node = head;
        while (node !== null) {
            if (node.child !== null) {
                const child = node.child;
                let tail = child;
                while (tail.next !== null) {
                    tail = tail.next;
                }
                tail.next = node.next;
                if (node.next !== null) {
                    node.next.prev = tail;
                }
                node.next = child;
                child.prev = node;
                node.child = null;
            }
            node = node.next;
        }
        return head;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the total number of nodes.

---

## Common Pitfalls

### Forgetting to Clear the `child` Pointers

The result must have every `child` pointer set to null. After splicing a child list into the main list, set `node.child` to null; otherwise the output still has stale pointers into the middle of the list, and the nodes would appear to belong to two levels.

### Not Updating `prev` on the Old `next`

This is a doubly linked list, so each splice changes two links in both directions. After connecting the child tail to the old `next`, also set the old `next`'s `prev` to the child tail, and set the child head's `prev` to the current node. Missing one `prev` leaves a list that looks right going forward but is broken going backward.

### Losing the Old `next` Before Splicing

Once `node.next` is overwritten with the child head, the original next node is unreachable unless it was saved first. Read it into a variable (or connect the child tail to it) before changing `node.next`.
