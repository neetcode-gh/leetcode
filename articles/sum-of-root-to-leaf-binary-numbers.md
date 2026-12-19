## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Depth First Search (DFS)** - Walking every root-to-leaf path while carrying state down the recursion
- **Binary Numbers** - A bit string read from most to least significant bit; appending a bit is `value * 2 + bit`
- **Stacks** - Replacing recursion with an explicit stack to do the same traversal iteratively

---

## 1. DFS With Path Strings

### Intuition

The most direct reading of the problem: walk every root-to-leaf path, write down the bits as a string, and convert that string from binary to a number when we reach a leaf. The answer is the sum over all leaves.

A node is a leaf only if it has no children. A node with a single child is not a leaf, so its path must continue.

### Algorithm

1. Define `dfs(node, path)`:
    - If `node` is `null`, return `0`.
    - Append `node.val` to `path`.
    - If `node` is a leaf, return `path` parsed as a base-2 number.
    - Otherwise return `dfs(node.left, path) + dfs(node.right, path)`.
2. Return `dfs(root, "")`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def sumRootToLeaf(self, root: Optional[TreeNode]) -> int:
        def dfs(node, path):
            if not node:
                return 0
            path += str(node.val)
            if not node.left and not node.right:
                return int(path, 2)
            return dfs(node.left, path) + dfs(node.right, path)

        return dfs(root, "")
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
    public int sumRootToLeaf(TreeNode root) {
        return dfs(root, "");
    }

    private int dfs(TreeNode node, String path) {
        if (node == null) {
            return 0;
        }
        path += node.val;
        if (node.left == null && node.right == null) {
            return Integer.parseInt(path, 2);
        }
        return dfs(node.left, path) + dfs(node.right, path);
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
    int sumRootToLeaf(TreeNode* root) {
        return dfs(root, "");
    }

private:
    int dfs(TreeNode* node, string path) {
        if (!node) {
            return 0;
        }
        path += to_string(node->val);
        if (!node->left && !node->right) {
            return stoi(path, nullptr, 2);
        }
        return dfs(node->left, path) + dfs(node->right, path);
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
    sumRootToLeaf(root) {
        const dfs = (node, path) => {
            if (!node) {
                return 0;
            }
            path += node.val;
            if (!node.left && !node.right) {
                return parseInt(path, 2);
            }
            return dfs(node.left, path) + dfs(node.right, path);
        };

        return dfs(root, "");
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
    public int SumRootToLeaf(TreeNode root) {
        return Dfs(root, "");
    }

    private int Dfs(TreeNode node, string path) {
        if (node == null) {
            return 0;
        }
        path += node.val;
        if (node.left == null && node.right == null) {
            return Convert.ToInt32(path, 2);
        }
        return Dfs(node.left, path) + Dfs(node.right, path);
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
func sumRootToLeaf(root *TreeNode) int {
    var dfs func(node *TreeNode, path string) int
    dfs = func(node *TreeNode, path string) int {
        if node == nil {
            return 0
        }
        path += strconv.Itoa(node.Val)
        if node.Left == nil && node.Right == nil {
            num, _ := strconv.ParseInt(path, 2, 64)
            return int(num)
        }
        return dfs(node.Left, path) + dfs(node.Right, path)
    }

    return dfs(root, "")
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
    fun sumRootToLeaf(root: TreeNode?): Int {
        fun dfs(node: TreeNode?, path: String): Int {
            if (node == null) {
                return 0
            }
            val next = path + node.`val`
            if (node.left == null && node.right == null) {
                return next.toInt(2)
            }
            return dfs(node.left, next) + dfs(node.right, next)
        }

        return dfs(root, "")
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
    func sumRootToLeaf(_ root: TreeNode?) -> Int {
        func dfs(_ node: TreeNode?, _ path: String) -> Int {
            guard let node = node else { return 0 }
            let next = path + String(node.val)
            if node.left == nil && node.right == nil {
                return Int(next, radix: 2)!
            }
            return dfs(node.left, next) + dfs(node.right, next)
        }

        return dfs(root, "")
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
    pub fn sum_root_to_leaf(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        Self::dfs(&root, String::new())
    }

    fn dfs(node: &Option<Rc<RefCell<TreeNode>>>, path: String) -> i32 {
        match node {
            None => 0,
            Some(n) => {
                let n = n.borrow();
                let next = format!("{}{}", path, n.val);
                if n.left.is_none() && n.right.is_none() {
                    return i32::from_str_radix(&next, 2).unwrap();
                }
                Self::dfs(&n.left, next.clone()) + Self::dfs(&n.right, next)
            }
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
    sumRootToLeaf(root: TreeNode | null): number {
        const dfs = (node: TreeNode | null, path: string): number => {
            if (!node) {
                return 0;
            }
            path += node.val;
            if (!node.left && !node.right) {
                return parseInt(path, 2);
            }
            return dfs(node.left, path) + dfs(node.right, path);
        };

        return dfs(root, "");
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot h)$
- Space complexity: $O(h^2)$

> Where $n$ is the number of nodes and $h$ is the height of the tree. Each leaf converts a string of up to $h$ characters, and every active call on the recursion stack holds its own copy of the path.

---

## 2. DFS With a Running Value (Optimal)

### Intuition

We do not have to keep the bits. Appending a bit `b` to a binary number `x` gives `2 * x + b`, so while going down we can keep just one integer, the number spelled by the path so far. At the root it is `root.val`, and at each child it becomes `2 * cur + child.val`.

When we reach a leaf, `cur` is exactly the number its path spells, and we add it to the answer. Leading zeros take care of themselves, since `2 * 0 + b = b`.

### Algorithm

1. Define `dfs(node, cur)`:
    - If `node` is `null`, return `0`.
    - Update `cur = cur * 2 + node.val`.
    - If `node` is a leaf, return `cur`.
    - Otherwise return `dfs(node.left, cur) + dfs(node.right, cur)`.
2. Return `dfs(root, 0)`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def sumRootToLeaf(self, root: Optional[TreeNode]) -> int:
        def dfs(node, cur):
            if not node:
                return 0
            cur = cur * 2 + node.val
            if not node.left and not node.right:
                return cur
            return dfs(node.left, cur) + dfs(node.right, cur)

        return dfs(root, 0)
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
    public int sumRootToLeaf(TreeNode root) {
        return dfs(root, 0);
    }

    private int dfs(TreeNode node, int cur) {
        if (node == null) {
            return 0;
        }
        cur = cur * 2 + node.val;
        if (node.left == null && node.right == null) {
            return cur;
        }
        return dfs(node.left, cur) + dfs(node.right, cur);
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
    int sumRootToLeaf(TreeNode* root) {
        return dfs(root, 0);
    }

private:
    int dfs(TreeNode* node, int cur) {
        if (!node) {
            return 0;
        }
        cur = cur * 2 + node->val;
        if (!node->left && !node->right) {
            return cur;
        }
        return dfs(node->left, cur) + dfs(node->right, cur);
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
    sumRootToLeaf(root) {
        const dfs = (node, cur) => {
            if (!node) {
                return 0;
            }
            cur = cur * 2 + node.val;
            if (!node.left && !node.right) {
                return cur;
            }
            return dfs(node.left, cur) + dfs(node.right, cur);
        };

        return dfs(root, 0);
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
    public int SumRootToLeaf(TreeNode root) {
        return Dfs(root, 0);
    }

    private int Dfs(TreeNode node, int cur) {
        if (node == null) {
            return 0;
        }
        cur = cur * 2 + node.val;
        if (node.left == null && node.right == null) {
            return cur;
        }
        return Dfs(node.left, cur) + Dfs(node.right, cur);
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
func sumRootToLeaf(root *TreeNode) int {
    var dfs func(node *TreeNode, cur int) int
    dfs = func(node *TreeNode, cur int) int {
        if node == nil {
            return 0
        }
        cur = cur*2 + node.Val
        if node.Left == nil && node.Right == nil {
            return cur
        }
        return dfs(node.Left, cur) + dfs(node.Right, cur)
    }

    return dfs(root, 0)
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
    fun sumRootToLeaf(root: TreeNode?): Int {
        fun dfs(node: TreeNode?, cur: Int): Int {
            if (node == null) {
                return 0
            }
            val next = cur * 2 + node.`val`
            if (node.left == null && node.right == null) {
                return next
            }
            return dfs(node.left, next) + dfs(node.right, next)
        }

        return dfs(root, 0)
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
    func sumRootToLeaf(_ root: TreeNode?) -> Int {
        func dfs(_ node: TreeNode?, _ cur: Int) -> Int {
            guard let node = node else { return 0 }
            let next = cur * 2 + node.val
            if node.left == nil && node.right == nil {
                return next
            }
            return dfs(node.left, next) + dfs(node.right, next)
        }

        return dfs(root, 0)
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
    pub fn sum_root_to_leaf(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        Self::dfs(&root, 0)
    }

    fn dfs(node: &Option<Rc<RefCell<TreeNode>>>, cur: i32) -> i32 {
        match node {
            None => 0,
            Some(n) => {
                let n = n.borrow();
                let next = cur * 2 + n.val;
                if n.left.is_none() && n.right.is_none() {
                    return next;
                }
                Self::dfs(&n.left, next) + Self::dfs(&n.right, next)
            }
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
    sumRootToLeaf(root: TreeNode | null): number {
        const dfs = (node: TreeNode | null, cur: number): number => {
            if (!node) {
                return 0;
            }
            cur = cur * 2 + node.val;
            if (!node.left && !node.right) {
                return cur;
            }
            return dfs(node.left, cur) + dfs(node.right, cur);
        };

        return dfs(root, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(h)$

> Where $n$ is the number of nodes and $h$ is the height of the tree. The space is the recursion stack.

---

## 3. Iterative DFS

### Intuition

The running-value idea works just as well with an explicit stack. Each stack entry stores a node together with the value of the path leading to its parent. Popping an entry gives us the node's own value, and we either add it to the answer (leaf) or push both children with the new value.

This avoids deep recursion on very tall trees.

### Algorithm

1. Set `res = 0` and push `(root, 0)` on a stack.
2. While the stack is not empty:
    - Pop `(node, prev)`; skip it if `node` is `null`.
    - Compute `cur = prev * 2 + node.val`.
    - If `node` is a leaf, add `cur` to `res`.
    - Otherwise push `(node.right, cur)` and `(node.left, cur)`.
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
    def sumRootToLeaf(self, root: Optional[TreeNode]) -> int:
        res = 0
        stack = [(root, 0)]

        while stack:
            node, cur = stack.pop()
            if not node:
                continue
            cur = cur * 2 + node.val
            if not node.left and not node.right:
                res += cur
            else:
                stack.append((node.right, cur))
                stack.append((node.left, cur))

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
    public int sumRootToLeaf(TreeNode root) {
        int res = 0;
        Deque<TreeNode> nodes = new ArrayDeque<>();
        Deque<Integer> values = new ArrayDeque<>();
        nodes.push(root);
        values.push(0);

        while (!nodes.isEmpty()) {
            TreeNode node = nodes.pop();
            int cur = values.pop() * 2 + node.val;
            if (node.left == null && node.right == null) {
                res += cur;
                continue;
            }
            if (node.right != null) {
                nodes.push(node.right);
                values.push(cur);
            }
            if (node.left != null) {
                nodes.push(node.left);
                values.push(cur);
            }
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
    int sumRootToLeaf(TreeNode* root) {
        int res = 0;
        stack<pair<TreeNode*, int>> stk;
        stk.push({root, 0});

        while (!stk.empty()) {
            auto [node, cur] = stk.top();
            stk.pop();
            if (!node) {
                continue;
            }
            cur = cur * 2 + node->val;
            if (!node->left && !node->right) {
                res += cur;
            } else {
                stk.push({node->right, cur});
                stk.push({node->left, cur});
            }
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
    sumRootToLeaf(root) {
        let res = 0;
        const stack = [[root, 0]];

        while (stack.length > 0) {
            const [node, prev] = stack.pop();
            if (!node) {
                continue;
            }
            const cur = prev * 2 + node.val;
            if (!node.left && !node.right) {
                res += cur;
            } else {
                stack.push([node.right, cur]);
                stack.push([node.left, cur]);
            }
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
    public int SumRootToLeaf(TreeNode root) {
        int res = 0;
        Stack<(TreeNode, int)> stack = new Stack<(TreeNode, int)>();
        stack.Push((root, 0));

        while (stack.Count > 0) {
            var (node, prev) = stack.Pop();
            if (node == null) {
                continue;
            }
            int cur = prev * 2 + node.val;
            if (node.left == null && node.right == null) {
                res += cur;
            } else {
                stack.Push((node.right, cur));
                stack.Push((node.left, cur));
            }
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
type item struct {
    node *TreeNode
    cur  int
}

func sumRootToLeaf(root *TreeNode) int {
    res := 0
    stack := []item{{root, 0}}

    for len(stack) > 0 {
        top := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        if top.node == nil {
            continue
        }
        cur := top.cur*2 + top.node.Val
        if top.node.Left == nil && top.node.Right == nil {
            res += cur
        } else {
            stack = append(stack, item{top.node.Right, cur})
            stack = append(stack, item{top.node.Left, cur})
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
    fun sumRootToLeaf(root: TreeNode?): Int {
        var res = 0
        val stack = ArrayDeque<Pair<TreeNode?, Int>>()
        stack.addLast(Pair(root, 0))

        while (stack.isNotEmpty()) {
            val (node, prev) = stack.removeLast()
            if (node == null) {
                continue
            }
            val cur = prev * 2 + node.`val`
            if (node.left == null && node.right == null) {
                res += cur
            } else {
                stack.addLast(Pair(node.right, cur))
                stack.addLast(Pair(node.left, cur))
            }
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
    func sumRootToLeaf(_ root: TreeNode?) -> Int {
        var res = 0
        var stack: [(TreeNode?, Int)] = [(root, 0)]

        while !stack.isEmpty {
            let (node, prev) = stack.removeLast()
            guard let node = node else { continue }
            let cur = prev * 2 + node.val
            if node.left == nil && node.right == nil {
                res += cur
            } else {
                stack.append((node.right, cur))
                stack.append((node.left, cur))
            }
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
    pub fn sum_root_to_leaf(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        let mut res = 0;
        let mut stack = vec![(root, 0)];

        while let Some((node, prev)) = stack.pop() {
            if let Some(n) = node {
                let n = n.borrow();
                let cur = prev * 2 + n.val;
                if n.left.is_none() && n.right.is_none() {
                    res += cur;
                } else {
                    stack.push((n.right.clone(), cur));
                    stack.push((n.left.clone(), cur));
                }
            }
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
    sumRootToLeaf(root: TreeNode | null): number {
        let res = 0;
        const stack: [TreeNode | null, number][] = [[root, 0]];

        while (stack.length > 0) {
            const [node, prev] = stack.pop()!;
            if (!node) {
                continue;
            }
            const cur = prev * 2 + node.val;
            if (!node.left && !node.right) {
                res += cur;
            } else {
                stack.push([node.right, cur]);
                stack.push([node.left, cur]);
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(h)$

> Where $n$ is the number of nodes and $h$ is the height of the tree. The stack holds at most one entry per level along the current path plus pending siblings.

---

## Common Pitfalls

### Hitting Python's Recursion Limit

Even a path of 1,000 zeros has 1,000 levels. The first two approaches can exceed Python's default recursion limit on that path. The NeetCode driver calls `sys.setrecursionlimit(20000)` before running the solution. When running locally, import `sys` and make the same call, or use the iterative DFS in approach 3.

### Counting Non-Leaf Nodes

A node with one child is not a leaf. Returning `cur` whenever either child is `null` adds partial paths to the answer. Only add the value when both children are `null`, as in `[0,0,1,null,1,1]` where the root's left child has a single child.

### Reading the Bits in the Wrong Order

The root is the most significant bit. Computing `cur = cur + node.val * 2^depth` or reversing the path produces the wrong number, for instance `001` versus `100`. Shift the existing value left and add the new bit at each step.

### Mutating Shared State Without Undoing It

If the path is stored in a shared list or string builder, remember to remove the last bit after returning from a child. Passing the value or the string as a function argument avoids this entirely.
