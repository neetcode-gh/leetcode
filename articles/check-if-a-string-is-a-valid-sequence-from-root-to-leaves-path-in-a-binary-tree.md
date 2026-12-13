## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Tree Traversal** - Navigating root-to-leaf paths using iterative DFS and level-order BFS
- **Leaf Node Identification** - Checking that a node has neither a left nor a right child
- **Prefix Pruning** - Stopping traversal along any branch as soon as a node value mismatches `arr[i]`

---

## 1. Iterative Depth-First Search (Stack)

### Intuition

A valid path must start at `root`, match `arr[i]` at depth `i` for every index $0 \le i < m$, and end at a **leaf** (a node with no children) when `i == m - 1`. We can explore candidate paths from the root using DFS, pairing each node with its current index `i` in `arr`.

Whenever a node's value does not match `arr[i]`, that entire subtree can be pruned immediately. Using an explicit stack instead of recursion prevents call-stack overflow on deep skewed trees (since `arr` can have length up to $5000$).

### Algorithm

1. If `root` is `null`, return `false`.
2. Initialize an explicit stack with `(root, 0)`.
3. While the stack is not empty, pop `(node, i)`:
   - If `node.val != arr[i]`, skip this branch.
   - If `i == arr.length - 1`:
     - If `node.left` is `null` and `node.right` is `null`, return `true`.
     - Otherwise, skip (a prefix ending at an internal node is not a root-to-leaf path).
   - Push `(node.right, i + 1)` and `(node.left, i + 1)` for any non-null children.
4. If the stack empties without finding a valid leaf, return `false`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def isValidSequence(self, root: Optional[TreeNode], arr: List[int]) -> bool:
        if not root:
            return False

        stack = [(root, 0)]
        last = len(arr) - 1

        while stack:
            node, i = stack.pop()
            if node.val != arr[i]:
                continue
            if i == last:
                if node.left is None and node.right is None:
                    return True
                continue
            if node.right:
                stack.append((node.right, i + 1))
            if node.left:
                stack.append((node.left, i + 1))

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
class Solution {
    public boolean isValidSequence(TreeNode root, int[] arr) {
        if (root == null) {
            return false;
        }

        Deque<TreeNode> nodes = new ArrayDeque<>();
        Deque<Integer> indices = new ArrayDeque<>();
        nodes.push(root);
        indices.push(0);
        int last = arr.length - 1;

        while (!nodes.isEmpty()) {
            TreeNode node = nodes.pop();
            int i = indices.pop();

            if (node.val != arr[i]) {
                continue;
            }
            if (i == last) {
                if (node.left == null && node.right == null) {
                    return true;
                }
                continue;
            }
            if (node.right != null) {
                nodes.push(node.right);
                indices.push(i + 1);
            }
            if (node.left != null) {
                nodes.push(node.left);
                indices.push(i + 1);
            }
        }

        return false;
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
    bool isValidSequence(TreeNode* root, vector<int>& arr) {
        if (!root) {
            return false;
        }

        vector<pair<TreeNode*, int>> stack{{root, 0}};
        int last = (int)arr.size() - 1;

        while (!stack.empty()) {
            auto [node, i] = stack.back();
            stack.pop_back();

            if (node->val != arr[i]) {
                continue;
            }
            if (i == last) {
                if (!node->left && !node->right) {
                    return true;
                }
                continue;
            }
            if (node->right) {
                stack.push_back({node->right, i + 1});
            }
            if (node->left) {
                stack.push_back({node->left, i + 1});
            }
        }

        return false;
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
     * @param {number[]} arr
     * @return {boolean}
     */
    isValidSequence(root, arr) {
        if (!root) {
            return false;
        }

        const stack = [[root, 0]];
        const last = arr.length - 1;

        while (stack.length > 0) {
            const [node, i] = stack.pop();
            if (node.val !== arr[i]) {
                continue;
            }
            if (i === last) {
                if (node.left === null && node.right === null) {
                    return true;
                }
                continue;
            }
            if (node.right !== null) {
                stack.push([node.right, i + 1]);
            }
            if (node.left !== null) {
                stack.push([node.left, i + 1]);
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
 *     public TreeNode(int val = 0, TreeNode left = null, TreeNode right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
public class Solution {
    public bool IsValidSequence(TreeNode root, int[] arr) {
        if (root == null) {
            return false;
        }

        var stack = new Stack<(TreeNode node, int idx)>();
        stack.Push((root, 0));
        int last = arr.Length - 1;

        while (stack.Count > 0) {
            var (node, i) = stack.Pop();
            if (node.val != arr[i]) {
                continue;
            }
            if (i == last) {
                if (node.left == null && node.right == null) {
                    return true;
                }
                continue;
            }
            if (node.right != null) {
                stack.Push((node.right, i + 1));
            }
            if (node.left != null) {
                stack.Push((node.left, i + 1));
            }
        }

        return false;
    }
}
```

```go
/**
 * Definition for a binary tree node.
 * type TreeNode struct {
 *     Val   int
 *     Left  *TreeNode
 *     Right *TreeNode
 * }
 */
func isValidSequence(root *TreeNode, arr []int) bool {
    if root == nil {
        return false
    }

    type entry struct {
        node *TreeNode
        idx  int
    }

    stack := []entry{{root, 0}}
    last := len(arr) - 1

    for len(stack) > 0 {
        top := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        node, i := top.node, top.idx

        if node.Val != arr[i] {
            continue
        }
        if i == last {
            if node.Left == nil && node.Right == nil {
                return true
            }
            continue
        }
        if node.Right != nil {
            stack = append(stack, entry{node.Right, i + 1})
        }
        if node.Left != nil {
            stack = append(stack, entry{node.Left, i + 1})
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
    fun isValidSequence(root: TreeNode?, arr: IntArray): Boolean {
        if (root == null) {
            return false
        }

        val stack = ArrayDeque<Pair<TreeNode, Int>>()
        stack.addLast(Pair(root, 0))
        val last = arr.size - 1

        while (stack.isNotEmpty()) {
            val (node, i) = stack.removeLast()
            if (node.`val` != arr[i]) {
                continue
            }
            if (i == last) {
                if (node.left == null && node.right == null) {
                    return true
                }
                continue
            }
            node.right?.let { stack.addLast(Pair(it, i + 1)) }
            node.left?.let { stack.addLast(Pair(it, i + 1)) }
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
    func isValidSequence(_ root: TreeNode?, _ arr: [Int]) -> Bool {
        guard let root = root else {
            return false
        }

        var stack: [(TreeNode, Int)] = [(root, 0)]
        let last = arr.count - 1

        while let (node, i) = stack.popLast() {
            if node.val != arr[i] {
                continue
            }
            if i == last {
                if node.left == nil && node.right == nil {
                    return true
                }
                continue
            }
            if let right = node.right {
                stack.append((right, i + 1))
            }
            if let left = node.left {
                stack.append((left, i + 1))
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
use std::cell::RefCell;
use std::rc::Rc;

impl Solution {
    pub fn is_valid_sequence(root: Option<Rc<RefCell<TreeNode>>>, arr: Vec<i32>) -> bool {
        let Some(root) = root else {
            return false;
        };

        let mut stack = vec![(root, 0usize)];
        let last = arr.len() - 1;

        while let Some((node, i)) = stack.pop() {
            let n = node.borrow();
            if n.val != arr[i] {
                continue;
            }
            if i == last {
                if n.left.is_none() && n.right.is_none() {
                    return true;
                }
                continue;
            }
            if let Some(right) = &n.right {
                stack.push((right.clone(), i + 1));
            }
            if let Some(left) = &n.left {
                stack.push((left.clone(), i + 1));
            }
        }

        false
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
     * @param {TreeNode | null} root
     * @param {number[]} arr
     * @return {boolean}
     */
    isValidSequence(root: TreeNode | null, arr: number[]): boolean {
        if (!root) {
            return false;
        }

        const stack: [TreeNode, number][] = [[root, 0]];
        const last = arr.length - 1;

        while (stack.length > 0) {
            const [node, i] = stack.pop()!;
            if (node.val !== arr[i]) {
                continue;
            }
            if (i === last) {
                if (node.left === null && node.right === null) {
                    return true;
                }
                continue;
            }
            if (node.right !== null) {
                stack.push([node.right, i + 1]);
            }
            if (node.left !== null) {
                stack.push([node.left, i + 1]);
            }
        }

        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(\min(h, m))$

> Where $n$ is the number of nodes in the tree, $h$ is the height of the tree, and $m$ is the length of `arr`. Each node is visited at most once, and we never descend beyond depth $m - 1$.

---

## 2. Breadth-First Search (Level-Order Traversal)

### Intuition

Every position `i` in `arr` corresponds directly to depth `i` in the tree. Using BFS, we can process the tree one level at a time in lockstep with `i = 0, 1, ..., arr.length - 1`, without needing to store index pairs alongside each node.

At level `i`, we only advance children of nodes whose value matches `arr[i]`. If the frontier ever becomes empty before reaching the last index, no valid path exists and we can stop immediately. On the final level `i == arr.length - 1`, any matching node that is also a leaf confirms a valid sequence.

### Algorithm

1. If `root` is `null`, return `false`.
2. Initialize a queue with `root`.
3. For each index `i` from `0` to `arr.length - 1`:
   - If the queue is empty, return `false`.
   - Record the current level size `width`.
   - Repeat `width` times:
     - Dequeue `node`.
     - If `node.val != arr[i]`, continue.
     - If `i == arr.length - 1`:
       - If `node.left` is `null` and `node.right` is `null`, return `true`.
     - Else:
       - Enqueue `node.left` if non-null and `node.right` if non-null.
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
    def isValidSequence(self, root: Optional[TreeNode], arr: List[int]) -> bool:
        if not root:
            return False

        queue = deque([root])
        last = len(arr) - 1

        for i, target in enumerate(arr):
            if not queue:
                return False
            for _ in range(len(queue)):
                node = queue.popleft()
                if node.val != target:
                    continue
                if i == last:
                    if node.left is None and node.right is None:
                        return True
                else:
                    if node.left:
                        queue.append(node.left)
                    if node.right:
                        queue.append(node.right)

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
class Solution {
    public boolean isValidSequence(TreeNode root, int[] arr) {
        if (root == null) {
            return false;
        }

        Queue<TreeNode> queue = new ArrayDeque<>();
        queue.offer(root);
        int last = arr.length - 1;

        for (int i = 0; i < arr.length; i++) {
            if (queue.isEmpty()) {
                return false;
            }
            int width = queue.size();
            for (int j = 0; j < width; j++) {
                TreeNode node = queue.poll();
                if (node.val != arr[i]) {
                    continue;
                }
                if (i == last) {
                    if (node.left == null && node.right == null) {
                        return true;
                    }
                } else {
                    if (node.left != null) {
                        queue.offer(node.left);
                    }
                    if (node.right != null) {
                        queue.offer(node.right);
                    }
                }
            }
        }

        return false;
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
    bool isValidSequence(TreeNode* root, vector<int>& arr) {
        if (!root) {
            return false;
        }

        queue<TreeNode*> q;
        q.push(root);
        int last = (int)arr.size() - 1;

        for (int i = 0; i < (int)arr.size(); i++) {
            if (q.empty()) {
                return false;
            }
            int width = q.size();
            for (int j = 0; j < width; j++) {
                TreeNode* node = q.front();
                q.pop();
                if (node->val != arr[i]) {
                    continue;
                }
                if (i == last) {
                    if (!node->left && !node->right) {
                        return true;
                    }
                } else {
                    if (node->left) {
                        q.push(node->left);
                    }
                    if (node->right) {
                        q.push(node->right);
                    }
                }
            }
        }

        return false;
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
     * @param {number[]} arr
     * @return {boolean}
     */
    isValidSequence(root, arr) {
        if (!root) {
            return false;
        }

        let level = [root];
        const last = arr.length - 1;

        for (let i = 0; i < arr.length; i++) {
            if (level.length === 0) {
                return false;
            }
            const nextLevel = [];
            for (const node of level) {
                if (node.val !== arr[i]) {
                    continue;
                }
                if (i === last) {
                    if (node.left === null && node.right === null) {
                        return true;
                    }
                } else {
                    if (node.left !== null) {
                        nextLevel.push(node.left);
                    }
                    if (node.right !== null) {
                        nextLevel.push(node.right);
                    }
                }
            }
            level = nextLevel;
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
 *     public TreeNode(int val = 0, TreeNode left = null, TreeNode right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
public class Solution {
    public bool IsValidSequence(TreeNode root, int[] arr) {
        if (root == null) {
            return false;
        }

        var queue = new Queue<TreeNode>();
        queue.Enqueue(root);
        int last = arr.Length - 1;

        for (int i = 0; i < arr.Length; i++) {
            if (queue.Count == 0) {
                return false;
            }
            int width = queue.Count;
            for (int j = 0; j < width; j++) {
                TreeNode node = queue.Dequeue();
                if (node.val != arr[i]) {
                    continue;
                }
                if (i == last) {
                    if (node.left == null && node.right == null) {
                        return true;
                    }
                } else {
                    if (node.left != null) {
                        queue.Enqueue(node.left);
                    }
                    if (node.right != null) {
                        queue.Enqueue(node.right);
                    }
                }
            }
        }

        return false;
    }
}
```

```go
/**
 * Definition for a binary tree node.
 * type TreeNode struct {
 *     Val   int
 *     Left  *TreeNode
 *     Right *TreeNode
 * }
 */
func isValidSequence(root *TreeNode, arr []int) bool {
    if root == nil {
        return false
    }

    level := []*TreeNode{root}
    last := len(arr) - 1

    for i, target := range arr {
        if len(level) == 0 {
            return false
        }
        nextLevel := make([]*TreeNode, 0)
        for _, node := range level {
            if node.Val != target {
                continue
            }
            if i == last {
                if node.Left == nil && node.Right == nil {
                    return true
                }
            } else {
                if node.Left != nil {
                    nextLevel = append(nextLevel, node.Left)
                }
                if node.Right != nil {
                    nextLevel = append(nextLevel, node.Right)
                }
            }
        }
        level = nextLevel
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
    fun isValidSequence(root: TreeNode?, arr: IntArray): Boolean {
        if (root == null) {
            return false
        }

        val queue = ArrayDeque<TreeNode>()
        queue.addLast(root)
        val last = arr.size - 1

        for (i in arr.indices) {
            if (queue.isEmpty()) {
                return false
            }
            val width = queue.size
            for (j in 0 until width) {
                val node = queue.removeFirst()
                if (node.`val` != arr[i]) {
                    continue
                }
                if (i == last) {
                    if (node.left == null && node.right == null) {
                        return true
                    }
                } else {
                    node.left?.let { queue.addLast(it) }
                    node.right?.let { queue.addLast(it) }
                }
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
    func isValidSequence(_ root: TreeNode?, _ arr: [Int]) -> Bool {
        guard let root = root else {
            return false
        }

        var level = [root]
        let last = arr.count - 1

        for i in 0..<arr.count {
            if level.isEmpty {
                return false
            }
            var nextLevel: [TreeNode] = []
            for node in level {
                if node.val != arr[i] {
                    continue
                }
                if i == last {
                    if node.left == nil && node.right == nil {
                        return true
                    }
                } else {
                    if let left = node.left {
                        nextLevel.append(left)
                    }
                    if let right = node.right {
                        nextLevel.append(right)
                    }
                }
            }
            level = nextLevel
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
use std::cell::RefCell;
use std::rc::Rc;

impl Solution {
    pub fn is_valid_sequence(root: Option<Rc<RefCell<TreeNode>>>, arr: Vec<i32>) -> bool {
        let Some(root) = root else {
            return false;
        };

        let mut queue = VecDeque::new();
        queue.push_back(root);
        let last = arr.len() - 1;

        for (i, &target) in arr.iter().enumerate() {
            if queue.is_empty() {
                return false;
            }
            let width = queue.len();
            for _ in 0..width {
                let node = queue.pop_front().unwrap();
                let n = node.borrow();
                if n.val != target {
                    continue;
                }
                if i == last {
                    if n.left.is_none() && n.right.is_none() {
                        return true;
                    }
                } else {
                    if let Some(left) = &n.left {
                        queue.push_back(left.clone());
                    }
                    if let Some(right) = &n.right {
                        queue.push_back(right.clone());
                    }
                }
            }
        }

        false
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
     * @param {TreeNode | null} root
     * @param {number[]} arr
     * @return {boolean}
     */
    isValidSequence(root: TreeNode | null, arr: number[]): boolean {
        if (!root) {
            return false;
        }

        let level: TreeNode[] = [root];
        const last = arr.length - 1;

        for (let i = 0; i < arr.length; i++) {
            if (level.length === 0) {
                return false;
            }
            const nextLevel: TreeNode[] = [];
            for (const node of level) {
                if (node.val !== arr[i]) {
                    continue;
                }
                if (i === last) {
                    if (node.left === null && node.right === null) {
                        return true;
                    }
                } else {
                    if (node.left !== null) {
                        nextLevel.push(node.left);
                    }
                    if (node.right !== null) {
                        nextLevel.push(node.right);
                    }
                }
            }
            level = nextLevel;
        }

        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(w)$

> Where $n$ is the number of nodes in the tree and $w$ is the maximum number of candidate nodes on any single level up to depth `arr.length - 1` ($O(n)$ in the worst case).

---

## Common Pitfalls

### Accepting a Matching Prefix That Does Not End at a Leaf

Matching all elements of `arr` is not enough: the node matched at `arr.length - 1` must have **both** `left == null` and `right == null`. Returning `true` whenever `i == arr.length` after stepping onto a `null` child is also wrong when the parent still had another non-null child (it was not a leaf).

### Missing an Empty Tree Input

Even though `arr` always has at least one element, `root` can be `null`. Checking `if root is None: return False` upfront prevents null-dereference errors before accessing `root.val`.

### Overflowing Recursion Depth on Skewed Trees

Because `arr.length` can be up to $5000$, a valid path in a skewed tree can have depth $5000$, exceeding Python's default recursion limit of $1000$. Using an explicit stack or level-order BFS handles maximum-depth inputs safely.
