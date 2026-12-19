## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search Trees** - Knowing that every value in the left subtree must be smaller and every value in the right subtree must be larger than the node
- **Depth-First Search (DFS)** - Visiting every node of a tree recursively
- **Post-order Traversal** - Computing information for the children first, then combining it at the parent
- **Recursion with Return Values** - Returning several facts about a subtree to its parent in a single call

---

## 1. Brute Force

### Intuition

The question asks about every subtree, so we can simply examine every subtree one at a time. For each node we ask two things: "is the subtree rooted here a BST?" and, if so, "what is the sum of its values?"

To check a BST we pass down an allowed range `(low, high)`. A node is valid only if its value lies strictly inside the range, and then its left child must fit in `(low, node.val)` while its right child must fit in `(node.val, high)`. This catches a value deep in a subtree that breaks a rule set by a distant ancestor.

The empty tree counts as a BST with sum `0`, so starting the answer at `0` handles trees where no real subtree is a BST with a positive sum.

### Algorithm

1. Start with `res = 0`.
2. Visit every node of the tree with DFS. For each node:
    - Run `isBST(node, -inf, inf)`.
    - If the subtree is a BST, add up all its values and update `res` with the larger of the two.
3. Continue into the left and right children.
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
    def maxSumBST(self, root: Optional[TreeNode]) -> int:
        res = 0

        def isBST(node, low, high):
            if not node:
                return True
            if not (low < node.val < high):
                return False
            return isBST(node.left, low, node.val) and isBST(node.right, node.val, high)

        def total(node):
            if not node:
                return 0
            return node.val + total(node.left) + total(node.right)

        def dfs(node):
            nonlocal res
            if not node:
                return
            if isBST(node, float("-inf"), float("inf")):
                res = max(res, total(node))
            dfs(node.left)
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
    private int res;

    public int maxSumBST(TreeNode root) {
        res = 0;
        dfs(root);
        return res;
    }

    private boolean isBST(TreeNode node, long low, long high) {
        if (node == null) return true;
        if (node.val <= low || node.val >= high) return false;
        return isBST(node.left, low, node.val) && isBST(node.right, node.val, high);
    }

    private int total(TreeNode node) {
        if (node == null) return 0;
        return node.val + total(node.left) + total(node.right);
    }

    private void dfs(TreeNode node) {
        if (node == null) return;
        if (isBST(node, Long.MIN_VALUE, Long.MAX_VALUE)) {
            res = Math.max(res, total(node));
        }
        dfs(node.left);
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
    int maxSumBST(TreeNode* root) {
        res = 0;
        dfs(root);
        return res;
    }

private:
    int res = 0;

    bool isBST(TreeNode* node, long long low, long long high) {
        if (!node) return true;
        if (node->val <= low || node->val >= high) return false;
        return isBST(node->left, low, node->val) && isBST(node->right, node->val, high);
    }

    int total(TreeNode* node) {
        if (!node) return 0;
        return node->val + total(node->left) + total(node->right);
    }

    void dfs(TreeNode* node) {
        if (!node) return;
        if (isBST(node, LLONG_MIN, LLONG_MAX)) {
            res = max(res, total(node));
        }
        dfs(node->left);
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
    maxSumBST(root) {
        let res = 0;

        const isBST = (node, low, high) => {
            if (node === null) return true;
            if (node.val <= low || node.val >= high) return false;
            return isBST(node.left, low, node.val) && isBST(node.right, node.val, high);
        };

        const total = node => {
            if (node === null) return 0;
            return node.val + total(node.left) + total(node.right);
        };

        const dfs = node => {
            if (node === null) return;
            if (isBST(node, -Infinity, Infinity)) {
                res = Math.max(res, total(node));
            }
            dfs(node.left);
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
    private int res;

    public int MaxSumBST(TreeNode root) {
        res = 0;
        Dfs(root);
        return res;
    }

    private bool IsBST(TreeNode node, long low, long high) {
        if (node == null) return true;
        if (node.val <= low || node.val >= high) return false;
        return IsBST(node.left, low, node.val) && IsBST(node.right, node.val, high);
    }

    private int Total(TreeNode node) {
        if (node == null) return 0;
        return node.val + Total(node.left) + Total(node.right);
    }

    private void Dfs(TreeNode node) {
        if (node == null) return;
        if (IsBST(node, long.MinValue, long.MaxValue)) {
            res = Math.Max(res, Total(node));
        }
        Dfs(node.left);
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

func maxSumBST(root *TreeNode) int {
    res := 0

    var isBST func(node *TreeNode, low, high int) bool
    isBST = func(node *TreeNode, low, high int) bool {
        if node == nil {
            return true
        }
        if node.Val <= low || node.Val >= high {
            return false
        }
        return isBST(node.Left, low, node.Val) && isBST(node.Right, node.Val, high)
    }

    var total func(node *TreeNode) int
    total = func(node *TreeNode) int {
        if node == nil {
            return 0
        }
        return node.Val + total(node.Left) + total(node.Right)
    }

    var dfs func(node *TreeNode)
    dfs = func(node *TreeNode) {
        if node == nil {
            return
        }
        if isBST(node, math.MinInt64, math.MaxInt64) {
            res = max(res, total(node))
        }
        dfs(node.Left)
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
    private var res = 0

    fun maxSumBST(root: TreeNode?): Int {
        res = 0
        dfs(root)
        return res
    }

    private fun isBST(node: TreeNode?, low: Long, high: Long): Boolean {
        if (node == null) return true
        if (node.`val` <= low || node.`val` >= high) return false
        return isBST(node.left, low, node.`val`.toLong()) && isBST(node.right, node.`val`.toLong(), high)
    }

    private fun total(node: TreeNode?): Int {
        if (node == null) return 0
        return node.`val` + total(node.left) + total(node.right)
    }

    private fun dfs(node: TreeNode?) {
        if (node == null) return
        if (isBST(node, Long.MIN_VALUE, Long.MAX_VALUE)) {
            res = maxOf(res, total(node))
        }
        dfs(node.left)
        dfs(node.right)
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
    func maxSumBST(_ root: TreeNode?) -> Int {
        var res = 0

        func isBST(_ node: TreeNode?, _ low: Int, _ high: Int) -> Bool {
            guard let node = node else { return true }
            if node.val <= low || node.val >= high { return false }
            return isBST(node.left, low, node.val) && isBST(node.right, node.val, high)
        }

        func total(_ node: TreeNode?) -> Int {
            guard let node = node else { return 0 }
            return node.val + total(node.left) + total(node.right)
        }

        func dfs(_ node: TreeNode?) {
            guard let node = node else { return }
            if isBST(node, Int.min, Int.max) {
                res = max(res, total(node))
            }
            dfs(node.left)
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

use std::rc::Rc;
use std::cell::RefCell;

impl Solution {
    pub fn max_sum_bst(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        fn is_bst(node: &Option<Rc<RefCell<TreeNode>>>, low: i64, high: i64) -> bool {
            match node {
                None => true,
                Some(node) => {
                    let node = node.borrow();
                    let val = node.val as i64;
                    if val <= low || val >= high {
                        return false;
                    }
                    is_bst(&node.left, low, val) && is_bst(&node.right, val, high)
                }
            }
        }

        fn total(node: &Option<Rc<RefCell<TreeNode>>>) -> i32 {
            match node {
                None => 0,
                Some(node) => {
                    let node = node.borrow();
                    node.val + total(&node.left) + total(&node.right)
                }
            }
        }

        fn dfs(node: &Option<Rc<RefCell<TreeNode>>>, res: &mut i32) {
            if let Some(n) = node {
                if is_bst(node, i64::MIN, i64::MAX) {
                    *res = (*res).max(total(node));
                }
                let n = n.borrow();
                dfs(&n.left, res);
                dfs(&n.right, res);
            }
        }

        let mut res = 0;
        dfs(&root, &mut res);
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
    maxSumBST(root: TreeNode | null): number {
        let res = 0;

        const isBST = (node: TreeNode | null, low: number, high: number): boolean => {
            if (node === null) return true;
            if (node.val <= low || node.val >= high) return false;
            return isBST(node.left, low, node.val) && isBST(node.right, node.val, high);
        };

        const total = (node: TreeNode | null): number => {
            if (node === null) return 0;
            return node.val + total(node.left) + total(node.right);
        };

        const dfs = (node: TreeNode | null): void => {
            if (node === null) return;
            if (isBST(node, -Infinity, Infinity)) {
                res = Math.max(res, total(node));
            }
            dfs(node.left);
            dfs(node.right);
        };

        dfs(root);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree.

---

## 2. Post-Order DFS

### Intuition

The brute force repeats work: the BST check for a node walks over the same nodes that the checks for its descendants already walked. We can avoid this by asking each subtree to describe itself once, and letting the parent combine the descriptions.

For every subtree we need four facts: is it a BST, its smallest value, its largest value, and the sum of its values. A node roots a BST exactly when:

- its left subtree is a BST and its largest value is smaller than `node.val`,
- its right subtree is a BST and its smallest value is larger than `node.val`.

If so, the node's subtree is a BST with sum `leftSum + node.val + rightSum`, smallest value `min(leftMin, node.val)` and largest value `max(rightMax, node.val)`. An empty child reports `(true, +inf, -inf, 0)`, so it never blocks the comparisons. If the subtree is not a BST, we report `false`; the other fields are never read because every ancestor of a non-BST is also not a BST.

Each time a BST is found we update the answer with its sum, so the result is the best over all subtrees visited.

### Algorithm

1. Start with `res = 0`.
2. Define `dfs(node)` returning `(isBST, min, max, sum)`:
    - If `node` is empty, return `(true, +inf, -inf, 0)`.
    - Get the results for the left and right children.
    - If both are BSTs and `leftMax < node.val < rightMin`:
        - Compute `total = leftSum + node.val + rightSum` and update `res`.
        - Return `(true, min(leftMin, node.val), max(rightMax, node.val), total)`.
    - Otherwise return `(false, 0, 0, 0)`.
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
    def maxSumBST(self, root: Optional[TreeNode]) -> int:
        res = 0

        def dfs(node):
            nonlocal res
            if not node:
                return True, float("inf"), float("-inf"), 0

            leftBst, leftMin, leftMax, leftSum = dfs(node.left)
            rightBst, rightMin, rightMax, rightSum = dfs(node.right)
            if leftBst and rightBst and leftMax < node.val < rightMin:
                total = leftSum + node.val + rightSum
                res = max(res, total)
                return True, min(leftMin, node.val), max(rightMax, node.val), total
            return False, 0, 0, 0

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
    private int res;

    public int maxSumBST(TreeNode root) {
        res = 0;
        dfs(root);
        return res;
    }

    private int[] dfs(TreeNode node) {
        if (node == null) {
            return new int[] {1, Integer.MAX_VALUE, Integer.MIN_VALUE, 0};
        }

        int[] left = dfs(node.left);
        int[] right = dfs(node.right);
        if (left[0] == 1 && right[0] == 1 && left[2] < node.val && node.val < right[1]) {
            int sum = left[3] + node.val + right[3];
            res = Math.max(res, sum);
            return new int[] {1, Math.min(left[1], node.val), Math.max(right[2], node.val), sum};
        }
        return new int[] {0, 0, 0, 0};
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
    int maxSumBST(TreeNode* root) {
        res = 0;
        dfs(root);
        return res;
    }

private:
    struct Info {
        bool bst;
        int lo;
        int hi;
        int sum;
    };

    int res = 0;

    Info dfs(TreeNode* node) {
        if (!node) {
            return {true, INT_MAX, INT_MIN, 0};
        }

        Info left = dfs(node->left);
        Info right = dfs(node->right);
        if (left.bst && right.bst && left.hi < node->val && node->val < right.lo) {
            int sum = left.sum + node->val + right.sum;
            res = max(res, sum);
            return {true, min(left.lo, node->val), max(right.hi, node->val), sum};
        }
        return {false, 0, 0, 0};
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
    maxSumBST(root) {
        let res = 0;

        const dfs = node => {
            if (node === null) {
                return [true, Infinity, -Infinity, 0];
            }

            const [leftBst, leftMin, leftMax, leftSum] = dfs(node.left);
            const [rightBst, rightMin, rightMax, rightSum] = dfs(node.right);
            if (leftBst && rightBst && leftMax < node.val && node.val < rightMin) {
                const total = leftSum + node.val + rightSum;
                res = Math.max(res, total);
                return [
                    true,
                    Math.min(leftMin, node.val),
                    Math.max(rightMax, node.val),
                    total,
                ];
            }
            return [false, 0, 0, 0];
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
    private int res;

    public int MaxSumBST(TreeNode root) {
        res = 0;
        Dfs(root);
        return res;
    }

    private (bool bst, int lo, int hi, int sum) Dfs(TreeNode node) {
        if (node == null) {
            return (true, int.MaxValue, int.MinValue, 0);
        }

        var left = Dfs(node.left);
        var right = Dfs(node.right);
        if (left.bst && right.bst && left.hi < node.val && node.val < right.lo) {
            int sum = left.sum + node.val + right.sum;
            res = Math.Max(res, sum);
            return (true, Math.Min(left.lo, node.val), Math.Max(right.hi, node.val), sum);
        }
        return (false, 0, 0, 0);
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

func maxSumBST(root *TreeNode) int {
    res := 0

    var dfs func(node *TreeNode) (bool, int, int, int)
    dfs = func(node *TreeNode) (bool, int, int, int) {
        if node == nil {
            return true, math.MaxInt64, math.MinInt64, 0
        }

        leftBst, leftMin, leftMax, leftSum := dfs(node.Left)
        rightBst, rightMin, rightMax, rightSum := dfs(node.Right)
        if leftBst && rightBst && leftMax < node.Val && node.Val < rightMin {
            total := leftSum + node.Val + rightSum
            res = max(res, total)
            return true, min(leftMin, node.Val), max(rightMax, node.Val), total
        }
        return false, 0, 0, 0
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
    private var res = 0

    fun maxSumBST(root: TreeNode?): Int {
        res = 0
        dfs(root)
        return res
    }

    private fun dfs(node: TreeNode?): IntArray {
        if (node == null) {
            return intArrayOf(1, Int.MAX_VALUE, Int.MIN_VALUE, 0)
        }

        val left = dfs(node.left)
        val right = dfs(node.right)
        if (left[0] == 1 && right[0] == 1 && left[2] < node.`val` && node.`val` < right[1]) {
            val sum = left[3] + node.`val` + right[3]
            res = maxOf(res, sum)
            return intArrayOf(1, minOf(left[1], node.`val`), maxOf(right[2], node.`val`), sum)
        }
        return intArrayOf(0, 0, 0, 0)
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
    func maxSumBST(_ root: TreeNode?) -> Int {
        var res = 0

        func dfs(_ node: TreeNode?) -> (Bool, Int, Int, Int) {
            guard let node = node else {
                return (true, Int.max, Int.min, 0)
            }

            let (leftBst, leftMin, leftMax, leftSum) = dfs(node.left)
            let (rightBst, rightMin, rightMax, rightSum) = dfs(node.right)
            if leftBst && rightBst && leftMax < node.val && node.val < rightMin {
                let total = leftSum + node.val + rightSum
                res = max(res, total)
                return (true, min(leftMin, node.val), max(rightMax, node.val), total)
            }
            return (false, 0, 0, 0)
        }

        _ = dfs(root)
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

use std::rc::Rc;
use std::cell::RefCell;

impl Solution {
    pub fn max_sum_bst(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        fn dfs(node: &Option<Rc<RefCell<TreeNode>>>, res: &mut i32) -> (bool, i32, i32, i32) {
            match node {
                None => (true, i32::MAX, i32::MIN, 0),
                Some(node) => {
                    let node = node.borrow();
                    let (left_bst, left_min, left_max, left_sum) = dfs(&node.left, res);
                    let (right_bst, right_min, right_max, right_sum) = dfs(&node.right, res);
                    if left_bst && right_bst && left_max < node.val && node.val < right_min {
                        let total = left_sum + node.val + right_sum;
                        *res = (*res).max(total);
                        (true, left_min.min(node.val), right_max.max(node.val), total)
                    } else {
                        (false, 0, 0, 0)
                    }
                }
            }
        }

        let mut res = 0;
        dfs(&root, &mut res);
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
    maxSumBST(root: TreeNode | null): number {
        let res = 0;

        const dfs = (node: TreeNode | null): [boolean, number, number, number] => {
            if (node === null) {
                return [true, Infinity, -Infinity, 0];
            }

            const [leftBst, leftMin, leftMax, leftSum] = dfs(node.left);
            const [rightBst, rightMin, rightMax, rightSum] = dfs(node.right);
            if (leftBst && rightBst && leftMax < node.val && node.val < rightMin) {
                const total = leftSum + node.val + rightSum;
                res = Math.max(res, total);
                return [
                    true,
                    Math.min(leftMin, node.val),
                    Math.max(rightMax, node.val),
                    total,
                ];
            }
            return [false, 0, 0, 0];
        };

        dfs(root);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree. The space is the recursion stack, which is $O(h)$ for a tree of height $h$ and $O(n)$ in the worst case.

---

## Common Pitfalls

### Only Comparing a Node With Its Direct Children

A node being larger than its left child and smaller than its right child is not enough. Every value in the left subtree must be smaller than the node, and every value in the right subtree larger. The tree `[5,4,8,3,6,7,9]` from the examples is not a BST because `6` sits in the left subtree of `5`, even though `4 < 5` locally. Carry a range (or the subtree's min and max) instead of checking only the parent-child edge.

### Allowing Equal Values

The BST rule here is strict on both sides. Using `<=` or `>=` in the comparison would accept a duplicate value as valid. Compare with `leftMax < node.val < rightMin`.

### Starting the Answer at a Negative Number

The empty tree is a BST with sum `0`, so the answer is never negative, even if every node is negative. Start `res` at `0` rather than at the first node's value or negative infinity.

### Reporting a Bad Subtree as Still Usable

Once a subtree fails to be a BST, none of its ancestors can be a BST either. The parent must treat that child as invalid, not just reuse its min and max, otherwise a large invalid subtree can be counted in a sum.
