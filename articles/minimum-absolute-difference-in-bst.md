## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search Trees (BST)** - Every value in the left subtree is smaller and every value in the right subtree is larger than the node
- **Inorder Traversal** - Visiting left, node, right yields the values of a BST in sorted order
- **Recursion and Stacks** - Traversing a tree recursively, or with an explicit stack

---

## 1. Inorder Traversal Into an Array

### Intuition

The smallest absolute difference between any two values in a sorted sequence is always between two neighbors: if `a < b < c`, then `c - a` is larger than both `b - a` and `c - b`. A BST gives us the sorted order for free, because an inorder traversal visits its values from smallest to largest.

So we collect the values with an inorder traversal and then compare every pair of adjacent values.

### Algorithm

1. Traverse the tree inorder (left, node, right) and append each value to a list `vals`.
2. Set `res` to a very large number.
3. For each index `i` from `1` to `len(vals) - 1`:
    - Update `res = min(res, vals[i] - vals[i - 1])`.
4. Return `res`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def getMinimumDifference(self, root: Optional[TreeNode]) -> int:
        vals = []

        def dfs(node):
            if not node:
                return
            dfs(node.left)
            vals.append(node.val)
            dfs(node.right)

        dfs(root)

        res = float("inf")
        for i in range(1, len(vals)):
            res = min(res, vals[i] - vals[i - 1])
        return res
```

```java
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
public class Solution {
    public int getMinimumDifference(TreeNode root) {
        List<Integer> vals = new ArrayList<>();
        dfs(root, vals);

        int res = Integer.MAX_VALUE;
        for (int i = 1; i < vals.size(); i++) {
            res = Math.min(res, vals.get(i) - vals.get(i - 1));
        }
        return res;
    }

    private void dfs(TreeNode node, List<Integer> vals) {
        if (node == null) {
            return;
        }
        dfs(node.left, vals);
        vals.add(node.val);
        dfs(node.right, vals);
    }
}
```

```cpp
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
    int getMinimumDifference(TreeNode* root) {
        vector<int> vals;
        dfs(root, vals);

        int res = INT_MAX;
        for (int i = 1; i < vals.size(); i++) {
            res = min(res, vals[i] - vals[i - 1]);
        }
        return res;
    }

private:
    void dfs(TreeNode* node, vector<int>& vals) {
        if (!node) {
            return;
        }
        dfs(node->left, vals);
        vals.push_back(node->val);
        dfs(node->right, vals);
    }
};
```

```javascript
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
     * @param {TreeNode} root
     * @return {number}
     */
    getMinimumDifference(root) {
        const vals = [];

        const dfs = (node) => {
            if (!node) {
                return;
            }
            dfs(node.left);
            vals.push(node.val);
            dfs(node.right);
        };

        dfs(root);

        let res = Infinity;
        for (let i = 1; i < vals.length; i++) {
            res = Math.min(res, vals[i] - vals[i - 1]);
        }
        return res;
    }
}
```

```csharp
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
    public int GetMinimumDifference(TreeNode root) {
        List<int> vals = new List<int>();
        Dfs(root, vals);

        int res = int.MaxValue;
        for (int i = 1; i < vals.Count; i++) {
            res = Math.Min(res, vals[i] - vals[i - 1]);
        }
        return res;
    }

    private void Dfs(TreeNode node, List<int> vals) {
        if (node == null) {
            return;
        }
        Dfs(node.left, vals);
        vals.Add(node.val);
        Dfs(node.right, vals);
    }
}
```

```go
/**
 * Definition for a binary tree node.
 * type TreeNode struct {
 *     Val int
 *     Left *TreeNode
 *     Right *TreeNode
 * }
 */
func getMinimumDifference(root *TreeNode) int {
    vals := []int{}

    var dfs func(node *TreeNode)
    dfs = func(node *TreeNode) {
        if node == nil {
            return
        }
        dfs(node.Left)
        vals = append(vals, node.Val)
        dfs(node.Right)
    }

    dfs(root)

    res := math.MaxInt32
    for i := 1; i < len(vals); i++ {
        if vals[i]-vals[i-1] < res {
            res = vals[i] - vals[i-1]
        }
    }
    return res
}
```

```kotlin
/**
 * Definition for a binary tree node.
 * class TreeNode(var `val`: Int) {
 *     var left: TreeNode? = null
 *     var right: TreeNode? = null
 * }
 */
class Solution {
    fun getMinimumDifference(root: TreeNode?): Int {
        val vals = ArrayList<Int>()

        fun dfs(node: TreeNode?) {
            if (node == null) {
                return
            }
            dfs(node.left)
            vals.add(node.`val`)
            dfs(node.right)
        }

        dfs(root)

        var res = Int.MAX_VALUE
        for (i in 1 until vals.size) {
            res = minOf(res, vals[i] - vals[i - 1])
        }
        return res
    }
}
```

```swift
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
 * }
 */
class Solution {
    func getMinimumDifference(_ root: TreeNode?) -> Int {
        var vals = [Int]()

        func dfs(_ node: TreeNode?) {
            guard let node = node else { return }
            dfs(node.left)
            vals.append(node.val)
            dfs(node.right)
        }

        dfs(root)

        var res = Int.max
        for i in 1..<vals.count {
            res = min(res, vals[i] - vals[i - 1])
        }
        return res
    }
}
```

```rust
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
    pub fn get_minimum_difference(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        let mut vals = Vec::new();
        Self::dfs(&root, &mut vals);

        let mut res = i32::MAX;
        for i in 1..vals.len() {
            res = res.min(vals[i] - vals[i - 1]);
        }
        res
    }

    fn dfs(node: &Option<Rc<RefCell<TreeNode>>>, vals: &mut Vec<i32>) {
        if let Some(n) = node {
            let n = n.borrow();
            Self::dfs(&n.left, vals);
            vals.push(n.val);
            Self::dfs(&n.right, vals);
        }
    }
}
```

```typescript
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
     * @param {TreeNode} root
     * @return {number}
     */
    getMinimumDifference(root: TreeNode | null): number {
        const vals: number[] = [];

        const dfs = (node: TreeNode | null): void => {
            if (!node) {
                return;
            }
            dfs(node.left);
            vals.push(node.val);
            dfs(node.right);
        };

        dfs(root);

        let res = Infinity;
        for (let i = 1; i < vals.length; i++) {
            res = Math.min(res, vals[i] - vals[i - 1]);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree. The list holds every value, and the recursion stack is at most the height of the tree.

---

## 2. Recursive Inorder With Previous Value

### Intuition

We do not need to keep the whole sorted list. When the inorder traversal reaches a node, the only value we compare it with is the one visited just before it. So we keep a single variable `prev` holding the previously visited value and update the answer on the fly.

The first node visited has no predecessor, so the comparison is skipped for it.

### Algorithm

1. Keep `prev` (initially none) and `res` (initially a very large number).
2. Define a recursive `dfs(node)`:
    - If `node` is `null`, return.
    - Visit the left subtree with `dfs(node.left)`.
    - If `prev` exists, update `res = min(res, node.val - prev)`.
    - Set `prev = node.val`.
    - Visit the right subtree with `dfs(node.right)`.
3. Call `dfs(root)` and return `res`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def getMinimumDifference(self, root: Optional[TreeNode]) -> int:
        prev = None
        res = float("inf")

        def dfs(node):
            nonlocal prev, res
            if not node:
                return
            dfs(node.left)
            if prev is not None:
                res = min(res, node.val - prev)
            prev = node.val
            dfs(node.right)

        dfs(root)
        return res
```

```java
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
public class Solution {
    private Integer prev;
    private int res;

    public int getMinimumDifference(TreeNode root) {
        prev = null;
        res = Integer.MAX_VALUE;
        dfs(root);
        return res;
    }

    private void dfs(TreeNode node) {
        if (node == null) {
            return;
        }
        dfs(node.left);
        if (prev != null) {
            res = Math.min(res, node.val - prev);
        }
        prev = node.val;
        dfs(node.right);
    }
}
```

```cpp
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
    int getMinimumDifference(TreeNode* root) {
        prev = -1;
        res = INT_MAX;
        dfs(root);
        return res;
    }

private:
    int prev;
    int res;

    void dfs(TreeNode* node) {
        if (!node) {
            return;
        }
        dfs(node->left);
        if (prev != -1) {
            res = min(res, node->val - prev);
        }
        prev = node->val;
        dfs(node->right);
    }
};
```

```javascript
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
     * @param {TreeNode} root
     * @return {number}
     */
    getMinimumDifference(root) {
        let prev = null;
        let res = Infinity;

        const dfs = (node) => {
            if (!node) {
                return;
            }
            dfs(node.left);
            if (prev !== null) {
                res = Math.min(res, node.val - prev);
            }
            prev = node.val;
            dfs(node.right);
        };

        dfs(root);
        return res;
    }
}
```

```csharp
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
    private int? prev;
    private int res;

    public int GetMinimumDifference(TreeNode root) {
        prev = null;
        res = int.MaxValue;
        Dfs(root);
        return res;
    }

    private void Dfs(TreeNode node) {
        if (node == null) {
            return;
        }
        Dfs(node.left);
        if (prev.HasValue) {
            res = Math.Min(res, node.val - prev.Value);
        }
        prev = node.val;
        Dfs(node.right);
    }
}
```

```go
/**
 * Definition for a binary tree node.
 * type TreeNode struct {
 *     Val int
 *     Left *TreeNode
 *     Right *TreeNode
 * }
 */
func getMinimumDifference(root *TreeNode) int {
    prev := -1
    res := math.MaxInt32

    var dfs func(node *TreeNode)
    dfs = func(node *TreeNode) {
        if node == nil {
            return
        }
        dfs(node.Left)
        if prev != -1 && node.Val-prev < res {
            res = node.Val - prev
        }
        prev = node.Val
        dfs(node.Right)
    }

    dfs(root)
    return res
}
```

```kotlin
/**
 * Definition for a binary tree node.
 * class TreeNode(var `val`: Int) {
 *     var left: TreeNode? = null
 *     var right: TreeNode? = null
 * }
 */
class Solution {
    fun getMinimumDifference(root: TreeNode?): Int {
        var prev: Int? = null
        var res = Int.MAX_VALUE

        fun dfs(node: TreeNode?) {
            if (node == null) {
                return
            }
            dfs(node.left)
            if (prev != null) {
                res = minOf(res, node.`val` - prev!!)
            }
            prev = node.`val`
            dfs(node.right)
        }

        dfs(root)
        return res
    }
}
```

```swift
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
 * }
 */
class Solution {
    func getMinimumDifference(_ root: TreeNode?) -> Int {
        var prev: Int? = nil
        var res = Int.max

        func dfs(_ node: TreeNode?) {
            guard let node = node else { return }
            dfs(node.left)
            if let p = prev {
                res = min(res, node.val - p)
            }
            prev = node.val
            dfs(node.right)
        }

        dfs(root)
        return res
    }
}
```

```rust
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
    pub fn get_minimum_difference(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        let mut prev: Option<i32> = None;
        let mut res = i32::MAX;
        Self::dfs(&root, &mut prev, &mut res);
        res
    }

    fn dfs(node: &Option<Rc<RefCell<TreeNode>>>, prev: &mut Option<i32>, res: &mut i32) {
        if let Some(n) = node {
            let n = n.borrow();
            Self::dfs(&n.left, prev, res);
            if let Some(p) = *prev {
                *res = (*res).min(n.val - p);
            }
            *prev = Some(n.val);
            Self::dfs(&n.right, prev, res);
        }
    }
}
```

```typescript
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
     * @param {TreeNode} root
     * @return {number}
     */
    getMinimumDifference(root: TreeNode | null): number {
        let prev: number | null = null;
        let res = Infinity;

        const dfs = (node: TreeNode | null): void => {
            if (!node) {
                return;
            }
            dfs(node.left);
            if (prev !== null) {
                res = Math.min(res, node.val - prev);
            }
            prev = node.val;
            dfs(node.right);
        };

        dfs(root);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(h)$

> Where $n$ is the number of nodes and $h$ is the height of the tree. The space is the recursion stack, which is $O(n)$ for a skewed tree and $O(\log n)$ for a balanced one.

---

## 3. Iterative Inorder Traversal

### Intuition

The same idea works without recursion. We simulate the inorder traversal with an explicit stack: push the current node and go as far left as possible, pop a node to visit it, then move to its right child.

Each popped node comes out in sorted order, so we compare it with the previously popped value, exactly like the recursive version.

### Algorithm

1. Create an empty `stack`, set `cur = root`, `prev` to none and `res` to a very large number.
2. While `cur` is not `null` or the stack is not empty:
    - While `cur` is not `null`, push it and move to `cur.left`.
    - Pop a node from the stack; this is the next value in sorted order.
    - If `prev` exists, update `res = min(res, node.val - prev)`.
    - Set `prev = node.val` and move to `node.right`.
3. Return `res`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def getMinimumDifference(self, root: Optional[TreeNode]) -> int:
        stack = []
        cur = root
        prev = None
        res = float("inf")

        while cur or stack:
            while cur:
                stack.append(cur)
                cur = cur.left
            cur = stack.pop()
            if prev is not None:
                res = min(res, cur.val - prev)
            prev = cur.val
            cur = cur.right

        return res
```

```java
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
public class Solution {
    public int getMinimumDifference(TreeNode root) {
        Deque<TreeNode> stack = new ArrayDeque<>();
        TreeNode cur = root;
        Integer prev = null;
        int res = Integer.MAX_VALUE;

        while (cur != null || !stack.isEmpty()) {
            while (cur != null) {
                stack.push(cur);
                cur = cur.left;
            }
            cur = stack.pop();
            if (prev != null) {
                res = Math.min(res, cur.val - prev);
            }
            prev = cur.val;
            cur = cur.right;
        }

        return res;
    }
}
```

```cpp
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
    int getMinimumDifference(TreeNode* root) {
        stack<TreeNode*> stk;
        TreeNode* cur = root;
        int prev = -1;
        int res = INT_MAX;

        while (cur || !stk.empty()) {
            while (cur) {
                stk.push(cur);
                cur = cur->left;
            }
            cur = stk.top();
            stk.pop();
            if (prev != -1) {
                res = min(res, cur->val - prev);
            }
            prev = cur->val;
            cur = cur->right;
        }

        return res;
    }
};
```

```javascript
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
     * @param {TreeNode} root
     * @return {number}
     */
    getMinimumDifference(root) {
        const stack = [];
        let cur = root;
        let prev = null;
        let res = Infinity;

        while (cur || stack.length > 0) {
            while (cur) {
                stack.push(cur);
                cur = cur.left;
            }
            cur = stack.pop();
            if (prev !== null) {
                res = Math.min(res, cur.val - prev);
            }
            prev = cur.val;
            cur = cur.right;
        }

        return res;
    }
}
```

```csharp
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
    public int GetMinimumDifference(TreeNode root) {
        Stack<TreeNode> stack = new Stack<TreeNode>();
        TreeNode cur = root;
        int? prev = null;
        int res = int.MaxValue;

        while (cur != null || stack.Count > 0) {
            while (cur != null) {
                stack.Push(cur);
                cur = cur.left;
            }
            cur = stack.Pop();
            if (prev.HasValue) {
                res = Math.Min(res, cur.val - prev.Value);
            }
            prev = cur.val;
            cur = cur.right;
        }

        return res;
    }
}
```

```go
/**
 * Definition for a binary tree node.
 * type TreeNode struct {
 *     Val int
 *     Left *TreeNode
 *     Right *TreeNode
 * }
 */
func getMinimumDifference(root *TreeNode) int {
    stack := []*TreeNode{}
    cur := root
    prev := -1
    res := math.MaxInt32

    for cur != nil || len(stack) > 0 {
        for cur != nil {
            stack = append(stack, cur)
            cur = cur.Left
        }
        cur = stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        if prev != -1 && cur.Val-prev < res {
            res = cur.Val - prev
        }
        prev = cur.Val
        cur = cur.Right
    }

    return res
}
```

```kotlin
/**
 * Definition for a binary tree node.
 * class TreeNode(var `val`: Int) {
 *     var left: TreeNode? = null
 *     var right: TreeNode? = null
 * }
 */
class Solution {
    fun getMinimumDifference(root: TreeNode?): Int {
        val stack = ArrayDeque<TreeNode>()
        var cur = root
        var prev: Int? = null
        var res = Int.MAX_VALUE

        while (cur != null || stack.isNotEmpty()) {
            while (cur != null) {
                stack.addLast(cur)
                cur = cur.left
            }
            val node = stack.removeLast()
            if (prev != null) {
                res = minOf(res, node.`val` - prev)
            }
            prev = node.`val`
            cur = node.right
        }

        return res
    }
}
```

```swift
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
 * }
 */
class Solution {
    func getMinimumDifference(_ root: TreeNode?) -> Int {
        var stack = [TreeNode]()
        var cur = root
        var prev: Int? = nil
        var res = Int.max

        while cur != nil || !stack.isEmpty {
            while let node = cur {
                stack.append(node)
                cur = node.left
            }
            let node = stack.removeLast()
            if let p = prev {
                res = min(res, node.val - p)
            }
            prev = node.val
            cur = node.right
        }

        return res
    }
}
```

```rust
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
    pub fn get_minimum_difference(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        let mut stack: Vec<Rc<RefCell<TreeNode>>> = Vec::new();
        let mut cur = root;
        let mut prev: Option<i32> = None;
        let mut res = i32::MAX;

        while cur.is_some() || !stack.is_empty() {
            while let Some(node) = cur {
                cur = node.borrow().left.clone();
                stack.push(node);
            }
            let node = stack.pop().unwrap();
            let val = node.borrow().val;
            if let Some(p) = prev {
                res = res.min(val - p);
            }
            prev = Some(val);
            cur = node.borrow().right.clone();
        }

        res
    }
}
```

```typescript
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
     * @param {TreeNode} root
     * @return {number}
     */
    getMinimumDifference(root: TreeNode | null): number {
        const stack: TreeNode[] = [];
        let cur: TreeNode | null = root;
        let prev: number | null = null;
        let res = Infinity;

        while (cur || stack.length > 0) {
            while (cur) {
                stack.push(cur);
                cur = cur.left;
            }
            const node = stack.pop()!;
            if (prev !== null) {
                res = Math.min(res, node.val - prev);
            }
            prev = node.val;
            cur = node.right;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(h)$

> Where $n$ is the number of nodes and $h$ is the height of the tree. The stack holds at most one root-to-node path.

---

## Common Pitfalls

### Only Comparing Parents With Children

The closest pair is not always a parent and its child. In the third example, `6` and `8` are only two apart, yet `6` is the right child of `3`, not a child of `8`. Comparing nodes in sorted order (inorder) covers every candidate pair, while checking parent and child edges does not.

### Using a Sentinel That Overflows

Starting `prev` at the smallest integer and always subtracting from it overflows in languages with fixed-width integers. Track whether `prev` exists with a separate flag or a nullable value instead of relying on an extreme number.

### Not Skipping the First Comparison

The first node visited in the inorder traversal has no previous value. Treating a placeholder such as `0` as a real previous value can produce a bogus difference with the first node. Only compare once at least two values have been seen.
