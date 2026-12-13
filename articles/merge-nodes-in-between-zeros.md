## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Linked List Traversal** - Iterating through singly-linked list nodes with pointer references
- **Dummy Head Pattern** - Using a sentinel node to simplify building or modifying the head of a linked list
- **Two Pointers (In-Place Modification)** - Reusing existing list nodes to avoid extra memory allocation

---

## 1. Build New Linked List

### Intuition

The list starts and ends with `0`, and every nonempty group of positive numbers is bounded by consecutive `0` nodes. By skipping the initial `0` node and walking forward, we can accumulate a running `total` for the current group. Whenever we reach a `0` node, the group is complete, so we append a new node with value `total` to our result list and reset `total` to `0`.

### Algorithm

1. Create a `dummy` node and set `tail = dummy` to track the end of the result list.
2. Start `curr` at `head.next` (skipping the leading `0`) and initialize `total = 0`.
3. While `curr` is not `null`:
   - If `curr.val == 0`, create a new node with value `total`, attach it to `tail.next`, advance `tail`, and reset `total = 0`.
   - Otherwise, add `curr.val` to `total`.
   - Advance `curr = curr.next`.
4. Return `dummy.next`.

::tabs-start

```python
# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next

class Solution:
    def mergeNodes(self, head: Optional[ListNode]) -> Optional[ListNode]:
        dummy = ListNode(0)
        tail = dummy
        curr = head.next
        total = 0

        while curr:
            if curr.val == 0:
                tail.next = ListNode(total)
                tail = tail.next
                total = 0
            else:
                total += curr.val
            curr = curr.next

        return dummy.next
```

```java
/**
 * Definition for singly-linked list.
 * public class ListNode {
 *     int val;
 *     ListNode next;
 *     ListNode() {}
 *     ListNode(int val) { this.val = val; }
 *     ListNode(int val, ListNode next) { this.val = val; this.next = next; }
 * }
 */

class Solution {
    public ListNode mergeNodes(ListNode head) {
        ListNode dummy = new ListNode(0);
        ListNode tail = dummy;
        ListNode curr = head.next;
        int total = 0;

        while (curr != null) {
            if (curr.val == 0) {
                tail.next = new ListNode(total);
                tail = tail.next;
                total = 0;
            } else {
                total += curr.val;
            }
            curr = curr.next;
        }

        return dummy.next;
    }
}
```

```cpp
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */

class Solution {
public:
    ListNode* mergeNodes(ListNode* head) {
        ListNode dummy(0);
        ListNode* tail = &dummy;
        ListNode* curr = head->next;
        int total = 0;

        while (curr != nullptr) {
            if (curr->val == 0) {
                tail->next = new ListNode(total);
                tail = tail->next;
                total = 0;
            } else {
                total += curr->val;
            }
            curr = curr->next;
        }

        return dummy.next;
    }
};
```

```javascript
/**
 * Definition for singly-linked list.
 * class ListNode {
 *     constructor(val = 0, next = null) {
 *         this.val = val;
 *         this.next = next;
 *     }
 * }
 */

class Solution {
    /**
     * @param {ListNode} head
     * @return {ListNode}
     */
    mergeNodes(head) {
        const dummy = new ListNode(0);
        let tail = dummy;
        let curr = head.next;
        let total = 0;

        while (curr !== null) {
            if (curr.val === 0) {
                tail.next = new ListNode(total);
                tail = tail.next;
                total = 0;
            } else {
                total += curr.val;
            }
            curr = curr.next;
        }

        return dummy.next;
    }
}
```

```csharp
/**
 * Definition for singly-linked list.
 * public class ListNode {
 *     public int val;
 *     public ListNode next;
 *     public ListNode(int val=0, ListNode next=null) {
 *         this.val = val;
 *         this.next = next;
 *     }
 * }
 */

public class Solution {
    public ListNode MergeNodes(ListNode head) {
        ListNode dummy = new ListNode(0);
        ListNode tail = dummy;
        ListNode curr = head.next;
        int total = 0;

        while (curr != null) {
            if (curr.val == 0) {
                tail.next = new ListNode(total);
                tail = tail.next;
                total = 0;
            } else {
                total += curr.val;
            }
            curr = curr.next;
        }

        return dummy.next;
    }
}
```

```go
/**
 * Definition for singly-linked list.
 * type ListNode struct {
 *     Val int
 *     Next *ListNode
 * }
 */

func mergeNodes(head *ListNode) *ListNode {
    dummy := &ListNode{Val: 0}
    tail := dummy
    curr := head.Next
    total := 0

    for curr != nil {
        if curr.Val == 0 {
            tail.Next = &ListNode{Val: total}
            tail = tail.Next
            total = 0
        } else {
            total += curr.Val
        }
        curr = curr.Next
    }

    return dummy.Next
}
```

```kotlin
/**
 * Definition for singly-linked list.
 * class ListNode(var `val`: Int) {
 *     var next: ListNode? = null
 * }
 */

class Solution {
    fun mergeNodes(head: ListNode?): ListNode? {
        val dummy = ListNode(0)
        var tail = dummy
        var curr = head?.next
        var total = 0

        while (curr != null) {
            if (curr.`val` == 0) {
                val nextNode = ListNode(total)
                tail.next = nextNode
                tail = nextNode
                total = 0
            } else {
                total += curr.`val`
            }
            curr = curr.next
        }

        return dummy.next
    }
}
```

```swift
/**
 * Definition for singly-linked list.
 * class ListNode {
 *     var val: Int
 *     var next: ListNode?
 *     init(_ val: Int) {
 *         self.val = val
 *         self.next = nil
 *     }
 * }
 */

class Solution {
    func mergeNodes(_ head: ListNode?) -> ListNode? {
        let dummy = ListNode(0)
        var tail = dummy
        var curr = head?.next
        var total = 0

        while let node = curr {
            if node.val == 0 {
                let nextNode = ListNode(total)
                tail.next = nextNode
                tail = nextNode
                total = 0
            } else {
                total += node.val
            }
            curr = node.next
        }

        return dummy.next
    }
}
```

```rust
// Definition for singly-linked list.
// #[derive(PartialEq, Eq, Clone, Debug)]
// pub struct ListNode {
//     pub val: i32,
//     pub next: Option<Box<ListNode>>,
// }
//
// impl ListNode {
//     #[inline]
//     pub fn new(val: i32) -> Self {
//         ListNode { next: None, val }
//     }
// }

impl Solution {
    pub fn merge_nodes(head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let mut curr = head.and_then(|node| node.next);
        let mut dummy = Box::new(ListNode::new(0));
        let mut tail = &mut dummy;
        let mut total = 0;

        while let Some(mut node) = curr {
            curr = node.next.take();
            if node.val == 0 {
                tail.next = Some(Box::new(ListNode::new(total)));
                tail = tail.next.as_mut().unwrap();
                total = 0;
            } else {
                total += node.val;
            }
        }

        dummy.next.take()
    }
}
```

```typescript
/**
 * Definition for singly-linked list.
 * class ListNode {
 *     constructor(val = 0, next = null) {
 *         this.val = val;
 *         this.next = next;
 *     }
 * }
 */

class Solution {
    /**
     * @param {ListNode} head
     * @return {ListNode}
     */
    mergeNodes(head: ListNode | null): ListNode | null {
        if (!head) return null;
        const dummy = new ListNode(0);
        let tail = dummy;
        let curr = head.next;
        let total = 0;

        while (curr !== null) {
            if (curr.val === 0) {
                tail.next = new ListNode(total);
                tail = tail.next;
                total = 0;
            } else {
                total += curr.val;
            }
            curr = curr.next;
        }

        return dummy.next;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the linked list. Up to $\lfloor n / 2 \rfloor$ new nodes are allocated for the returned list.

---

## 2. In-Place Modification (Two Pointers)

### Intuition

Instead of allocating a brand-new linked list, we can reuse the first positive node of each group to store that group's sum. A `modify` pointer stays at the start of the current group while a `curr` pointer scans forward until the closing `0`. Once the sum is written into `modify.val`, we advance `curr` past the `0` to the start of the next group (or `null` at the end), link `modify.next` directly to `curr`, and move `modify` forward.

### Algorithm

1. Initialize both `modify` and `curr` to `head.next` (the first node of the first positive group).
2. While `curr` is not `null`:
   - Accumulate `total` by advancing `curr` while `curr.val != 0`.
   - Set `modify.val = total`.
   - Move `curr = curr.next` to skip the separating `0` node.
   - Link `modify.next = curr` and advance `modify = modify.next`.
3. Return `head.next`.

::tabs-start

```python
# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next

class Solution:
    def mergeNodes(self, head: Optional[ListNode]) -> Optional[ListNode]:
        modify = head.next
        curr = head.next

        while curr:
            total = 0
            while curr.val != 0:
                total += curr.val
                curr = curr.next
            modify.val = total
            curr = curr.next
            modify.next = curr
            modify = modify.next

        return head.next
```

```java
/**
 * Definition for singly-linked list.
 * public class ListNode {
 *     int val;
 *     ListNode next;
 *     ListNode() {}
 *     ListNode(int val) { this.val = val; }
 *     ListNode(int val, ListNode next) { this.val = val; this.next = next; }
 * }
 */

class Solution {
    public ListNode mergeNodes(ListNode head) {
        ListNode modify = head.next;
        ListNode curr = head.next;

        while (curr != null) {
            int total = 0;
            while (curr.val != 0) {
                total += curr.val;
                curr = curr.next;
            }
            modify.val = total;
            curr = curr.next;
            modify.next = curr;
            modify = modify.next;
        }

        return head.next;
    }
}
```

```cpp
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */

class Solution {
public:
    ListNode* mergeNodes(ListNode* head) {
        ListNode* modify = head->next;
        ListNode* curr = head->next;

        while (curr != nullptr) {
            int total = 0;
            while (curr->val != 0) {
                total += curr->val;
                curr = curr->next;
            }
            modify->val = total;
            curr = curr->next;
            modify->next = curr;
            modify = modify->next;
        }

        return head->next;
    }
};
```

```javascript
/**
 * Definition for singly-linked list.
 * class ListNode {
 *     constructor(val = 0, next = null) {
 *         this.val = val;
 *         this.next = next;
 *     }
 * }
 */

class Solution {
    /**
     * @param {ListNode} head
     * @return {ListNode}
     */
    mergeNodes(head) {
        let modify = head.next;
        let curr = head.next;

        while (curr !== null) {
            let total = 0;
            while (curr.val !== 0) {
                total += curr.val;
                curr = curr.next;
            }
            modify.val = total;
            curr = curr.next;
            modify.next = curr;
            modify = modify.next;
        }

        return head.next;
    }
}
```

```csharp
/**
 * Definition for singly-linked list.
 * public class ListNode {
 *     public int val;
 *     public ListNode next;
 *     public ListNode(int val=0, ListNode next=null) {
 *         this.val = val;
 *         this.next = next;
 *     }
 * }
 */

public class Solution {
    public ListNode MergeNodes(ListNode head) {
        ListNode modify = head.next;
        ListNode curr = head.next;

        while (curr != null) {
            int total = 0;
            while (curr.val != 0) {
                total += curr.val;
                curr = curr.next;
            }
            modify.val = total;
            curr = curr.next;
            modify.next = curr;
            modify = modify.next;
        }

        return head.next;
    }
}
```

```go
/**
 * Definition for singly-linked list.
 * type ListNode struct {
 *     Val int
 *     Next *ListNode
 * }
 */

func mergeNodes(head *ListNode) *ListNode {
    modify := head.Next
    curr := head.Next

    for curr != nil {
        total := 0
        for curr.Val != 0 {
            total += curr.Val
            curr = curr.Next
        }
        modify.Val = total
        curr = curr.Next
        modify.Next = curr
        modify = modify.Next
    }

    return head.Next
}
```

```kotlin
/**
 * Definition for singly-linked list.
 * class ListNode(var `val`: Int) {
 *     var next: ListNode? = null
 * }
 */

class Solution {
    fun mergeNodes(head: ListNode?): ListNode? {
        var modify = head?.next
        var curr = head?.next

        while (curr != null && modify != null) {
            var total = 0
            while (curr != null && curr.`val` != 0) {
                total += curr.`val`
                curr = curr.next
            }
            modify.`val` = total
            curr = curr?.next
            modify.next = curr
            modify = modify.next
        }

        return head?.next
    }
}
```

```swift
/**
 * Definition for singly-linked list.
 * class ListNode {
 *     var val: Int
 *     var next: ListNode?
 *     init(_ val: Int) {
 *         self.val = val
 *         self.next = nil
 *     }
 * }
 */

class Solution {
    func mergeNodes(_ head: ListNode?) -> ListNode? {
        var modify = head?.next
        var curr = head?.next

        while let modNode = modify, var node = curr {
            var total = 0
            while node.val != 0 {
                total += node.val
                guard let nextNode = node.next else { break }
                node = nextNode
            }
            modNode.val = total
            curr = node.next
            modNode.next = curr
            modify = modNode.next
        }

        return head?.next
    }
}
```

```rust
// Definition for singly-linked list.
// #[derive(PartialEq, Eq, Clone, Debug)]
// pub struct ListNode {
//     pub val: i32,
//     pub next: Option<Box<ListNode>>,
// }
//
// impl ListNode {
//     #[inline]
//     pub fn new(val: i32) -> Self {
//         ListNode { next: None, val }
//     }
// }

impl Solution {
    pub fn merge_nodes(head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let mut curr = head.and_then(|node| node.next);
        let mut res_head: Option<Box<ListNode>> = None;
        let mut tail = &mut res_head;

        while let Some(mut start_node) = curr {
            let mut total = start_node.val;
            curr = start_node.next.take();
            while let Some(mut node) = curr {
                curr = node.next.take();
                if node.val == 0 {
                    break;
                }
                total += node.val;
            }
            start_node.val = total;
            *tail = Some(start_node);
            tail = &mut tail.as_mut().unwrap().next;
        }

        res_head
    }
}
```

```typescript
/**
 * Definition for singly-linked list.
 * class ListNode {
 *     constructor(val = 0, next = null) {
 *         this.val = val;
 *         this.next = next;
 *     }
 * }
 */

class Solution {
    /**
     * @param {ListNode} head
     * @return {ListNode}
     */
    mergeNodes(head: ListNode | null): ListNode | null {
        if (!head) return null;
        let modify = head.next;
        let curr = head.next;

        while (curr !== null && modify !== null) {
            let total = 0;
            while (curr !== null && curr.val !== 0) {
                total += curr.val;
                curr = curr.next;
            }
            modify.val = total;
            curr = curr ? curr.next : null;
            modify.next = curr;
            modify = modify.next;
        }

        return head.next;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the number of nodes in the linked list. Existing nodes are updated and relinked without allocating new ones.

---

## Common Pitfalls

### Including the Leading Zero in the Output

Starting the main loop at `head` instead of `head.next` causes the initial `0` node to emit a spurious `0` node at the front of the result list. Always skip the leading `0` before accumulating sums.

### Forgetting to Terminate the Final Merged Node

In the in-place approach, leaving `modify.next` pointing at the trailing `0` node (instead of advancing `curr` past that `0` to `null` first) leaves a leftover `0` at the end of the returned list.

### Using Recursion on Long Linked Lists

The list can have up to $2 \times 10^5$ nodes. A recursive solution that recurses per node will overflow the call stack in most languages; always traverse iteratively.
