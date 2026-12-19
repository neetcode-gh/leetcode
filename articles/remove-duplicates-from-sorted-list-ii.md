## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Linked List Fundamentals** - Relinking `next` pointers is how nodes get removed
- **Dummy Node Technique** - A sentinel in front of the head avoids special cases when the head is removed
- **Hash Maps** - Counting occurrences is the direct way to tell which values repeat

---

## 1. Hash Map Counting

### Intuition

A value should survive only if it occurs exactly once. The simplest way to know that is to count how often every value appears, then keep the nodes whose count is 1.

Because the list is sorted, duplicates sit side by side, but counting with a hash map does not even need that. A second pass over the list picks the nodes with count 1 and chains them onto a new list that starts at a dummy node.

### Algorithm

1. Walk the list once and record the number of occurrences of each value in a hash map.
2. Create a `dummy` node and a pointer `tail = dummy`.
3. Walk the list again. For each node whose value has a count of 1, set `tail.next` to it and move `tail` onto it.
4. After the walk, set `tail.next = null`, because the last kept node may still point at a removed node.
5. Return `dummy.next`.

::tabs-start

```python
# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next

class Solution:
    def deleteDuplicates(self, head: Optional[ListNode]) -> Optional[ListNode]:
        count = {}
        cur = head
        while cur:
            count[cur.val] = count.get(cur.val, 0) + 1
            cur = cur.next

        dummy = ListNode(0)
        tail = dummy
        cur = head
        while cur:
            if count[cur.val] == 1:
                tail.next = cur
                tail = cur
            cur = cur.next
        tail.next = None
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
    public ListNode deleteDuplicates(ListNode head) {
        Map<Integer, Integer> count = new HashMap<>();
        ListNode cur = head;
        while (cur != null) {
            count.merge(cur.val, 1, Integer::sum);
            cur = cur.next;
        }

        ListNode dummy = new ListNode(0);
        ListNode tail = dummy;
        cur = head;
        while (cur != null) {
            if (count.get(cur.val) == 1) {
                tail.next = cur;
                tail = cur;
            }
            cur = cur.next;
        }
        tail.next = null;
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
    ListNode* deleteDuplicates(ListNode* head) {
        unordered_map<int, int> count;
        for (ListNode* cur = head; cur; cur = cur->next) {
            count[cur->val]++;
        }

        ListNode dummy(0);
        ListNode* tail = &dummy;
        for (ListNode* cur = head; cur; cur = cur->next) {
            if (count[cur->val] == 1) {
                tail->next = cur;
                tail = cur;
            }
        }
        tail->next = nullptr;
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
    deleteDuplicates(head) {
        const count = new Map();
        let cur = head;
        while (cur !== null) {
            count.set(cur.val, (count.get(cur.val) || 0) + 1);
            cur = cur.next;
        }

        const dummy = new ListNode(0);
        let tail = dummy;
        cur = head;
        while (cur !== null) {
            if (count.get(cur.val) === 1) {
                tail.next = cur;
                tail = cur;
            }
            cur = cur.next;
        }
        tail.next = null;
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
    public ListNode DeleteDuplicates(ListNode head) {
        Dictionary<int, int> count = new Dictionary<int, int>();
        ListNode cur = head;
        while (cur != null) {
            count[cur.val] = count.GetValueOrDefault(cur.val, 0) + 1;
            cur = cur.next;
        }

        ListNode dummy = new ListNode(0);
        ListNode tail = dummy;
        cur = head;
        while (cur != null) {
            if (count[cur.val] == 1) {
                tail.next = cur;
                tail = cur;
            }
            cur = cur.next;
        }
        tail.next = null;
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

func deleteDuplicates(head *ListNode) *ListNode {
    count := map[int]int{}
    for cur := head; cur != nil; cur = cur.Next {
        count[cur.Val]++
    }

    dummy := &ListNode{}
    tail := dummy
    for cur := head; cur != nil; cur = cur.Next {
        if count[cur.Val] == 1 {
            tail.Next = cur
            tail = cur
        }
    }
    tail.Next = nil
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
    fun deleteDuplicates(head: ListNode?): ListNode? {
        val count = HashMap<Int, Int>()
        var cur = head
        while (cur != null) {
            count[cur.`val`] = (count[cur.`val`] ?: 0) + 1
            cur = cur.next
        }

        val dummy = ListNode(0)
        var tail = dummy
        cur = head
        while (cur != null) {
            if (count[cur.`val`] == 1) {
                tail.next = cur
                tail = cur
            }
            cur = cur.next
        }
        tail.next = null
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
 *     convenience init(_ val: Int, _ next: ListNode?) {
 *         self.init(val)
 *         self.next = next
 *     }
 * }
 */

class Solution {
    func deleteDuplicates(_ head: ListNode?) -> ListNode? {
        var count: [Int: Int] = [:]
        var cur = head
        while let node = cur {
            count[node.val, default: 0] += 1
            cur = node.next
        }

        let dummy = ListNode(0)
        var tail = dummy
        cur = head
        while let node = cur {
            if count[node.val] == 1 {
                tail.next = node
                tail = node
            }
            cur = node.next
        }
        tail.next = nil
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

use std::collections::HashMap;

impl Solution {
    pub fn delete_duplicates(head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let mut count: HashMap<i32, i32> = HashMap::new();
        let mut cur = head.as_ref();
        while let Some(node) = cur {
            *count.entry(node.val).or_insert(0) += 1;
            cur = node.next.as_ref();
        }

        let mut dummy = Box::new(ListNode::new(0));
        let mut tail = &mut dummy;
        let mut cur = head;
        while let Some(mut node) = cur {
            cur = node.next.take();
            if count[&node.val] == 1 {
                tail.next = Some(node);
                tail = tail.next.as_mut().unwrap();
            }
        }
        dummy.next
    }
}
```

```typescript
/**
 * Definition for singly-linked list.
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
     * @param {ListNode} head
     * @return {ListNode}
     */
    deleteDuplicates(head: ListNode | null): ListNode | null {
        const count = new Map<number, number>();
        let cur = head;
        while (cur !== null) {
            count.set(cur.val, (count.get(cur.val) ?? 0) + 1);
            cur = cur.next;
        }

        const dummy = new ListNode(0);
        let tail = dummy;
        cur = head;
        while (cur !== null) {
            if (count.get(cur.val) === 1) {
                tail.next = cur;
                tail = cur;
            }
            cur = cur.next;
        }
        tail.next = null;
        return dummy.next;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the list.

---

## 2. Dummy Node and Skipping Runs

### Intuition

Since the values are sorted, every group of equal values forms one consecutive run. We can remove a whole run in one step: if a node is the start of a run of length two or more, jump past the run and link the previous kept node to whatever follows it.

The head itself may be part of a removed run, so we put a `dummy` node in front of the list. `prev` always points to the last node known to stay, which starts as the dummy node.

### Algorithm

1. Create `dummy` pointing at `head` and set `prev = dummy`.
2. While `prev.next` exists, let `node = prev.next`.
3. If `node.next` has the same value as `node`:
    - Advance `node` while the next node has that same value, so `node` ends on the last node of the run.
    - Set `prev.next = node.next`, which removes the whole run. Leave `prev` where it is, since the node after the run may start another duplicate run.
4. Otherwise `node` is unique, so move `prev = node`.
5. Return `dummy.next`.

::tabs-start

```python
# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next

class Solution:
    def deleteDuplicates(self, head: Optional[ListNode]) -> Optional[ListNode]:
        dummy = ListNode(0, head)
        prev = dummy
        while prev.next:
            node = prev.next
            if node.next and node.next.val == node.val:
                while node.next and node.next.val == node.val:
                    node = node.next
                prev.next = node.next
            else:
                prev = node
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
    public ListNode deleteDuplicates(ListNode head) {
        ListNode dummy = new ListNode(0, head);
        ListNode prev = dummy;
        while (prev.next != null) {
            ListNode node = prev.next;
            if (node.next != null && node.next.val == node.val) {
                while (node.next != null && node.next.val == node.val) {
                    node = node.next;
                }
                prev.next = node.next;
            } else {
                prev = node;
            }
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
    ListNode* deleteDuplicates(ListNode* head) {
        ListNode dummy(0, head);
        ListNode* prev = &dummy;
        while (prev->next != nullptr) {
            ListNode* node = prev->next;
            if (node->next != nullptr && node->next->val == node->val) {
                while (node->next != nullptr && node->next->val == node->val) {
                    node = node->next;
                }
                prev->next = node->next;
            } else {
                prev = node;
            }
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
    deleteDuplicates(head) {
        const dummy = new ListNode(0, head);
        let prev = dummy;
        while (prev.next !== null) {
            let node = prev.next;
            if (node.next !== null && node.next.val === node.val) {
                while (node.next !== null && node.next.val === node.val) {
                    node = node.next;
                }
                prev.next = node.next;
            } else {
                prev = node;
            }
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
    public ListNode DeleteDuplicates(ListNode head) {
        ListNode dummy = new ListNode(0, head);
        ListNode prev = dummy;
        while (prev.next != null) {
            ListNode node = prev.next;
            if (node.next != null && node.next.val == node.val) {
                while (node.next != null && node.next.val == node.val) {
                    node = node.next;
                }
                prev.next = node.next;
            } else {
                prev = node;
            }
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

func deleteDuplicates(head *ListNode) *ListNode {
    dummy := &ListNode{Next: head}
    prev := dummy
    for prev.Next != nil {
        node := prev.Next
        if node.Next != nil && node.Next.Val == node.Val {
            for node.Next != nil && node.Next.Val == node.Val {
                node = node.Next
            }
            prev.Next = node.Next
        } else {
            prev = node
        }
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
    fun deleteDuplicates(head: ListNode?): ListNode? {
        val dummy = ListNode(0)
        dummy.next = head
        var prev = dummy
        while (prev.next != null) {
            var node = prev.next!!
            if (node.next != null && node.next!!.`val` == node.`val`) {
                while (node.next != null && node.next!!.`val` == node.`val`) {
                    node = node.next!!
                }
                prev.next = node.next
            } else {
                prev = node
            }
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
 *     convenience init(_ val: Int, _ next: ListNode?) {
 *         self.init(val)
 *         self.next = next
 *     }
 * }
 */

class Solution {
    func deleteDuplicates(_ head: ListNode?) -> ListNode? {
        let dummy = ListNode(0, head)
        var prev = dummy
        while let first = prev.next {
            var node = first
            if let next = node.next, next.val == node.val {
                while let next = node.next, next.val == node.val {
                    node = next
                }
                prev.next = node.next
            } else {
                prev = node
            }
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
    pub fn delete_duplicates(head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let mut dummy = Box::new(ListNode::new(0));
        let mut tail = &mut dummy;
        let mut current = head;
        while let Some(mut node) = current {
            current = node.next.take();
            if current.as_ref().map_or(false, |next| next.val == node.val) {
                while current.as_ref().map_or(false, |next| next.val == node.val) {
                    current = current.unwrap().next;
                }
            } else {
                tail.next = Some(node);
                tail = tail.next.as_mut().unwrap();
            }
        }
        dummy.next
    }
}
```

```typescript
/**
 * Definition for singly-linked list.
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
     * @param {ListNode} head
     * @return {ListNode}
     */
    deleteDuplicates(head: ListNode | null): ListNode | null {
        const dummy = new ListNode(0, head);
        let prev: ListNode = dummy;
        while (prev.next !== null) {
            let node: ListNode = prev.next;
            if (node.next !== null && node.next.val === node.val) {
                while (node.next !== null && node.next.val === node.val) {
                    node = node.next;
                }
                prev.next = node.next;
            } else {
                prev = node;
            }
        }
        return dummy.next;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the number of nodes in the list.

---

## Common Pitfalls

### Keeping One Copy of Each Duplicate

This problem removes every node whose value repeats, not just the extra copies. Skipping to the last node of a run and then keeping that node would leave a value that should be gone. After detecting a run, jump `prev.next` to the node after the run.

### Advancing `prev` After Removing a Run

After cutting out a run, the node that now follows `prev` might begin another run of duplicates. If `prev` moves forward right away, that next run is never checked. Only advance `prev` when the node after it is confirmed to be unique.

### Not Handling a Duplicate Head

If the first values are duplicates, the head itself must be deleted. Without a dummy node in front, you need special-case code for this. A dummy node lets `prev.next` update the head the same way as any other node.
