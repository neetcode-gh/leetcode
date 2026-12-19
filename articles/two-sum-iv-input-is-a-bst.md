## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Sets** - Remembering the values already seen so the complement `k - val` can be checked in $O(1)$
- **Binary Search Trees (BST)** - Inorder traversal gives sorted values, and a value can be searched in $O(h)$
- **Two Pointers** - Finding a pair with a given sum in a sorted array by moving pointers inward

---

## 1. Depth First Search With a Hash Set

### Intuition

For each node with value `v`, we need another node with value `k - v`. If we visit the nodes in any order and remember the values seen so far, then when we reach a node we only have to ask whether `k - v` is already in the set. If it is, that earlier node is a different node, so the pair is valid.

Checking before inserting the current value guarantees a node is never paired with itself, which matters for cases like `[1,0,3]` with `k = 6`.

### Algorithm

1. Create an empty set `seen`.
2. Define `dfs(node)`:
    - If `node` is `null`, return `false`.
    - If `k - node.val` is in `seen`, return `true`.
    - Add `node.val` to `seen`.
    - Return `dfs(node.left) or dfs(node.right)`.
3. Return `dfs(root)`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def findTarget(self, root: Optional[TreeNode], k: int) -> bool:
        seen = set()

        def dfs(node):
            if not node:
                return False
            if k - node.val in seen:
                return True
            seen.add(node.val)
            return dfs(node.left) or dfs(node.right)

        return dfs(root)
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
    public boolean findTarget(TreeNode root, int k) {
        return dfs(root, k, new HashSet<>());
    }

    private boolean dfs(TreeNode node, int k, Set<Integer> seen) {
        if (node == null) {
            return false;
        }
        if (seen.contains(k - node.val)) {
            return true;
        }
        seen.add(node.val);
        return dfs(node.left, k, seen) || dfs(node.right, k, seen);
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
    bool findTarget(TreeNode* root, int k) {
        unordered_set<int> seen;
        return dfs(root, k, seen);
    }

private:
    bool dfs(TreeNode* node, int k, unordered_set<int>& seen) {
        if (!node) {
            return false;
        }
        if (seen.count(k - node->val)) {
            return true;
        }
        seen.insert(node->val);
        return dfs(node->left, k, seen) || dfs(node->right, k, seen);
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
     * @param {number} k
     * @return {boolean}
     */
    findTarget(root, k) {
        const seen = new Set();

        const dfs = (node) => {
            if (!node) {
                return false;
            }
            if (seen.has(k - node.val)) {
                return true;
            }
            seen.add(node.val);
            return dfs(node.left) || dfs(node.right);
        };

        return dfs(root);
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
    public bool FindTarget(TreeNode root, int k) {
        return Dfs(root, k, new HashSet<int>());
    }

    private bool Dfs(TreeNode node, int k, HashSet<int> seen) {
        if (node == null) {
            return false;
        }
        if (seen.Contains(k - node.val)) {
            return true;
        }
        seen.Add(node.val);
        return Dfs(node.left, k, seen) || Dfs(node.right, k, seen);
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
func findTarget(root *TreeNode, k int) bool {
    seen := make(map[int]bool)

    var dfs func(node *TreeNode) bool
    dfs = func(node *TreeNode) bool {
        if node == nil {
            return false
        }
        if seen[k-node.Val] {
            return true
        }
        seen[node.Val] = true
        return dfs(node.Left) || dfs(node.Right)
    }

    return dfs(root)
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
    fun findTarget(root: TreeNode?, k: Int): Boolean {
        val seen = HashSet<Int>()

        fun dfs(node: TreeNode?): Boolean {
            if (node == null) {
                return false
            }
            if ((k - node.`val`) in seen) {
                return true
            }
            seen.add(node.`val`)
            return dfs(node.left) || dfs(node.right)
        }

        return dfs(root)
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
    func findTarget(_ root: TreeNode?, _ k: Int) -> Bool {
        var seen = Set<Int>()

        func dfs(_ node: TreeNode?) -> Bool {
            guard let node = node else { return false }
            if seen.contains(k - node.val) {
                return true
            }
            seen.insert(node.val)
            return dfs(node.left) || dfs(node.right)
        }

        return dfs(root)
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
    pub fn find_target(root: Option<Rc<RefCell<TreeNode>>>, k: i32) -> bool {
        let mut seen = HashSet::new();
        Self::dfs(&root, k, &mut seen)
    }

    fn dfs(node: &Option<Rc<RefCell<TreeNode>>>, k: i32, seen: &mut HashSet<i32>) -> bool {
        match node {
            None => false,
            Some(n) => {
                let n = n.borrow();
                if seen.contains(&(k - n.val)) {
                    return true;
                }
                seen.insert(n.val);
                Self::dfs(&n.left, k, seen) || Self::dfs(&n.right, k, seen)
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
     * @param {number} k
     * @return {boolean}
     */
    findTarget(root: TreeNode | null, k: number): boolean {
        const seen = new Set<number>();

        const dfs = (node: TreeNode | null): boolean => {
            if (!node) {
                return false;
            }
            if (seen.has(k - node.val)) {
                return true;
            }
            seen.add(node.val);
            return dfs(node.left) || dfs(node.right);
        };

        return dfs(root);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree.

---

## 2. Inorder Traversal and Two Pointers

### Intuition

An inorder traversal of a BST produces its values in increasing order. Finding two values in a sorted array that add up to `k` is the classic two-pointer problem: start at both ends, and if the sum is too small move the left pointer right, if it is too large move the right pointer left.

The pointers always sit on different indices, and the BST has distinct values, so they refer to different nodes.

### Algorithm

1. Run an inorder traversal and store the values in a list `vals`.
2. Set `l = 0` and `r = len(vals) - 1`.
3. While `l < r`:
    - Let `total = vals[l] + vals[r]`.
    - If `total == k`, return `true`.
    - If `total < k`, move `l` right; otherwise move `r` left.
4. Return `false`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def findTarget(self, root: Optional[TreeNode], k: int) -> bool:
        vals = []

        def inorder(node):
            if not node:
                return
            inorder(node.left)
            vals.append(node.val)
            inorder(node.right)

        inorder(root)

        l, r = 0, len(vals) - 1
        while l < r:
            total = vals[l] + vals[r]
            if total == k:
                return True
            if total < k:
                l += 1
            else:
                r -= 1
        return False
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
    public boolean findTarget(TreeNode root, int k) {
        List<Integer> vals = new ArrayList<>();
        inorder(root, vals);

        int l = 0, r = vals.size() - 1;
        while (l < r) {
            int total = vals.get(l) + vals.get(r);
            if (total == k) {
                return true;
            }
            if (total < k) {
                l++;
            } else {
                r--;
            }
        }
        return false;
    }

    private void inorder(TreeNode node, List<Integer> vals) {
        if (node == null) {
            return;
        }
        inorder(node.left, vals);
        vals.add(node.val);
        inorder(node.right, vals);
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
    bool findTarget(TreeNode* root, int k) {
        vector<int> vals;
        inorder(root, vals);

        int l = 0, r = (int)vals.size() - 1;
        while (l < r) {
            int total = vals[l] + vals[r];
            if (total == k) {
                return true;
            }
            if (total < k) {
                l++;
            } else {
                r--;
            }
        }
        return false;
    }

private:
    void inorder(TreeNode* node, vector<int>& vals) {
        if (!node) {
            return;
        }
        inorder(node->left, vals);
        vals.push_back(node->val);
        inorder(node->right, vals);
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
     * @param {number} k
     * @return {boolean}
     */
    findTarget(root, k) {
        const vals = [];

        const inorder = (node) => {
            if (!node) {
                return;
            }
            inorder(node.left);
            vals.push(node.val);
            inorder(node.right);
        };

        inorder(root);

        let l = 0;
        let r = vals.length - 1;
        while (l < r) {
            const total = vals[l] + vals[r];
            if (total === k) {
                return true;
            }
            if (total < k) {
                l++;
            } else {
                r--;
            }
        }
        return false;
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
    public bool FindTarget(TreeNode root, int k) {
        List<int> vals = new List<int>();
        Inorder(root, vals);

        int l = 0, r = vals.Count - 1;
        while (l < r) {
            int total = vals[l] + vals[r];
            if (total == k) {
                return true;
            }
            if (total < k) {
                l++;
            } else {
                r--;
            }
        }
        return false;
    }

    private void Inorder(TreeNode node, List<int> vals) {
        if (node == null) {
            return;
        }
        Inorder(node.left, vals);
        vals.Add(node.val);
        Inorder(node.right, vals);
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
func findTarget(root *TreeNode, k int) bool {
    vals := []int{}

    var inorder func(node *TreeNode)
    inorder = func(node *TreeNode) {
        if node == nil {
            return
        }
        inorder(node.Left)
        vals = append(vals, node.Val)
        inorder(node.Right)
    }

    inorder(root)

    l, r := 0, len(vals)-1
    for l < r {
        total := vals[l] + vals[r]
        if total == k {
            return true
        }
        if total < k {
            l++
        } else {
            r--
        }
    }
    return false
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
    fun findTarget(root: TreeNode?, k: Int): Boolean {
        val vals = ArrayList<Int>()

        fun inorder(node: TreeNode?) {
            if (node == null) {
                return
            }
            inorder(node.left)
            vals.add(node.`val`)
            inorder(node.right)
        }

        inorder(root)

        var l = 0
        var r = vals.size - 1
        while (l < r) {
            val total = vals[l] + vals[r]
            if (total == k) {
                return true
            }
            if (total < k) {
                l++
            } else {
                r--
            }
        }
        return false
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
    func findTarget(_ root: TreeNode?, _ k: Int) -> Bool {
        var vals = [Int]()

        func inorder(_ node: TreeNode?) {
            guard let node = node else { return }
            inorder(node.left)
            vals.append(node.val)
            inorder(node.right)
        }

        inorder(root)

        var l = 0
        var r = vals.count - 1
        while l < r {
            let total = vals[l] + vals[r]
            if total == k {
                return true
            }
            if total < k {
                l += 1
            } else {
                r -= 1
            }
        }
        return false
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
    pub fn find_target(root: Option<Rc<RefCell<TreeNode>>>, k: i32) -> bool {
        let mut vals = Vec::new();
        Self::inorder(&root, &mut vals);

        if vals.len() < 2 {
            return false;
        }
        let mut l = 0;
        let mut r = vals.len() - 1;
        while l < r {
            let total = vals[l] + vals[r];
            if total == k {
                return true;
            }
            if total < k {
                l += 1;
            } else {
                r -= 1;
            }
        }
        false
    }

    fn inorder(node: &Option<Rc<RefCell<TreeNode>>>, vals: &mut Vec<i32>) {
        if let Some(n) = node {
            let n = n.borrow();
            Self::inorder(&n.left, vals);
            vals.push(n.val);
            Self::inorder(&n.right, vals);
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
     * @param {number} k
     * @return {boolean}
     */
    findTarget(root: TreeNode | null, k: number): boolean {
        const vals: number[] = [];

        const inorder = (node: TreeNode | null): void => {
            if (!node) {
                return;
            }
            inorder(node.left);
            vals.push(node.val);
            inorder(node.right);
        };

        inorder(root);

        let l = 0;
        let r = vals.length - 1;
        while (l < r) {
            const total = vals[l] + vals[r];
            if (total === k) {
                return true;
            }
            if (total < k) {
                l++;
            } else {
                r--;
            }
        }
        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree.

---

## 3. Search the BST for Each Complement

### Intuition

We can avoid extra storage by using the tree itself as the lookup structure. For every node with value `v`, search the BST for the value `k - v`. A BST search follows one path, so it takes $O(h)$ time and needs no memory beyond a few pointers.

The search may land on the very same node (when `v` is exactly half of `k`). That node cannot be used twice, so we only accept a match whose node is different from the current one.

### Algorithm

1. Define `search(target)` that walks from `root`, going left when `target < cur.val` and right otherwise, and returns the node with value `target` or `null`.
2. Define `dfs(node)`:
    - If `node` is `null`, return `false`.
    - Let `other = search(k - node.val)`.
    - If `other` exists and is not `node`, return `true`.
    - Return `dfs(node.left) or dfs(node.right)`.
3. Return `dfs(root)`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def findTarget(self, root: Optional[TreeNode], k: int) -> bool:
        def search(target):
            cur = root
            while cur:
                if cur.val == target:
                    return cur
                cur = cur.left if target < cur.val else cur.right
            return None

        def dfs(node):
            if not node:
                return False
            other = search(k - node.val)
            if other and other is not node:
                return True
            return dfs(node.left) or dfs(node.right)

        return dfs(root)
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
    public boolean findTarget(TreeNode root, int k) {
        return dfs(root, root, k);
    }

    private boolean dfs(TreeNode root, TreeNode node, int k) {
        if (node == null) {
            return false;
        }
        TreeNode other = search(root, k - node.val);
        if (other != null && other != node) {
            return true;
        }
        return dfs(root, node.left, k) || dfs(root, node.right, k);
    }

    private TreeNode search(TreeNode root, int target) {
        TreeNode cur = root;
        while (cur != null) {
            if (cur.val == target) {
                return cur;
            }
            cur = target < cur.val ? cur.left : cur.right;
        }
        return null;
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
    bool findTarget(TreeNode* root, int k) {
        return dfs(root, root, k);
    }

private:
    bool dfs(TreeNode* root, TreeNode* node, int k) {
        if (!node) {
            return false;
        }
        TreeNode* other = search(root, k - node->val);
        if (other && other != node) {
            return true;
        }
        return dfs(root, node->left, k) || dfs(root, node->right, k);
    }

    TreeNode* search(TreeNode* root, int target) {
        TreeNode* cur = root;
        while (cur) {
            if (cur->val == target) {
                return cur;
            }
            cur = target < cur->val ? cur->left : cur->right;
        }
        return nullptr;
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
     * @param {number} k
     * @return {boolean}
     */
    findTarget(root, k) {
        const search = (target) => {
            let cur = root;
            while (cur) {
                if (cur.val === target) {
                    return cur;
                }
                cur = target < cur.val ? cur.left : cur.right;
            }
            return null;
        };

        const dfs = (node) => {
            if (!node) {
                return false;
            }
            const other = search(k - node.val);
            if (other && other !== node) {
                return true;
            }
            return dfs(node.left) || dfs(node.right);
        };

        return dfs(root);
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
    public bool FindTarget(TreeNode root, int k) {
        return Dfs(root, root, k);
    }

    private bool Dfs(TreeNode root, TreeNode node, int k) {
        if (node == null) {
            return false;
        }
        TreeNode other = Search(root, k - node.val);
        if (other != null && other != node) {
            return true;
        }
        return Dfs(root, node.left, k) || Dfs(root, node.right, k);
    }

    private TreeNode Search(TreeNode root, int target) {
        TreeNode cur = root;
        while (cur != null) {
            if (cur.val == target) {
                return cur;
            }
            cur = target < cur.val ? cur.left : cur.right;
        }
        return null;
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
func findTarget(root *TreeNode, k int) bool {
    search := func(target int) *TreeNode {
        cur := root
        for cur != nil {
            if cur.Val == target {
                return cur
            }
            if target < cur.Val {
                cur = cur.Left
            } else {
                cur = cur.Right
            }
        }
        return nil
    }

    var dfs func(node *TreeNode) bool
    dfs = func(node *TreeNode) bool {
        if node == nil {
            return false
        }
        other := search(k - node.Val)
        if other != nil && other != node {
            return true
        }
        return dfs(node.Left) || dfs(node.Right)
    }

    return dfs(root)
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
    fun findTarget(root: TreeNode?, k: Int): Boolean {
        fun search(target: Int): TreeNode? {
            var cur = root
            while (cur != null) {
                if (cur.`val` == target) {
                    return cur
                }
                cur = if (target < cur.`val`) cur.left else cur.right
            }
            return null
        }

        fun dfs(node: TreeNode?): Boolean {
            if (node == null) {
                return false
            }
            val other = search(k - node.`val`)
            if (other != null && other !== node) {
                return true
            }
            return dfs(node.left) || dfs(node.right)
        }

        return dfs(root)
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
    func findTarget(_ root: TreeNode?, _ k: Int) -> Bool {
        func search(_ target: Int) -> TreeNode? {
            var cur = root
            while let node = cur {
                if node.val == target {
                    return node
                }
                cur = target < node.val ? node.left : node.right
            }
            return nil
        }

        func dfs(_ node: TreeNode?) -> Bool {
            guard let node = node else { return false }
            if let other = search(k - node.val), other !== node {
                return true
            }
            return dfs(node.left) || dfs(node.right)
        }

        return dfs(root)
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
    pub fn find_target(root: Option<Rc<RefCell<TreeNode>>>, k: i32) -> bool {
        Self::dfs(&root, &root, k)
    }

    fn dfs(
        root: &Option<Rc<RefCell<TreeNode>>>,
        node: &Option<Rc<RefCell<TreeNode>>>,
        k: i32,
    ) -> bool {
        match node {
            None => false,
            Some(n) => {
                if let Some(other) = Self::search(root, k - n.borrow().val) {
                    if !Rc::ptr_eq(&other, n) {
                        return true;
                    }
                }
                let n = n.borrow();
                Self::dfs(root, &n.left, k) || Self::dfs(root, &n.right, k)
            }
        }
    }

    fn search(
        root: &Option<Rc<RefCell<TreeNode>>>,
        target: i32,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let mut cur = root.clone();
        while let Some(node) = cur {
            let val = node.borrow().val;
            if val == target {
                return Some(node);
            }
            cur = if target < val {
                node.borrow().left.clone()
            } else {
                node.borrow().right.clone()
            };
        }
        None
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
     * @param {number} k
     * @return {boolean}
     */
    findTarget(root: TreeNode | null, k: number): boolean {
        const search = (target: number): TreeNode | null => {
            let cur = root;
            while (cur) {
                if (cur.val === target) {
                    return cur;
                }
                cur = target < cur.val ? cur.left : cur.right;
            }
            return null;
        };

        const dfs = (node: TreeNode | null): boolean => {
            if (!node) {
                return false;
            }
            const other = search(k - node.val);
            if (other && other !== node) {
                return true;
            }
            return dfs(node.left) || dfs(node.right);
        };

        return dfs(root);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot h)$
- Space complexity: $O(h)$

> Where $n$ is the number of nodes and $h$ is the height of the tree. The space is the recursion stack; $h$ is $O(\log n)$ for a balanced tree and $O(n)$ for a skewed one.

---

## Common Pitfalls

### Assuming the Tree Is Balanced

A BST can be a chain of 10,000 nodes. All three Python approaches use a recursive traversal, even though the complement search in approach 3 is iterative. The NeetCode driver calls `sys.setrecursionlimit(20000)` to handle this depth. If you run the code locally, import `sys` and make the same call before traversing the tree, or use an explicit stack.

### Pairing a Node With Itself

If `k` is twice a node's value, a lookup for `k - val` finds that very node. The two nodes must be different, so either check before inserting into the set, or confirm the found node is not the current one. The third example, `[1,0,3]` with `k = 6`, has to return `false`.

### Using Only a Comparison With the Root

Because the tree is a BST, it is tempting to compare `k` with the root and descend into one side. The two values of a valid pair can be in different subtrees, so the whole tree has to be examined.

### Ignoring Negative Values

Values and `k` can be negative, so a pair may include a negative number and `k - val` can be larger than `k`. Do not prune branches just because a value exceeds `k`.
