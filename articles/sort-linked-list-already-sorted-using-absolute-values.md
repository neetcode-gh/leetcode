## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Linked List Traversal** - Navigating through nodes sequentially using `next` pointers
- **Pointer Manipulation** - Unlinking nodes and prepending or appending them in $O(1)$ time
- **Sorting** - Ordering numbers in ascending order and understanding how negation reverses order

---

## 1. Sorting

### Intuition

A straightforward baseline ignores the absolute-value ordering guarantee and sorts the values directly. We traverse the linked list to collect all node values into an array, sort the array in nondecreasing order, and then make a second pass over the list to write the sorted values back into the existing nodes.

### Algorithm

1. Traverse the linked list from `head` and append each node's value to an array `vals`.
2. Sort `vals` in nondecreasing order.
3. Traverse the linked list again from `head`, overwriting each node's `val` with the next element of `vals`.
4. Return `head`.

::tabs-start

```python
# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next

class Solution:
    def sortLinkedList(self, head: Optional[ListNode]) -> Optional[ListNode]:
        vals = []
        curr = head
        while curr:
            vals.append(curr.val)
            curr = curr.next

        vals.sort()

        curr = head
        for v in vals:
            curr.val = v
            curr = curr.next

        return head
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

public class Solution {
    public ListNode sortLinkedList(ListNode head) {
        List<Integer> vals = new ArrayList<>();
        ListNode curr = head;
        while (curr != null) {
            vals.add(curr.val);
            curr = curr.next;
        }

        Collections.sort(vals);

        curr = head;
        for (int v : vals) {
            curr.val = v;
            curr = curr.next;
        }

        return head;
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
    ListNode* sortLinkedList(ListNode* head) {
        vector<int> vals;
        ListNode* curr = head;
        while (curr) {
            vals.push_back(curr->val);
            curr = curr->next;
        }

        sort(vals.begin(), vals.end());

        curr = head;
        for (int v : vals) {
            curr->val = v;
            curr = curr->next;
        }

        return head;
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
    sortLinkedList(head) {
        const vals = [];
        let curr = head;
        while (curr !== null) {
            vals.push(curr.val);
            curr = curr.next;
        }

        vals.sort((a, b) => a - b);

        curr = head;
        for (const v of vals) {
            curr.val = v;
            curr = curr.next;
        }

        return head;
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
    public ListNode SortLinkedList(ListNode head) {
        List<int> vals = new List<int>();
        ListNode curr = head;
        while (curr != null) {
            vals.Add(curr.val);
            curr = curr.next;
        }

        vals.Sort();

        curr = head;
        foreach (int v in vals) {
            curr.val = v;
            curr = curr.next;
        }

        return head;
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

func sortLinkedList(head *ListNode) *ListNode {
    var vals []int
    for curr := head; curr != nil; curr = curr.Next {
        vals = append(vals, curr.Val)
    }

    sort.Ints(vals)

    curr := head
    for _, v := range vals {
        curr.Val = v
        curr = curr.Next
    }

    return head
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
    fun sortLinkedList(head: ListNode?): ListNode? {
        val vals = ArrayList<Int>()
        var curr = head
        while (curr != null) {
            vals.add(curr.`val`)
            curr = curr.next
        }

        vals.sort()

        curr = head
        for (v in vals) {
            curr!!.`val` = v
            curr = curr.next
        }

        return head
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
    func sortLinkedList(_ head: ListNode?) -> ListNode? {
        var vals: [Int] = []
        var curr = head
        while let node = curr {
            vals.append(node.val)
            curr = node.next
        }

        vals.sort()

        curr = head
        var i = 0
        while let node = curr {
            node.val = vals[i]
            i += 1
            curr = node.next
        }

        return head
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
    pub fn sort_linked_list(mut head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let mut vals = Vec::new();
        let mut curr = head.as_ref();
        while let Some(node) = curr {
            vals.push(node.val);
            curr = node.next.as_ref();
        }

        vals.sort_unstable();

        let mut curr = head.as_mut();
        let mut i = 0;
        while let Some(node) = curr {
            node.val = vals[i];
            i += 1;
            curr = node.next.as_mut();
        }

        head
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
    sortLinkedList(head: ListNode | null): ListNode | null {
        const vals: number[] = [];
        let curr: ListNode | null = head;
        while (curr !== null) {
            vals.push(curr.val);
            curr = curr.next;
        }

        vals.sort((a, b) => a - b);

        curr = head;
        for (const v of vals) {
            curr!.val = v;
            curr = curr!.next;
        }

        return head;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the linked list.

---

## 2. Partition Into Negative and Non-Negative Lists

### Intuition

Because the list is already sorted in nondecreasing order by absolute value, all non-negative nodes (`val >= 0`) already appear in nondecreasing order, while all negative nodes (`val < 0`) appear in nonincreasing order (larger magnitude means a smaller negative number). Prepending each negative node to a `negHead` list reverses them into ascending order, while appending each non-negative node to a `posDummy` list preserves their ascending order. Finally, we connect the tail of the negative list to the head of the non-negative list.

### Algorithm

1. Initialize `negHead = null` and `negTail = null` for negative nodes, and a dummy node `posDummy` with `posTail = posDummy` for non-negative nodes.
2. Traverse the list with `curr = head`:
    - Save `nxt = curr.next` and set `curr.next = null`.
    - If `curr.val < 0`, prepend `curr` before `negHead` (and set `negTail = curr` if `negTail` is `null`).
    - Otherwise, append `curr` to `posTail.next` and advance `posTail = curr`.
    - Advance `curr = nxt`.
3. If `negHead` is `null`, return `posDummy.next`.
4. Otherwise, set `negTail.next = posDummy.next` and return `negHead`.

::tabs-start

```python
# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next

class Solution:
    def sortLinkedList(self, head: Optional[ListNode]) -> Optional[ListNode]:
        neg_head = None
        neg_tail = None
        pos_dummy = ListNode(0)
        pos_tail = pos_dummy

        curr = head
        while curr:
            nxt = curr.next
            curr.next = None
            if curr.val < 0:
                curr.next = neg_head
                neg_head = curr
                if neg_tail is None:
                    neg_tail = curr
            else:
                pos_tail.next = curr
                pos_tail = curr
            curr = nxt

        if neg_head is None:
            return pos_dummy.next

        neg_tail.next = pos_dummy.next
        return neg_head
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

public class Solution {
    public ListNode sortLinkedList(ListNode head) {
        ListNode negHead = null;
        ListNode negTail = null;
        ListNode posDummy = new ListNode(0);
        ListNode posTail = posDummy;

        ListNode curr = head;
        while (curr != null) {
            ListNode nxt = curr.next;
            curr.next = null;
            if (curr.val < 0) {
                curr.next = negHead;
                negHead = curr;
                if (negTail == null) {
                    negTail = curr;
                }
            } else {
                posTail.next = curr;
                posTail = curr;
            }
            curr = nxt;
        }

        if (negHead == null) {
            return posDummy.next;
        }

        negTail.next = posDummy.next;
        return negHead;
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
    ListNode* sortLinkedList(ListNode* head) {
        ListNode* negHead = nullptr;
        ListNode* negTail = nullptr;
        ListNode posDummy(0);
        ListNode* posTail = &posDummy;

        ListNode* curr = head;
        while (curr) {
            ListNode* nxt = curr->next;
            curr->next = nullptr;
            if (curr->val < 0) {
                curr->next = negHead;
                negHead = curr;
                if (!negTail) {
                    negTail = curr;
                }
            } else {
                posTail->next = curr;
                posTail = curr;
            }
            curr = nxt;
        }

        if (!negHead) {
            return posDummy.next;
        }

        negTail->next = posDummy.next;
        return negHead;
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
    sortLinkedList(head) {
        let negHead = null;
        let negTail = null;
        const posDummy = new ListNode(0);
        let posTail = posDummy;

        let curr = head;
        while (curr !== null) {
            const nxt = curr.next;
            curr.next = null;
            if (curr.val < 0) {
                curr.next = negHead;
                negHead = curr;
                if (negTail === null) {
                    negTail = curr;
                }
            } else {
                posTail.next = curr;
                posTail = curr;
            }
            curr = nxt;
        }

        if (negHead === null) {
            return posDummy.next;
        }

        negTail.next = posDummy.next;
        return negHead;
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
    public ListNode SortLinkedList(ListNode head) {
        ListNode negHead = null;
        ListNode negTail = null;
        ListNode posDummy = new ListNode(0);
        ListNode posTail = posDummy;

        ListNode curr = head;
        while (curr != null) {
            ListNode nxt = curr.next;
            curr.next = null;
            if (curr.val < 0) {
                curr.next = negHead;
                negHead = curr;
                if (negTail == null) {
                    negTail = curr;
                }
            } else {
                posTail.next = curr;
                posTail = curr;
            }
            curr = nxt;
        }

        if (negHead == null) {
            return posDummy.next;
        }

        negTail.next = posDummy.next;
        return negHead;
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

func sortLinkedList(head *ListNode) *ListNode {
    var negHead, negTail *ListNode
    posDummy := &ListNode{}
    posTail := posDummy

    curr := head
    for curr != nil {
        nxt := curr.Next
        curr.Next = nil
        if curr.Val < 0 {
            curr.Next = negHead
            negHead = curr
            if negTail == nil {
                negTail = curr
            }
        } else {
            posTail.Next = curr
            posTail = curr
        }
        curr = nxt
    }

    if negHead == nil {
        return posDummy.Next
    }

    negTail.Next = posDummy.Next
    return negHead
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
    fun sortLinkedList(head: ListNode?): ListNode? {
        var negHead: ListNode? = null
        var negTail: ListNode? = null
        val posDummy = ListNode(0)
        var posTail = posDummy

        var curr = head
        while (curr != null) {
            val nxt = curr.next
            curr.next = null
            if (curr.`val` < 0) {
                curr.next = negHead
                negHead = curr
                if (negTail == null) {
                    negTail = curr
                }
            } else {
                posTail.next = curr
                posTail = curr
            }
            curr = nxt
        }

        if (negHead == null) {
            return posDummy.next
        }

        negTail!!.next = posDummy.next
        return negHead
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
    func sortLinkedList(_ head: ListNode?) -> ListNode? {
        var negHead: ListNode? = nil
        var negTail: ListNode? = nil
        let posDummy = ListNode(0)
        var posTail = posDummy

        var curr = head
        while let node = curr {
            let nxt = node.next
            node.next = nil
            if node.val < 0 {
                node.next = negHead
                negHead = node
                if negTail == nil {
                    negTail = node
                }
            } else {
                posTail.next = node
                posTail = node
            }
            curr = nxt
        }

        guard let first = negHead else {
            return posDummy.next
        }

        negTail?.next = posDummy.next
        return first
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
    pub fn sort_linked_list(mut head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let mut neg_head: Option<Box<ListNode>> = None;
        let mut pos_head: Option<Box<ListNode>> = None;
        let mut pos_tail = &mut pos_head;

        while let Some(mut node) = head {
            head = node.next.take();
            if node.val < 0 {
                node.next = neg_head;
                neg_head = Some(node);
            } else {
                *pos_tail = Some(node);
                pos_tail = &mut pos_tail.as_mut().unwrap().next;
            }
        }

        let mut tail = &mut neg_head;
        while let Some(node) = tail {
            tail = &mut node.next;
        }
        *tail = pos_head;
        neg_head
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
    sortLinkedList(head: ListNode | null): ListNode | null {
        let negHead: ListNode | null = null;
        let negTail: ListNode | null = null;
        const posDummy = new ListNode(0);
        let posTail: ListNode = posDummy;

        let curr: ListNode | null = head;
        while (curr !== null) {
            const nxt: ListNode | null = curr.next;
            curr.next = null;
            if (curr.val < 0) {
                curr.next = negHead;
                negHead = curr;
                if (negTail === null) {
                    negTail = curr;
                }
            } else {
                posTail.next = curr;
                posTail = curr;
            }
            curr = nxt;
        }

        if (negHead === null) {
            return posDummy.next;
        }

        negTail!.next = posDummy.next;
        return negHead;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the number of nodes in the linked list.

---

## 3. In-Place Move Negative Nodes to Front

### Intuition

We can achieve the same $O(n)$ time and $O(1)$ space without maintaining a second list or a dummy node. Starting with `curr` at `head`, whenever `curr.next` has a negative value, its absolute value is at least as large as every earlier node's absolute value—meaning its actual value is less than or equal to the current `head`. Unlinking `curr.next` and moving it directly in front of `head` places it into sorted order immediately while leaving `curr` positioned before the next unvisited node.

### Algorithm

1. If `head` is `null`, return `null`.
2. Initialize `curr = head`.
3. While `curr.next` is not `null`:
    - If `curr.next.val < 0`:
        - Detach `node = curr.next` by setting `curr.next = node.next`.
        - Prepend `node` before `head` by setting `node.next = head` and `head = node`.
    - Otherwise, advance `curr = curr.next`.
4. Return `head`.

::tabs-start

```python
# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next

class Solution:
    def sortLinkedList(self, head: Optional[ListNode]) -> Optional[ListNode]:
        if not head:
            return None

        curr = head
        while curr.next:
            if curr.next.val < 0:
                node = curr.next
                curr.next = node.next
                node.next = head
                head = node
            else:
                curr = curr.next

        return head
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

public class Solution {
    public ListNode sortLinkedList(ListNode head) {
        if (head == null) {
            return null;
        }

        ListNode curr = head;
        while (curr.next != null) {
            if (curr.next.val < 0) {
                ListNode node = curr.next;
                curr.next = node.next;
                node.next = head;
                head = node;
            } else {
                curr = curr.next;
            }
        }

        return head;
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
    ListNode* sortLinkedList(ListNode* head) {
        if (!head) {
            return nullptr;
        }

        ListNode* curr = head;
        while (curr->next) {
            if (curr->next->val < 0) {
                ListNode* node = curr->next;
                curr->next = node->next;
                node->next = head;
                head = node;
            } else {
                curr = curr->next;
            }
        }

        return head;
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
    sortLinkedList(head) {
        if (head === null) {
            return null;
        }

        let curr = head;
        while (curr.next !== null) {
            if (curr.next.val < 0) {
                const node = curr.next;
                curr.next = node.next;
                node.next = head;
                head = node;
            } else {
                curr = curr.next;
            }
        }

        return head;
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
    public ListNode SortLinkedList(ListNode head) {
        if (head == null) {
            return null;
        }

        ListNode curr = head;
        while (curr.next != null) {
            if (curr.next.val < 0) {
                ListNode node = curr.next;
                curr.next = node.next;
                node.next = head;
                head = node;
            } else {
                curr = curr.next;
            }
        }

        return head;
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

func sortLinkedList(head *ListNode) *ListNode {
    if head == nil {
        return nil
    }

    curr := head
    for curr.Next != nil {
        if curr.Next.Val < 0 {
            node := curr.Next
            curr.Next = node.Next
            node.Next = head
            head = node
        } else {
            curr = curr.Next
        }
    }

    return head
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
    fun sortLinkedList(head: ListNode?): ListNode? {
        if (head == null) {
            return null
        }

        var newHead: ListNode = head
        var curr: ListNode = head
        while (curr.next != null) {
            val nxt = curr.next!!
            if (nxt.`val` < 0) {
                curr.next = nxt.next
                nxt.next = newHead
                newHead = nxt
            } else {
                curr = nxt
            }
        }

        return newHead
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
    func sortLinkedList(_ head: ListNode?) -> ListNode? {
        guard let first = head else { return nil }

        var newHead = first
        var curr = first
        while let nxt = curr.next {
            if nxt.val < 0 {
                curr.next = nxt.next
                nxt.next = newHead
                newHead = nxt
            } else {
                curr = nxt
            }
        }

        return newHead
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
    pub fn sort_linked_list(head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let mut first = head?;
        let mut front: Option<Box<ListNode>> = None;
        let mut curr = &mut first;

        while curr.next.is_some() {
            if curr.next.as_ref().unwrap().val < 0 {
                let mut neg = curr.next.take().unwrap();
                curr.next = neg.next.take();
                neg.next = front;
                front = Some(neg);
            } else {
                curr = curr.next.as_mut().unwrap();
            }
        }

        let mut tail = &mut front;
        while let Some(node) = tail {
            tail = &mut node.next;
        }
        *tail = Some(first);
        front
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
    sortLinkedList(head: ListNode | null): ListNode | null {
        if (head === null) {
            return null;
        }

        let curr: ListNode = head;
        while (curr.next !== null) {
            if (curr.next.val < 0) {
                const node: ListNode = curr.next;
                curr.next = node.next;
                node.next = head;
                head = node;
            } else {
                curr = curr.next;
            }
        }

        return head;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the number of nodes in the linked list.

---

## Common Pitfalls

### Advancing `curr` After Moving a Negative Node to the Front

When `curr.next` is unlinked and moved to `head`, `curr.next` immediately points to the next unexamined node. Advancing `curr = curr.next` unconditionally skips that node, leaving consecutive negative values out of order.

### Creating a Cycle by Not Clearing the Tail Pointer

When partitioning into separate negative and non-negative lists, the last non-negative node may still point to a negative node that was prepended to the front of the list. Always detach `curr.next = null` (or terminate `posTail.next = null`) to avoid creating a cycle in the returned list.

### Using Default Lexicographic Sort in JavaScript or TypeScript

In the sorting approach, calling `vals.sort()` without a numeric comparator sorts values as strings, placing `10` before `2`. Always supply `(a, b) => a - b` when sorting numbers in JavaScript and TypeScript.
