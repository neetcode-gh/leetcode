## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Linked List Traversal** - Tracking `prev`, `curr`, and `next` nodes simultaneously while walking a singly-linked list
- **Local Extrema Detection** - Identifying strict peaks (`prev < curr > next`) and strict valleys (`prev > curr < next`)
- **Single-Pass Aggregation** - Maintaining running minimum and maximum bounds without storing intermediate arrays

---

## 1. Store Critical Point Indices

### Intuition

A node at position `index` is a critical point if it has both a previous neighbor and a next neighbor, and its value is strictly greater than both or strictly smaller than both. If we walk through the list and record the position of every critical point in a list, the recorded indices are naturally in strictly increasing order.

With at least two critical points:
- The **maximum distance** is always between the very first and very last critical points (`indices[-1] - indices[0]`).
- The **minimum distance** must occur between two **adjacent** critical points (`indices[i] - indices[i - 1]`), because any non-adjacent pair spans a strictly larger gap.

### Algorithm

1. Initialize `prev = head`, `curr = head.next`, `index = 1`, and an empty list `critical`.
2. While `curr` and `curr.next` are not `null`:
   - If `(curr.val > prev.val && curr.val > curr.next.val)` or `(curr.val < prev.val && curr.val < curr.next.val)`, append `index` to `critical`.
   - Advance `prev = curr`, `curr = curr.next`, and increment `index`.
3. If `critical` has fewer than 2 elements, return `[-1, -1]`.
4. Compute `minDist` as the minimum of `critical[i] - critical[i - 1]` for all `i >= 1`, and `maxDist = critical[last] - critical[0]`.
5. Return `[minDist, maxDist]`.

::tabs-start

```python
# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next

class Solution:
    def nodesBetweenCriticalPoints(self, head: Optional[ListNode]) -> List[int]:
        critical = []
        prev, curr = head, head.next
        index = 1

        while curr and curr.next:
            if (curr.val > prev.val and curr.val > curr.next.val) or (
                curr.val < prev.val and curr.val < curr.next.val
            ):
                critical.append(index)
            prev, curr = curr, curr.next
            index += 1

        if len(critical) < 2:
            return [-1, -1]

        min_dist = critical[1] - critical[0]
        for i in range(2, len(critical)):
            min_dist = min(min_dist, critical[i] - critical[i - 1])

        return [min_dist, critical[-1] - critical[0]]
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
    public int[] nodesBetweenCriticalPoints(ListNode head) {
        List<Integer> critical = new ArrayList<>();
        ListNode prev = head, curr = head.next;
        int index = 1;

        while (curr != null && curr.next != null) {
            if ((curr.val > prev.val && curr.val > curr.next.val)
                || (curr.val < prev.val && curr.val < curr.next.val)) {
                critical.add(index);
            }
            prev = curr;
            curr = curr.next;
            index++;
        }

        if (critical.size() < 2) {
            return new int[] {-1, -1};
        }

        int minDist = critical.get(1) - critical.get(0);
        for (int i = 2; i < critical.size(); i++) {
            minDist = Math.min(minDist, critical.get(i) - critical.get(i - 1));
        }

        int maxDist = critical.get(critical.size() - 1) - critical.get(0);
        return new int[] {minDist, maxDist};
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
    vector<int> nodesBetweenCriticalPoints(ListNode* head) {
        vector<int> critical;
        ListNode* prev = head;
        ListNode* curr = head->next;
        int index = 1;

        while (curr != nullptr && curr->next != nullptr) {
            if ((curr->val > prev->val && curr->val > curr->next->val) ||
                (curr->val < prev->val && curr->val < curr->next->val)) {
                critical.push_back(index);
            }
            prev = curr;
            curr = curr->next;
            index++;
        }

        if (critical.size() < 2) {
            return {-1, -1};
        }

        int minDist = critical[1] - critical[0];
        for (size_t i = 2; i < critical.size(); i++) {
            minDist = min(minDist, critical[i] - critical[i - 1]);
        }

        return {minDist, critical.back() - critical.front()};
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
     * @return {number[]}
     */
    nodesBetweenCriticalPoints(head) {
        const critical = [];
        let prev = head;
        let curr = head.next;
        let index = 1;

        while (curr !== null && curr.next !== null) {
            if (
                (curr.val > prev.val && curr.val > curr.next.val) ||
                (curr.val < prev.val && curr.val < curr.next.val)
            ) {
                critical.push(index);
            }
            prev = curr;
            curr = curr.next;
            index++;
        }

        if (critical.length < 2) {
            return [-1, -1];
        }

        let minDist = critical[1] - critical[0];
        for (let i = 2; i < critical.length; i++) {
            minDist = Math.min(minDist, critical[i] - critical[i - 1]);
        }

        return [minDist, critical[critical.length - 1] - critical[0]];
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
    public int[] NodesBetweenCriticalPoints(ListNode head) {
        var critical = new List<int>();
        ListNode prev = head, curr = head.next;
        int index = 1;

        while (curr != null && curr.next != null) {
            if ((curr.val > prev.val && curr.val > curr.next.val) ||
                (curr.val < prev.val && curr.val < curr.next.val)) {
                critical.Add(index);
            }
            prev = curr;
            curr = curr.next;
            index++;
        }

        if (critical.Count < 2) {
            return new int[] { -1, -1 };
        }

        int minDist = critical[1] - critical[0];
        for (int i = 2; i < critical.Count; i++) {
            minDist = Math.Min(minDist, critical[i] - critical[i - 1]);
        }

        return new int[] { minDist, critical[critical.Count - 1] - critical[0] };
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

func nodesBetweenCriticalPoints(head *ListNode) []int {
    var critical []int
    prev, curr := head, head.Next
    index := 1

    for curr != nil && curr.Next != nil {
        if (curr.Val > prev.Val && curr.Val > curr.Next.Val) ||
            (curr.Val < prev.Val && curr.Val < curr.Next.Val) {
            critical = append(critical, index)
        }
        prev = curr
        curr = curr.Next
        index++
    }

    if len(critical) < 2 {
        return []int{-1, -1}
    }

    minDist := critical[1] - critical[0]
    for i := 2; i < len(critical); i++ {
        if diff := critical[i] - critical[i-1]; diff < minDist {
            minDist = diff
        }
    }

    return []int{minDist, critical[len(critical)-1] - critical[0]}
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
    fun nodesBetweenCriticalPoints(head: ListNode?): IntArray {
        val critical = mutableListOf<Int>()
        var prev = head ?: return intArrayOf(-1, -1)
        var curr = prev.next
        var index = 1

        while (curr != null && curr.next != null) {
            val next = curr.next!!
            if ((curr.`val` > prev.`val` && curr.`val` > next.`val`) ||
                (curr.`val` < prev.`val` && curr.`val` < next.`val`)) {
                critical.add(index)
            }
            prev = curr
            curr = next
            index++
        }

        if (critical.size < 2) {
            return intArrayOf(-1, -1)
        }

        var minDist = critical[1] - critical[0]
        for (i in 2 until critical.size) {
            minDist = minOf(minDist, critical[i] - critical[i - 1])
        }

        return intArrayOf(minDist, critical.last() - critical.first())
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
    func nodesBetweenCriticalPoints(_ head: ListNode?) -> [Int] {
        guard var prev = head, var curr = prev.next else {
            return [-1, -1]
        }
        var critical = [Int]()
        var index = 1

        while let next = curr.next {
            if (curr.val > prev.val && curr.val > next.val)
                || (curr.val < prev.val && curr.val < next.val)
            {
                critical.append(index)
            }
            prev = curr
            curr = next
            index += 1
        }

        if critical.count < 2 {
            return [-1, -1]
        }

        var minDist = critical[1] - critical[0]
        for i in 2..<critical.count {
            minDist = min(minDist, critical[i] - critical[i - 1])
        }

        return [minDist, critical[critical.count - 1] - critical[0]]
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
    pub fn nodes_between_critical_points(head: Option<Box<ListNode>>) -> Vec<i32> {
        let mut prev_node = match head {
            Some(node) => node,
            None => return vec![-1, -1],
        };
        let mut prev_val = prev_node.val;
        let mut curr = prev_node.next.take();
        let mut critical = Vec::new();
        let mut index = 1;

        while let Some(mut node) = curr {
            if let Some(next_node) = node.next.as_ref() {
                if (node.val > prev_val && node.val > next_node.val)
                    || (node.val < prev_val && node.val < next_node.val)
                {
                    critical.push(index);
                }
            }
            prev_val = node.val;
            curr = node.next.take();
            index += 1;
        }

        if critical.len() < 2 {
            return vec![-1, -1];
        }

        let mut min_dist = critical[1] - critical[0];
        for i in 2..critical.len() {
            min_dist = min_dist.min(critical[i] - critical[i - 1]);
        }

        vec![min_dist, critical[critical.len() - 1] - critical[0]]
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
     * @param {ListNode | null} head
     * @return {number[]}
     */
    nodesBetweenCriticalPoints(head: ListNode | null): number[] {
        if (!head) return [-1, -1];
        const critical: number[] = [];
        let prev: ListNode = head;
        let curr: ListNode | null = head.next;
        let index = 1;

        while (curr !== null && curr.next !== null) {
            if (
                (curr.val > prev.val && curr.val > curr.next.val) ||
                (curr.val < prev.val && curr.val < curr.next.val)
            ) {
                critical.push(index);
            }
            prev = curr;
            curr = curr.next;
            index++;
        }

        if (critical.length < 2) {
            return [-1, -1];
        }

        let minDist = critical[1] - critical[0];
        for (let i = 2; i < critical.length; i++) {
            minDist = Math.min(minDist, critical[i] - critical[i - 1]);
        }

        return [minDist, critical[critical.length - 1] - critical[0]];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the linked list. In an alternating sequence, almost every interior node is a critical point, so `critical` stores $O(n)$ indices.

---

## 2. One Pass (Constant Space)

### Intuition

We never need the full array of critical point positions. Computing the maximum distance only requires the index of the **first** critical point (`firstIdx`) and the **last** critical point (`lastIdx`). Computing the minimum distance only requires comparing each newly discovered critical point against the immediately preceding one (`lastIdx`). Tracking just these three scalars (`firstIdx`, `lastIdx`, and `minDist`) reduces auxiliary space to $O(1)$.

### Algorithm

1. Initialize `prev = head`, `curr = head.next`, `index = 1`, `firstIdx = -1`, `lastIdx = -1`, and `minDist = +infinity`.
2. While `curr` and `curr.next` are not `null`:
   - Check if `curr` is strictly greater or strictly smaller than both `prev` and `curr.next`.
   - If it is a critical point:
     - If `firstIdx == -1`, set `firstIdx = index`.
     - Otherwise, update `minDist = min(minDist, index - lastIdx)`.
     - Set `lastIdx = index`.
   - Advance `prev = curr`, `curr = curr.next`, and increment `index`.
3. If `firstIdx == lastIdx` (fewer than two critical points were found), return `[-1, -1]`.
4. Otherwise, return `[minDist, lastIdx - firstIdx]`.

::tabs-start

```python
# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next

class Solution:
    def nodesBetweenCriticalPoints(self, head: Optional[ListNode]) -> List[int]:
        prev, curr = head, head.next
        index = 1
        first_idx = last_idx = -1
        min_dist = float('inf')

        while curr and curr.next:
            if (curr.val > prev.val and curr.val > curr.next.val) or (
                curr.val < prev.val and curr.val < curr.next.val
            ):
                if first_idx == -1:
                    first_idx = index
                else:
                    min_dist = min(min_dist, index - last_idx)
                last_idx = index
            prev, curr = curr, curr.next
            index += 1

        if first_idx == last_idx:
            return [-1, -1]
        return [min_dist, last_idx - first_idx]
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
    public int[] nodesBetweenCriticalPoints(ListNode head) {
        ListNode prev = head, curr = head.next;
        int index = 1;
        int firstIdx = -1, lastIdx = -1;
        int minDist = Integer.MAX_VALUE;

        while (curr != null && curr.next != null) {
            if ((curr.val > prev.val && curr.val > curr.next.val)
                || (curr.val < prev.val && curr.val < curr.next.val)) {
                if (firstIdx == -1) {
                    firstIdx = index;
                } else {
                    minDist = Math.min(minDist, index - lastIdx);
                }
                lastIdx = index;
            }
            prev = curr;
            curr = curr.next;
            index++;
        }

        if (firstIdx == lastIdx) {
            return new int[] {-1, -1};
        }
        return new int[] {minDist, lastIdx - firstIdx};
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
    vector<int> nodesBetweenCriticalPoints(ListNode* head) {
        ListNode* prev = head;
        ListNode* curr = head->next;
        int index = 1;
        int firstIdx = -1, lastIdx = -1;
        int minDist = INT_MAX;

        while (curr != nullptr && curr->next != nullptr) {
            if ((curr->val > prev->val && curr->val > curr->next->val) ||
                (curr->val < prev->val && curr->val < curr->next->val)) {
                if (firstIdx == -1) {
                    firstIdx = index;
                } else {
                    minDist = min(minDist, index - lastIdx);
                }
                lastIdx = index;
            }
            prev = curr;
            curr = curr->next;
            index++;
        }

        if (firstIdx == lastIdx) {
            return {-1, -1};
        }
        return {minDist, lastIdx - firstIdx};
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
     * @return {number[]}
     */
    nodesBetweenCriticalPoints(head) {
        let prev = head;
        let curr = head.next;
        let index = 1;
        let firstIdx = -1;
        let lastIdx = -1;
        let minDist = Infinity;

        while (curr !== null && curr.next !== null) {
            if (
                (curr.val > prev.val && curr.val > curr.next.val) ||
                (curr.val < prev.val && curr.val < curr.next.val)
            ) {
                if (firstIdx === -1) {
                    firstIdx = index;
                } else {
                    minDist = Math.min(minDist, index - lastIdx);
                }
                lastIdx = index;
            }
            prev = curr;
            curr = curr.next;
            index++;
        }

        if (firstIdx === lastIdx) {
            return [-1, -1];
        }
        return [minDist, lastIdx - firstIdx];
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
    public int[] NodesBetweenCriticalPoints(ListNode head) {
        ListNode prev = head, curr = head.next;
        int index = 1;
        int firstIdx = -1, lastIdx = -1;
        int minDist = int.MaxValue;

        while (curr != null && curr.next != null) {
            if ((curr.val > prev.val && curr.val > curr.next.val) ||
                (curr.val < prev.val && curr.val < curr.next.val)) {
                if (firstIdx == -1) {
                    firstIdx = index;
                } else {
                    minDist = Math.Min(minDist, index - lastIdx);
                }
                lastIdx = index;
            }
            prev = curr;
            curr = curr.next;
            index++;
        }

        if (firstIdx == lastIdx) {
            return new int[] { -1, -1 };
        }
        return new int[] { minDist, lastIdx - firstIdx };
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

func nodesBetweenCriticalPoints(head *ListNode) []int {
    prev, curr := head, head.Next
    index := 1
    firstIdx, lastIdx := -1, -1
    minDist := -1

    for curr != nil && curr.Next != nil {
        if (curr.Val > prev.Val && curr.Val > curr.Next.Val) ||
            (curr.Val < prev.Val && curr.Val < curr.Next.Val) {
            if firstIdx == -1 {
                firstIdx = index
            } else if diff := index - lastIdx; minDist == -1 || diff < minDist {
                minDist = diff
            }
            lastIdx = index
        }
        prev = curr
        curr = curr.Next
        index++
    }

    if firstIdx == lastIdx {
        return []int{-1, -1}
    }
    return []int{minDist, lastIdx - firstIdx}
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
    fun nodesBetweenCriticalPoints(head: ListNode?): IntArray {
        var prev = head ?: return intArrayOf(-1, -1)
        var curr = prev.next
        var index = 1
        var firstIdx = -1
        var lastIdx = -1
        var minDist = Int.MAX_VALUE

        while (curr != null && curr.next != null) {
            val next = curr.next!!
            if ((curr.`val` > prev.`val` && curr.`val` > next.`val`) ||
                (curr.`val` < prev.`val` && curr.`val` < next.`val`)) {
                if (firstIdx == -1) {
                    firstIdx = index
                } else {
                    minDist = minOf(minDist, index - lastIdx)
                }
                lastIdx = index
            }
            prev = curr
            curr = next
            index++
        }

        if (firstIdx == lastIdx) {
            return intArrayOf(-1, -1)
        }
        return intArrayOf(minDist, lastIdx - firstIdx)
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
    func nodesBetweenCriticalPoints(_ head: ListNode?) -> [Int] {
        guard var prev = head, var curr = prev.next else {
            return [-1, -1]
        }
        var index = 1
        var firstIdx = -1
        var lastIdx = -1
        var minDist = Int.max

        while let next = curr.next {
            if (curr.val > prev.val && curr.val > next.val)
                || (curr.val < prev.val && curr.val < next.val)
            {
                if firstIdx == -1 {
                    firstIdx = index
                } else {
                    minDist = min(minDist, index - lastIdx)
                }
                lastIdx = index
            }
            prev = curr
            curr = next
            index += 1
        }

        if firstIdx == lastIdx {
            return [-1, -1]
        }
        return [minDist, lastIdx - firstIdx]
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
    pub fn nodes_between_critical_points(head: Option<Box<ListNode>>) -> Vec<i32> {
        let mut prev_node = match head {
            Some(node) => node,
            None => return vec![-1, -1],
        };
        let mut prev_val = prev_node.val;
        let mut curr = prev_node.next.take();
        let mut index = 1;
        let mut first_idx = -1;
        let mut last_idx = -1;
        let mut min_dist = i32::MAX;

        while let Some(mut node) = curr {
            if let Some(next_node) = node.next.as_ref() {
                if (node.val > prev_val && node.val > next_node.val)
                    || (node.val < prev_val && node.val < next_node.val)
                {
                    if first_idx == -1 {
                        first_idx = index;
                    } else {
                        min_dist = min_dist.min(index - last_idx);
                    }
                    last_idx = index;
                }
            }
            prev_val = node.val;
            curr = node.next.take();
            index += 1;
        }

        if first_idx == last_idx {
            vec![-1, -1]
        } else {
            vec![min_dist, last_idx - first_idx]
        }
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
     * @param {ListNode | null} head
     * @return {number[]}
     */
    nodesBetweenCriticalPoints(head: ListNode | null): number[] {
        if (!head) return [-1, -1];
        let prev: ListNode = head;
        let curr: ListNode | null = head.next;
        let index = 1;
        let firstIdx = -1;
        let lastIdx = -1;
        let minDist = Infinity;

        while (curr !== null && curr.next !== null) {
            if (
                (curr.val > prev.val && curr.val > curr.next.val) ||
                (curr.val < prev.val && curr.val < curr.next.val)
            ) {
                if (firstIdx === -1) {
                    firstIdx = index;
                } else {
                    minDist = Math.min(minDist, index - lastIdx);
                }
                lastIdx = index;
            }
            prev = curr;
            curr = curr.next;
            index++;
        }

        if (firstIdx === lastIdx) {
            return [-1, -1];
        }
        return [minDist, lastIdx - firstIdx];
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

### Using Non-Strict Inequalities for Extrema

A critical point must be **strictly** greater than both neighbors or **strictly** smaller than both neighbors. Using `>=` or `<=` mistakenly marks plateau nodes (such as `[2, 3, 3, 2]`) as critical points.

### Forgetting the Single Critical Point Case

Checking only `if firstIdx == -1` fails when the list contains **exactly one** critical point: `firstIdx` and `lastIdx` are both non-negative and equal, `minDist` was never updated, and `lastIdx - firstIdx` is `0`. Check `firstIdx == lastIdx` (which handles both 0 and 1 critical points) to return `[-1, -1]`.

### Updating `lastIdx` Before Computing `index - lastIdx`

If you assign `lastIdx = index` before updating `minDist`, every adjacent distance computes as `0`. Always update `minDist` using the previous `lastIdx` before overwriting `lastIdx`.
