## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Tree Traversals** - Performing iterative BFS (level-order) and postorder DFS traversals
- **Lowest Common Ancestor (LCA)** - Identifying the deepest node whose subtree contains a given set of target nodes
- **Hash Sets & Hash Maps** - Checking membership in $O(1)$ average time and storing per-node subtree counts

---

## 1. BFS + Bottom-Up Subtree Counting

### Intuition

By definition, the lowest common ancestor is the deepest node whose subtree contains all `k` requested nodes. If we traverse the tree level by level (BFS) and record visited nodes in an array, every parent appears before its children and nodes appear in non-decreasing depth order. Walking that array in reverse visits nodes from deepest to shallowest, letting us aggregate target counts bottom-up and return the very first node whose count reaches `k`.

### Algorithm

1. Insert the value of every node in `nodes` into a hash set `wanted`.
2. Run a BFS starting from `root`, appending each visited node to a list `order`.
3. Create a hash map `counts` mapping node values to the number of target nodes in their subtrees.
4. Iterate through `order` in reverse:
    - Initialize `count = 1` if `node.val` is in `wanted`, else `0`.
    - Add `counts[node.left.val]` if `node.left` exists, and `counts[node.right.val]` if `node.right` exists.
    - If `count == nodes.length`, return `node` immediately.
    - Store `counts[node.val] = count`.
5. Return `root`.

::tabs-start

```python
class Solution:
    def lowestCommonAncestor(self, root: TreeNode, nodes: List[TreeNode]) -> TreeNode:
        wanted = {node.val for node in nodes}
        order = [root]
        for node in order:
            if node.left:
                order.append(node.left)
            if node.right:
                order.append(node.right)

        counts = {}
        for node in reversed(order):
            count = 1 if node.val in wanted else 0
            if node.left:
                count += counts[node.left.val]
            if node.right:
                count += counts[node.right.val]
            if count == len(nodes):
                return node
            counts[node.val] = count

        return root
```

```java
class Solution {
    public TreeNode lowestCommonAncestor(TreeNode root, TreeNode[] nodes) {
        Set<Integer> wanted = new HashSet<>();
        for (TreeNode node : nodes) {
            wanted.add(node.val);
        }

        List<TreeNode> order = new ArrayList<>();
        order.add(root);
        for (int i = 0; i < order.size(); i++) {
            TreeNode node = order.get(i);
            if (node.left != null) order.add(node.left);
            if (node.right != null) order.add(node.right);
        }

        Map<Integer, Integer> counts = new HashMap<>();
        for (int i = order.size() - 1; i >= 0; i--) {
            TreeNode node = order.get(i);
            int count = wanted.contains(node.val) ? 1 : 0;
            if (node.left != null) count += counts.get(node.left.val);
            if (node.right != null) count += counts.get(node.right.val);
            if (count == nodes.length) {
                return node;
            }
            counts.put(node.val, count);
        }

        return root;
    }
}
```

```cpp
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, vector<TreeNode*>& nodes) {
        unordered_set<int> wanted;
        for (TreeNode* node : nodes) {
            wanted.insert(node->val);
        }

        vector<TreeNode*> order = {root};
        for (int i = 0; i < (int)order.size(); i++) {
            TreeNode* node = order[i];
            if (node->left) order.push_back(node->left);
            if (node->right) order.push_back(node->right);
        }

        unordered_map<int, int> counts;
        for (int i = (int)order.size() - 1; i >= 0; i--) {
            TreeNode* node = order[i];
            int count = wanted.count(node->val) ? 1 : 0;
            if (node->left) count += counts[node->left->val];
            if (node->right) count += counts[node->right->val];
            if (count == (int)nodes.size()) {
                return node;
            }
            counts[node->val] = count;
        }

        return root;
    }
};
```

```javascript
class Solution {
    /**
     * @param {TreeNode} root
     * @param {TreeNode[]} nodes
     * @return {TreeNode}
     */
    lowestCommonAncestor(root, nodes) {
        const wanted = new Set(nodes.map((node) => node.val));
        const order = [root];
        for (let i = 0; i < order.length; i++) {
            const node = order[i];
            if (node.left) order.push(node.left);
            if (node.right) order.push(node.right);
        }

        const counts = new Map();
        for (let i = order.length - 1; i >= 0; i--) {
            const node = order[i];
            let count = wanted.has(node.val) ? 1 : 0;
            if (node.left) count += counts.get(node.left.val);
            if (node.right) count += counts.get(node.right.val);
            if (count === nodes.length) {
                return node;
            }
            counts.set(node.val, count);
        }

        return root;
    }
}
```

```csharp
public class Solution {
    public TreeNode LowestCommonAncestor(TreeNode root, TreeNode[] nodes) {
        var wanted = new HashSet<int>();
        foreach (var node in nodes) {
            wanted.Add(node.val);
        }

        var order = new List<TreeNode> { root };
        for (int i = 0; i < order.Count; i++) {
            var node = order[i];
            if (node.left != null) order.Add(node.left);
            if (node.right != null) order.Add(node.right);
        }

        var counts = new Dictionary<int, int>();
        for (int i = order.Count - 1; i >= 0; i--) {
            var node = order[i];
            int count = wanted.Contains(node.val) ? 1 : 0;
            if (node.left != null) count += counts[node.left.val];
            if (node.right != null) count += counts[node.right.val];
            if (count == nodes.Length) {
                return node;
            }
            counts[node.val] = count;
        }

        return root;
    }
}
```

```go
func lowestCommonAncestor(root *TreeNode, nodes []*TreeNode) *TreeNode {
    wanted := make(map[int]bool, len(nodes))
    for _, node := range nodes {
        wanted[node.Val] = true
    }

    order := []*TreeNode{root}
    for i := 0; i < len(order); i++ {
        node := order[i]
        if node.Left != nil {
            order = append(order, node.Left)
        }
        if node.Right != nil {
            order = append(order, node.Right)
        }
    }

    counts := make(map[int]int, len(order))
    for i := len(order) - 1; i >= 0; i-- {
        node := order[i]
        count := 0
        if wanted[node.Val] {
            count++
        }
        if node.Left != nil {
            count += counts[node.Left.Val]
        }
        if node.Right != nil {
            count += counts[node.Right.Val]
        }
        if count == len(nodes) {
            return node
        }
        counts[node.Val] = count
    }

    return root
}
```

```kotlin
class Solution {
    fun lowestCommonAncestor(root: TreeNode?, nodes: Array<TreeNode>): TreeNode? {
        if (root == null) return null
        val wanted = HashSet<Int>(nodes.size)
        for (node in nodes) {
            wanted.add(node.`val`)
        }

        val order = mutableListOf(root)
        var i = 0
        while (i < order.size) {
            val node = order[i++]
            node.left?.let { order.add(it) }
            node.right?.let { order.add(it) }
        }

        val counts = HashMap<Int, Int>(order.size)
        for (idx in order.lastIndex downTo 0) {
            val node = order[idx]
            var count = if (node.`val` in wanted) 1 else 0
            node.left?.let { count += counts[it.`val`]!! }
            node.right?.let { count += counts[it.`val`]!! }
            if (count == nodes.size) {
                return node
            }
            counts[node.`val`] = count
        }

        return root
    }
}
```

```swift
class Solution {
    func lowestCommonAncestor(_ root: TreeNode?, _ nodes: [TreeNode]) -> TreeNode? {
        guard let root = root else { return nil }
        let wanted = Set(nodes.map { $0.val })

        var order = [root]
        var i = 0
        while i < order.count {
            let node = order[i]
            i += 1
            if let left = node.left { order.append(left) }
            if let right = node.right { order.append(right) }
        }

        var counts = [Int: Int]()
        for node in order.reversed() {
            var count = wanted.contains(node.val) ? 1 : 0
            if let left = node.left { count += counts[left.val]! }
            if let right = node.right { count += counts[right.val]! }
            if count == nodes.count {
                return node
            }
            counts[node.val] = count
        }

        return root
    }
}
```

```rust
impl Solution {
    pub fn lowest_common_ancestor(
        root: Option<Rc<RefCell<TreeNode>>>,
        nodes: Vec<Option<Rc<RefCell<TreeNode>>>>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let root_rc = root.clone()?;
        let wanted: HashSet<i32> = nodes
            .iter()
            .filter_map(|n| n.as_ref().map(|rc| rc.borrow().val))
            .collect();

        let mut order = vec![root_rc];
        let mut i = 0;
        while i < order.len() {
            let node = order[i].clone();
            let borrowed = node.borrow();
            if let Some(left) = &borrowed.left {
                order.push(left.clone());
            }
            if let Some(right) = &borrowed.right {
                order.push(right.clone());
            }
            i += 1;
        }

        let mut counts = HashMap::<i32, usize>::with_capacity(order.len());
        for node in order.into_iter().rev() {
            let borrowed = node.borrow();
            let mut count = usize::from(wanted.contains(&borrowed.val));
            if let Some(left) = &borrowed.left {
                count += counts[&left.borrow().val];
            }
            if let Some(right) = &borrowed.right {
                count += counts[&right.borrow().val];
            }
            if count == nodes.len() {
                return Some(node.clone());
            }
            counts.insert(borrowed.val, count);
        }

        root
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode | null} root
     * @param {TreeNode[]} nodes
     * @return {TreeNode | null}
     */
    lowestCommonAncestor(
        root: TreeNode | null,
        nodes: TreeNode[],
    ): TreeNode | null {
        if (root === null) return null;
        const wanted = new Set<number>(nodes.map((node) => node.val));
        const order: TreeNode[] = [root];
        for (let i = 0; i < order.length; i++) {
            const node = order[i];
            if (node.left) order.push(node.left);
            if (node.right) order.push(node.right);
        }

        const counts = new Map<number, number>();
        for (let i = order.length - 1; i >= 0; i--) {
            const node = order[i];
            let count = wanted.has(node.val) ? 1 : 0;
            if (node.left) count += counts.get(node.left.val)!;
            if (node.right) count += counts.get(node.right.val)!;
            if (count === nodes.length) {
                return node;
            }
            counts.set(node.val, count);
        }

        return root;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the binary tree.

---

## 2. Iterative Postorder DFS with Pruning (Optimal Space)

### Intuition

Because every node in `nodes` is guaranteed to exist in the tree, we never need to explore below a target node: if all other targets lie in its subtree, it is the LCA; if another target lies elsewhere, returning this node notifies ancestors that this branch contains at least one target. Whenever both the left and right subtrees return non-null nodes, the current node is the merge point (LCA). Simulating this postorder DFS with an explicit stack avoids storing a full $O(n)$ node map while preventing call stack overflow on skewed trees of depth `10,000`.

### Algorithm

1. Insert the value of every node in `nodes` into a hash set `wanted`.
2. Initialize an explicit traversal stack with `(root, false)` and a `results` stack to hold subtree return values.
3. While the traversal stack is not empty, pop `(node, visited)`:
    - If `node` is `null` or `node.val` is in `wanted`, push `node` onto `results` (pruning `node`'s subtree).
    - Else if `visited` is `false`, push `(node, true)`, then `(node.right, false)`, then `(node.left, false)` onto the traversal stack.
    - Else (`visited` is `true`), pop `rightRes` and `leftRes` from `results`:
        - If both `leftRes` and `rightRes` are non-null, push `node` onto `results`.
        - Otherwise push whichever of `leftRes` or `rightRes` is non-null (or `null` if both are `null`).
4. Return the single remaining node on `results`.

::tabs-start

```python
class Solution:
    def lowestCommonAncestor(self, root: TreeNode, nodes: List[TreeNode]) -> TreeNode:
        wanted = {node.val for node in nodes}
        stack = [(root, False)]
        results = []

        while stack:
            node, visited = stack.pop()
            if node is None or node.val in wanted:
                results.append(node)
            elif not visited:
                stack.append((node, True))
                stack.append((node.right, False))
                stack.append((node.left, False))
            else:
                right_res = results.pop()
                left_res = results.pop()
                if left_res and right_res:
                    results.append(node)
                else:
                    results.append(left_res or right_res)

        return results[-1]
```

```java
class Solution {
    public TreeNode lowestCommonAncestor(TreeNode root, TreeNode[] nodes) {
        Set<Integer> wanted = new HashSet<>();
        for (TreeNode node : nodes) {
            wanted.add(node.val);
        }

        List<TreeNode> nodeStack = new ArrayList<>();
        List<Boolean> visitedStack = new ArrayList<>();
        List<TreeNode> results = new ArrayList<>();
        nodeStack.add(root);
        visitedStack.add(false);

        while (!nodeStack.isEmpty()) {
            int last = nodeStack.size() - 1;
            TreeNode node = nodeStack.remove(last);
            boolean visited = visitedStack.remove(last);

            if (node == null || wanted.contains(node.val)) {
                results.add(node);
            } else if (!visited) {
                nodeStack.add(node);
                visitedStack.add(true);
                nodeStack.add(node.right);
                visitedStack.add(false);
                nodeStack.add(node.left);
                visitedStack.add(false);
            } else {
                TreeNode rightRes = results.remove(results.size() - 1);
                TreeNode leftRes = results.remove(results.size() - 1);
                if (leftRes != null && rightRes != null) {
                    results.add(node);
                } else {
                    results.add(leftRes != null ? leftRes : rightRes);
                }
            }
        }

        return results.get(results.size() - 1);
    }
}
```

```cpp
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, vector<TreeNode*>& nodes) {
        unordered_set<int> wanted;
        for (TreeNode* node : nodes) {
            wanted.insert(node->val);
        }

        vector<pair<TreeNode*, bool>> stack = {{root, false}};
        vector<TreeNode*> results;

        while (!stack.empty()) {
            auto [node, visited] = stack.back();
            stack.pop_back();

            if (!node || wanted.count(node->val)) {
                results.push_back(node);
            } else if (!visited) {
                stack.push_back({node, true});
                stack.push_back({node->right, false});
                stack.push_back({node->left, false});
            } else {
                TreeNode* rightRes = results.back();
                results.pop_back();
                TreeNode* leftRes = results.back();
                results.pop_back();
                if (leftRes && rightRes) {
                    results.push_back(node);
                } else {
                    results.push_back(leftRes ? leftRes : rightRes);
                }
            }
        }

        return results.back();
    }
};
```

```javascript
class Solution {
    /**
     * @param {TreeNode} root
     * @param {TreeNode[]} nodes
     * @return {TreeNode}
     */
    lowestCommonAncestor(root, nodes) {
        const wanted = new Set(nodes.map((node) => node.val));
        const stack = [[root, false]];
        const results = [];

        while (stack.length > 0) {
            const [node, visited] = stack.pop();
            if (node === null || wanted.has(node.val)) {
                results.push(node);
            } else if (!visited) {
                stack.push([node, true]);
                stack.push([node.right, false]);
                stack.push([node.left, false]);
            } else {
                const rightRes = results.pop();
                const leftRes = results.pop();
                if (leftRes !== null && rightRes !== null) {
                    results.push(node);
                } else {
                    results.push(leftRes !== null ? leftRes : rightRes);
                }
            }
        }

        return results[results.length - 1];
    }
}
```

```csharp
public class Solution {
    public TreeNode LowestCommonAncestor(TreeNode root, TreeNode[] nodes) {
        var wanted = new HashSet<int>();
        foreach (var node in nodes) {
            wanted.Add(node.val);
        }

        var stack = new Stack<(TreeNode node, bool visited)>();
        var results = new Stack<TreeNode>();
        stack.Push((root, false));

        while (stack.Count > 0) {
            var (node, visited) = stack.Pop();
            if (node == null || wanted.Contains(node.val)) {
                results.Push(node);
            } else if (!visited) {
                stack.Push((node, true));
                stack.Push((node.right, false));
                stack.Push((node.left, false));
            } else {
                TreeNode rightRes = results.Pop();
                TreeNode leftRes = results.Pop();
                if (leftRes != null && rightRes != null) {
                    results.Push(node);
                } else {
                    results.Push(leftRes ?? rightRes);
                }
            }
        }

        return results.Peek();
    }
}
```

```go
func lowestCommonAncestor(root *TreeNode, nodes []*TreeNode) *TreeNode {
    wanted := make(map[int]bool, len(nodes))
    for _, node := range nodes {
        wanted[node.Val] = true
    }

    type frame struct {
        node    *TreeNode
        visited bool
    }

    stack := []frame{{root, false}}
    results := []*TreeNode{}

    for len(stack) > 0 {
        f := stack[len(stack)-1]
        stack = stack[:len(stack)-1]

        if f.node == nil || wanted[f.node.Val] {
            results = append(results, f.node)
        } else if !f.visited {
            stack = append(stack,
                frame{f.node, true},
                frame{f.node.Right, false},
                frame{f.node.Left, false},
            )
        } else {
            rightRes := results[len(results)-1]
            leftRes := results[len(results)-2]
            results = results[:len(results)-2]
            if leftRes != nil && rightRes != nil {
                results = append(results, f.node)
            } else if leftRes != nil {
                results = append(results, leftRes)
            } else {
                results = append(results, rightRes)
            }
        }
    }

    return results[len(results)-1]
}
```

```kotlin
class Solution {
    fun lowestCommonAncestor(root: TreeNode?, nodes: Array<TreeNode>): TreeNode? {
        val wanted = HashSet<Int>(nodes.size)
        for (node in nodes) {
            wanted.add(node.`val`)
        }

        val nodeStack = mutableListOf<TreeNode?>(root)
        val visitedStack = mutableListOf(false)
        val results = mutableListOf<TreeNode?>()

        while (nodeStack.isNotEmpty()) {
            val last = nodeStack.lastIndex
            val node = nodeStack.removeAt(last)
            val visited = visitedStack.removeAt(last)

            if (node == null || node.`val` in wanted) {
                results.add(node)
            } else if (!visited) {
                nodeStack.add(node)
                visitedStack.add(true)
                nodeStack.add(node.right)
                visitedStack.add(false)
                nodeStack.add(node.left)
                visitedStack.add(false)
            } else {
                val rightRes = results.removeAt(results.lastIndex)
                val leftRes = results.removeAt(results.lastIndex)
                if (leftRes != null && rightRes != null) {
                    results.add(node)
                } else {
                    results.add(leftRes ?: rightRes)
                }
            }
        }

        return results.last()
    }
}
```

```swift
class Solution {
    func lowestCommonAncestor(_ root: TreeNode?, _ nodes: [TreeNode]) -> TreeNode? {
        let wanted = Set(nodes.map { $0.val })
        var stack: [(TreeNode?, Bool)] = [(root, false)]
        var results = [TreeNode?]()

        while let (node, visited) = stack.popLast() {
            guard let curr = node else {
                results.append(nil)
                continue
            }
            if wanted.contains(curr.val) {
                results.append(curr)
            } else if !visited {
                stack.append((curr, true))
                stack.append((curr.right, false))
                stack.append((curr.left, false))
            } else {
                let rightRes = results.removeLast()
                let leftRes = results.removeLast()
                if leftRes != nil && rightRes != nil {
                    results.append(curr)
                } else {
                    results.append(leftRes ?? rightRes)
                }
            }
        }

        return results.last ?? nil
    }
}
```

```rust
impl Solution {
    pub fn lowest_common_ancestor(
        root: Option<Rc<RefCell<TreeNode>>>,
        nodes: Vec<Option<Rc<RefCell<TreeNode>>>>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let wanted: HashSet<i32> = nodes
            .iter()
            .filter_map(|n| n.as_ref().map(|rc| rc.borrow().val))
            .collect();

        let mut stack: Vec<(Option<Rc<RefCell<TreeNode>>>, bool)> = vec![(root, false)];
        let mut results: Vec<Option<Rc<RefCell<TreeNode>>>> = Vec::new();

        while let Some((node_opt, visited)) = stack.pop() {
            match node_opt {
                None => results.push(None),
                Some(node) => {
                    if wanted.contains(&node.borrow().val) {
                        results.push(Some(node));
                    } else if !visited {
                        let left = node.borrow().left.clone();
                        let right = node.borrow().right.clone();
                        stack.push((Some(node), true));
                        stack.push((right, false));
                        stack.push((left, false));
                    } else {
                        let right_res = results.pop().unwrap();
                        let left_res = results.pop().unwrap();
                        if left_res.is_some() && right_res.is_some() {
                            results.push(Some(node));
                        } else {
                            results.push(left_res.or(right_res));
                        }
                    }
                }
            }
        }

        results.pop().flatten()
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode | null} root
     * @param {TreeNode[]} nodes
     * @return {TreeNode | null}
     */
    lowestCommonAncestor(
        root: TreeNode | null,
        nodes: TreeNode[],
    ): TreeNode | null {
        const wanted = new Set<number>(nodes.map((node) => node.val));
        const stack: [TreeNode | null, boolean][] = [[root, false]];
        const results: (TreeNode | null)[] = [];

        while (stack.length > 0) {
            const [node, visited] = stack.pop()!;
            if (node === null || wanted.has(node.val)) {
                results.push(node);
            } else if (!visited) {
                stack.push([node, true]);
                stack.push([node.right, false]);
                stack.push([node.left, false]);
            } else {
                const rightRes = results.pop()!;
                const leftRes = results.pop()!;
                if (leftRes !== null && rightRes !== null) {
                    results.push(node);
                } else {
                    results.push(leftRes !== null ? leftRes : rightRes);
                }
            }
        }

        return results[results.length - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(h + k)$

> Where $n$ is the number of nodes in the tree, $h$ is the height of the tree ($O(n)$ in the worst case), and $k$ is the number of nodes in `nodes`.

---

## Common Pitfalls

### Running Pairwise LCA Repeatedly

Calling a two-node LCA function in a loop for each of the `k` requested nodes takes $O(n \cdot k)$ time, which can degrade to $10^8$ operations when $n = 10{,}000$ and $k = 10{,}000$. Converting `nodes` into a hash set solves the problem for all `k` targets in a single $O(n)$ traversal.

### Recursive Stack Overflow on Skewed Trees

With up to `10,000` nodes, a chain-shaped tree reaches depth `10,000`, which exceeds default recursion limits in languages such as Python. Implementing BFS or iterative postorder DFS with an explicit stack handles worst-case tree heights reliably.

### Pushing `null` into Java's `ArrayDeque`

In Java, `ArrayDeque` throws a `NullPointerException` if you push `null` onto it. When simulating postorder DFS with nullable results, use `ArrayList` (or filter nulls before pushing) instead of `ArrayDeque`.
