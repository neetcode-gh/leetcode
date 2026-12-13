## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Linked List Deletion & Dummy Head** - Removing nodes cleanly, including the original head, by anchoring traversal at a sentinel node
- **Binary Search** - Searching a sorted array in $O(\log m)$ time
- **Hash Sets & Direct-Address Arrays** - Achieving $O(1)$ membership checks for integer keys

---

## 1. Sorting + Binary Search

### Intuition

Scanning the entire `nums` array linearly for every node in the linked list would take $O(n \cdot m)$ time, which is too slow when both `nums` and the list can have up to $10^5$ elements. If we sort `nums` first, we can test whether each node's value appears in `nums` using binary search in $O(\log m)$ time. Anchoring a `dummy` node in front of `head` lets us unlink removed nodes uniformly even when the original `head` is deleted.

### Algorithm

1. Sort `nums` in ascending order.
2. Create a `dummy` node with `dummy.next = head` and set `curr = dummy`.
3. While `curr.next` is not `null`:
   - Binary search for `curr.next.val` in `nums`.
   - If found, bypass the node by setting `curr.next = curr.next.next`.
   - Otherwise, advance `curr = curr.next`.
4. Return `dummy.next`.

::tabs-start

```python
# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next

class Solution:
    def modifiedList(self, nums: List[int], head: Optional[ListNode]) -> Optional[ListNode]:
        nums.sort()

        def contains(target: int) -> bool:
            lo, hi = 0, len(nums) - 1
            while lo <= hi:
                mid = lo + (hi - lo) // 2
                if nums[mid] == target:
                    return True
                elif nums[mid] < target:
                    lo = mid + 1
                else:
                    hi = mid - 1
            return False

        dummy = ListNode(0, head)
        curr = dummy
        while curr.next:
            if contains(curr.next.val):
                curr.next = curr.next.next
            else:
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
    private boolean contains(int[] nums, int target) {
        int lo = 0, hi = nums.length - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] == target) {
                return true;
            } else if (nums[mid] < target) {
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        return false;
    }

    public ListNode modifiedList(int[] nums, ListNode head) {
        Arrays.sort(nums);
        ListNode dummy = new ListNode(0, head);
        ListNode curr = dummy;

        while (curr.next != null) {
            if (contains(nums, curr.next.val)) {
                curr.next = curr.next.next;
            } else {
                curr = curr.next;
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
    ListNode* modifiedList(vector<int>& nums, ListNode* head) {
        sort(nums.begin(), nums.end());
        ListNode dummy(0, head);
        ListNode* curr = &dummy;

        while (curr->next != nullptr) {
            if (binary_search(nums.begin(), nums.end(), curr->next->val)) {
                curr->next = curr->next->next;
            } else {
                curr = curr->next;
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
     * @param {number[]} nums
     * @param {ListNode} head
     * @return {ListNode}
     */
    modifiedList(nums, head) {
        nums.sort((a, b) => a - b);

        const contains = (target) => {
            let lo = 0,
                hi = nums.length - 1;
            while (lo <= hi) {
                const mid = lo + Math.floor((hi - lo) / 2);
                if (nums[mid] === target) return true;
                if (nums[mid] < target) lo = mid + 1;
                else hi = mid - 1;
            }
            return false;
        };

        const dummy = new ListNode(0, head);
        let curr = dummy;

        while (curr.next !== null) {
            if (contains(curr.next.val)) {
                curr.next = curr.next.next;
            } else {
                curr = curr.next;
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
    public ListNode ModifiedList(int[] nums, ListNode head) {
        Array.Sort(nums);
        ListNode dummy = new ListNode(0, head);
        ListNode curr = dummy;

        while (curr.next != null) {
            if (Array.BinarySearch(nums, curr.next.val) >= 0) {
                curr.next = curr.next.next;
            } else {
                curr = curr.next;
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

func modifiedList(nums []int, head *ListNode) *ListNode {
    sort.Ints(nums)

    contains := func(target int) bool {
        lo, hi := 0, len(nums)-1
        for lo <= hi {
            mid := lo + (hi-lo)/2
            if nums[mid] == target {
                return true
            }
            if nums[mid] < target {
                lo = mid + 1
            } else {
                hi = mid - 1
            }
        }
        return false
    }

    dummy := &ListNode{Val: 0, Next: head}
    curr := dummy

    for curr.Next != nil {
        if contains(curr.Next.Val) {
            curr.Next = curr.Next.Next
        } else {
            curr = curr.Next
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
    fun modifiedList(nums: IntArray, head: ListNode?): ListNode? {
        nums.sort()
        val dummy = ListNode(0)
        dummy.next = head
        var curr: ListNode? = dummy

        while (curr?.next != null) {
            val nextNode = curr.next!!
            if (nums.binarySearch(nextNode.`val`) >= 0) {
                curr.next = nextNode.next
            } else {
                curr = nextNode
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
 * }
 */

class Solution {
    func modifiedList(_ nums: [Int], _ head: ListNode?) -> ListNode? {
        let sorted = nums.sorted()

        func contains(_ target: Int) -> Bool {
            var lo = 0, hi = sorted.count - 1
            while lo <= hi {
                let mid = lo + (hi - lo) / 2
                if sorted[mid] == target {
                    return true
                } else if sorted[mid] < target {
                    lo = mid + 1
                } else {
                    hi = mid - 1
                }
            }
            return false
        }

        let dummy = ListNode(0)
        dummy.next = head
        var curr: ListNode? = dummy

        while let nextNode = curr?.next {
            if contains(nextNode.val) {
                curr?.next = nextNode.next
            } else {
                curr = nextNode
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
    pub fn modified_list(nums: Vec<i32>, head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let mut nums = nums;
        nums.sort_unstable();
        let mut dummy = Box::new(ListNode::new(0));
        let mut tail = &mut dummy;
        let mut curr = head;

        while let Some(mut node) = curr {
            curr = node.next.take();
            if nums.binary_search(&node.val).is_err() {
                tail.next = Some(node);
                tail = tail.next.as_mut().unwrap();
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
     * @param {number[]} nums
     * @param {ListNode | null} head
     * @return {ListNode | null}
     */
    modifiedList(nums: number[], head: ListNode | null): ListNode | null {
        nums.sort((a, b) => a - b);

        const contains = (target: number): boolean => {
            let lo = 0,
                hi = nums.length - 1;
            while (lo <= hi) {
                const mid = lo + Math.floor((hi - lo) / 2);
                if (nums[mid] === target) return true;
                if (nums[mid] < target) lo = mid + 1;
                else hi = mid - 1;
            }
            return false;
        };

        const dummy = new ListNode(0, head);
        let curr: ListNode = dummy;

        while (curr.next !== null) {
            if (contains(curr.next.val)) {
                curr.next = curr.next.next;
            } else {
                curr = curr.next;
            }
        }

        return dummy.next;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((m + n) \log m)$
- Space complexity: $O(1)$ or $O(m)$ depending on the sorting algorithm

> Where $m$ is the length of `nums` and $n$ is the number of nodes in the linked list.

---

## 2. Hash Set

### Intuition

Instead of sorting `nums` and paying $O(\log m)$ per node lookup, we can insert all values of `nums` into a hash set in $O(m)$ time. Each node in the linked list can then be checked in $O(1)$ average time. Using a `dummy` node before `head` lets us skip consecutive removed nodes (including leading ones) with a single pointer loop.

### Algorithm

1. Insert all elements of `nums` into a hash set `toRemove`.
2. Create a `dummy` node with `dummy.next = head` and set `curr = dummy`.
3. While `curr.next` is not `null`:
   - If `curr.next.val` is in `toRemove`, unlink it via `curr.next = curr.next.next`.
   - Otherwise, advance `curr = curr.next`.
4. Return `dummy.next`.

::tabs-start

```python
# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next

class Solution:
    def modifiedList(self, nums: List[int], head: Optional[ListNode]) -> Optional[ListNode]:
        to_remove = set(nums)
        dummy = ListNode(0, head)
        curr = dummy

        while curr.next:
            if curr.next.val in to_remove:
                curr.next = curr.next.next
            else:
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
    public ListNode modifiedList(int[] nums, ListNode head) {
        Set<Integer> toRemove = new HashSet<>();
        for (int num : nums) {
            toRemove.add(num);
        }

        ListNode dummy = new ListNode(0, head);
        ListNode curr = dummy;

        while (curr.next != null) {
            if (toRemove.contains(curr.next.val)) {
                curr.next = curr.next.next;
            } else {
                curr = curr.next;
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
    ListNode* modifiedList(vector<int>& nums, ListNode* head) {
        unordered_set<int> toRemove(nums.begin(), nums.end());
        ListNode dummy(0, head);
        ListNode* curr = &dummy;

        while (curr->next != nullptr) {
            if (toRemove.count(curr->next->val)) {
                curr->next = curr->next->next;
            } else {
                curr = curr->next;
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
     * @param {number[]} nums
     * @param {ListNode} head
     * @return {ListNode}
     */
    modifiedList(nums, head) {
        const toRemove = new Set(nums);
        const dummy = new ListNode(0, head);
        let curr = dummy;

        while (curr.next !== null) {
            if (toRemove.has(curr.next.val)) {
                curr.next = curr.next.next;
            } else {
                curr = curr.next;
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
    public ListNode ModifiedList(int[] nums, ListNode head) {
        var toRemove = new HashSet<int>(nums);
        ListNode dummy = new ListNode(0, head);
        ListNode curr = dummy;

        while (curr.next != null) {
            if (toRemove.Contains(curr.next.val)) {
                curr.next = curr.next.next;
            } else {
                curr = curr.next;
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

func modifiedList(nums []int, head *ListNode) *ListNode {
    toRemove := make(map[int]bool, len(nums))
    for _, num := range nums {
        toRemove[num] = true
    }

    dummy := &ListNode{Val: 0, Next: head}
    curr := dummy

    for curr.Next != nil {
        if toRemove[curr.Next.Val] {
            curr.Next = curr.Next.Next
        } else {
            curr = curr.Next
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
    fun modifiedList(nums: IntArray, head: ListNode?): ListNode? {
        val toRemove = nums.toHashSet()
        val dummy = ListNode(0)
        dummy.next = head
        var curr: ListNode? = dummy

        while (curr?.next != null) {
            val nextNode = curr.next!!
            if (nextNode.`val` in toRemove) {
                curr.next = nextNode.next
            } else {
                curr = nextNode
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
 * }
 */

class Solution {
    func modifiedList(_ nums: [Int], _ head: ListNode?) -> ListNode? {
        let toRemove = Set(nums)
        let dummy = ListNode(0)
        dummy.next = head
        var curr: ListNode? = dummy

        while let nextNode = curr?.next {
            if toRemove.contains(nextNode.val) {
                curr?.next = nextNode.next
            } else {
                curr = nextNode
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
    pub fn modified_list(nums: Vec<i32>, head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let to_remove: std::collections::HashSet<i32> = nums.into_iter().collect();
        let mut dummy = Box::new(ListNode::new(0));
        let mut tail = &mut dummy;
        let mut curr = head;

        while let Some(mut node) = curr {
            curr = node.next.take();
            if !to_remove.contains(&node.val) {
                tail.next = Some(node);
                tail = tail.next.as_mut().unwrap();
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
     * @param {number[]} nums
     * @param {ListNode | null} head
     * @return {ListNode | null}
     */
    modifiedList(nums: number[], head: ListNode | null): ListNode | null {
        const toRemove = new Set(nums);
        const dummy = new ListNode(0, head);
        let curr: ListNode = dummy;

        while (curr.next !== null) {
            if (toRemove.has(curr.next.val)) {
                curr.next = curr.next.next;
            } else {
                curr = curr.next;
            }
        }

        return dummy.next;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m + n)$
- Space complexity: $O(m)$

> Where $m$ is the length of `nums` and $n$ is the number of nodes in the linked list.

---

## 3. Boolean Array Lookup

### Intuition

All values in `nums` and the linked list are positive integers bounded by $10^5$. Because the value range is small and dense, we can replace the hash set with a direct-indexed boolean array of size `maxVal + 1`, where `maxVal` is the maximum element in `nums`. Checking whether a node should be deleted becomes a single bounds check and array indexing operation with guaranteed worst-case $O(1)$ time and no hashing overhead.

### Algorithm

1. Find `maxVal`, the maximum value in `nums`.
2. Allocate a boolean array `toRemove` of size `maxVal + 1` initialized to `false`, and set `toRemove[num] = true` for each `num` in `nums`.
3. Create a `dummy` node with `dummy.next = head` and set `curr = dummy`.
4. While `curr.next` is not `null`:
   - If `curr.next.val <= maxVal` and `toRemove[curr.next.val]` is `true`, bypass it (`curr.next = curr.next.next`).
   - Otherwise, advance `curr = curr.next`.
5. Return `dummy.next`.

::tabs-start

```python
# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next

class Solution:
    def modifiedList(self, nums: List[int], head: Optional[ListNode]) -> Optional[ListNode]:
        max_val = max(nums)
        to_remove = [False] * (max_val + 1)
        for num in nums:
            to_remove[num] = True

        dummy = ListNode(0, head)
        curr = dummy

        while curr.next:
            val = curr.next.val
            if val <= max_val and to_remove[val]:
                curr.next = curr.next.next
            else:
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
    public ListNode modifiedList(int[] nums, ListNode head) {
        int maxVal = 0;
        for (int num : nums) {
            if (num > maxVal) {
                maxVal = num;
            }
        }

        boolean[] toRemove = new boolean[maxVal + 1];
        for (int num : nums) {
            toRemove[num] = true;
        }

        ListNode dummy = new ListNode(0, head);
        ListNode curr = dummy;

        while (curr.next != null) {
            int val = curr.next.val;
            if (val <= maxVal && toRemove[val]) {
                curr.next = curr.next.next;
            } else {
                curr = curr.next;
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
    ListNode* modifiedList(vector<int>& nums, ListNode* head) {
        int maxVal = *max_element(nums.begin(), nums.end());
        vector<bool> toRemove(maxVal + 1, false);
        for (int num : nums) {
            toRemove[num] = true;
        }

        ListNode dummy(0, head);
        ListNode* curr = &dummy;

        while (curr->next != nullptr) {
            int val = curr->next->val;
            if (val <= maxVal && toRemove[val]) {
                curr->next = curr->next->next;
            } else {
                curr = curr->next;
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
     * @param {number[]} nums
     * @param {ListNode} head
     * @return {ListNode}
     */
    modifiedList(nums, head) {
        let maxVal = 0;
        for (const num of nums) {
            if (num > maxVal) maxVal = num;
        }

        const toRemove = new Uint8Array(maxVal + 1);
        for (const num of nums) {
            toRemove[num] = 1;
        }

        const dummy = new ListNode(0, head);
        let curr = dummy;

        while (curr.next !== null) {
            const val = curr.next.val;
            if (val <= maxVal && toRemove[val] === 1) {
                curr.next = curr.next.next;
            } else {
                curr = curr.next;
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
    public ListNode ModifiedList(int[] nums, ListNode head) {
        int maxVal = 0;
        foreach (int num in nums) {
            if (num > maxVal) maxVal = num;
        }

        bool[] toRemove = new bool[maxVal + 1];
        foreach (int num in nums) {
            toRemove[num] = true;
        }

        ListNode dummy = new ListNode(0, head);
        ListNode curr = dummy;

        while (curr.next != null) {
            int val = curr.next.val;
            if (val <= maxVal && toRemove[val]) {
                curr.next = curr.next.next;
            } else {
                curr = curr.next;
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

func modifiedList(nums []int, head *ListNode) *ListNode {
    maxVal := 0
    for _, num := range nums {
        if num > maxVal {
            maxVal = num
        }
    }

    toRemove := make([]bool, maxVal+1)
    for _, num := range nums {
        toRemove[num] = true
    }

    dummy := &ListNode{Val: 0, Next: head}
    curr := dummy

    for curr.Next != nil {
        val := curr.Next.Val
        if val <= maxVal && toRemove[val] {
            curr.Next = curr.Next.Next
        } else {
            curr = curr.Next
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
    fun modifiedList(nums: IntArray, head: ListNode?): ListNode? {
        var maxVal = 0
        for (num in nums) {
            if (num > maxVal) maxVal = num
        }

        val toRemove = BooleanArray(maxVal + 1)
        for (num in nums) {
            toRemove[num] = true
        }

        val dummy = ListNode(0)
        dummy.next = head
        var curr: ListNode? = dummy

        while (curr?.next != null) {
            val nextNode = curr.next!!
            val v = nextNode.`val`
            if (v <= maxVal && toRemove[v]) {
                curr.next = nextNode.next
            } else {
                curr = nextNode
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
 * }
 */

class Solution {
    func modifiedList(_ nums: [Int], _ head: ListNode?) -> ListNode? {
        var maxVal = 0
        for num in nums {
            if num > maxVal {
                maxVal = num
            }
        }

        var toRemove = Array(repeating: false, count: maxVal + 1)
        for num in nums {
            toRemove[num] = true
        }

        let dummy = ListNode(0)
        dummy.next = head
        var curr: ListNode? = dummy

        while let nextNode = curr?.next {
            let val = nextNode.val
            if val <= maxVal && toRemove[val] {
                curr?.next = nextNode.next
            } else {
                curr = nextNode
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
    pub fn modified_list(nums: Vec<i32>, head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let max_val = *nums.iter().max().unwrap_or(&0) as usize;
        let mut to_remove = vec![false; max_val + 1];
        for num in nums {
            to_remove[num as usize] = true;
        }

        let mut dummy = Box::new(ListNode::new(0));
        let mut tail = &mut dummy;
        let mut curr = head;

        while let Some(mut node) = curr {
            curr = node.next.take();
            let val = node.val as usize;
            if val > max_val || !to_remove[val] {
                tail.next = Some(node);
                tail = tail.next.as_mut().unwrap();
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
     * @param {number[]} nums
     * @param {ListNode | null} head
     * @return {ListNode | null}
     */
    modifiedList(nums: number[], head: ListNode | null): ListNode | null {
        let maxVal = 0;
        for (const num of nums) {
            if (num > maxVal) maxVal = num;
        }

        const toRemove = new Uint8Array(maxVal + 1);
        for (const num of nums) {
            toRemove[num] = 1;
        }

        const dummy = new ListNode(0, head);
        let curr: ListNode = dummy;

        while (curr.next !== null) {
            const val = curr.next.val;
            if (val <= maxVal && toRemove[val] === 1) {
                curr.next = curr.next.next;
            } else {
                curr = curr.next;
            }
        }

        return dummy.next;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m + n + M)$
- Space complexity: $O(M)$

> Where $m$ is the length of `nums`, $n$ is the number of nodes in the linked list, and $M = \max(\text{nums}) \le 10^5$.

---

## Common Pitfalls

### Advancing `curr` After Deleting a Node

When `curr.next` is removed by setting `curr.next = curr.next.next`, you must **not** advance `curr` in the same iteration. Otherwise, two consecutive nodes that both belong to `nums` will cause the second one to be skipped and left in the output list.

### Forgetting to Handle Head Deletion

If the original `head` (or several consecutive leading nodes) appears in `nums`, returning `head` directly yields the deleted nodes. Using a `dummy` node linked to `head` and returning `dummy.next` handles any number of leading deletions automatically.

### Indexing Out of Bounds in the Boolean Array

When sizing `toRemove` to `max(nums) + 1`, a surviving linked list node can still hold a value strictly greater than `max(nums)`. Always check `val <= maxVal` before indexing `toRemove[val]`.
