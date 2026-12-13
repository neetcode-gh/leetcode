## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Linked List Traversal** - Navigating through nodes sequentially using `next` pointers
- **Dummy Node Technique** - Using a sentinel node before the head to simplify deletions at the front of the list
- **Hash Maps & Frequency Counting** - Storing value occurrences in $O(1)$ average time to identify duplicates

---

## 1. Hash Map (Two Passes)

### Intuition

Because the linked list is unsorted, duplicate occurrences of a value can appear anywhere in the list, so we cannot decide whether to delete a node until we have seen every value. In a first pass, we traverse the list and record the frequency of each value in a hash map. In a second pass, we attach a sentinel `dummy` node before `head` so head deletions require no special handling, and unlink every node whose recorded frequency is greater than `1`.

### Algorithm

1. Initialize an empty hash map `freq` and traverse the list from `head`, incrementing `freq[curr.val]` for each node.
2. Create a `dummy` node with `dummy.next = head`, and set `prev = dummy` and `curr = head`.
3. While `curr` is not `null`:
    - If `freq[curr.val] > 1`, remove `curr` from the list by setting `prev.next = curr.next`.
    - Otherwise, keep `curr` by advancing `prev = curr`.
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
    def deleteDuplicatesUnsorted(self, head: ListNode) -> ListNode:
        freq = {}
        curr = head
        while curr:
            freq[curr.val] = freq.get(curr.val, 0) + 1
            curr = curr.next

        dummy = ListNode(0, head)
        prev, curr = dummy, head
        while curr:
            if freq[curr.val] > 1:
                prev.next = curr.next
            else:
                prev = curr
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

public class Solution {
    public ListNode deleteDuplicatesUnsorted(ListNode head) {
        Map<Integer, Integer> freq = new HashMap<>();
        ListNode curr = head;
        while (curr != null) {
            freq.put(curr.val, freq.getOrDefault(curr.val, 0) + 1);
            curr = curr.next;
        }

        ListNode dummy = new ListNode(0, head);
        ListNode prev = dummy;
        curr = head;
        while (curr != null) {
            if (freq.get(curr.val) > 1) {
                prev.next = curr.next;
            } else {
                prev = curr;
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
    ListNode* deleteDuplicatesUnsorted(ListNode* head) {
        unordered_map<int, int> freq;
        ListNode* curr = head;
        while (curr) {
            freq[curr->val]++;
            curr = curr->next;
        }

        ListNode dummy(0, head);
        ListNode* prev = &dummy;
        curr = head;
        while (curr) {
            if (freq[curr->val] > 1) {
                prev->next = curr->next;
            } else {
                prev = curr;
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
    deleteDuplicatesUnsorted(head) {
        const freq = new Map();
        let curr = head;
        while (curr !== null) {
            freq.set(curr.val, (freq.get(curr.val) || 0) + 1);
            curr = curr.next;
        }

        const dummy = new ListNode(0, head);
        let prev = dummy;
        curr = head;
        while (curr !== null) {
            if (freq.get(curr.val) > 1) {
                prev.next = curr.next;
            } else {
                prev = curr;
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
    public ListNode DeleteDuplicatesUnsorted(ListNode head) {
        Dictionary<int, int> freq = new Dictionary<int, int>();
        ListNode curr = head;
        while (curr != null) {
            if (freq.ContainsKey(curr.val)) {
                freq[curr.val]++;
            } else {
                freq[curr.val] = 1;
            }
            curr = curr.next;
        }

        ListNode dummy = new ListNode(0, head);
        ListNode prev = dummy;
        curr = head;
        while (curr != null) {
            if (freq[curr.val] > 1) {
                prev.next = curr.next;
            } else {
                prev = curr;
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

func deleteDuplicatesUnsorted(head *ListNode) *ListNode {
    freq := make(map[int]int)
    for curr := head; curr != nil; curr = curr.Next {
        freq[curr.Val]++
    }

    dummy := &ListNode{Val: 0, Next: head}
    prev := dummy
    for curr := head; curr != nil; curr = curr.Next {
        if freq[curr.Val] > 1 {
            prev.Next = curr.Next
        } else {
            prev = curr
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
    fun deleteDuplicatesUnsorted(head: ListNode?): ListNode? {
        val freq = HashMap<Int, Int>()
        var curr = head
        while (curr != null) {
            freq[curr.`val`] = (freq[curr.`val`] ?: 0) + 1
            curr = curr.next
        }

        val dummy = ListNode(0)
        dummy.next = head
        var prev: ListNode = dummy
        curr = head
        while (curr != null) {
            if ((freq[curr.`val`] ?: 0) > 1) {
                prev.next = curr.next
            } else {
                prev = curr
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
 * public class ListNode {
 *     public var val: Int
 *     public var next: ListNode?
 *     public init() { self.val = 0; self.next = nil; }
 *     public init(_ val: Int) { self.val = val; self.next = nil; }
 *     public init(_ val: Int, _ next: ListNode?) { self.val = val; self.next = next; }
 * }
 */

class Solution {
    func deleteDuplicatesUnsorted(_ head: ListNode?) -> ListNode? {
        var freq: [Int: Int] = [:]
        var curr = head
        while let node = curr {
            freq[node.val, default: 0] += 1
            curr = node.next
        }

        let dummy = ListNode(0)
        dummy.next = head
        var prev = dummy
        curr = head
        while let node = curr {
            if freq[node.val, default: 0] > 1 {
                prev.next = node.next
            } else {
                prev = node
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

use std::collections::HashMap;

impl Solution {
    pub fn delete_duplicates_unsorted(mut head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let mut freq: HashMap<i32, i32> = HashMap::new();
        let mut curr = head.as_ref();
        while let Some(node) = curr {
            *freq.entry(node.val).or_insert(0) += 1;
            curr = node.next.as_ref();
        }

        let mut dummy = Box::new(ListNode::new(0));
        let mut tail = &mut dummy.next;
        while let Some(mut node) = head {
            head = node.next.take();
            if freq[&node.val] == 1 {
                *tail = Some(node);
                tail = &mut tail.as_mut().unwrap().next;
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
    deleteDuplicatesUnsorted(head: ListNode | null): ListNode | null {
        const freq = new Map<number, number>();
        let curr: ListNode | null = head;
        while (curr !== null) {
            freq.set(curr.val, (freq.get(curr.val) || 0) + 1);
            curr = curr.next;
        }

        const dummy = new ListNode(0, head);
        let prev: ListNode = dummy;
        curr = head;
        while (curr !== null) {
            if ((freq.get(curr.val) || 0) > 1) {
                prev.next = curr.next;
            } else {
                prev = curr;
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

> Where $n$ is the number of nodes in the linked list.

---

## 2. Frequency Array

### Intuition

Since every node value is bounded by $1 \le \text{Node.val} \le 10^5$, we can replace the hash map with a direct-indexed frequency array to avoid hashing overhead. We find the maximum node value $m$ in the list so the array is sized tightly to $m + 1$, count the occurrences of each value, and then unlink all nodes with frequency greater than `1`.

### Algorithm

1. If `head` is `null`, return `null`.
2. Traverse the list to find `maxVal`, the largest value among all nodes.
3. Allocate an integer array `freq` of size `maxVal + 1` initialized to `0`, and traverse the list to increment `freq[curr.val]` for each node.
4. Create a `dummy` node with `dummy.next = head`, and set `prev = dummy` and `curr = head`.
5. While `curr` is not `null`:
    - If `freq[curr.val] > 1`, remove `curr` by setting `prev.next = curr.next`.
    - Otherwise, advance `prev = curr`.
    - Advance `curr = curr.next`.
6. Return `dummy.next`.

::tabs-start

```python
# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next

class Solution:
    def deleteDuplicatesUnsorted(self, head: ListNode) -> ListNode:
        if not head:
            return None

        max_val = 0
        curr = head
        while curr:
            if curr.val > max_val:
                max_val = curr.val
            curr = curr.next

        freq = [0] * (max_val + 1)
        curr = head
        while curr:
            freq[curr.val] += 1
            curr = curr.next

        dummy = ListNode(0, head)
        prev, curr = dummy, head
        while curr:
            if freq[curr.val] > 1:
                prev.next = curr.next
            else:
                prev = curr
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

public class Solution {
    public ListNode deleteDuplicatesUnsorted(ListNode head) {
        if (head == null) {
            return null;
        }

        int maxVal = 0;
        ListNode curr = head;
        while (curr != null) {
            if (curr.val > maxVal) {
                maxVal = curr.val;
            }
            curr = curr.next;
        }

        int[] freq = new int[maxVal + 1];
        curr = head;
        while (curr != null) {
            freq[curr.val]++;
            curr = curr.next;
        }

        ListNode dummy = new ListNode(0, head);
        ListNode prev = dummy;
        curr = head;
        while (curr != null) {
            if (freq[curr.val] > 1) {
                prev.next = curr.next;
            } else {
                prev = curr;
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
    ListNode* deleteDuplicatesUnsorted(ListNode* head) {
        if (!head) {
            return nullptr;
        }

        int maxVal = 0;
        ListNode* curr = head;
        while (curr) {
            if (curr->val > maxVal) {
                maxVal = curr->val;
            }
            curr = curr->next;
        }

        vector<int> freq(maxVal + 1, 0);
        curr = head;
        while (curr) {
            freq[curr->val]++;
            curr = curr->next;
        }

        ListNode dummy(0, head);
        ListNode* prev = &dummy;
        curr = head;
        while (curr) {
            if (freq[curr->val] > 1) {
                prev->next = curr->next;
            } else {
                prev = curr;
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
    deleteDuplicatesUnsorted(head) {
        if (head === null) {
            return null;
        }

        let maxVal = 0;
        let curr = head;
        while (curr !== null) {
            if (curr.val > maxVal) {
                maxVal = curr.val;
            }
            curr = curr.next;
        }

        const freq = new Int32Array(maxVal + 1);
        curr = head;
        while (curr !== null) {
            freq[curr.val]++;
            curr = curr.next;
        }

        const dummy = new ListNode(0, head);
        let prev = dummy;
        curr = head;
        while (curr !== null) {
            if (freq[curr.val] > 1) {
                prev.next = curr.next;
            } else {
                prev = curr;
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
    public ListNode DeleteDuplicatesUnsorted(ListNode head) {
        if (head == null) {
            return null;
        }

        int maxVal = 0;
        ListNode curr = head;
        while (curr != null) {
            if (curr.val > maxVal) {
                maxVal = curr.val;
            }
            curr = curr.next;
        }

        int[] freq = new int[maxVal + 1];
        curr = head;
        while (curr != null) {
            freq[curr.val]++;
            curr = curr.next;
        }

        ListNode dummy = new ListNode(0, head);
        ListNode prev = dummy;
        curr = head;
        while (curr != null) {
            if (freq[curr.val] > 1) {
                prev.next = curr.next;
            } else {
                prev = curr;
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

func deleteDuplicatesUnsorted(head *ListNode) *ListNode {
    if head == nil {
        return nil
    }

    maxVal := 0
    for curr := head; curr != nil; curr = curr.Next {
        if curr.Val > maxVal {
            maxVal = curr.Val
        }
    }

    freq := make([]int, maxVal+1)
    for curr := head; curr != nil; curr = curr.Next {
        freq[curr.Val]++
    }

    dummy := &ListNode{Val: 0, Next: head}
    prev := dummy
    for curr := head; curr != nil; curr = curr.Next {
        if freq[curr.Val] > 1 {
            prev.Next = curr.Next
        } else {
            prev = curr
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
    fun deleteDuplicatesUnsorted(head: ListNode?): ListNode? {
        if (head == null) {
            return null
        }

        var maxVal = 0
        var curr = head
        while (curr != null) {
            if (curr.`val` > maxVal) {
                maxVal = curr.`val`
            }
            curr = curr.next
        }

        val freq = IntArray(maxVal + 1)
        curr = head
        while (curr != null) {
            freq[curr.`val`]++
            curr = curr.next
        }

        val dummy = ListNode(0)
        dummy.next = head
        var prev: ListNode = dummy
        curr = head
        while (curr != null) {
            if (freq[curr.`val`] > 1) {
                prev.next = curr.next
            } else {
                prev = curr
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
 * public class ListNode {
 *     public var val: Int
 *     public var next: ListNode?
 *     public init() { self.val = 0; self.next = nil; }
 *     public init(_ val: Int) { self.val = val; self.next = nil; }
 *     public init(_ val: Int, _ next: ListNode?) { self.val = val; self.next = next; }
 * }
 */

class Solution {
    func deleteDuplicatesUnsorted(_ head: ListNode?) -> ListNode? {
        guard head != nil else { return nil }

        var maxVal = 0
        var curr = head
        while let node = curr {
            if node.val > maxVal {
                maxVal = node.val
            }
            curr = node.next
        }

        var freq = [Int](repeating: 0, count: maxVal + 1)
        curr = head
        while let node = curr {
            freq[node.val] += 1
            curr = node.next
        }

        let dummy = ListNode(0)
        dummy.next = head
        var prev = dummy
        curr = head
        while let node = curr {
            if freq[node.val] > 1 {
                prev.next = node.next
            } else {
                prev = node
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
    pub fn delete_duplicates_unsorted(mut head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let mut max_val = 0;
        let mut curr = head.as_ref();
        while let Some(node) = curr {
            if node.val > max_val {
                max_val = node.val;
            }
            curr = node.next.as_ref();
        }

        let mut freq = vec![0i32; (max_val + 1) as usize];
        let mut curr = head.as_ref();
        while let Some(node) = curr {
            freq[node.val as usize] += 1;
            curr = node.next.as_ref();
        }

        let mut dummy = Box::new(ListNode::new(0));
        let mut tail = &mut dummy.next;
        while let Some(mut node) = head {
            head = node.next.take();
            if freq[node.val as usize] == 1 {
                *tail = Some(node);
                tail = &mut tail.as_mut().unwrap().next;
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
    deleteDuplicatesUnsorted(head: ListNode | null): ListNode | null {
        if (head === null) {
            return null;
        }

        let maxVal = 0;
        let curr: ListNode | null = head;
        while (curr !== null) {
            if (curr.val > maxVal) {
                maxVal = curr.val;
            }
            curr = curr.next;
        }

        const freq = new Int32Array(maxVal + 1);
        curr = head;
        while (curr !== null) {
            freq[curr.val]++;
            curr = curr.next;
        }

        const dummy = new ListNode(0, head);
        let prev: ListNode = dummy;
        curr = head;
        while (curr !== null) {
            if (freq[curr.val] > 1) {
                prev.next = curr.next;
            } else {
                prev = curr;
            }
            curr = curr.next;
        }

        return dummy.next;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(m)$

> Where $n$ is the number of nodes in the linked list and $m$ is the maximum node value.

---

## Common Pitfalls

### Advancing `prev` After Deleting a Node

When `curr` is removed by setting `prev.next = curr.next`, `prev` must stay at its current node because `curr` is no longer part of the list. Advancing `prev = curr` unconditionally causes consecutive duplicate nodes to remain attached or breaks the link chain.

### Forgetting a Dummy Head for Leading or Complete Deletions

If the head node itself is a duplicate—or every value in the list is duplicated, as in `[2, 1, 1, 2]`—returning the original `head` produces stale nodes instead of the new head or `null`. Placing a sentinel `dummy` node before `head` handles both head deletions and empty outputs cleanly via `return dummy.next`.

### Retaining One Copy of Duplicate Values

Unlike deduplication problems that keep the first occurrence of each value, this problem requires removing *all* nodes whose value appears more than once. Checking a `seen` set in a single pass leaves the first occurrence behind; you must first determine full frequencies (or all duplicated values) before unlinking nodes.
