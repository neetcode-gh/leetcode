## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Tree Traversal** - Visiting all nodes using iterative postorder DFS or breadth-first search (BFS)
- **Subtree Sums** - Recognizing that removing one edge always isolates one non-root node's subtree from the rest of the tree
- **Integer Parity & Edge Cases** - Handling odd sums, negative values, and zero-sum trees without counting the entire tree as a valid split

---

## 1. Iterative Postorder DFS

### Intuition

Removing any single edge disconnects the tree into two components: the subtree rooted at the child end of that edge, and all remaining nodes. Therefore, an equal partition exists if and only if the total sum `total` of the tree is even and some **proper** (non-root) subtree has sum `total / 2`.

We compute every subtree sum bottom-up using an iterative postorder traversal with an explicit stack (which safely handles skewed trees of depth up to $10^4$). Recording each subtree sum in a list `seen` places the root's total sum at the very end. Popping that final element gives `total` while ensuring only proper subtrees remain in `seen`, cleanly handling trees whose total sum is `0`.

### Algorithm

1. If `root` is `null`, return `false`.
2. Initialize `nodeStack = [root]`, `visitedStack = [false]`, `valStack` (to hold child subtree sums), and `seen` (to collect every subtree sum).
3. While `nodeStack` is not empty:
   - Pop `node` and `visited`.
   - If `visited` is `true`:
     - Pop `rightSum` from `valStack` if `node.right` exists (else `0`), then pop `leftSum` if `node.left` exists (else `0`).
     - Compute `curSum = node.val + leftSum + rightSum`, push it to `valStack`, and append it to `seen`.
   - Otherwise:
     - Push `(node, true)`, then `(node.right, false)` if `node.right` exists, then `(node.left, false)` if `node.left` exists.
4. Pop the last element of `seen` as `total` (removing the root's own subtree).
5. If `total % 2 != 0`, return `false`.
6. Return `true` if `total / 2` appears in `seen`, and `false` otherwise.

::tabs-start

```python
class Solution:
    def checkEqualTree(self, root: Optional[TreeNode]) -> bool:
        if not root:
            return False

        node_stack = [root]
        visited_stack = [False]
        val_stack = []
        seen = []

        while node_stack:
            node = node_stack.pop()
            visited = visited_stack.pop()
            if visited:
                right_sum = val_stack.pop() if node.right else 0
                left_sum = val_stack.pop() if node.left else 0
                cur_sum = node.val + left_sum + right_sum
                val_stack.append(cur_sum)
                seen.append(cur_sum)
            else:
                node_stack.append(node)
                visited_stack.append(True)
                if node.right:
                    node_stack.append(node.right)
                    visited_stack.append(False)
                if node.left:
                    node_stack.append(node.left)
                    visited_stack.append(False)

        total = seen.pop()
        if total % 2 != 0:
            return False
        target = total // 2
        return target in seen
```

```java
class Solution {
    public boolean checkEqualTree(TreeNode root) {
        if (root == null) return false;

        Deque<TreeNode> nodeStack = new ArrayDeque<>();
        Deque<Boolean> visitedStack = new ArrayDeque<>();
        Deque<Long> valStack = new ArrayDeque<>();
        List<Long> seen = new ArrayList<>();

        nodeStack.push(root);
        visitedStack.push(false);

        while (!nodeStack.isEmpty()) {
            TreeNode node = nodeStack.pop();
            boolean visited = visitedStack.pop();
            if (visited) {
                long rightSum = (node.right != null) ? valStack.pop() : 0L;
                long leftSum = (node.left != null) ? valStack.pop() : 0L;
                long curSum = node.val + leftSum + rightSum;
                valStack.push(curSum);
                seen.add(curSum);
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

        long total = seen.remove(seen.size() - 1);
        if (total % 2 != 0) return false;
        long target = total / 2;
        for (long sum : seen) {
            if (sum == target) return true;
        }
        return false;
    }
}
```

```cpp
class Solution {
public:
    bool checkEqualTree(TreeNode* root) {
        if (!root) return false;

        vector<TreeNode*> nodeStack = {root};
        vector<bool> visitedStack = {false};
        vector<long long> valStack;
        vector<long long> seen;

        while (!nodeStack.empty()) {
            TreeNode* node = nodeStack.back();
            bool visited = visitedStack.back();
            nodeStack.pop_back();
            visitedStack.pop_back();

            if (visited) {
                long long rightSum = 0;
                if (node->right) {
                    rightSum = valStack.back();
                    valStack.pop_back();
                }
                long long leftSum = 0;
                if (node->left) {
                    leftSum = valStack.back();
                    valStack.pop_back();
                }
                long long curSum = node->val + leftSum + rightSum;
                valStack.push_back(curSum);
                seen.push_back(curSum);
            } else {
                nodeStack.push_back(node);
                visitedStack.push_back(true);
                if (node->right) {
                    nodeStack.push_back(node->right);
                    visitedStack.push_back(false);
                }
                if (node->left) {
                    nodeStack.push_back(node->left);
                    visitedStack.push_back(false);
                }
            }
        }

        long long total = seen.back();
        seen.pop_back();
        if (total % 2 != 0) return false;
        long long target = total / 2;
        for (long long sum : seen) {
            if (sum == target) return true;
        }
        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {TreeNode} root
     * @return {boolean}
     */
    checkEqualTree(root) {
        if (root === null) return false;

        const nodeStack = [root];
        const visitedStack = [false];
        const valStack = [];
        const seen = [];

        while (nodeStack.length > 0) {
            const node = nodeStack.pop();
            const visited = visitedStack.pop();
            if (visited) {
                const rightSum = node.right !== null ? valStack.pop() : 0;
                const leftSum = node.left !== null ? valStack.pop() : 0;
                const curSum = node.val + leftSum + rightSum;
                valStack.push(curSum);
                seen.push(curSum);
            } else {
                nodeStack.push(node);
                visitedStack.push(true);
                if (node.right !== null) {
                    nodeStack.push(node.right);
                    visitedStack.push(false);
                }
                if (node.left !== null) {
                    nodeStack.push(node.left);
                    visitedStack.push(false);
                }
            }
        }

        const total = seen.pop();
        if (total % 2 !== 0) return false;
        const target = total / 2;
        return seen.includes(target);
    }
}
```

```csharp
public class Solution {
    public bool CheckEqualTree(TreeNode root) {
        if (root == null) return false;

        Stack<TreeNode> nodeStack = new Stack<TreeNode>();
        Stack<bool> visitedStack = new Stack<bool>();
        Stack<long> valStack = new Stack<long>();
        List<long> seen = new List<long>();

        nodeStack.Push(root);
        visitedStack.Push(false);

        while (nodeStack.Count > 0) {
            TreeNode node = nodeStack.Pop();
            bool visited = visitedStack.Pop();
            if (visited) {
                long rightSum = node.right != null ? valStack.Pop() : 0L;
                long leftSum = node.left != null ? valStack.Pop() : 0L;
                long curSum = node.val + leftSum + rightSum;
                valStack.Push(curSum);
                seen.Add(curSum);
            } else {
                nodeStack.Push(node);
                visitedStack.Push(true);
                if (node.right != null) {
                    nodeStack.Push(node.right);
                    visitedStack.Push(false);
                }
                if (node.left != null) {
                    nodeStack.Push(node.left);
                    visitedStack.Push(false);
                }
            }
        }

        long total = seen[seen.Count - 1];
        seen.RemoveAt(seen.Count - 1);
        if (total % 2 != 0) return false;
        long target = total / 2;
        foreach (long sum in seen) {
            if (sum == target) return true;
        }
        return false;
    }
}
```

```go
func checkEqualTree(root *TreeNode) bool {
    if root == nil {
        return false
    }

    nodeStack := []*TreeNode{root}
    visitedStack := []bool{false}
    valStack := []int64{}
    seen := []int64{}

    for len(nodeStack) > 0 {
        last := len(nodeStack) - 1
        node := nodeStack[last]
        visited := visitedStack[last]
        nodeStack = nodeStack[:last]
        visitedStack = visitedStack[:last]

        if visited {
            var rightSum, leftSum int64
            if node.Right != nil {
                rightSum = valStack[len(valStack)-1]
                valStack = valStack[:len(valStack)-1]
            }
            if node.Left != nil {
                leftSum = valStack[len(valStack)-1]
                valStack = valStack[:len(valStack)-1]
            }
            curSum := int64(node.Val) + leftSum + rightSum
            valStack = append(valStack, curSum)
            seen = append(seen, curSum)
        } else {
            nodeStack = append(nodeStack, node)
            visitedStack = append(visitedStack, true)
            if node.Right != nil {
                nodeStack = append(nodeStack, node.Right)
                visitedStack = append(visitedStack, false)
            }
            if node.Left != nil {
                nodeStack = append(nodeStack, node.Left)
                visitedStack = append(visitedStack, false)
            }
        }
    }

    total := seen[len(seen)-1]
    seen = seen[:len(seen)-1]
    if total%2 != 0 {
        return false
    }
    target := total / 2
    for _, sum := range seen {
        if sum == target {
            return true
        }
    }
    return false
}
```

```kotlin
class Solution {
    fun checkEqualTree(root: TreeNode?): Boolean {
        if (root == null) return false

        val nodeStack = java.util.ArrayDeque<TreeNode>()
        val visitedStack = java.util.ArrayDeque<Boolean>()
        val valStack = java.util.ArrayDeque<Long>()
        val seen = mutableListOf<Long>()

        nodeStack.push(root)
        visitedStack.push(false)

        while (nodeStack.isNotEmpty()) {
            val node = nodeStack.pop()
            val visited = visitedStack.pop()
            if (visited) {
                val rightSum = if (node.right != null) valStack.pop() else 0L
                val leftSum = if (node.left != null) valStack.pop() else 0L
                val curSum = node.`val`.toLong() + leftSum + rightSum
                valStack.push(curSum)
                seen.add(curSum)
            } else {
                nodeStack.push(node)
                visitedStack.push(true)
                node.right?.let {
                    nodeStack.push(it)
                    visitedStack.push(false)
                }
                node.left?.let {
                    nodeStack.push(it)
                    visitedStack.push(false)
                }
            }
        }

        val total = seen.removeAt(seen.lastIndex)
        if (total % 2L != 0L) return false
        val target = total / 2L
        return seen.any { it == target }
    }
}
```

```swift
class Solution {
    func checkEqualTree(_ root: TreeNode?) -> Bool {
        guard let root = root else { return false }

        var nodeStack = [root]
        var visitedStack = [false]
        var valStack = [Int]()
        var seen = [Int]()

        while let node = nodeStack.popLast(), let visited = visitedStack.popLast() {
            if visited {
                let rightSum = node.right != nil ? valStack.removeLast() : 0
                let leftSum = node.left != nil ? valStack.removeLast() : 0
                let curSum = node.val + leftSum + rightSum
                valStack.append(curSum)
                seen.append(curSum)
            } else {
                nodeStack.append(node)
                visitedStack.append(true)
                if let right = node.right {
                    nodeStack.append(right)
                    visitedStack.append(false)
                }
                if let left = node.left {
                    nodeStack.append(left)
                    visitedStack.append(false)
                }
            }
        }

        let total = seen.removeLast()
        if total % 2 != 0 { return false }
        let target = total / 2
        return seen.contains(target)
    }
}
```

```rust
impl Solution {
    pub fn check_equal_tree(root: Option<Rc<RefCell<TreeNode>>>) -> bool {
        let Some(root_node) = root else {
            return false;
        };

        let mut node_stack = vec![root_node];
        let mut visited_stack = vec![false];
        let mut val_stack: Vec<i64> = Vec::new();
        let mut seen: Vec<i64> = Vec::new();

        while let (Some(node), Some(visited)) = (node_stack.pop(), visited_stack.pop()) {
            let (val, left, right) = {
                let b = node.borrow();
                (b.val as i64, b.left.clone(), b.right.clone())
            };
            if visited {
                let right_sum = if right.is_some() { val_stack.pop().unwrap() } else { 0 };
                let left_sum = if left.is_some() { val_stack.pop().unwrap() } else { 0 };
                let cur_sum = val + left_sum + right_sum;
                val_stack.push(cur_sum);
                seen.push(cur_sum);
            } else {
                node_stack.push(node);
                visited_stack.push(true);
                if let Some(r) = right {
                    node_stack.push(r);
                    visited_stack.push(false);
                }
                if let Some(l) = left {
                    node_stack.push(l);
                    visited_stack.push(false);
                }
            }
        }

        let total = seen.pop().unwrap();
        if total % 2 != 0 {
            return false;
        }
        let target = total / 2;
        seen.contains(&target)
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode} root
     * @return {boolean}
     */
    checkEqualTree(root: TreeNode | null): boolean {
        if (root === null) return false;

        const nodeStack: TreeNode[] = [root];
        const visitedStack: boolean[] = [false];
        const valStack: number[] = [];
        const seen: number[] = [];

        while (nodeStack.length > 0) {
            const node = nodeStack.pop()!;
            const visited = visitedStack.pop()!;
            if (visited) {
                const rightSum = node.right !== null ? valStack.pop()! : 0;
                const leftSum = node.left !== null ? valStack.pop()! : 0;
                const curSum = node.val + leftSum + rightSum;
                valStack.push(curSum);
                seen.push(curSum);
            } else {
                nodeStack.push(node);
                visitedStack.push(true);
                if (node.right !== null) {
                    nodeStack.push(node.right);
                    visitedStack.push(false);
                }
                if (node.left !== null) {
                    nodeStack.push(node.left);
                    visitedStack.push(false);
                }
            }
        }

        const total = seen.pop()!;
        if (total % 2 !== 0) return false;
        const target = total / 2;
        return seen.includes(target);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the binary tree.

---

## 2. Breadth-First Search + Bottom-Up Accumulation

### Intuition

Instead of tracking visit states on a stack, we can flatten the tree in level order (BFS) while recording each node's parent index and initial value. Because every parent appears at a smaller index than its children, iterating backward from the last node down to index `1` lets each node add its completed subtree sum directly into `sums[parents[i]]`.

After this single reverse sweep, `sums[0]` holds the total sum of the entire tree, and `sums[1..n - 1]` holds the subtree sum of every proper (non-root) node. We then simply check whether `sums[0]` is even and any entry from index `1` onward equals `sums[0] / 2`.

### Algorithm

1. If `root` is `null`, return `false`.
2. Initialize `nodes = [root]`, `parents = [-1]`, and an empty list `sums`.
3. Traverse `nodes` with index `i` from `0` to `nodes.length - 1`:
   - Append `nodes[i].val` to `sums`.
   - For each non-null child (`left`, `right`), append the child to `nodes` and append `i` to `parents`.
4. Iterate `i` from `nodes.length - 1` down to `1`:
   - Add `sums[i]` to `sums[parents[i]]`.
5. Let `total = sums[0]`. If `total % 2 != 0`, return `false`.
6. Check whether any `sums[i]` for `1 <= i < sums.length` equals `total / 2`; return `true` if found, otherwise `false`.

::tabs-start

```python
class Solution:
    def checkEqualTree(self, root: Optional[TreeNode]) -> bool:
        if not root:
            return False

        nodes = [root]
        parents = [-1]
        sums = []

        for i, node in enumerate(nodes):
            sums.append(node.val)
            if node.left:
                nodes.append(node.left)
                parents.append(i)
            if node.right:
                nodes.append(node.right)
                parents.append(i)

        for i in range(len(nodes) - 1, 0, -1):
            sums[parents[i]] += sums[i]

        total = sums[0]
        if total % 2 != 0:
            return False
        target = total // 2
        return any(sums[i] == target for i in range(1, len(sums)))
```

```java
class Solution {
    public boolean checkEqualTree(TreeNode root) {
        if (root == null) return false;

        List<TreeNode> nodes = new ArrayList<>();
        List<Integer> parents = new ArrayList<>();
        List<Long> sums = new ArrayList<>();
        nodes.add(root);
        parents.add(-1);

        for (int i = 0; i < nodes.size(); i++) {
            TreeNode node = nodes.get(i);
            sums.add((long) node.val);
            if (node.left != null) {
                nodes.add(node.left);
                parents.add(i);
            }
            if (node.right != null) {
                nodes.add(node.right);
                parents.add(i);
            }
        }

        for (int i = nodes.size() - 1; i > 0; i--) {
            int p = parents.get(i);
            sums.set(p, sums.get(p) + sums.get(i));
        }

        long total = sums.get(0);
        if (total % 2 != 0) return false;
        long target = total / 2;
        for (int i = 1; i < sums.size(); i++) {
            if (sums.get(i) == target) return true;
        }
        return false;
    }
}
```

```cpp
class Solution {
public:
    bool checkEqualTree(TreeNode* root) {
        if (!root) return false;

        vector<TreeNode*> nodes = {root};
        vector<int> parents = {-1};
        vector<long long> sums;

        for (int i = 0; i < (int)nodes.size(); i++) {
            TreeNode* node = nodes[i];
            sums.push_back(node->val);
            if (node->left) {
                nodes.push_back(node->left);
                parents.push_back(i);
            }
            if (node->right) {
                nodes.push_back(node->right);
                parents.push_back(i);
            }
        }

        for (int i = (int)nodes.size() - 1; i > 0; i--) {
            sums[parents[i]] += sums[i];
        }

        long long total = sums[0];
        if (total % 2 != 0) return false;
        long long target = total / 2;
        for (int i = 1; i < (int)sums.size(); i++) {
            if (sums[i] == target) return true;
        }
        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {TreeNode} root
     * @return {boolean}
     */
    checkEqualTree(root) {
        if (root === null) return false;

        const nodes = [root];
        const parents = [-1];
        const sums = [];

        for (let i = 0; i < nodes.length; i++) {
            const node = nodes[i];
            sums.push(node.val);
            if (node.left !== null) {
                nodes.push(node.left);
                parents.push(i);
            }
            if (node.right !== null) {
                nodes.push(node.right);
                parents.push(i);
            }
        }

        for (let i = nodes.length - 1; i > 0; i--) {
            sums[parents[i]] += sums[i];
        }

        const total = sums[0];
        if (total % 2 !== 0) return false;
        const target = total / 2;
        for (let i = 1; i < sums.length; i++) {
            if (sums[i] === target) return true;
        }
        return false;
    }
}
```

```csharp
public class Solution {
    public bool CheckEqualTree(TreeNode root) {
        if (root == null) return false;

        List<TreeNode> nodes = new List<TreeNode> { root };
        List<int> parents = new List<int> { -1 };
        List<long> sums = new List<long>();

        for (int i = 0; i < nodes.Count; i++) {
            TreeNode node = nodes[i];
            sums.Add(node.val);
            if (node.left != null) {
                nodes.Add(node.left);
                parents.Add(i);
            }
            if (node.right != null) {
                nodes.Add(node.right);
                parents.Add(i);
            }
        }

        for (int i = nodes.Count - 1; i > 0; i--) {
            sums[parents[i]] += sums[i];
        }

        long total = sums[0];
        if (total % 2 != 0) return false;
        long target = total / 2;
        for (int i = 1; i < sums.Count; i++) {
            if (sums[i] == target) return true;
        }
        return false;
    }
}
```

```go
func checkEqualTree(root *TreeNode) bool {
    if root == nil {
        return false
    }

    nodes := []*TreeNode{root}
    parents := []int{-1}
    sums := []int64{}

    for i := 0; i < len(nodes); i++ {
        node := nodes[i]
        sums = append(sums, int64(node.Val))
        if node.Left != nil {
            nodes = append(nodes, node.Left)
            parents = append(parents, i)
        }
        if node.Right != nil {
            nodes = append(nodes, node.Right)
            parents = append(parents, i)
        }
    }

    for i := len(nodes) - 1; i > 0; i-- {
        sums[parents[i]] += sums[i]
    }

    total := sums[0]
    if total%2 != 0 {
        return false
    }
    target := total / 2
    for i := 1; i < len(sums); i++ {
        if sums[i] == target {
            return true
        }
    }
    return false
}
```

```kotlin
class Solution {
    fun checkEqualTree(root: TreeNode?): Boolean {
        if (root == null) return false

        val nodes = mutableListOf(root)
        val parents = mutableListOf(-1)
        val sums = mutableListOf<Long>()

        var i = 0
        while (i < nodes.size) {
            val node = nodes[i]
            sums.add(node.`val`.toLong())
            node.left?.let {
                nodes.add(it)
                parents.add(i)
            }
            node.right?.let {
                nodes.add(it)
                parents.add(i)
            }
            i++
        }

        for (j in nodes.lastIndex downTo 1) {
            sums[parents[j]] += sums[j]
        }

        val total = sums[0]
        if (total % 2L != 0L) return false
        val target = total / 2L
        for (j in 1 until sums.size) {
            if (sums[j] == target) return true
        }
        return false
    }
}
```

```swift
class Solution {
    func checkEqualTree(_ root: TreeNode?) -> Bool {
        guard let root = root else { return false }

        var nodes = [root]
        var parents = [-1]
        var sums = [Int]()

        var i = 0
        while i < nodes.count {
            let node = nodes[i]
            sums.append(node.val)
            if let left = node.left {
                nodes.append(left)
                parents.append(i)
            }
            if let right = node.right {
                nodes.append(right)
                parents.append(i)
            }
            i += 1
        }

        if nodes.count < 2 { return false }
        for j in stride(from: nodes.count - 1, through: 1, by: -1) {
            sums[parents[j]] += sums[j]
        }

        let total = sums[0]
        if total % 2 != 0 { return false }
        let target = total / 2
        for j in 1..<sums.count {
            if sums[j] == target { return true }
        }
        return false
    }
}
```

```rust
impl Solution {
    pub fn check_equal_tree(root: Option<Rc<RefCell<TreeNode>>>) -> bool {
        let Some(root_node) = root else {
            return false;
        };

        let mut nodes = vec![root_node];
        let mut parents = vec![0usize];
        let mut sums: Vec<i64> = Vec::new();

        let mut i = 0;
        while i < nodes.len() {
            let (val, left, right) = {
                let b = nodes[i].borrow();
                (b.val as i64, b.left.clone(), b.right.clone())
            };
            sums.push(val);
            if let Some(l) = left {
                nodes.push(l);
                parents.push(i);
            }
            if let Some(r) = right {
                nodes.push(r);
                parents.push(i);
            }
            i += 1;
        }

        for j in (1..nodes.len()).rev() {
            let val = sums[j];
            sums[parents[j]] += val;
        }

        let total = sums[0];
        if total % 2 != 0 {
            return false;
        }
        let target = total / 2;
        sums.iter().skip(1).any(|&s| s == target)
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode} root
     * @return {boolean}
     */
    checkEqualTree(root: TreeNode | null): boolean {
        if (root === null) return false;

        const nodes: TreeNode[] = [root];
        const parents: number[] = [-1];
        const sums: number[] = [];

        for (let i = 0; i < nodes.length; i++) {
            const node = nodes[i];
            sums.push(node.val);
            if (node.left !== null) {
                nodes.push(node.left);
                parents.push(i);
            }
            if (node.right !== null) {
                nodes.push(node.right);
                parents.push(i);
            }
        }

        for (let i = nodes.length - 1; i > 0; i--) {
            sums[parents[i]] += sums[i];
        }

        const total = sums[0];
        if (total % 2 !== 0) return false;
        const target = total / 2;
        for (let i = 1; i < sums.length; i++) {
            if (sums[i] === target) return true;
        }
        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the binary tree.

---

## Common Pitfalls

### Including the Root's Subtree Sum When `total == 0`

When the entire tree sums to `0` (for example, `[0, 1, -1]`), `total / 2` is also `0`. If you leave the root's sum inside the candidate set, you will falsely match the whole tree even though no edge splits it into two non-empty zero-sum parts; always exclude the root's sum before searching.

### Checking `total % 2 == 1` for Odd Negative Sums

In C++, Java, C#, Go, Kotlin, Swift, and Rust, `-3 % 2` evaluates to `-1`, not `1`. Checking `total % 2 == 1` would wrongly treat odd negative totals as even; always check `total % 2 != 0`.

### Overflowing the Call Stack on Skewed Trees

With up to $10^4$ nodes, a single-chain tree reaches depth $10^4$, which exceeds Python's default recursion limit and can trigger stack overflow errors. An iterative postorder DFS or BFS with bottom-up accumulation runs safely on any tree shape.
