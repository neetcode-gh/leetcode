## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Trees & Linked Lists** - Traversing tree nodes and singly linked lists simultaneously
- **Depth-First Search (DFS)** - Recursively or iteratively exploring downward paths in a tree
- **KMP String Matching (Prefix Function)** - Reusing partial prefix matches via an `lps` failure table

---

## 1. BFS + DFS Matching

### Intuition

A matching downward path can start at any node in the binary tree. Once a starting node is fixed, every subsequent node in the linked list must match either the immediate left child or immediate right child of the current tree node—no nodes may be skipped.

This naturally separates into two responsibilities: an outer BFS that visits every node in the binary tree as a potential starting point, and a recursive helper `match(listNode, treeNode)` that verifies whether the remaining linked list matches a contiguous downward path starting at `treeNode`. Using BFS for the outer traversal avoids recursion stack overflow on deeply skewed trees (up to $2500$ nodes), while the inner `match` helper recurses at most $m \le 100$ levels deep.

### Algorithm

1. Define a helper `match(listNode, treeNode)`:
   - If `listNode` is `null`, we have matched the entire linked list—return `true`.
   - If `treeNode` is `null` or `treeNode.val != listNode.val`, return `false`.
   - Return `match(listNode.next, treeNode.left) || match(listNode.next, treeNode.right)`.
2. In `isSubPath(head, root)`:
   - If `root` is `null`, return `false`.
   - Initialize a BFS queue with `root`.
   - While the queue is non-empty, dequeue `node`:
     - If `node.val == head.val` and `match(head, node)` is `true`, return `true`.
     - Enqueue `node.left` and `node.right` if non-null.
   - Return `false`.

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
    def isSubPath(self, head: Optional[ListNode], root: Optional[TreeNode]) -> bool:
        def match(list_node: Optional[ListNode], tree_node: Optional[TreeNode]) -> bool:
            if not list_node:
                return True
            if not tree_node or tree_node.val != list_node.val:
                return False
            return match(list_node.next, tree_node.left) or match(
                list_node.next, tree_node.right
            )

        if not root:
            return False

        q = deque([root])
        while q:
            node = q.popleft()
            if node.val == head.val and match(head, node):
                return True
            if node.left:
                q.append(node.left)
            if node.right:
                q.append(node.right)

        return False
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
public class Solution {
    public boolean isSubPath(ListNode head, TreeNode root) {
        if (root == null) {
            return false;
        }

        Queue<TreeNode> q = new ArrayDeque<>();
        q.offer(root);

        while (!q.isEmpty()) {
            TreeNode node = q.poll();
            if (node.val == head.val && match(head, node)) {
                return true;
            }
            if (node.left != null) {
                q.offer(node.left);
            }
            if (node.right != null) {
                q.offer(node.right);
            }
        }

        return false;
    }

    private boolean match(ListNode listNode, TreeNode treeNode) {
        if (listNode == null) {
            return true;
        }
        if (treeNode == null || treeNode.val != listNode.val) {
            return false;
        }
        return match(listNode.next, treeNode.left)
                || match(listNode.next, treeNode.right);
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
    bool isSubPath(ListNode* head, TreeNode* root) {
        if (!root) {
            return false;
        }

        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            TreeNode* node = q.front();
            q.pop();
            if (node->val == head->val && match(head, node)) {
                return true;
            }
            if (node->left) {
                q.push(node->left);
            }
            if (node->right) {
                q.push(node->right);
            }
        }

        return false;
    }

private:
    bool match(ListNode* listNode, TreeNode* treeNode) {
        if (!listNode) {
            return true;
        }
        if (!treeNode || treeNode->val != listNode->val) {
            return false;
        }
        return match(listNode->next, treeNode->left) ||
               match(listNode->next, treeNode->right);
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
     * @param {TreeNode} root
     * @return {boolean}
     */
    isSubPath(head, root) {
        const match = (listNode, treeNode) => {
            if (!listNode) {
                return true;
            }
            if (!treeNode || treeNode.val !== listNode.val) {
                return false;
            }
            return (
                match(listNode.next, treeNode.left) ||
                match(listNode.next, treeNode.right)
            );
        };

        if (!root) {
            return false;
        }

        let level = [root];
        while (level.length > 0) {
            const next = [];
            for (const node of level) {
                if (node.val === head.val && match(head, node)) {
                    return true;
                }
                if (node.left) {
                    next.push(node.left);
                }
                if (node.right) {
                    next.push(node.right);
                }
            }
            level = next;
        }

        return false;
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
    public bool IsSubPath(ListNode head, TreeNode root) {
        if (root == null) {
            return false;
        }

        Queue<TreeNode> q = new Queue<TreeNode>();
        q.Enqueue(root);

        while (q.Count > 0) {
            TreeNode node = q.Dequeue();
            if (node.val == head.val && Match(head, node)) {
                return true;
            }
            if (node.left != null) {
                q.Enqueue(node.left);
            }
            if (node.right != null) {
                q.Enqueue(node.right);
            }
        }

        return false;
    }

    private bool Match(ListNode listNode, TreeNode treeNode) {
        if (listNode == null) {
            return true;
        }
        if (treeNode == null || treeNode.val != listNode.val) {
            return false;
        }
        return Match(listNode.next, treeNode.left) ||
               Match(listNode.next, treeNode.right);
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
 * Definition for a binary tree node.
 * type TreeNode struct {
 *     Val int
 *     Left *TreeNode
 *     Right *TreeNode
 * }
 */
func isSubPath(head *ListNode, root *TreeNode) bool {
    var match func(listNode *ListNode, treeNode *TreeNode) bool
    match = func(listNode *ListNode, treeNode *TreeNode) bool {
        if listNode == nil {
            return true
        }
        if treeNode == nil || treeNode.Val != listNode.Val {
            return false
        }
        return match(listNode.Next, treeNode.Left) ||
            match(listNode.Next, treeNode.Right)
    }

    if root == nil {
        return false
    }

    level := []*TreeNode{root}
    for len(level) > 0 {
        next := []*TreeNode{}
        for _, node := range level {
            if node.Val == head.Val && match(head, node) {
                return true
            }
            if node.Left != nil {
                next = append(next, node.Left)
            }
            if node.Right != nil {
                next = append(next, node.Right)
            }
        }
        level = next
    }

    return false
}
```

```kotlin
/**
 * Definition for singly-linked list.
 * class ListNode(var `val`: Int) {
 *     var next: ListNode? = null
 * }
 * Definition for a binary tree node.
 * class TreeNode(var `val`: Int) {
 *     var left: TreeNode? = null
 *     var right: TreeNode? = null
 * }
 */
class Solution {
    fun isSubPath(head: ListNode?, root: TreeNode?): Boolean {
        if (head == null || root == null) {
            return false
        }

        val q = ArrayDeque<TreeNode>()
        q.addLast(root)

        while (q.isNotEmpty()) {
            val node = q.removeFirst()
            if (node.`val` == head.`val` && match(head, node)) {
                return true
            }
            node.left?.let { q.addLast(it) }
            node.right?.let { q.addLast(it) }
        }

        return false
    }

    private fun match(listNode: ListNode?, treeNode: TreeNode?): Boolean {
        if (listNode == null) {
            return true
        }
        if (treeNode == null || treeNode.`val` != listNode.`val`) {
            return false
        }
        return match(listNode.next, treeNode.left) ||
            match(listNode.next, treeNode.right)
    }
}
```

```swift
/**
 * Definition for singly-linked list.
 * class ListNode {
 *     var val: Int
 *     var next: ListNode?
 *     init(_ val: Int, _ next: ListNode? = nil) {
 *         self.val = val
 *         self.next = next
 *     }
 * }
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
 * }
 */
class Solution {
    func isSubPath(_ head: ListNode?, _ root: TreeNode?) -> Bool {
        guard let head = head, let root = root else {
            return false
        }

        var level = [root]
        while !level.isEmpty {
            var next = [TreeNode]()
            for node in level {
                if node.val == head.val && match(head, node) {
                    return true
                }
                if let left = node.left {
                    next.append(left)
                }
                if let right = node.right {
                    next.append(right)
                }
            }
            level = next
        }

        return false
    }

    private func match(_ listNode: ListNode?, _ treeNode: TreeNode?) -> Bool {
        guard let listNode = listNode else {
            return true
        }
        guard let treeNode = treeNode, treeNode.val == listNode.val else {
            return false
        }
        return match(listNode.next, treeNode.left)
            || match(listNode.next, treeNode.right)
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
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct TreeNode {
//     pub val: i32,
//     pub left: Option<Rc<RefCell<TreeNode>>>,
//     pub right: Option<Rc<RefCell<TreeNode>>>,
// }
use std::cell::RefCell;
use std::collections::VecDeque;
use std::rc::Rc;

impl Solution {
    pub fn is_sub_path(head: Option<Box<ListNode>>, root: Option<Rc<RefCell<TreeNode>>>) -> bool {
        fn match_path(
            list_node: Option<&Box<ListNode>>,
            tree_node: Option<&Rc<RefCell<TreeNode>>>,
        ) -> bool {
            let Some(ln) = list_node else {
                return true;
            };
            let Some(tn) = tree_node else {
                return false;
            };
            let t = tn.borrow();
            if t.val != ln.val {
                return false;
            }
            match_path(ln.next.as_ref(), t.left.as_ref())
                || match_path(ln.next.as_ref(), t.right.as_ref())
        }

        let (Some(head_box), Some(root_rc)) = (head.as_ref(), root) else {
            return false;
        };

        let mut q = VecDeque::new();
        q.push_back(root_rc);

        while let Some(node) = q.pop_front() {
            let n = node.borrow();
            if n.val == head_box.val && match_path(head.as_ref(), Some(&node)) {
                return true;
            }
            if let Some(left) = n.left.clone() {
                q.push_back(left);
            }
            if let Some(right) = n.right.clone() {
                q.push_back(right);
            }
        }

        false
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
     * @param {TreeNode} root
     * @return {boolean}
     */
    isSubPath(head: ListNode | null, root: TreeNode | null): boolean {
        const match = (
            listNode: ListNode | null,
            treeNode: TreeNode | null,
        ): boolean => {
            if (!listNode) {
                return true;
            }
            if (!treeNode || treeNode.val !== listNode.val) {
                return false;
            }
            return (
                match(listNode.next, treeNode.left) ||
                match(listNode.next, treeNode.right)
            );
        };

        if (!head || !root) {
            return false;
        }

        let level: TreeNode[] = [root];
        while (level.length > 0) {
            const next: TreeNode[] = [];
            for (const node of level) {
                if (node.val === head.val && match(head, node)) {
                    return true;
                }
                if (node.left) {
                    next.push(node.left);
                }
                if (node.right) {
                    next.push(node.right);
                }
            }
            level = next;
        }

        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot \min(m, h))$
- Space complexity: $O(w + \min(m, h))$

> Where $n$ is the number of nodes in the binary tree, $m$ is the number of nodes in the linked list, $h$ is the height of the tree, and $w$ is the maximum width of any level. Each tree node can be visited by `match` from at most $\min(m, h)$ ancestors above it.

---

## 2. Iterative Depth First Search

### Intuition

With up to $2500$ tree nodes, a deeply skewed tree can exceed the default recursion limit in environments like Python (`1000`). We can eliminate recursion completely by converting the linked list into an array `vals` and using two explicit stacks.

The outer stack `starts` visits every tree node as a candidate starting point. Whenever a candidate's value matches `vals[0]`, an inner stack `paths` explores downward `(node, index)` pairs to see if the rest of `vals` can be matched continuously.

### Algorithm

1. Copy all values from the linked list `head` into an array `vals`.
2. Initialize a stack `starts` with `root`.
3. While `starts` is non-empty:
   - Pop `start`. If `start` is `null`, continue.
   - Push `start.left` and `start.right` onto `starts`.
   - If `start.val != vals[0]`, skip starting a match here.
   - Initialize an inner stack `paths` with `(start, 0)`.
   - While `paths` is non-empty:
     - Pop `(node, idx)`.
     - If `node` is `null` or `node.val != vals[idx]`, continue.
     - If `idx + 1 == vals.length`, return `true`.
     - Push `(node.left, idx + 1)` and `(node.right, idx + 1)` onto `paths`.
4. If no starting node yields a full match, return `false`.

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
    def isSubPath(self, head: Optional[ListNode], root: Optional[TreeNode]) -> bool:
        vals = []
        while head:
            vals.append(head.val)
            head = head.next

        starts = [root]
        while starts:
            start = starts.pop()
            if not start:
                continue
            starts.append(start.left)
            starts.append(start.right)
            if start.val != vals[0]:
                continue

            paths = [(start, 0)]
            while paths:
                node, idx = paths.pop()
                if not node or node.val != vals[idx]:
                    continue
                if idx + 1 == len(vals):
                    return True
                paths.append((node.left, idx + 1))
                paths.append((node.right, idx + 1))

        return False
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
public class Solution {
    public boolean isSubPath(ListNode head, TreeNode root) {
        List<Integer> vals = new ArrayList<>();
        for (ListNode curr = head; curr != null; curr = curr.next) {
            vals.add(curr.val);
        }

        Deque<TreeNode> starts = new ArrayDeque<>();
        if (root != null) {
            starts.push(root);
        }

        while (!starts.isEmpty()) {
            TreeNode start = starts.pop();
            if (start.left != null) {
                starts.push(start.left);
            }
            if (start.right != null) {
                starts.push(start.right);
            }
            if (start.val != vals.get(0)) {
                continue;
            }

            Deque<TreeNode> nodeStack = new ArrayDeque<>();
            Deque<Integer> idxStack = new ArrayDeque<>();
            nodeStack.push(start);
            idxStack.push(0);

            while (!nodeStack.isEmpty()) {
                TreeNode node = nodeStack.pop();
                int idx = idxStack.pop();
                if (node.val != vals.get(idx)) {
                    continue;
                }
                if (idx + 1 == vals.size()) {
                    return true;
                }
                if (node.left != null) {
                    nodeStack.push(node.left);
                    idxStack.push(idx + 1);
                }
                if (node.right != null) {
                    nodeStack.push(node.right);
                    idxStack.push(idx + 1);
                }
            }
        }

        return false;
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
    bool isSubPath(ListNode* head, TreeNode* root) {
        vector<int> vals;
        for (ListNode* curr = head; curr; curr = curr->next) {
            vals.push_back(curr->val);
        }

        vector<TreeNode*> starts = {root};
        while (!starts.empty()) {
            TreeNode* start = starts.back();
            starts.pop_back();
            if (!start) {
                continue;
            }
            starts.push_back(start->left);
            starts.push_back(start->right);
            if (start->val != vals[0]) {
                continue;
            }

            vector<pair<TreeNode*, int>> paths = {{start, 0}};
            while (!paths.empty()) {
                auto [node, idx] = paths.back();
                paths.pop_back();
                if (!node || node->val != vals[idx]) {
                    continue;
                }
                if (idx + 1 == (int)vals.size()) {
                    return true;
                }
                paths.push_back({node->left, idx + 1});
                paths.push_back({node->right, idx + 1});
            }
        }

        return false;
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
     * @param {TreeNode} root
     * @return {boolean}
     */
    isSubPath(head, root) {
        const vals = [];
        for (let curr = head; curr !== null; curr = curr.next) {
            vals.push(curr.val);
        }

        const starts = [root];
        while (starts.length > 0) {
            const start = starts.pop();
            if (!start) {
                continue;
            }
            starts.push(start.left, start.right);
            if (start.val !== vals[0]) {
                continue;
            }

            const paths = [[start, 0]];
            while (paths.length > 0) {
                const [node, idx] = paths.pop();
                if (!node || node.val !== vals[idx]) {
                    continue;
                }
                if (idx + 1 === vals.length) {
                    return true;
                }
                paths.push([node.left, idx + 1], [node.right, idx + 1]);
            }
        }

        return false;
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
    public bool IsSubPath(ListNode head, TreeNode root) {
        List<int> vals = new List<int>();
        for (ListNode curr = head; curr != null; curr = curr.next) {
            vals.Add(curr.val);
        }

        Stack<TreeNode> starts = new Stack<TreeNode>();
        starts.Push(root);

        while (starts.Count > 0) {
            TreeNode start = starts.Pop();
            if (start == null) {
                continue;
            }
            starts.Push(start.left);
            starts.Push(start.right);
            if (start.val != vals[0]) {
                continue;
            }

            Stack<(TreeNode node, int idx)> paths = new Stack<(TreeNode, int)>();
            paths.Push((start, 0));

            while (paths.Count > 0) {
                var (node, idx) = paths.Pop();
                if (node == null || node.val != vals[idx]) {
                    continue;
                }
                if (idx + 1 == vals.Count) {
                    return true;
                }
                paths.Push((node.left, idx + 1));
                paths.Push((node.right, idx + 1));
            }
        }

        return false;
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
 * Definition for a binary tree node.
 * type TreeNode struct {
 *     Val int
 *     Left *TreeNode
 *     Right *TreeNode
 * }
 */
func isSubPath(head *ListNode, root *TreeNode) bool {
    vals := []int{}
    for curr := head; curr != nil; curr = curr.Next {
        vals = append(vals, curr.Val)
    }

    type state struct {
        node *TreeNode
        idx  int
    }

    starts := []*TreeNode{root}
    for len(starts) > 0 {
        start := starts[len(starts)-1]
        starts = starts[:len(starts)-1]
        if start == nil {
            continue
        }
        starts = append(starts, start.Left, start.Right)
        if start.Val != vals[0] {
            continue
        }

        paths := []state{{start, 0}}
        for len(paths) > 0 {
            top := paths[len(paths)-1]
            paths = paths[:len(paths)-1]
            node, idx := top.node, top.idx
            if node == nil || node.Val != vals[idx] {
                continue
            }
            if idx+1 == len(vals) {
                return true
            }
            paths = append(paths, state{node.Left, idx + 1}, state{node.Right, idx + 1})
        }
    }

    return false
}
```

```kotlin
/**
 * Definition for singly-linked list.
 * class ListNode(var `val`: Int) {
 *     var next: ListNode? = null
 * }
 * Definition for a binary tree node.
 * class TreeNode(var `val`: Int) {
 *     var left: TreeNode? = null
 *     var right: TreeNode? = null
 * }
 */
class Solution {
    fun isSubPath(head: ListNode?, root: TreeNode?): Boolean {
        if (head == null || root == null) {
            return false
        }

        val vals = mutableListOf<Int>()
        var curr = head
        while (curr != null) {
            vals.add(curr.`val`)
            curr = curr.next
        }

        val starts = ArrayDeque<TreeNode>()
        starts.addLast(root)

        while (starts.isNotEmpty()) {
            val start = starts.removeLast()
            start.left?.let { starts.addLast(it) }
            start.right?.let { starts.addLast(it) }
            if (start.`val` != vals[0]) {
                continue
            }

            val paths = ArrayDeque<Pair<TreeNode, Int>>()
            paths.addLast(Pair(start, 0))

            while (paths.isNotEmpty()) {
                val (node, idx) = paths.removeLast()
                if (node.`val` != vals[idx]) {
                    continue
                }
                if (idx + 1 == vals.size) {
                    return true
                }
                node.left?.let { paths.addLast(Pair(it, idx + 1)) }
                node.right?.let { paths.addLast(Pair(it, idx + 1)) }
            }
        }

        return false
    }
}
```

```swift
/**
 * Definition for singly-linked list.
 * class ListNode {
 *     var val: Int
 *     var next: ListNode?
 *     init(_ val: Int, _ next: ListNode? = nil) {
 *         self.val = val
 *         self.next = next
 *     }
 * }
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
 * }
 */
class Solution {
    func isSubPath(_ head: ListNode?, _ root: TreeNode?) -> Bool {
        var vals = [Int]()
        var curr = head
        while let node = curr {
            vals.append(node.val)
            curr = node.next
        }

        var starts: [TreeNode?] = [root]
        while !starts.isEmpty {
            guard let start = starts.removeLast() else {
                continue
            }
            starts.append(start.left)
            starts.append(start.right)
            if start.val != vals[0] {
                continue
            }

            var paths: [(TreeNode?, Int)] = [(start, 0)]
            while !paths.isEmpty {
                let (candidate, idx) = paths.removeLast()
                guard let node = candidate, node.val == vals[idx] else {
                    continue
                }
                if idx + 1 == vals.count {
                    return true
                }
                paths.append((node.left, idx + 1))
                paths.append((node.right, idx + 1))
            }
        }

        return false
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
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct TreeNode {
//     pub val: i32,
//     pub left: Option<Rc<RefCell<TreeNode>>>,
//     pub right: Option<Rc<RefCell<TreeNode>>>,
// }
use std::cell::RefCell;
use std::rc::Rc;

impl Solution {
    pub fn is_sub_path(head: Option<Box<ListNode>>, root: Option<Rc<RefCell<TreeNode>>>) -> bool {
        let mut vals = Vec::new();
        let mut curr = head.as_ref();
        while let Some(node) = curr {
            vals.push(node.val);
            curr = node.next.as_ref();
        }

        let mut starts = vec![root];
        while let Some(candidate) = starts.pop() {
            let Some(start) = candidate else {
                continue;
            };
            let matches_first = {
                let n = start.borrow();
                starts.push(n.left.clone());
                starts.push(n.right.clone());
                n.val == vals[0]
            };
            if !matches_first {
                continue;
            }

            let mut paths = vec![(Some(start), 0usize)];
            while let Some((candidate, idx)) = paths.pop() {
                let Some(node) = candidate else {
                    continue;
                };
                let n = node.borrow();
                if n.val != vals[idx] {
                    continue;
                }
                if idx + 1 == vals.len() {
                    return true;
                }
                paths.push((n.left.clone(), idx + 1));
                paths.push((n.right.clone(), idx + 1));
            }
        }

        false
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
     * @param {TreeNode} root
     * @return {boolean}
     */
    isSubPath(head: ListNode | null, root: TreeNode | null): boolean {
        const vals: number[] = [];
        for (let curr = head; curr !== null; curr = curr.next) {
            vals.push(curr.val);
        }

        const starts: (TreeNode | null)[] = [root];
        while (starts.length > 0) {
            const start = starts.pop();
            if (!start) {
                continue;
            }
            starts.push(start.left, start.right);
            if (start.val !== vals[0]) {
                continue;
            }

            const paths: [TreeNode | null, number][] = [[start, 0]];
            while (paths.length > 0) {
                const [node, idx] = paths.pop()!;
                if (!node || node.val !== vals[idx]) {
                    continue;
                }
                if (idx + 1 === vals.length) {
                    return true;
                }
                paths.push([node.left, idx + 1], [node.right, idx + 1]);
            }
        }

        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot \min(m, h))$
- Space complexity: $O(n + m)$

> Where $n$ is the number of nodes in the binary tree, $m$ is the number of nodes in the linked list, and $h$ is the height of the binary tree.

---

## 3. KMP Algorithm + Iterative DFS

### Intuition

Searching for the linked list along every downward tree path is directly analogous to searching for a pattern string inside a text. Instead of restarting from index `0` at every tree node and re-comparing overlapping prefixes, we can apply the Knuth-Morris-Pratt (KMP) algorithm.

First, we extract the linked list values into an array `pattern` and build its longest prefix-suffix (`lps`) table. Then we traverse the tree in a single iterative DFS pass, carrying the length `idx` of the currently matched prefix down to each child. On a mismatch, `lps[idx - 1]` tells us the longest prefix that still matches the suffix ending at the current path, so each tree node is visited only once.

### Algorithm

1. Extract the linked list values into `pattern` of length `m`.
2. Build the KMP `lps` array of size `m`:
   - Initialize `lps[0] = 0` and `j = 0`.
   - For `i` from `1` to `m - 1`:
     - While `j > 0` and `pattern[i] != pattern[j]`, set `j = lps[j - 1]`.
     - If `pattern[i] == pattern[j]`, increment `j`.
     - Set `lps[i] = j`.
3. If `root` is `null`, return `false`. Push `(root, 0)` onto an iterative DFS stack.
4. While the stack is non-empty:
   - Pop `(node, idx)`.
   - While `idx > 0` and `node.val != pattern[idx]`, set `idx = lps[idx - 1]`.
   - If `node.val == pattern[idx]`, increment `idx`.
   - If `idx == m`, return `true`.
   - Push `(node.left, idx)` and `(node.right, idx)` for any non-null children.
5. Return `false`.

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
    def isSubPath(self, head: Optional[ListNode], root: Optional[TreeNode]) -> bool:
        pattern = []
        while head:
            pattern.append(head.val)
            head = head.next

        m = len(pattern)
        lps = [0] * m
        j = 0
        for i in range(1, m):
            while j > 0 and pattern[i] != pattern[j]:
                j = lps[j - 1]
            if pattern[i] == pattern[j]:
                j += 1
            lps[i] = j

        if not root:
            return False

        stack = [(root, 0)]
        while stack:
            node, idx = stack.pop()
            while idx > 0 and node.val != pattern[idx]:
                idx = lps[idx - 1]
            if node.val == pattern[idx]:
                idx += 1
            if idx == m:
                return True
            if node.left:
                stack.append((node.left, idx))
            if node.right:
                stack.append((node.right, idx))

        return False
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
public class Solution {
    public boolean isSubPath(ListNode head, TreeNode root) {
        List<Integer> list = new ArrayList<>();
        for (ListNode curr = head; curr != null; curr = curr.next) {
            list.add(curr.val);
        }

        int m = list.size();
        int[] pattern = new int[m];
        for (int i = 0; i < m; i++) {
            pattern[i] = list.get(i);
        }

        int[] lps = new int[m];
        int j = 0;
        for (int i = 1; i < m; i++) {
            while (j > 0 && pattern[i] != pattern[j]) {
                j = lps[j - 1];
            }
            if (pattern[i] == pattern[j]) {
                j++;
            }
            lps[i] = j;
        }

        if (root == null) {
            return false;
        }

        Deque<TreeNode> nodeStack = new ArrayDeque<>();
        Deque<Integer> idxStack = new ArrayDeque<>();
        nodeStack.push(root);
        idxStack.push(0);

        while (!nodeStack.isEmpty()) {
            TreeNode node = nodeStack.pop();
            int idx = idxStack.pop();

            while (idx > 0 && node.val != pattern[idx]) {
                idx = lps[idx - 1];
            }
            if (node.val == pattern[idx]) {
                idx++;
            }
            if (idx == m) {
                return true;
            }
            if (node.left != null) {
                nodeStack.push(node.left);
                idxStack.push(idx);
            }
            if (node.right != null) {
                nodeStack.push(node.right);
                idxStack.push(idx);
            }
        }

        return false;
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
    bool isSubPath(ListNode* head, TreeNode* root) {
        vector<int> pattern;
        for (ListNode* curr = head; curr; curr = curr->next) {
            pattern.push_back(curr->val);
        }

        int m = pattern.size();
        vector<int> lps(m, 0);
        int j = 0;
        for (int i = 1; i < m; i++) {
            while (j > 0 && pattern[i] != pattern[j]) {
                j = lps[j - 1];
            }
            if (pattern[i] == pattern[j]) {
                j++;
            }
            lps[i] = j;
        }

        if (!root) {
            return false;
        }

        vector<pair<TreeNode*, int>> st = {{root, 0}};
        while (!st.empty()) {
            auto [node, idx] = st.back();
            st.pop_back();

            while (idx > 0 && node->val != pattern[idx]) {
                idx = lps[idx - 1];
            }
            if (node->val == pattern[idx]) {
                idx++;
            }
            if (idx == m) {
                return true;
            }
            if (node->left) {
                st.push_back({node->left, idx});
            }
            if (node->right) {
                st.push_back({node->right, idx});
            }
        }

        return false;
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
     * @param {TreeNode} root
     * @return {boolean}
     */
    isSubPath(head, root) {
        const pattern = [];
        for (let curr = head; curr !== null; curr = curr.next) {
            pattern.push(curr.val);
        }

        const m = pattern.length;
        const lps = new Array(m).fill(0);
        let j = 0;
        for (let i = 1; i < m; i++) {
            while (j > 0 && pattern[i] !== pattern[j]) {
                j = lps[j - 1];
            }
            if (pattern[i] === pattern[j]) {
                j++;
            }
            lps[i] = j;
        }

        if (!root) {
            return false;
        }

        const stack = [[root, 0]];
        while (stack.length > 0) {
            let [node, idx] = stack.pop();
            while (idx > 0 && node.val !== pattern[idx]) {
                idx = lps[idx - 1];
            }
            if (node.val === pattern[idx]) {
                idx++;
            }
            if (idx === m) {
                return true;
            }
            if (node.left) {
                stack.push([node.left, idx]);
            }
            if (node.right) {
                stack.push([node.right, idx]);
            }
        }

        return false;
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
    public bool IsSubPath(ListNode head, TreeNode root) {
        List<int> pattern = new List<int>();
        for (ListNode curr = head; curr != null; curr = curr.next) {
            pattern.Add(curr.val);
        }

        int m = pattern.Count;
        int[] lps = new int[m];
        int j = 0;
        for (int i = 1; i < m; i++) {
            while (j > 0 && pattern[i] != pattern[j]) {
                j = lps[j - 1];
            }
            if (pattern[i] == pattern[j]) {
                j++;
            }
            lps[i] = j;
        }

        if (root == null) {
            return false;
        }

        Stack<(TreeNode node, int idx)> stack = new Stack<(TreeNode, int)>();
        stack.Push((root, 0));

        while (stack.Count > 0) {
            var (node, idx) = stack.Pop();
            while (idx > 0 && node.val != pattern[idx]) {
                idx = lps[idx - 1];
            }
            if (node.val == pattern[idx]) {
                idx++;
            }
            if (idx == m) {
                return true;
            }
            if (node.left != null) {
                stack.Push((node.left, idx));
            }
            if (node.right != null) {
                stack.Push((node.right, idx));
            }
        }

        return false;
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
 * Definition for a binary tree node.
 * type TreeNode struct {
 *     Val int
 *     Left *TreeNode
 *     Right *TreeNode
 * }
 */
func isSubPath(head *ListNode, root *TreeNode) bool {
    pattern := []int{}
    for curr := head; curr != nil; curr = curr.Next {
        pattern = append(pattern, curr.Val)
    }

    m := len(pattern)
    lps := make([]int, m)
    j := 0
    for i := 1; i < m; i++ {
        for j > 0 && pattern[i] != pattern[j] {
            j = lps[j-1]
        }
        if pattern[i] == pattern[j] {
            j++
        }
        lps[i] = j
    }

    if root == nil {
        return false
    }

    type state struct {
        node *TreeNode
        idx  int
    }

    stack := []state{{root, 0}}
    for len(stack) > 0 {
        top := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        node, idx := top.node, top.idx

        for idx > 0 && node.Val != pattern[idx] {
            idx = lps[idx-1]
        }
        if node.Val == pattern[idx] {
            idx++
        }
        if idx == m {
            return true
        }
        if node.Left != nil {
            stack = append(stack, state{node.Left, idx})
        }
        if node.Right != nil {
            stack = append(stack, state{node.Right, idx})
        }
    }

    return false
}
```

```kotlin
/**
 * Definition for singly-linked list.
 * class ListNode(var `val`: Int) {
 *     var next: ListNode? = null
 * }
 * Definition for a binary tree node.
 * class TreeNode(var `val`: Int) {
 *     var left: TreeNode? = null
 *     var right: TreeNode? = null
 * }
 */
class Solution {
    fun isSubPath(head: ListNode?, root: TreeNode?): Boolean {
        val pattern = mutableListOf<Int>()
        var curr = head
        while (curr != null) {
            pattern.add(curr.`val`)
            curr = curr.next
        }

        val m = pattern.size
        val lps = IntArray(m)
        var j = 0
        for (i in 1 until m) {
            while (j > 0 && pattern[i] != pattern[j]) {
                j = lps[j - 1]
            }
            if (pattern[i] == pattern[j]) {
                j++
            }
            lps[i] = j
        }

        if (root == null) {
            return false
        }

        val stack = ArrayDeque<Pair<TreeNode, Int>>()
        stack.addLast(Pair(root, 0))

        while (stack.isNotEmpty()) {
            val (node, startIdx) = stack.removeLast()
            var idx = startIdx
            while (idx > 0 && node.`val` != pattern[idx]) {
                idx = lps[idx - 1]
            }
            if (node.`val` == pattern[idx]) {
                idx++
            }
            if (idx == m) {
                return true
            }
            node.left?.let { stack.addLast(Pair(it, idx)) }
            node.right?.let { stack.addLast(Pair(it, idx)) }
        }

        return false
    }
}
```

```swift
/**
 * Definition for singly-linked list.
 * class ListNode {
 *     var val: Int
 *     var next: ListNode?
 *     init(_ val: Int, _ next: ListNode? = nil) {
 *         self.val = val
 *         self.next = next
 *     }
 * }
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
 * }
 */
class Solution {
    func isSubPath(_ head: ListNode?, _ root: TreeNode?) -> Bool {
        var pattern = [Int]()
        var curr = head
        while let node = curr {
            pattern.append(node.val)
            curr = node.next
        }

        let m = pattern.count
        var lps = Array(repeating: 0, count: m)
        var j = 0
        for i in 1..<m {
            while j > 0 && pattern[i] != pattern[j] {
                j = lps[j - 1]
            }
            if pattern[i] == pattern[j] {
                j += 1
            }
            lps[i] = j
        }

        guard let root = root else {
            return false
        }

        var stack: [(TreeNode, Int)] = [(root, 0)]
        while !stack.isEmpty {
            var (node, idx) = stack.removeLast()
            while idx > 0 && node.val != pattern[idx] {
                idx = lps[idx - 1]
            }
            if node.val == pattern[idx] {
                idx += 1
            }
            if idx == m {
                return true
            }
            if let left = node.left {
                stack.append((left, idx))
            }
            if let right = node.right {
                stack.append((right, idx))
            }
        }

        return false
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
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct TreeNode {
//     pub val: i32,
//     pub left: Option<Rc<RefCell<TreeNode>>>,
//     pub right: Option<Rc<RefCell<TreeNode>>>,
// }
use std::cell::RefCell;
use std::rc::Rc;

impl Solution {
    pub fn is_sub_path(head: Option<Box<ListNode>>, root: Option<Rc<RefCell<TreeNode>>>) -> bool {
        let mut pattern = Vec::new();
        let mut curr = head.as_ref();
        while let Some(node) = curr {
            pattern.push(node.val);
            curr = node.next.as_ref();
        }

        let m = pattern.len();
        let mut lps = vec![0usize; m];
        let mut j = 0usize;
        for i in 1..m {
            while j > 0 && pattern[i] != pattern[j] {
                j = lps[j - 1];
            }
            if pattern[i] == pattern[j] {
                j += 1;
            }
            lps[i] = j;
        }

        let Some(root) = root else {
            return false;
        };

        let mut stack = vec![(root, 0usize)];
        while let Some((node, mut idx)) = stack.pop() {
            let n = node.borrow();
            while idx > 0 && n.val != pattern[idx] {
                idx = lps[idx - 1];
            }
            if n.val == pattern[idx] {
                idx += 1;
            }
            if idx == m {
                return true;
            }
            if let Some(left) = n.left.clone() {
                stack.push((left, idx));
            }
            if let Some(right) = n.right.clone() {
                stack.push((right, idx));
            }
        }

        false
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
     * @param {TreeNode} root
     * @return {boolean}
     */
    isSubPath(head: ListNode | null, root: TreeNode | null): boolean {
        const pattern: number[] = [];
        for (let curr = head; curr !== null; curr = curr.next) {
            pattern.push(curr.val);
        }

        const m = pattern.length;
        const lps: number[] = new Array(m).fill(0);
        let j = 0;
        for (let i = 1; i < m; i++) {
            while (j > 0 && pattern[i] !== pattern[j]) {
                j = lps[j - 1];
            }
            if (pattern[i] === pattern[j]) {
                j++;
            }
            lps[i] = j;
        }

        if (!root) {
            return false;
        }

        const stack: [TreeNode, number][] = [[root, 0]];
        while (stack.length > 0) {
            let [node, idx] = stack.pop()!;
            while (idx > 0 && node.val !== pattern[idx]) {
                idx = lps[idx - 1];
            }
            if (node.val === pattern[idx]) {
                idx++;
            }
            if (idx === m) {
                return true;
            }
            if (node.left) {
                stack.push([node.left, idx]);
            }
            if (node.right) {
                stack.push([node.right, idx]);
            }
        }

        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(m + h)$

> Where $n$ is the number of nodes in the binary tree, $m$ is the number of nodes in the linked list, and $h$ is the height of the binary tree.

---

## Common Pitfalls

### Allowing Skipped Nodes During a Partial Match

A classic bug is combining the starting-node search and the path-matching logic into a single recursive function:

```python
# Incorrect: allows skipping intermediate tree nodes after matching head!
if root.val == head.val:
    if isSubPath(head.next, root.left) or isSubPath(head.next, root.right):
        return True
```

Because `isSubPath` is allowed to skip unmatched nodes, calling `isSubPath(head.next, root.left)` lets the remaining list skip over `root.left` and match further down the tree, violating the requirement that consecutive list values must occupy parent-child nodes. Always separate starting a match from continuing an active match (or use KMP).

### Stopping Too Early on a Partial Mismatch

If a downward path matches a prefix of the linked list and then mismatches, a valid match may still begin at an intermediate node along that same prefix (for example, `head = [1, 1, 2]` on path `1 -> 1 -> 1 -> 2`). Make sure you either try starting from every node independently or use KMP's `lps` table to fall back cleanly instead of resetting to `0` at the next child.

### Reversing the Order of Base Cases

In the recursive `match(listNode, treeNode)` helper, always check `listNode == null` *before* checking `treeNode == null`. When the last node of the linked list matches a leaf of the tree, the recursive call passes `listNode.next == null` and `treeNode.left == null`, which must return `true`.
