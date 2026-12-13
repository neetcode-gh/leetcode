## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Trees** - Understanding node structure with left and right children
- **Preorder Traversal (DFS)** - Visiting a node before its left and right subtrees
- **Stacks** - Maintaining an ancestor path to attach nodes at their proper depth
- **String Parsing** - Reading multi-digit integers and delimiters in a single pass

---

## 1. Depth First Search

### Intuition

Preorder traversal visits a node, then its entire left subtree at `depth + 1`, and then its entire right subtree at `depth + 1`. As we scan `traversal` from left to right, we can track the current index `i` and the already-counted depth `nextDepth` of the upcoming node. A recursive call `dfs(depth)` only consumes the next node if `nextDepth == depth`; otherwise, it returns `null` immediately without rescanning any dashes. Because a single child is always guaranteed to be the left child, building `node.left` before `node.right` naturally places every node in its exact position.

### Algorithm

1. Initialize pointer `i = 0` and `nextDepth = 0` (the root always starts at depth `0`).
2. Define a recursive function `dfs(depth)`:
   - If `i >= len(traversal)` or `nextDepth != depth`, return `null`.
   - Parse all consecutive digit characters starting at `i` to form `val`, advancing `i`.
   - Count all consecutive `'-'` characters starting at `i`, advancing `i` and storing the count in `nextDepth`.
   - Create `node = TreeNode(val)`.
   - Set `node.left = dfs(depth + 1)` and `node.right = dfs(depth + 1)`.
   - Return `node`.
3. Return `dfs(0)`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right

class Solution:
    def recoverFromPreorder(self, traversal: str) -> Optional[TreeNode]:
        n = len(traversal)
        i = 0
        next_depth = 0

        def dfs(depth: int) -> Optional[TreeNode]:
            nonlocal i, next_depth
            if i >= n or next_depth != depth:
                return None

            val = 0
            while i < n and traversal[i] != "-":
                val = val * 10 + (ord(traversal[i]) - ord("0"))
                i += 1

            dashes = 0
            while i < n and traversal[i] == "-":
                dashes += 1
                i += 1
            next_depth = dashes

            node = TreeNode(val)
            node.left = dfs(depth + 1)
            node.right = dfs(depth + 1)
            return node

        return dfs(0)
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
    public TreeNode recoverFromPreorder(String traversal) {
        int[] state = {0, 0}; // state[0] = index, state[1] = nextDepth
        return dfs(traversal, 0, state);
    }

    private TreeNode dfs(String traversal, int depth, int[] state) {
        int n = traversal.length();
        if (state[0] >= n || state[1] != depth) {
            return null;
        }

        int val = 0;
        while (state[0] < n && traversal.charAt(state[0]) != '-') {
            val = val * 10 + (traversal.charAt(state[0]++) - '0');
        }

        int dashes = 0;
        while (state[0] < n && traversal.charAt(state[0]) == '-') {
            dashes++;
            state[0]++;
        }
        state[1] = dashes;

        TreeNode node = new TreeNode(val);
        node.left = dfs(traversal, depth + 1, state);
        node.right = dfs(traversal, depth + 1, state);
        return node;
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
    TreeNode* recoverFromPreorder(string traversal) {
        int i = 0, nextDepth = 0;
        return dfs(traversal, 0, i, nextDepth);
    }

private:
    TreeNode* dfs(const string& traversal, int depth, int& i, int& nextDepth) {
        int n = traversal.size();
        if (i >= n || nextDepth != depth) {
            return nullptr;
        }

        int val = 0;
        while (i < n && traversal[i] != '-') {
            val = val * 10 + (traversal[i++] - '0');
        }

        int dashes = 0;
        while (i < n && traversal[i] == '-') {
            dashes++;
            i++;
        }
        nextDepth = dashes;

        TreeNode* node = new TreeNode(val);
        node->left = dfs(traversal, depth + 1, i, nextDepth);
        node->right = dfs(traversal, depth + 1, i, nextDepth);
        return node;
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
     * @param {string} traversal
     * @return {TreeNode}
     */
    recoverFromPreorder(traversal) {
        const n = traversal.length;
        let i = 0;
        let nextDepth = 0;

        const dfs = (depth) => {
            if (i >= n || nextDepth !== depth) {
                return null;
            }

            let val = 0;
            while (i < n && traversal[i] !== '-') {
                val = val * 10 + (traversal.charCodeAt(i++) - 48);
            }

            let dashes = 0;
            while (i < n && traversal[i] === '-') {
                dashes++;
                i++;
            }
            nextDepth = dashes;

            const node = new TreeNode(val);
            node.left = dfs(depth + 1);
            node.right = dfs(depth + 1);
            return node;
        };

        return dfs(0);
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
    public TreeNode RecoverFromPreorder(string traversal) {
        int n = traversal.Length;
        int i = 0, nextDepth = 0;

        TreeNode Dfs(int depth) {
            if (i >= n || nextDepth != depth) {
                return null;
            }

            int val = 0;
            while (i < n && traversal[i] != '-') {
                val = val * 10 + (traversal[i++] - '0');
            }

            int dashes = 0;
            while (i < n && traversal[i] == '-') {
                dashes++;
                i++;
            }
            nextDepth = dashes;

            TreeNode node = new TreeNode(val);
            node.left = Dfs(depth + 1);
            node.right = Dfs(depth + 1);
            return node;
        }

        return Dfs(0);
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

func recoverFromPreorder(traversal string) *TreeNode {
    n := len(traversal)
    i, nextDepth := 0, 0

    var dfs func(depth int) *TreeNode
    dfs = func(depth int) *TreeNode {
        if i >= n || nextDepth != depth {
            return nil
        }

        val := 0
        for i < n && traversal[i] != '-' {
            val = val*10 + int(traversal[i]-'0')
            i++
        }

        dashes := 0
        for i < n && traversal[i] == '-' {
            dashes++
            i++
        }
        nextDepth = dashes

        node := &TreeNode{Val: val}
        node.Left = dfs(depth + 1)
        node.Right = dfs(depth + 1)
        return node
    }

    return dfs(0)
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
    fun recoverFromPreorder(traversal: String): TreeNode? {
        val n = traversal.length
        var i = 0
        var nextDepth = 0

        fun dfs(depth: Int): TreeNode? {
            if (i >= n || nextDepth != depth) {
                return null
            }

            var value = 0
            while (i < n && traversal[i] != '-') {
                value = value * 10 + (traversal[i++] - '0')
            }

            var dashes = 0
            while (i < n && traversal[i] == '-') {
                dashes++
                i++
            }
            nextDepth = dashes

            val node = TreeNode(value)
            node.left = dfs(depth + 1)
            node.right = dfs(depth + 1)
            return node
        }

        return dfs(0)
    }
}
```

```swift
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     public var val: Int
 *     public var left: TreeNode?
 *     public var right: TreeNode?
 *     public init(_ val: Int) {
 *         self.val = val
 *         self.left = nil
 *         self.right = nil
 *     }
 * }
 */

class Solution {
    func recoverFromPreorder(_ traversal: String) -> TreeNode? {
        let bytes = Array(traversal.utf8)
        let n = bytes.count
        var i = 0
        var nextDepth = 0

        func dfs(_ depth: Int) -> TreeNode? {
            if i >= n || nextDepth != depth {
                return nil
            }

            var val = 0
            while i < n && bytes[i] != 45 {
                val = val * 10 + Int(bytes[i] - 48)
                i += 1
            }

            var dashes = 0
            while i < n && bytes[i] == 45 {
                dashes += 1
                i += 1
            }
            nextDepth = dashes

            let node = TreeNode(val)
            node.left = dfs(depth + 1)
            node.right = dfs(depth + 1)
            return node
        }

        return dfs(0)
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
    pub fn recover_from_preorder(traversal: String) -> Option<Rc<RefCell<TreeNode>>> {
        let bytes = traversal.as_bytes();
        let mut i = 0;
        let mut next_depth = 0;
        Self::dfs(bytes, &mut i, &mut next_depth, 0)
    }

    fn dfs(
        bytes: &[u8],
        i: &mut usize,
        next_depth: &mut usize,
        depth: usize,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        if *i >= bytes.len() || *next_depth != depth {
            return None;
        }

        let mut val = 0;
        while *i < bytes.len() && bytes[*i] != b'-' {
            val = val * 10 + (bytes[*i] - b'0') as i32;
            *i += 1;
        }

        let mut dashes = 0;
        while *i < bytes.len() && bytes[*i] == b'-' {
            dashes += 1;
            *i += 1;
        }
        *next_depth = dashes;

        let mut node = TreeNode::new(val);
        node.left = Self::dfs(bytes, i, next_depth, depth + 1);
        node.right = Self::dfs(bytes, i, next_depth, depth + 1);
        Some(Rc::new(RefCell::new(node)))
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
 *     constructor(val?: number, left?: TreeNode | null, right?: TreeNode | null) {
 *         this.val = val === undefined ? 0 : val;
 *         this.left = left === undefined ? null : left;
 *         this.right = right === undefined ? null : right;
 *     }
 * }
 */

class Solution {
    /**
     * @param {string} traversal
     * @return {TreeNode | null}
     */
    recoverFromPreorder(traversal: string): TreeNode | null {
        const n = traversal.length;
        let i = 0;
        let nextDepth = 0;

        const dfs = (depth: number): TreeNode | null => {
            if (i >= n || nextDepth !== depth) {
                return null;
            }

            let val = 0;
            while (i < n && traversal[i] !== '-') {
                val = val * 10 + (traversal.charCodeAt(i++) - 48);
            }

            let dashes = 0;
            while (i < n && traversal[i] === '-') {
                dashes++;
                i++;
            }
            nextDepth = dashes;

            const node = new TreeNode(val);
            node.left = dfs(depth + 1);
            node.right = dfs(depth + 1);
            return node;
        };

        return dfs(0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(S)$
- Space complexity: $O(h)$

> Where $S$ is the length of the `traversal` string and $h$ is the height of the reconstructed tree ($h \le n$, where $n$ is the number of nodes). Each character in `traversal` is processed once, and the recursion stack holds at most $h + 1$ active frames.

---

## 2. Iterative Stack

### Intuition

We can eliminate recursion by maintaining an explicit stack representing the active path from the root to the most recently added node. Because each element at index `d` in the stack sits at depth `d`, the stack size tells us the depth of the next child of `stack.top()`. When we parse a new node at `depth`, popping from the stack until its size equals `depth` exposes the node's exact parent at the top of the stack.

### Algorithm

1. Initialize an empty `stack` and index `i = 0`.
2. While `i < len(traversal)`:
   - Count consecutive `'-'` characters to determine `depth`.
   - Parse consecutive digits to compute `val`, and create `node = TreeNode(val)`.
   - Pop from `stack` while `stack.size > depth` so the top of `stack` is the parent at `depth - 1`.
   - If `stack` is not empty, attach `node` as `parent.left` if `parent.left` is `null`; otherwise attach it as `parent.right`.
   - Push `node` onto `stack`.
3. Return `stack[0]`, which always remains the root of the tree.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right

class Solution:
    def recoverFromPreorder(self, traversal: str) -> Optional[TreeNode]:
        stack = []
        n = len(traversal)
        i = 0

        while i < n:
            depth = 0
            while i < n and traversal[i] == "-":
                depth += 1
                i += 1

            val = 0
            while i < n and traversal[i] != "-":
                val = val * 10 + (ord(traversal[i]) - ord("0"))
                i += 1

            node = TreeNode(val)
            while len(stack) > depth:
                stack.pop()

            if stack:
                if stack[-1].left is None:
                    stack[-1].left = node
                else:
                    stack[-1].right = node

            stack.append(node)

        return stack[0]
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
    public TreeNode recoverFromPreorder(String traversal) {
        List<TreeNode> stack = new ArrayList<>();
        int n = traversal.length();
        int i = 0;

        while (i < n) {
            int depth = 0;
            while (i < n && traversal.charAt(i) == '-') {
                depth++;
                i++;
            }

            int val = 0;
            while (i < n && traversal.charAt(i) != '-') {
                val = val * 10 + (traversal.charAt(i++) - '0');
            }

            TreeNode node = new TreeNode(val);
            while (stack.size() > depth) {
                stack.remove(stack.size() - 1);
            }

            if (!stack.isEmpty()) {
                TreeNode parent = stack.get(stack.size() - 1);
                if (parent.left == null) {
                    parent.left = node;
                } else {
                    parent.right = node;
                }
            }

            stack.add(node);
        }

        return stack.get(0);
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
    TreeNode* recoverFromPreorder(string traversal) {
        vector<TreeNode*> stack;
        int n = traversal.size();
        int i = 0;

        while (i < n) {
            int depth = 0;
            while (i < n && traversal[i] == '-') {
                depth++;
                i++;
            }

            int val = 0;
            while (i < n && traversal[i] != '-') {
                val = val * 10 + (traversal[i++] - '0');
            }

            TreeNode* node = new TreeNode(val);
            while (stack.size() > depth) {
                stack.pop_back();
            }

            if (!stack.empty()) {
                if (!stack.back()->left) {
                    stack.back()->left = node;
                } else {
                    stack.back()->right = node;
                }
            }

            stack.push_back(node);
        }

        return stack[0];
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
     * @param {string} traversal
     * @return {TreeNode}
     */
    recoverFromPreorder(traversal) {
        const stack = [];
        const n = traversal.length;
        let i = 0;

        while (i < n) {
            let depth = 0;
            while (i < n && traversal[i] === '-') {
                depth++;
                i++;
            }

            let val = 0;
            while (i < n && traversal[i] !== '-') {
                val = val * 10 + (traversal.charCodeAt(i++) - 48);
            }

            const node = new TreeNode(val);
            while (stack.length > depth) {
                stack.pop();
            }

            if (stack.length > 0) {
                const parent = stack[stack.length - 1];
                if (parent.left === null) {
                    parent.left = node;
                } else {
                    parent.right = node;
                }
            }

            stack.push(node);
        }

        return stack[0];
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
    public TreeNode RecoverFromPreorder(string traversal) {
        var stack = new List<TreeNode>();
        int n = traversal.Length;
        int i = 0;

        while (i < n) {
            int depth = 0;
            while (i < n && traversal[i] == '-') {
                depth++;
                i++;
            }

            int val = 0;
            while (i < n && traversal[i] != '-') {
                val = val * 10 + (traversal[i++] - '0');
            }

            var node = new TreeNode(val);
            while (stack.Count > depth) {
                stack.RemoveAt(stack.Count - 1);
            }

            if (stack.Count > 0) {
                var parent = stack[stack.Count - 1];
                if (parent.left == null) {
                    parent.left = node;
                } else {
                    parent.right = node;
                }
            }

            stack.Add(node);
        }

        return stack[0];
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

func recoverFromPreorder(traversal string) *TreeNode {
    stack := []*TreeNode{}
    n := len(traversal)
    i := 0

    for i < n {
        depth := 0
        for i < n && traversal[i] == '-' {
            depth++
            i++
        }

        val := 0
        for i < n && traversal[i] != '-' {
            val = val*10 + int(traversal[i]-'0')
            i++
        }

        node := &TreeNode{Val: val}
        stack = stack[:depth]

        if len(stack) > 0 {
            parent := stack[len(stack)-1]
            if parent.Left == nil {
                parent.Left = node
            } else {
                parent.Right = node
            }
        }

        stack = append(stack, node)
    }

    return stack[0]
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
    fun recoverFromPreorder(traversal: String): TreeNode? {
        val stack = mutableListOf<TreeNode>()
        val n = traversal.length
        var i = 0

        while (i < n) {
            var depth = 0
            while (i < n && traversal[i] == '-') {
                depth++
                i++
            }

            var value = 0
            while (i < n && traversal[i] != '-') {
                value = value * 10 + (traversal[i++] - '0')
            }

            val node = TreeNode(value)
            while (stack.size > depth) {
                stack.removeAt(stack.lastIndex)
            }

            if (stack.isNotEmpty()) {
                val parent = stack.last()
                if (parent.left == null) {
                    parent.left = node
                } else {
                    parent.right = node
                }
            }

            stack.add(node)
        }

        return stack[0]
    }
}
```

```swift
/**
 * Definition for a binary tree node.
 * public class TreeNode {
 *     public var val: Int
 *     public var left: TreeNode?
 *     public var right: TreeNode?
 *     public init(_ val: Int) {
 *         self.val = val
 *         self.left = nil
 *         self.right = nil
 *     }
 * }
 */

class Solution {
    func recoverFromPreorder(_ traversal: String) -> TreeNode? {
        let bytes = Array(traversal.utf8)
        let n = bytes.count
        var stack = [TreeNode]()
        var i = 0

        while i < n {
            var depth = 0
            while i < n && bytes[i] == 45 {
                depth += 1
                i += 1
            }

            var val = 0
            while i < n && bytes[i] != 45 {
                val = val * 10 + Int(bytes[i] - 48)
                i += 1
            }

            let node = TreeNode(val)
            while stack.count > depth {
                stack.removeLast()
            }

            if let parent = stack.last {
                if parent.left == nil {
                    parent.left = node
                } else {
                    parent.right = node
                }
            }

            stack.append(node)
        }

        return stack[0]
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
    pub fn recover_from_preorder(traversal: String) -> Option<Rc<RefCell<TreeNode>>> {
        let bytes = traversal.as_bytes();
        let n = bytes.len();
        let mut stack: Vec<Rc<RefCell<TreeNode>>> = Vec::new();
        let mut i = 0;

        while i < n {
            let mut depth = 0;
            while i < n && bytes[i] == b'-' {
                depth += 1;
                i += 1;
            }

            let mut val = 0;
            while i < n && bytes[i] != b'-' {
                val = val * 10 + (bytes[i] - b'0') as i32;
                i += 1;
            }

            let node = Rc::new(RefCell::new(TreeNode::new(val)));
            stack.truncate(depth);

            if let Some(parent) = stack.last() {
                let mut parent_ref = parent.borrow_mut();
                if parent_ref.left.is_none() {
                    parent_ref.left = Some(node.clone());
                } else {
                    parent_ref.right = Some(node.clone());
                }
            }

            stack.push(node);
        }

        Some(stack[0].clone())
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
 *     constructor(val?: number, left?: TreeNode | null, right?: TreeNode | null) {
 *         this.val = val === undefined ? 0 : val;
 *         this.left = left === undefined ? null : left;
 *         this.right = right === undefined ? null : right;
 *     }
 * }
 */

class Solution {
    /**
     * @param {string} traversal
     * @return {TreeNode | null}
     */
    recoverFromPreorder(traversal: string): TreeNode | null {
        const stack: TreeNode[] = [];
        const n = traversal.length;
        let i = 0;

        while (i < n) {
            let depth = 0;
            while (i < n && traversal[i] === '-') {
                depth++;
                i++;
            }

            let val = 0;
            while (i < n && traversal[i] !== '-') {
                val = val * 10 + (traversal.charCodeAt(i++) - 48);
            }

            const node = new TreeNode(val);
            while (stack.length > depth) {
                stack.pop();
            }

            if (stack.length > 0) {
                const parent = stack[stack.length - 1];
                if (parent.left === null) {
                    parent.left = node;
                } else {
                    parent.right = node;
                }
            }

            stack.push(node);
        }

        return stack[0];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(S)$
- Space complexity: $O(h)$

> Where $S$ is the length of the `traversal` string and $h$ is the height of the reconstructed tree ($h \le n$, where $n$ is the number of nodes). Each node is pushed onto and popped from the stack at most once.

---

## Common Pitfalls

### Parsing Only Single-Digit Values

Node values can be up to $10^9$, so a value may span up to 10 characters. Always accumulate all consecutive non-dash digits using `val = val * 10 + digit` rather than reading a single character.

### Recounting Dashes Repeatedly in Recursion

In a recursive solution, rescanning the dashes before checking whether `dashes == depth` can re-read the same dash sequence at every ancestor while backtracking out of a deep branch. Parsing `nextDepth` once right after each node value keeps the recursive traversal strictly $O(S)$.

### Popping the Root From the Stack

When trimming the stack before attaching a node at `depth`, pop only while `stack.size > depth` (strictly greater). Because every non-root node has `depth >= 1`, the root remains safely at `stack[0]` throughout the traversal.
