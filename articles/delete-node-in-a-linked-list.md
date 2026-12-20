## Prerequisites

- **Singly linked lists** — Understand how a node stores a value and a pointer to its successor.

---

## 1. Copy the Successor

### Intuition

A typical deletion changes the previous node’s link, which we cannot access here. We can still change the value at the current position. The successor is guaranteed to exist. Copy its value here and point past it. The remaining list now has exactly the desired sequence of values.

### Walkthrough

Suppose `3 → 8 → 1 → 7` is the list and we hold the node containing `8`. Copying `1` into it temporarily leaves `3 → 1 → 1 → 7`. Redirect the link from the first `1` to `7`. The result is `3 → 1 → 7`. The node we received remains in the list, but its old value has disappeared.

### Algorithm

1. Read the successor of the given node.
2. Copy the successor’s value into the given node.
3. Link the given node to the successor’s next node.

::tabs-start

```python
# Definition for a singly linked list node.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next
class Solution:
    def deleteNode(self, node: ListNode) -> None:
        node.val = node.next.val
        node.next = node.next.next
```

```java
/**
 * public static class ListNode {
 *     int val;
 *     ListNode next;
 *     ListNode() {}
 *     ListNode(int val) { this.val = val; }
 *     ListNode(int val, ListNode next) {
 *         this.val = val;
 *         this.next = next;
 *     }
 * }
 */
class Solution {
    public void deleteNode(ListNode node) {
        node.val = node.next.val;
        node.next = node.next.next;
    }
}
```

```cpp
/**
 * struct ListNode {
 *     int val;
 *     ListNode* next;
 *     ListNode(int val = 0, ListNode* next = nullptr)
 *         : val(val), next(next) {}
 * };
 */
class Solution {
public:
    void deleteNode(ListNode* node) {
        ListNode* next = node->next;
        node->val = next->val;
        node->next = next->next;
        delete next;
    }
};
```

```javascript
/**
 * class ListNode {
 *     constructor(val = 0, next = null) {
 *         this.val = val;
 *         this.next = next;
 *     }
 * }
 */
class Solution {
    /**
     * @param {ListNode} node
     * @return {void}
     */
    deleteNode(node) {
        node.val = node.next.val;
        node.next = node.next.next;
    }
}
```

```csharp
/**
 * public class ListNode {
 *     public int val;
 *     public ListNode next;
 *     public ListNode(int val = 0, ListNode next = null) {
 *         this.val = val;
 *         this.next = next;
 *     }
 * }
 */
public class Solution {
    public void DeleteNode(ListNode node) {
        node.val = node.next.val;
        node.next = node.next.next;
    }
}
```

```go
/**
 * type ListNode struct {
 *     Val int
 *     Next *ListNode
 * }
 */
func deleteNode(node *ListNode) {
	node.Val = node.Next.Val
	node.Next = node.Next.Next
}
```

```kotlin
/**
 * class ListNode(var `val`: Int) {
 *     var next: ListNode? = null
 * }
 */
class Solution {
    fun deleteNode(node: ListNode) {
        val next = node.next!!
        node.`val` = next.`val`
        node.next = next.next
    }
}
```

```swift
/**
 * public class ListNode {
 *     public var val: Int
 *     public var next: ListNode?
 *     public init(_ val: Int = 0, _ next: ListNode? = nil) {
 *         self.val = val
 *         self.next = next
 *     }
 * }
 */
class Solution {
    func deleteNode(_ node: ListNode) {
        let next = node.next!
        node.val = next.val
        node.next = next.next
    }
}
```

```rust
/**
 * #[derive(PartialEq, Eq, Clone, Debug)]
 * pub struct ListNode {
 *     pub val: i32,
 *     pub next: Option<Box<ListNode>>,
 * }
 * impl ListNode {
 *     pub fn new(val: i32) -> Self {
 *         Self { val, next: None }
 *     }
 * }
 */
impl Solution {
    pub fn delete_node(node: &mut ListNode) {
        let successor = node.next.take().unwrap();
        *node = *successor;
    }
}
```

```typescript
/**
 * class ListNode {
 *     val: number;
 *     next: ListNode | null;
 *     constructor(val = 0, next: ListNode | null = null) {
 *         this.val = val;
 *         this.next = next;
 *     }
 * }
 */
class Solution {
    /**
     * @param {ListNode} node
     * @return {void}
     */
    deleteNode(node: ListNode): void {
        const next = node.next!;
        node.val = next.val;
        node.next = next.next;
    }
}
```

::tabs-end

### Time & Space Complexity

- **Time complexity:** $O(1)$ because only two adjacent nodes are accessed.
- **Space complexity:** $O(1)$ for the successor reference.

---

## Common Pitfalls

Assigning `node = node.next` only changes the local variable in a reference-based implementation. Update the fields that other references can observe. This works because the task asks for removal of a value and excludes the tail.
