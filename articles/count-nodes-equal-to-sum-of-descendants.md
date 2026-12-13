## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Trees** - Navigating parent-child pointers and understanding subtrees and descendants
- **Postorder Traversal** - Computing child subtree values before evaluating their parent node
- **Iterative Tree Traversal** - Using queues or explicit stacks to avoid recursion stack overflow on deep trees
- **64-bit Integer Arithmetic** - Preventing 32-bit signed integer overflow when summing up to $10^5$ node values

---

## 1. Reverse Level-Order Traversal (BFS + Hash Map)

### Intuition

To check whether a node's value equals the sum of its descendants, we need the total sum of its left subtree and the total sum of its right subtree first. Because the tree can contain up to $10^5$ nodes and form a chain of depth $10^5$, naive recursion can hit stack limits. Instead, we can list all nodes top-down with BFS so every parent appears before its children, then walk that list in reverse to process every node strictly after its children.

### Algorithm

1. If `root` is `null`, return `0`.
2. Perform a level-order traversal (BFS) starting from `root` to collect all nodes in an array `nodes`.
3. Create a map `totals` keyed by node reference to store each node's full subtree sum (using 64-bit integers) and initialize `answer = 0`.
4. Iterate through `nodes` in reverse order:
   - Compute `descendants = totals[node.left] + totals[node.right]` (defaulting to `0` for missing children).
   - If `node.val == descendants`, increment `answer`.
   - Record `totals[node] = descendants + node.val`.
5. Return `answer`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right

class Solution:
    def equalToDescendants(self, root: Optional[TreeNode]) -> int:
        if not root:
            return 0

        nodes = [root]
        for node in nodes:
            if node.left:
                nodes.append(node.left)
            if node.right:
                nodes.append(node.right)

        totals = {}
        answer = 0
        for node in reversed(nodes):
            descendants = totals.get(node.left, 0) + totals.get(node.right, 0)
            if node.val == descendants:
                answer += 1
            totals[node] = descendants + node.val

        return answer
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
    public int equalToDescendants(TreeNode root) {
        if (root == null) {
            return 0;
        }

        List<TreeNode> nodes = new ArrayList<>();
        nodes.add(root);
        for (int i = 0; i < nodes.size(); i++) {
            TreeNode node = nodes.get(i);
            if (node.left != null) {
                nodes.add(node.left);
            }
            if (node.right != null) {
                nodes.add(node.right);
            }
        }

        Map<TreeNode, Long> totals = new IdentityHashMap<>();
        int answer = 0;
        for (int i = nodes.size() - 1; i >= 0; i--) {
            TreeNode node = nodes.get(i);
            long descendants = totals.getOrDefault(node.left, 0L)
                + totals.getOrDefault(node.right, 0L);
            if (node.val == descendants) {
                answer++;
            }
            totals.put(node, descendants + node.val);
        }

        return answer;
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
    int equalToDescendants(TreeNode* root) {
        if (!root) {
            return 0;
        }

        vector<TreeNode*> nodes{root};
        for (size_t i = 0; i < nodes.size(); i++) {
            TreeNode* node = nodes[i];
            if (node->left) {
                nodes.push_back(node->left);
            }
            if (node->right) {
                nodes.push_back(node->right);
            }
        }

        unordered_map<TreeNode*, long long> totals;
        totals.reserve(nodes.size());
        int answer = 0;
        for (int i = (int)nodes.size() - 1; i >= 0; i--) {
            TreeNode* node = nodes[i];
            long long leftSum = node->left ? totals[node->left] : 0;
            long long rightSum = node->right ? totals[node->right] : 0;
            long long descendants = leftSum + rightSum;
            if (node->val == descendants) {
                answer++;
            }
            totals[node] = descendants + node->val;
        }

        return answer;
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
    equalToDescendants(root) {
        if (!root) {
            return 0;
        }

        const nodes = [root];
        for (let i = 0; i < nodes.length; i++) {
            const node = nodes[i];
            if (node.left) {
                nodes.push(node.left);
            }
            if (node.right) {
                nodes.push(node.right);
            }
        }

        const totals = new Map();
        let answer = 0;
        for (let i = nodes.length - 1; i >= 0; i--) {
            const node = nodes[i];
            const descendants =
                (totals.get(node.left) || 0) + (totals.get(node.right) || 0);
            if (node.val === descendants) {
                answer++;
            }
            totals.set(node, descendants + node.val);
        }

        return answer;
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
    public int EqualToDescendants(TreeNode root) {
        if (root == null) {
            return 0;
        }

        List<TreeNode> nodes = new List<TreeNode> { root };
        for (int i = 0; i < nodes.Count; i++) {
            TreeNode node = nodes[i];
            if (node.left != null) {
                nodes.Add(node.left);
            }
            if (node.right != null) {
                nodes.Add(node.right);
            }
        }

        Dictionary<TreeNode, long> totals = new Dictionary<TreeNode, long>();
        int answer = 0;
        for (int i = nodes.Count - 1; i >= 0; i--) {
            TreeNode node = nodes[i];
            long descendants = (node.left == null ? 0L : totals[node.left])
                + (node.right == null ? 0L : totals[node.right]);
            if (node.val == descendants) {
                answer++;
            }
            totals[node] = descendants + node.val;
        }

        return answer;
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
func equalToDescendants(root *TreeNode) int {
    if root == nil {
        return 0
    }

    nodes := []*TreeNode{root}
    for i := 0; i < len(nodes); i++ {
        node := nodes[i]
        if node.Left != nil {
            nodes = append(nodes, node.Left)
        }
        if node.Right != nil {
            nodes = append(nodes, node.Right)
        }
    }

    totals := make(map[*TreeNode]int64, len(nodes))
    answer := 0
    for i := len(nodes) - 1; i >= 0; i-- {
        node := nodes[i]
        descendants := totals[node.Left] + totals[node.Right]
        if int64(node.Val) == descendants {
            answer++
        }
        totals[node] = descendants + int64(node.Val)
    }

    return answer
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
    fun equalToDescendants(root: TreeNode?): Int {
        if (root == null) {
            return 0
        }

        val nodes = mutableListOf(root)
        var i = 0
        while (i < nodes.size) {
            val node = nodes[i++]
            node.left?.let { nodes.add(it) }
            node.right?.let { nodes.add(it) }
        }

        val totals = java.util.IdentityHashMap<TreeNode, Long>()
        var answer = 0
        for (node in nodes.asReversed()) {
            val descendants = (totals[node.left] ?: 0L) + (totals[node.right] ?: 0L)
            if (node.`val`.toLong() == descendants) {
                answer++
            }
            totals[node] = descendants + node.`val`
        }

        return answer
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
    func equalToDescendants(_ root: TreeNode?) -> Int {
        guard let root = root else {
            return 0
        }

        var nodes = [root]
        var i = 0
        while i < nodes.count {
            let node = nodes[i]
            i += 1
            if let left = node.left {
                nodes.append(left)
            }
            if let right = node.right {
                nodes.append(right)
            }
        }

        var totals = [ObjectIdentifier: Int64]()
        var answer = 0
        for node in nodes.reversed() {
            let leftSum = node.left.map { totals[ObjectIdentifier($0)]! } ?? 0
            let rightSum = node.right.map { totals[ObjectIdentifier($0)]! } ?? 0
            let descendants = leftSum + rightSum
            if Int64(node.val) == descendants {
                answer += 1
            }
            totals[ObjectIdentifier(node)] = descendants + Int64(node.val)
        }

        return answer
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

impl Solution {
    pub fn equal_to_descendants(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        let root = match root {
            Some(r) => r,
            None => return 0,
        };

        let mut nodes = vec![root];
        let mut i = 0;
        while i < nodes.len() {
            let (left, right) = {
                let n = nodes[i].borrow();
                (n.left.clone(), n.right.clone())
            };
            if let Some(l) = left {
                nodes.push(l);
            }
            if let Some(r) = right {
                nodes.push(r);
            }
            i += 1;
        }

        let mut totals: HashMap<*const RefCell<TreeNode>, i64> = HashMap::new();
        let mut answer = 0;
        for node in nodes.iter().rev() {
            let n = node.borrow();
            let left_sum = n.left.as_ref().map_or(0, |p| totals[&Rc::as_ptr(p)]);
            let right_sum = n.right.as_ref().map_or(0, |p| totals[&Rc::as_ptr(p)]);
            let descendants = left_sum + right_sum;
            if n.val as i64 == descendants {
                answer += 1;
            }
            totals.insert(Rc::as_ptr(node), descendants + n.val as i64);
        }

        answer
    }
}
```

```typescript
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
    equalToDescendants(root: TreeNode | null): number {
        if (!root) {
            return 0;
        }

        const nodes: TreeNode[] = [root];
        for (let i = 0; i < nodes.length; i++) {
            const node = nodes[i];
            if (node.left) {
                nodes.push(node.left);
            }
            if (node.right) {
                nodes.push(node.right);
            }
        }

        const totals = new Map<TreeNode, number>();
        let answer = 0;
        for (let i = nodes.length - 1; i >= 0; i--) {
            const node = nodes[i];
            const descendants =
                (totals.get(node.left) || 0) + (totals.get(node.right) || 0);
            if (node.val === descendants) {
                answer++;
            }
            totals.set(node, descendants + node.val);
        }

        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the binary tree.

---

## 2. Iterative Postorder DFS (Explicit Stack)

### Intuition

We can eliminate both the $O(n)$ node array and the hash map by simulating postorder DFS with two explicit stacks: a traversal stack of `(node, visited)` entries and a value stack `sums` holding finished subtree sums. Because the left subtree always finishes before the right subtree, when a parent is popped a second time (`visited == true`), its right subtree sum sits directly on top of `sums` and its left subtree sum sits immediately beneath it. This keeps memory proportional to the tree height while remaining completely safe against deep skewed trees.

### Algorithm

1. If `root` is `null`, return `0`.
2. Initialize an explicit traversal stack with `(root, false)`, an empty 64-bit integer stack `sums`, and `answer = 0`.
3. While the traversal stack is non-empty, pop `(node, visited)`:
   - If `visited` is `false`:
     - Push `(node, true)` back onto the stack.
     - If `node.right` exists, push `(node.right, false)`.
     - If `node.left` exists, push `(node.left, false)`.
   - If `visited` is `true`:
     - Pop `rightSum` from `sums` if `node.right` exists (otherwise `0`).
     - Pop `leftSum` from `sums` if `node.left` exists (otherwise `0`).
     - Compute `descendants = leftSum + rightSum`.
     - If `node.val == descendants`, increment `answer`.
     - Push `descendants + node.val` onto `sums`.
4. Return `answer`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right

class Solution:
    def equalToDescendants(self, root: Optional[TreeNode]) -> int:
        if not root:
            return 0

        stack = [(root, False)]
        sums = []
        answer = 0

        while stack:
            node, visited = stack.pop()
            if visited:
                right_sum = sums.pop() if node.right else 0
                left_sum = sums.pop() if node.left else 0
                descendants = left_sum + right_sum
                if node.val == descendants:
                    answer += 1
                sums.append(descendants + node.val)
            else:
                stack.append((node, True))
                if node.right:
                    stack.append((node.right, False))
                if node.left:
                    stack.append((node.left, False))

        return answer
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
    public int equalToDescendants(TreeNode root) {
        if (root == null) {
            return 0;
        }

        Deque<TreeNode> nodeStack = new ArrayDeque<>();
        Deque<Boolean> visitedStack = new ArrayDeque<>();
        Deque<Long> sums = new ArrayDeque<>();
        nodeStack.push(root);
        visitedStack.push(false);
        int answer = 0;

        while (!nodeStack.isEmpty()) {
            TreeNode node = nodeStack.pop();
            boolean visited = visitedStack.pop();
            if (visited) {
                long rightSum = node.right != null ? sums.pop() : 0L;
                long leftSum = node.left != null ? sums.pop() : 0L;
                long descendants = leftSum + rightSum;
                if (node.val == descendants) {
                    answer++;
                }
                sums.push(descendants + node.val);
            } else {
                nodeStack.push(node);
                visitedStack.push(true);
                if (node.right != null) {
                    nodeStack.push(node.right);
                    visitedStack.push(false);
                }
                if (node.left != null) {
                    nodeStack.push(node.left);
                    visitedStack.push(false);
                }
            }
        }

        return answer;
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
    int equalToDescendants(TreeNode* root) {
        if (!root) {
            return 0;
        }

        vector<pair<TreeNode*, bool>> stack;
        vector<long long> sums;
        stack.push_back({root, false});
        int answer = 0;

        while (!stack.empty()) {
            auto [node, visited] = stack.back();
            stack.pop_back();
            if (visited) {
                long long rightSum = 0;
                if (node->right) {
                    rightSum = sums.back();
                    sums.pop_back();
                }
                long long leftSum = 0;
                if (node->left) {
                    leftSum = sums.back();
                    sums.pop_back();
                }
                long long descendants = leftSum + rightSum;
                if (node->val == descendants) {
                    answer++;
                }
                sums.push_back(descendants + node->val);
            } else {
                stack.push_back({node, true});
                if (node->right) {
                    stack.push_back({node->right, false});
                }
                if (node->left) {
                    stack.push_back({node->left, false});
                }
            }
        }

        return answer;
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
    equalToDescendants(root) {
        if (!root) {
            return 0;
        }

        const stack = [[root, false]];
        const sums = [];
        let answer = 0;

        while (stack.length > 0) {
            const [node, visited] = stack.pop();
            if (visited) {
                const rightSum = node.right ? sums.pop() : 0;
                const leftSum = node.left ? sums.pop() : 0;
                const descendants = leftSum + rightSum;
                if (node.val === descendants) {
                    answer++;
                }
                sums.push(descendants + node.val);
            } else {
                stack.push([node, true]);
                if (node.right) {
                    stack.push([node.right, false]);
                }
                if (node.left) {
                    stack.push([node.left, false]);
                }
            }
        }

        return answer;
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
    public int EqualToDescendants(TreeNode root) {
        if (root == null) {
            return 0;
        }

        Stack<(TreeNode node, bool visited)> stack = new Stack<(TreeNode, bool)>();
        Stack<long> sums = new Stack<long>();
        stack.Push((root, false));
        int answer = 0;

        while (stack.Count > 0) {
            var (node, visited) = stack.Pop();
            if (visited) {
                long rightSum = node.right != null ? sums.Pop() : 0L;
                long leftSum = node.left != null ? sums.Pop() : 0L;
                long descendants = leftSum + rightSum;
                if (node.val == descendants) {
                    answer++;
                }
                sums.Push(descendants + node.val);
            } else {
                stack.Push((node, true));
                if (node.right != null) {
                    stack.Push((node.right, false));
                }
                if (node.left != null) {
                    stack.Push((node.left, false));
                }
            }
        }

        return answer;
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
func equalToDescendants(root *TreeNode) int {
    if root == nil {
        return 0
    }

    type frame struct {
        node    *TreeNode
        visited bool
    }

    stack := []frame{{node: root, visited: false}}
    var sums []int64
    answer := 0

    for len(stack) > 0 {
        top := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        node := top.node

        if top.visited {
            var rightSum, leftSum int64
            if node.Right != nil {
                rightSum = sums[len(sums)-1]
                sums = sums[:len(sums)-1]
            }
            if node.Left != nil {
                leftSum = sums[len(sums)-1]
                sums = sums[:len(sums)-1]
            }
            descendants := leftSum + rightSum
            if int64(node.Val) == descendants {
                answer++
            }
            sums = append(sums, descendants+int64(node.Val))
        } else {
            stack = append(stack, frame{node: node, visited: true})
            if node.Right != nil {
                stack = append(stack, frame{node: node.Right, visited: false})
            }
            if node.Left != nil {
                stack = append(stack, frame{node: node.Left, visited: false})
            }
        }
    }

    return answer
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
    fun equalToDescendants(root: TreeNode?): Int {
        if (root == null) {
            return 0
        }

        val stack = mutableListOf(Pair(root, false))
        val sums = mutableListOf<Long>()
        var answer = 0

        while (stack.isNotEmpty()) {
            val (node, visited) = stack.removeAt(stack.lastIndex)
            if (visited) {
                val rightSum = if (node.right != null) sums.removeAt(sums.lastIndex) else 0L
                val leftSum = if (node.left != null) sums.removeAt(sums.lastIndex) else 0L
                val descendants = leftSum + rightSum
                if (node.`val`.toLong() == descendants) {
                    answer++
                }
                sums.add(descendants + node.`val`)
            } else {
                stack.add(Pair(node, true))
                node.right?.let { stack.add(Pair(it, false)) }
                node.left?.let { stack.add(Pair(it, false)) }
            }
        }

        return answer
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
    func equalToDescendants(_ root: TreeNode?) -> Int {
        guard let root = root else {
            return 0
        }

        var stack: [(TreeNode, Bool)] = [(root, false)]
        var sums: [Int64] = []
        var answer = 0

        while let (node, visited) = stack.popLast() {
            if visited {
                let rightSum = node.right != nil ? sums.removeLast() : 0
                let leftSum = node.left != nil ? sums.removeLast() : 0
                let descendants = leftSum + rightSum
                if Int64(node.val) == descendants {
                    answer += 1
                }
                sums.append(descendants + Int64(node.val))
            } else {
                stack.append((node, true))
                if let right = node.right {
                    stack.append((right, false))
                }
                if let left = node.left {
                    stack.append((left, false))
                }
            }
        }

        return answer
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

impl Solution {
    pub fn equal_to_descendants(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        let root = match root {
            Some(r) => r,
            None => return 0,
        };

        let mut stack: Vec<(Rc<RefCell<TreeNode>>, bool)> = vec![(root, false)];
        let mut sums: Vec<i64> = Vec::new();
        let mut answer = 0;

        while let Some((node, visited)) = stack.pop() {
            if visited {
                let n = node.borrow();
                let right_sum = if n.right.is_some() { sums.pop().unwrap() } else { 0 };
                let left_sum = if n.left.is_some() { sums.pop().unwrap() } else { 0 };
                let descendants = left_sum + right_sum;
                if n.val as i64 == descendants {
                    answer += 1;
                }
                sums.push(descendants + n.val as i64);
            } else {
                let (left, right) = {
                    let n = node.borrow();
                    (n.left.clone(), n.right.clone())
                };
                stack.push((node, true));
                if let Some(r) = right {
                    stack.push((r, false));
                }
                if let Some(l) = left {
                    stack.push((l, false));
                }
            }
        }

        answer
    }
}
```

```typescript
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
    equalToDescendants(root: TreeNode | null): number {
        if (!root) {
            return 0;
        }

        const stack: [TreeNode, boolean][] = [[root, false]];
        const sums: number[] = [];
        let answer = 0;

        while (stack.length > 0) {
            const [node, visited] = stack.pop()!;
            if (visited) {
                const rightSum = node.right ? sums.pop()! : 0;
                const leftSum = node.left ? sums.pop()! : 0;
                const descendants = leftSum + rightSum;
                if (node.val === descendants) {
                    answer++;
                }
                sums.push(descendants + node.val);
            } else {
                stack.push([node, true]);
                if (node.right) {
                    stack.push([node.right, false]);
                }
                if (node.left) {
                    stack.push([node.left, false]);
                }
            }
        }

        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(h)$

> Where $n$ is the number of nodes in the binary tree and $h$ is the height of the tree ($O(\log n)$ for a balanced tree, $O(n)$ in the worst case for a skewed tree).

---

## Common Pitfalls

### 32-Bit Integer Overflow in Subtree Sums

With up to $10^5$ nodes each having a value up to $10^5$, a subtree sum can reach $10^{10}$, which overflows a signed 32-bit integer. Always store subtree and descendant sums in a 64-bit integer type (`long`, `long long`, `int64`, `i64`) in fixed-width languages.

### Stack Overflow from Recursive DFS on Skewed Trees

A skewed binary tree with $10^5$ nodes has depth $10^5$, which exceeds default recursion limits in Python and can overflow the call stack in languages like Java, JavaScript, and C#. Using an iterative traversal (explicit stack or reverse BFS) avoids call-stack limits entirely.

### Confusing Descendant Sum with Full Subtree Sum

A node must be compared against the sum of its descendants *excluding itself*, whereas the value passed upward to its parent must *include* `node.val`. Comparing against `descendants + node.val` causes every non-zero node to fail and falsely matches zero-valued nodes whose descendants sum to a non-zero number.
