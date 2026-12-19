## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search Trees** - An in-order traversal of a BST visits values in sorted order
- **Divide and Conquer** - Picking the middle as root keeps both subtrees about the same size
- **Fast and Slow Pointers** - Finds the middle of a linked list in one pass

---

## 1. Array and Divide and Conquer

### Intuition

A height-balanced BST is easiest to build when we can jump to the middle of a sorted range: that middle value becomes the root, the values before it form the left subtree and the values after it form the right subtree. Repeating this on both halves keeps the two sides within one node of each other in size, so the tree stays balanced.

A linked list gives no direct access to the middle, so we first copy the values into an array. Then building the tree is the standard recursion on index ranges.

### Algorithm

1. Walk the list and copy every value into an array `vals`.
2. Define `build(l, r)` for the range `vals[l..r]`:
    - If `l > r`, return null.
    - Let `mid = (l + r) / 2` and create a node with `vals[mid]`.
    - Set its left child to `build(l, mid - 1)` and its right child to `build(mid + 1, r)`.
3. Return `build(0, n - 1)`, where `n` is the number of values.

::tabs-start

```python
# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right

class Solution:
    def sortedListToBST(self, head: Optional[ListNode]) -> Optional[TreeNode]:
        vals = []
        while head:
            vals.append(head.val)
            head = head.next

        def build(l: int, r: int) -> Optional[TreeNode]:
            if l > r:
                return None
            mid = (l + r) // 2
            return TreeNode(vals[mid], build(l, mid - 1), build(mid + 1, r))

        return build(0, len(vals) - 1)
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
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     int val;
 *     TreeNode left;
 *     TreeNode right;
 *     TreeNode() {}
 *     TreeNode(int val) { this.val = val; }
 *     TreeNode(int val, TreeNode left, TreeNode right) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */

class Solution {
    private List<Integer> vals;

    public TreeNode sortedListToBST(ListNode head) {
        vals = new ArrayList<>();
        while (head != null) {
            vals.add(head.val);
            head = head.next;
        }
        return build(0, vals.size() - 1);
    }

    private TreeNode build(int l, int r) {
        if (l > r) {
            return null;
        }
        int mid = (l + r) / 2;
        TreeNode root = new TreeNode(vals.get(mid));
        root.left = build(l, mid - 1);
        root.right = build(mid + 1, r);
        return root;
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
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

class Solution {
public:
    TreeNode* sortedListToBST(ListNode* head) {
        vector<int> vals;
        while (head) {
            vals.push_back(head->val);
            head = head->next;
        }
        return build(vals, 0, (int)vals.size() - 1);
    }

private:
    TreeNode* build(const vector<int>& vals, int l, int r) {
        if (l > r) return nullptr;
        int mid = (l + r) / 2;
        TreeNode* root = new TreeNode(vals[mid]);
        root->left = build(vals, l, mid - 1);
        root->right = build(vals, mid + 1, r);
        return root;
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
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     constructor(val = 0, left = null, right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */

class Solution {
    /**
     * @param {ListNode} head
     * @return {TreeNode}
     */
    sortedListToBST(head) {
        const vals = [];
        while (head !== null) {
            vals.push(head.val);
            head = head.next;
        }

        const build = (l, r) => {
            if (l > r) return null;
            const mid = Math.floor((l + r) / 2);
            return new TreeNode(vals[mid], build(l, mid - 1), build(mid + 1, r));
        };

        return build(0, vals.length - 1);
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
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     public int val;
 *     public TreeNode left;
 *     public TreeNode right;
 *     public TreeNode(int val=0, TreeNode left=null, TreeNode right=null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */

public class Solution {
    private List<int> vals;

    public TreeNode SortedListToBST(ListNode head) {
        vals = new List<int>();
        while (head != null) {
            vals.Add(head.val);
            head = head.next;
        }
        return Build(0, vals.Count - 1);
    }

    private TreeNode Build(int l, int r) {
        if (l > r) {
            return null;
        }
        int mid = (l + r) / 2;
        TreeNode root = new TreeNode(vals[mid]);
        root.left = Build(l, mid - 1);
        root.right = Build(mid + 1, r);
        return root;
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
/**
 * Definition for a binary tree node.
 * type TreeNode struct {
 *     Val int
 *     Left *TreeNode
 *     Right *TreeNode
 * }
 */

func sortedListToBST(head *ListNode) *TreeNode {
    vals := []int{}
    for node := head; node != nil; node = node.Next {
        vals = append(vals, node.Val)
    }

    var build func(l, r int) *TreeNode
    build = func(l, r int) *TreeNode {
        if l > r {
            return nil
        }
        mid := (l + r) / 2
        return &TreeNode{Val: vals[mid], Left: build(l, mid-1), Right: build(mid+1, r)}
    }
    return build(0, len(vals)-1)
}
```

```kotlin
/**
 * Definition for singly-linked list.
 * class ListNode(var `val`: Int) {
 *     var next: ListNode? = null
 * }
 */
/**
 * Definition for a binary tree node.
 * class TreeNode(var `val`: Int) {
 *     var left: TreeNode? = null
 *     var right: TreeNode? = null
 * }
 */

class Solution {
    fun sortedListToBST(head: ListNode?): TreeNode? {
        val vals = mutableListOf<Int>()
        var node = head
        while (node != null) {
            vals.add(node.`val`)
            node = node.next
        }
        return build(vals, 0, vals.size - 1)
    }

    private fun build(vals: List<Int>, l: Int, r: Int): TreeNode? {
        if (l > r) {
            return null
        }
        val mid = (l + r) / 2
        val root = TreeNode(vals[mid])
        root.left = build(vals, l, mid - 1)
        root.right = build(vals, mid + 1, r)
        return root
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
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     var val: Int
 *     var left: TreeNode?
 *     var right: TreeNode?
 *     init(_ val: Int) {
 *         self.val = val
 *         self.left = nil
 *         self.right = nil
 *     }
 *     convenience init(_ val: Int, _ left: TreeNode?, _ right: TreeNode?) {
 *         self.init(val)
 *         self.left = left
 *         self.right = right
 *     }
 * }
 */

class Solution {
    func sortedListToBST(_ head: ListNode?) -> TreeNode? {
        var vals: [Int] = []
        var node = head
        while let cur = node {
            vals.append(cur.val)
            node = cur.next
        }

        func build(_ l: Int, _ r: Int) -> TreeNode? {
            if l > r {
                return nil
            }
            let mid = (l + r) / 2
            return TreeNode(vals[mid], build(l, mid - 1), build(mid + 1, r))
        }

        return build(0, vals.count - 1)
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
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct TreeNode {
//     pub val: i32,
//     pub left: Option<Rc<RefCell<TreeNode>>>,
//     pub right: Option<Rc<RefCell<TreeNode>>>,
// }
//
// impl TreeNode {
//     #[inline]
//     pub fn new(val: i32) -> Self {
//         TreeNode {
//             val,
//             left: None,
//             right: None,
//         }
//     }
// }

impl Solution {
    pub fn sorted_list_to_bst(head: Option<Box<ListNode>>) -> Option<Rc<RefCell<TreeNode>>> {
        fn build(vals: &[i32]) -> Option<Rc<RefCell<TreeNode>>> {
            if vals.is_empty() {
                return None;
            }
            let mid = vals.len() / 2;
            let mut root = TreeNode::new(vals[mid]);
            root.left = build(&vals[..mid]);
            root.right = build(&vals[mid + 1..]);
            Some(Rc::new(RefCell::new(root)))
        }

        let mut vals = Vec::new();
        let mut cur = head.as_ref();
        while let Some(node) = cur {
            vals.push(node.val);
            cur = node.next.as_ref();
        }
        build(&vals)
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
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     val: number;
 *     left: TreeNode | null;
 *     right: TreeNode | null;
 *     constructor(val = 0, left: TreeNode | null = null, right: TreeNode | null = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */

class Solution {
    /**
     * @param {ListNode} head
     * @return {TreeNode}
     */
    sortedListToBST(head: ListNode | null): TreeNode | null {
        const vals: number[] = [];
        while (head !== null) {
            vals.push(head.val);
            head = head.next;
        }

        const build = (l: number, r: number): TreeNode | null => {
            if (l > r) return null;
            const mid = Math.floor((l + r) / 2);
            return new TreeNode(vals[mid], build(l, mid - 1), build(mid + 1, r));
        };

        return build(0, vals.length - 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the list. The array holds $n$ values, and the recursion goes $O(\log n)$ deep. The Rust version slices the array instead of passing indices.

---

## 2. Slow and Fast Pointers

### Intuition

To avoid the extra array, find the middle node directly in the list. A slow pointer that moves one step while a fast pointer moves two ends on the middle node when the fast one reaches the end. That node becomes the root.

We then cut the list just before the middle with a `prev` pointer. The part before the middle builds the left subtree and the part after it builds the right subtree, each by the same procedure. This uses no array, but each level of recursion scans the list again. Note that the cut changes the input list.

### Algorithm

1. If the list is empty, return null. If it has one node, return a tree node with that value.
2. Start `slow` and `fast` at `head`, with `prev = null`. While `fast` and `fast.next` exist, set `prev = slow`, move `slow` one step and `fast` two steps.
3. Set `prev.next = null` so the left half ends just before the middle.
4. Create the root from `slow.val`.
5. Set `root.left` to the result for `head`, and `root.right` to the result for `slow.next`.
6. Return `root`.

::tabs-start

```python
# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right

class Solution:
    def sortedListToBST(self, head: Optional[ListNode]) -> Optional[TreeNode]:
        if not head:
            return None
        if not head.next:
            return TreeNode(head.val)

        slow, fast, prev = head, head, None
        while fast and fast.next:
            prev = slow
            slow = slow.next
            fast = fast.next.next

        prev.next = None
        root = TreeNode(slow.val)
        root.left = self.sortedListToBST(head)
        root.right = self.sortedListToBST(slow.next)
        return root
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
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     int val;
 *     TreeNode left;
 *     TreeNode right;
 *     TreeNode() {}
 *     TreeNode(int val) { this.val = val; }
 *     TreeNode(int val, TreeNode left, TreeNode right) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */

class Solution {
    public TreeNode sortedListToBST(ListNode head) {
        if (head == null) {
            return null;
        }
        if (head.next == null) {
            return new TreeNode(head.val);
        }

        ListNode slow = head, fast = head, prev = null;
        while (fast != null && fast.next != null) {
            prev = slow;
            slow = slow.next;
            fast = fast.next.next;
        }

        prev.next = null;
        TreeNode root = new TreeNode(slow.val);
        root.left = sortedListToBST(head);
        root.right = sortedListToBST(slow.next);
        return root;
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
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

class Solution {
public:
    TreeNode* sortedListToBST(ListNode* head) {
        if (!head) return nullptr;
        if (!head->next) return new TreeNode(head->val);

        ListNode *slow = head, *fast = head, *prev = nullptr;
        while (fast && fast->next) {
            prev = slow;
            slow = slow->next;
            fast = fast->next->next;
        }

        prev->next = nullptr;
        TreeNode* root = new TreeNode(slow->val);
        root->left = sortedListToBST(head);
        root->right = sortedListToBST(slow->next);
        return root;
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
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     constructor(val = 0, left = null, right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */

class Solution {
    /**
     * @param {ListNode} head
     * @return {TreeNode}
     */
    sortedListToBST(head) {
        if (head === null) return null;
        if (head.next === null) return new TreeNode(head.val);

        let slow = head,
            fast = head,
            prev = null;
        while (fast !== null && fast.next !== null) {
            prev = slow;
            slow = slow.next;
            fast = fast.next.next;
        }

        prev.next = null;
        const root = new TreeNode(slow.val);
        root.left = this.sortedListToBST(head);
        root.right = this.sortedListToBST(slow.next);
        return root;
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
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     public int val;
 *     public TreeNode left;
 *     public TreeNode right;
 *     public TreeNode(int val=0, TreeNode left=null, TreeNode right=null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */

public class Solution {
    public TreeNode SortedListToBST(ListNode head) {
        if (head == null) {
            return null;
        }
        if (head.next == null) {
            return new TreeNode(head.val);
        }

        ListNode slow = head, fast = head, prev = null;
        while (fast != null && fast.next != null) {
            prev = slow;
            slow = slow.next;
            fast = fast.next.next;
        }

        prev.next = null;
        TreeNode root = new TreeNode(slow.val);
        root.left = SortedListToBST(head);
        root.right = SortedListToBST(slow.next);
        return root;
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
/**
 * Definition for a binary tree node.
 * type TreeNode struct {
 *     Val int
 *     Left *TreeNode
 *     Right *TreeNode
 * }
 */

func sortedListToBST(head *ListNode) *TreeNode {
    if head == nil {
        return nil
    }
    if head.Next == nil {
        return &TreeNode{Val: head.Val}
    }

    slow, fast := head, head
    var prev *ListNode
    for fast != nil && fast.Next != nil {
        prev = slow
        slow = slow.Next
        fast = fast.Next.Next
    }

    prev.Next = nil
    root := &TreeNode{Val: slow.Val}
    root.Left = sortedListToBST(head)
    root.Right = sortedListToBST(slow.Next)
    return root
}
```

```kotlin
/**
 * Definition for singly-linked list.
 * class ListNode(var `val`: Int) {
 *     var next: ListNode? = null
 * }
 */
/**
 * Definition for a binary tree node.
 * class TreeNode(var `val`: Int) {
 *     var left: TreeNode? = null
 *     var right: TreeNode? = null
 * }
 */

class Solution {
    fun sortedListToBST(head: ListNode?): TreeNode? {
        if (head == null) return null
        if (head.next == null) return TreeNode(head.`val`)

        var slow: ListNode = head
        var fast: ListNode? = head
        var prev: ListNode? = null
        while (fast != null && fast.next != null) {
            prev = slow
            slow = slow.next!!
            fast = fast.next!!.next
        }

        prev!!.next = null
        val root = TreeNode(slow.`val`)
        root.left = sortedListToBST(head)
        root.right = sortedListToBST(slow.next)
        return root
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
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     var val: Int
 *     var left: TreeNode?
 *     var right: TreeNode?
 *     init(_ val: Int) {
 *         self.val = val
 *         self.left = nil
 *         self.right = nil
 *     }
 *     convenience init(_ val: Int, _ left: TreeNode?, _ right: TreeNode?) {
 *         self.init(val)
 *         self.left = left
 *         self.right = right
 *     }
 * }
 */

class Solution {
    func sortedListToBST(_ head: ListNode?) -> TreeNode? {
        guard let head = head else {
            return nil
        }
        if head.next == nil {
            return TreeNode(head.val)
        }

        var slow: ListNode = head
        var fast: ListNode? = head
        var prev: ListNode? = nil
        while fast != nil && fast!.next != nil {
            prev = slow
            slow = slow.next!
            fast = fast!.next!.next
        }

        prev!.next = nil
        let root = TreeNode(slow.val)
        root.left = sortedListToBST(head)
        root.right = sortedListToBST(slow.next)
        return root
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
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct TreeNode {
//     pub val: i32,
//     pub left: Option<Rc<RefCell<TreeNode>>>,
//     pub right: Option<Rc<RefCell<TreeNode>>>,
// }
//
// impl TreeNode {
//     #[inline]
//     pub fn new(val: i32) -> Self {
//         TreeNode {
//             val,
//             left: None,
//             right: None,
//         }
//     }
// }

impl Solution {
    pub fn sorted_list_to_bst(head: Option<Box<ListNode>>) -> Option<Rc<RefCell<TreeNode>>> {
        let mut head = head?;
        if head.next.is_none() {
            return Some(Rc::new(RefCell::new(TreeNode::new(head.val))));
        }

        let mut len = 0;
        let mut cur = Some(&head);
        while let Some(node) = cur {
            len += 1;
            cur = node.next.as_ref();
        }

        let mut prev = &mut head;
        for _ in 0..len / 2 - 1 {
            prev = prev.next.as_mut().unwrap();
        }
        let mut mid = prev.next.take().unwrap();
        let right = mid.next.take();

        let mut root = TreeNode::new(mid.val);
        root.left = Self::sorted_list_to_bst(Some(head));
        root.right = Self::sorted_list_to_bst(right);
        Some(Rc::new(RefCell::new(root)))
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
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     val: number;
 *     left: TreeNode | null;
 *     right: TreeNode | null;
 *     constructor(val = 0, left: TreeNode | null = null, right: TreeNode | null = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */

class Solution {
    /**
     * @param {ListNode} head
     * @return {TreeNode}
     */
    sortedListToBST(head: ListNode | null): TreeNode | null {
        if (head === null) return null;
        if (head.next === null) return new TreeNode(head.val);

        let slow: ListNode = head;
        let fast: ListNode | null = head;
        let prev: ListNode | null = null;
        while (fast !== null && fast.next !== null) {
            prev = slow;
            slow = slow.next!;
            fast = fast.next.next;
        }

        prev!.next = null;
        const root = new TreeNode(slow.val);
        root.left = this.sortedListToBST(head);
        root.right = this.sortedListToBST(slow.next);
        return root;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(\log n)$

> Where $n$ is the number of nodes in the list. The recursion is $O(\log n)$ deep because each call halves the list, and every level of the recursion scans $n$ nodes in total. The Rust version finds the same middle node by counting the list's length and walking halfway, since two pointers into one owned list are awkward in Rust.

---

## 3. Simulated In-Order Traversal

### Intuition

In a BST, an in-order traversal visits values in increasing order, which is exactly the order of the list. So if we build the tree by in-order recursion, the next list node is always the one the tree needs next.

We first count the nodes. Then `build(lo, hi)` first builds the left subtree, which uses up the list nodes smaller than the root, takes the current list node as the root, moves the list pointer forward, and builds the right subtree from the nodes after it. Each list node is read exactly once, in order, so no array and no repeated scanning is needed.

### Algorithm

1. Count the nodes to get the length `n`, and keep a pointer `current` at `head`.
2. Define `build(lo, hi)` over index positions:
    - If `lo > hi`, return null.
    - Let `mid = (lo + hi) / 2` and build the left subtree with `build(lo, mid - 1)`.
    - Create the root from `current.val`, then move `current` to `current.next`.
    - Build the right subtree with `build(mid + 1, hi)` and return the root.
3. Return `build(0, n - 1)`.

::tabs-start

```python
# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right

class Solution:
    def sortedListToBST(self, head: Optional[ListNode]) -> Optional[TreeNode]:
        length = 0
        node = head
        while node:
            length += 1
            node = node.next
        current = head

        def build(lo: int, hi: int) -> Optional[TreeNode]:
            nonlocal current
            if lo > hi:
                return None
            mid = (lo + hi) // 2
            left = build(lo, mid - 1)
            root = TreeNode(current.val, left)
            current = current.next
            root.right = build(mid + 1, hi)
            return root

        return build(0, length - 1)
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
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     int val;
 *     TreeNode left;
 *     TreeNode right;
 *     TreeNode() {}
 *     TreeNode(int val) { this.val = val; }
 *     TreeNode(int val, TreeNode left, TreeNode right) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */

class Solution {
    private ListNode current;

    public TreeNode sortedListToBST(ListNode head) {
        int length = 0;
        for (ListNode node = head; node != null; node = node.next) {
            length++;
        }
        current = head;
        return build(0, length - 1);
    }

    private TreeNode build(int lo, int hi) {
        if (lo > hi) {
            return null;
        }
        int mid = (lo + hi) / 2;
        TreeNode left = build(lo, mid - 1);
        TreeNode root = new TreeNode(current.val);
        current = current.next;
        root.left = left;
        root.right = build(mid + 1, hi);
        return root;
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
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

class Solution {
public:
    TreeNode* sortedListToBST(ListNode* head) {
        int length = 0;
        for (ListNode* node = head; node != nullptr; node = node->next) {
            length++;
        }
        current = head;
        return build(0, length - 1);
    }

private:
    ListNode* current = nullptr;

    TreeNode* build(int lo, int hi) {
        if (lo > hi) {
            return nullptr;
        }
        int mid = (lo + hi) / 2;
        TreeNode* left = build(lo, mid - 1);
        TreeNode* root = new TreeNode(current->val);
        current = current->next;
        root->left = left;
        root->right = build(mid + 1, hi);
        return root;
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
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     constructor(val = 0, left = null, right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */

class Solution {
    /**
     * @param {ListNode} head
     * @return {TreeNode}
     */
    sortedListToBST(head) {
        let length = 0;
        for (let node = head; node !== null; node = node.next) {
            length++;
        }
        let current = head;
        const build = (lo, hi) => {
            if (lo > hi) {
                return null;
            }
            const mid = Math.floor((lo + hi) / 2);
            const left = build(lo, mid - 1);
            const root = new TreeNode(current.val, left);
            current = current.next;
            root.right = build(mid + 1, hi);
            return root;
        };
        return build(0, length - 1);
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
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     public int val;
 *     public TreeNode left;
 *     public TreeNode right;
 *     public TreeNode(int val=0, TreeNode left=null, TreeNode right=null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */

public class Solution {
    private ListNode current;

    public TreeNode SortedListToBST(ListNode head) {
        int length = 0;
        for (ListNode node = head; node != null; node = node.next) {
            length++;
        }
        current = head;
        return Build(0, length - 1);
    }

    private TreeNode Build(int lo, int hi) {
        if (lo > hi) {
            return null;
        }
        int mid = (lo + hi) / 2;
        TreeNode left = Build(lo, mid - 1);
        TreeNode root = new TreeNode(current.val, left);
        current = current.next;
        root.right = Build(mid + 1, hi);
        return root;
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
/**
 * Definition for a binary tree node.
 * type TreeNode struct {
 *     Val int
 *     Left *TreeNode
 *     Right *TreeNode
 * }
 */

func sortedListToBST(head *ListNode) *TreeNode {
    length := 0
    for node := head; node != nil; node = node.Next {
        length++
    }
    current := head
    var build func(lo, hi int) *TreeNode
    build = func(lo, hi int) *TreeNode {
        if lo > hi {
            return nil
        }
        mid := (lo + hi) / 2
        left := build(lo, mid-1)
        root := &TreeNode{Val: current.Val, Left: left}
        current = current.Next
        root.Right = build(mid+1, hi)
        return root
    }
    return build(0, length-1)
}
```

```kotlin
/**
 * Definition for singly-linked list.
 * class ListNode(var `val`: Int) {
 *     var next: ListNode? = null
 * }
 */
/**
 * Definition for a binary tree node.
 * class TreeNode(var `val`: Int) {
 *     var left: TreeNode? = null
 *     var right: TreeNode? = null
 * }
 */

class Solution {
    private var current: ListNode? = null

    fun sortedListToBST(head: ListNode?): TreeNode? {
        var length = 0
        var node = head
        while (node != null) {
            length++
            node = node.next
        }
        current = head
        return build(0, length - 1)
    }

    private fun build(lo: Int, hi: Int): TreeNode? {
        if (lo > hi) {
            return null
        }
        val mid = (lo + hi) / 2
        val left = build(lo, mid - 1)
        val listNode = current!!
        val root = TreeNode(listNode.`val`)
        current = listNode.next
        root.left = left
        root.right = build(mid + 1, hi)
        return root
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
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     var val: Int
 *     var left: TreeNode?
 *     var right: TreeNode?
 *     init(_ val: Int) {
 *         self.val = val
 *         self.left = nil
 *         self.right = nil
 *     }
 *     convenience init(_ val: Int, _ left: TreeNode?, _ right: TreeNode?) {
 *         self.init(val)
 *         self.left = left
 *         self.right = right
 *     }
 * }
 */

class Solution {
    func sortedListToBST(_ head: ListNode?) -> TreeNode? {
        var length = 0
        var node = head
        while let current = node {
            length += 1
            node = current.next
        }
        var current = head

        func build(_ lo: Int, _ hi: Int) -> TreeNode? {
            if lo > hi {
                return nil
            }
            let mid = (lo + hi) / 2
            let left = build(lo, mid - 1)
            let root = TreeNode(current!.val)
            current = current!.next
            root.left = left
            root.right = build(mid + 1, hi)
            return root
        }

        return build(0, length - 1)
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
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct TreeNode {
//     pub val: i32,
//     pub left: Option<Rc<RefCell<TreeNode>>>,
//     pub right: Option<Rc<RefCell<TreeNode>>>,
// }
//
// impl TreeNode {
//     #[inline]
//     pub fn new(val: i32) -> Self {
//         TreeNode {
//             val,
//             left: None,
//             right: None,
//         }
//     }
// }

use std::rc::Rc;
use std::cell::RefCell;

impl Solution {
    pub fn sorted_list_to_bst(head: Option<Box<ListNode>>) -> Option<Rc<RefCell<TreeNode>>> {
        fn build(current: &mut Option<Box<ListNode>>, lo: i32, hi: i32) -> Option<Rc<RefCell<TreeNode>>> {
            if lo > hi {
                return None;
            }
            let mid = lo + (hi - lo) / 2;
            let left = build(current, lo, mid - 1);
            let node = current.take().unwrap();
            let mut root = TreeNode::new(node.val);
            *current = node.next;
            root.left = left;
            root.right = build(current, mid + 1, hi);
            Some(Rc::new(RefCell::new(root)))
        }

        let mut length = 0;
        let mut node = &head;
        while let Some(current) = node {
            length += 1;
            node = &current.next;
        }
        let mut current = head;
        build(&mut current, 0, length - 1)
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
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     val: number;
 *     left: TreeNode | null;
 *     right: TreeNode | null;
 *     constructor(val = 0, left: TreeNode | null = null, right: TreeNode | null = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */

class Solution {
    /**
     * @param {ListNode} head
     * @return {TreeNode}
     */
    sortedListToBST(head: ListNode | null): TreeNode | null {
        let length = 0;
        for (let node = head; node !== null; node = node.next) {
            length++;
        }
        let current = head;
        const build = (lo: number, hi: number): TreeNode | null => {
            if (lo > hi) {
                return null;
            }
            const mid = Math.floor((lo + hi) / 2);
            const left = build(lo, mid - 1);
            const root = new TreeNode(current!.val, left);
            current = current!.next;
            root.right = build(mid + 1, hi);
            return root;
        };
        return build(0, length - 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(\log n)$

> Where $n$ is the number of nodes in the list. The recursion depth is $O(\log n)$, and the tree itself is the output.

---

## Common Pitfalls

### Splitting the List Without Cutting the Left Half

When using the slow and fast pointers, the left half must end at the node before the middle. If `prev.next` is not set to null, the left recursion walks into the middle and beyond, and the recursion never shrinks. Track `prev` and cut the list explicitly.

### Advancing the List Pointer at the Wrong Time

In the in-order approach, the list pointer must move only after the left subtree is built. Reading the current node before recursing left, or building the right subtree first, assigns values to the wrong positions and breaks the BST order.

### Unbalanced Splits

Taking the first node (or any off-center node) as the root of every range builds a chain instead of a height-balanced tree. Pick the middle of the current range for every subtree, so the two sides differ in size by at most one node.
