## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Trees** - Each node has a value and up to two children, and a leaf has none
- **Depth First Search (DFS)** - Visiting every node while carrying its depth down the recursion
- **Breadth First Search (BFS)** - Processing a tree one level at a time with a queue

---

## 1. Depth First Search

### Intuition

The deepest leaves are exactly the nodes that sit on the last level of the tree, so we only need to find the largest depth and add up every node at that depth. A node on the last level can never have children, which means it is automatically a leaf.

We can do this in a single DFS by tracking the deepest depth seen so far and a running `total` for that depth. When we reach a node deeper than anything before, the old total no longer matters, so we restart it with this node's value. When we reach a node at the same depth, we add it to the total.

### Algorithm

1. Keep two variables: `maxDepth = -1` and `total = 0`.
2. Run a DFS from the root with `depth = 0`. For each non-null node:
    - If `depth > maxDepth`, set `maxDepth = depth` and `total = node.val`.
    - Otherwise, if `depth == maxDepth`, add `node.val` to `total`.
    - Recurse into the left and right children with `depth + 1`.
3. After the DFS finishes, `total` is the sum of the values on the deepest level. Return it.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right

class Solution:
    def deepestLeavesSum(self, root: Optional[TreeNode]) -> int:
        max_depth = -1
        total = 0

        def dfs(node, depth):
            nonlocal max_depth, total
            if not node:
                return

            if depth > max_depth:
                max_depth = depth
                total = node.val
            elif depth == max_depth:
                total += node.val

            dfs(node.left, depth + 1)
            dfs(node.right, depth + 1)

        dfs(root, 0)
        return total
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
    private int maxDepth;
    private int total;

    public int deepestLeavesSum(TreeNode root) {
        maxDepth = -1;
        total = 0;
        dfs(root, 0);
        return total;
    }

    private void dfs(TreeNode node, int depth) {
        if (node == null) {
            return;
        }

        if (depth > maxDepth) {
            maxDepth = depth;
            total = node.val;
        } else if (depth == maxDepth) {
            total += node.val;
        }

        dfs(node.left, depth + 1);
        dfs(node.right, depth + 1);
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
    int deepestLeavesSum(TreeNode* root) {
        maxDepth = -1;
        total = 0;
        dfs(root, 0);
        return total;
    }

private:
    int maxDepth;
    int total;

    void dfs(TreeNode* node, int depth) {
        if (!node) {
            return;
        }

        if (depth > maxDepth) {
            maxDepth = depth;
            total = node->val;
        } else if (depth == maxDepth) {
            total += node->val;
        }

        dfs(node->left, depth + 1);
        dfs(node->right, depth + 1);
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
    deepestLeavesSum(root) {
        let maxDepth = -1;
        let total = 0;

        const dfs = (node, depth) => {
            if (!node) {
                return;
            }

            if (depth > maxDepth) {
                maxDepth = depth;
                total = node.val;
            } else if (depth === maxDepth) {
                total += node.val;
            }

            dfs(node.left, depth + 1);
            dfs(node.right, depth + 1);
        };

        dfs(root, 0);
        return total;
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
    private int maxDepth;
    private int total;

    public int DeepestLeavesSum(TreeNode root) {
        maxDepth = -1;
        total = 0;
        Dfs(root, 0);
        return total;
    }

    private void Dfs(TreeNode node, int depth) {
        if (node == null) {
            return;
        }

        if (depth > maxDepth) {
            maxDepth = depth;
            total = node.val;
        } else if (depth == maxDepth) {
            total += node.val;
        }

        Dfs(node.left, depth + 1);
        Dfs(node.right, depth + 1);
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
func deepestLeavesSum(root *TreeNode) int {
    maxDepth := -1
    total := 0

    var dfs func(node *TreeNode, depth int)
    dfs = func(node *TreeNode, depth int) {
        if node == nil {
            return
        }

        if depth > maxDepth {
            maxDepth = depth
            total = node.Val
        } else if depth == maxDepth {
            total += node.Val
        }

        dfs(node.Left, depth+1)
        dfs(node.Right, depth+1)
    }

    dfs(root, 0)
    return total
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
    fun deepestLeavesSum(root: TreeNode?): Int {
        var maxDepth = -1
        var total = 0

        fun dfs(node: TreeNode?, depth: Int) {
            if (node == null) return

            if (depth > maxDepth) {
                maxDepth = depth
                total = node.`val`
            } else if (depth == maxDepth) {
                total += node.`val`
            }

            dfs(node.left, depth + 1)
            dfs(node.right, depth + 1)
        }

        dfs(root, 0)
        return total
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
    func deepestLeavesSum(_ root: TreeNode?) -> Int {
        var maxDepth = -1
        var total = 0

        func dfs(_ node: TreeNode?, _ depth: Int) {
            guard let node = node else { return }

            if depth > maxDepth {
                maxDepth = depth
                total = node.val
            } else if depth == maxDepth {
                total += node.val
            }

            dfs(node.left, depth + 1)
            dfs(node.right, depth + 1)
        }

        dfs(root, 0)
        return total
    }
}
```

```rust
impl Solution {
    pub fn deepest_leaves_sum(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        let mut max_depth = -1;
        let mut total = 0;
        Self::dfs(&root, 0, &mut max_depth, &mut total);
        total
    }

    fn dfs(node: &Option<Rc<RefCell<TreeNode>>>, depth: i32, max_depth: &mut i32, total: &mut i32) {
        if let Some(n) = node {
            let n = n.borrow();
            if depth > *max_depth {
                *max_depth = depth;
                *total = n.val;
            } else if depth == *max_depth {
                *total += n.val;
            }

            Self::dfs(&n.left, depth + 1, max_depth, total);
            Self::dfs(&n.right, depth + 1, max_depth, total);
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode} root
     * @return {number}
     */
    deepestLeavesSum(root: TreeNode | null): number {
        let maxDepth = -1;
        let total = 0;

        const dfs = (node: TreeNode | null, depth: number): void => {
            if (!node) {
                return;
            }

            if (depth > maxDepth) {
                maxDepth = depth;
                total = node.val;
            } else if (depth === maxDepth) {
                total += node.val;
            }

            dfs(node.left, depth + 1);
            dfs(node.right, depth + 1);
        };

        dfs(root, 0);
        return total;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(h)$

> Where $n$ is the number of nodes in the tree and $h$ is its height. The recursion stack uses $O(h)$ space, which is $O(n)$ for a skewed tree.

---

## 2. Breadth First Search

### Intuition

A BFS visits the tree one level at a time, and the very last level it processes is the deepest one. So we can sum the values of each level as we go and simply keep the sum of the final level.

At the start of every round the queue holds exactly the nodes of one level. We reset the sum to zero, add up that level while pushing its children for the next round, and when the queue is finally empty the sum we computed last belongs to the deepest level.

### Algorithm

1. Put the root into a queue and set `levelSum = 0`.
2. While the queue is not empty:
    - Reset `levelSum = 0`.
    - Take the current size of the queue, which is the number of nodes on this level.
    - Pop that many nodes, add each value to `levelSum`, and push its non-null children.
3. When the loop ends, `levelSum` holds the sum of the last level. Return it.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right

class Solution:
    def deepestLeavesSum(self, root: Optional[TreeNode]) -> int:
        q = deque([root])
        level_sum = 0

        while q:
            level_sum = 0
            for _ in range(len(q)):
                node = q.popleft()
                level_sum += node.val
                if node.left:
                    q.append(node.left)
                if node.right:
                    q.append(node.right)

        return level_sum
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
    public int deepestLeavesSum(TreeNode root) {
        Queue<TreeNode> q = new LinkedList<>();
        q.offer(root);
        int levelSum = 0;

        while (!q.isEmpty()) {
            levelSum = 0;
            for (int i = q.size(); i > 0; i--) {
                TreeNode node = q.poll();
                levelSum += node.val;
                if (node.left != null) {
                    q.offer(node.left);
                }
                if (node.right != null) {
                    q.offer(node.right);
                }
            }
        }

        return levelSum;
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
    int deepestLeavesSum(TreeNode* root) {
        queue<TreeNode*> q;
        q.push(root);
        int levelSum = 0;

        while (!q.empty()) {
            levelSum = 0;
            for (int i = q.size(); i > 0; i--) {
                TreeNode* node = q.front();
                q.pop();
                levelSum += node->val;
                if (node->left) {
                    q.push(node->left);
                }
                if (node->right) {
                    q.push(node->right);
                }
            }
        }

        return levelSum;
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
    deepestLeavesSum(root) {
        let level = [root];
        let levelSum = 0;

        while (level.length > 0) {
            levelSum = 0;
            const next = [];
            for (const node of level) {
                levelSum += node.val;
                if (node.left) {
                    next.push(node.left);
                }
                if (node.right) {
                    next.push(node.right);
                }
            }
            level = next;
        }

        return levelSum;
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
    public int DeepestLeavesSum(TreeNode root) {
        Queue<TreeNode> q = new Queue<TreeNode>();
        q.Enqueue(root);
        int levelSum = 0;

        while (q.Count > 0) {
            levelSum = 0;
            for (int i = q.Count; i > 0; i--) {
                TreeNode node = q.Dequeue();
                levelSum += node.val;
                if (node.left != null) {
                    q.Enqueue(node.left);
                }
                if (node.right != null) {
                    q.Enqueue(node.right);
                }
            }
        }

        return levelSum;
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
func deepestLeavesSum(root *TreeNode) int {
    level := []*TreeNode{root}
    levelSum := 0

    for len(level) > 0 {
        levelSum = 0
        var next []*TreeNode
        for _, node := range level {
            levelSum += node.Val
            if node.Left != nil {
                next = append(next, node.Left)
            }
            if node.Right != nil {
                next = append(next, node.Right)
            }
        }
        level = next
    }

    return levelSum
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
    fun deepestLeavesSum(root: TreeNode?): Int {
        val q: ArrayDeque<TreeNode> = ArrayDeque()
        q.add(root!!)
        var levelSum = 0

        while (q.isNotEmpty()) {
            levelSum = 0
            repeat(q.size) {
                val node = q.removeFirst()
                levelSum += node.`val`
                node.left?.let { q.add(it) }
                node.right?.let { q.add(it) }
            }
        }

        return levelSum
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
    func deepestLeavesSum(_ root: TreeNode?) -> Int {
        guard let root = root else { return 0 }
        var level = [root]
        var levelSum = 0

        while !level.isEmpty {
            levelSum = 0
            var next = [TreeNode]()
            for node in level {
                levelSum += node.val
                if let left = node.left {
                    next.append(left)
                }
                if let right = node.right {
                    next.append(right)
                }
            }
            level = next
        }

        return levelSum
    }
}
```

```rust
impl Solution {
    pub fn deepest_leaves_sum(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        let mut q: VecDeque<Rc<RefCell<TreeNode>>> = VecDeque::new();
        if let Some(node) = root {
            q.push_back(node);
        }
        let mut level_sum = 0;

        while !q.is_empty() {
            level_sum = 0;
            for _ in 0..q.len() {
                let node = q.pop_front().unwrap();
                let node = node.borrow();
                level_sum += node.val;
                if let Some(left) = &node.left {
                    q.push_back(left.clone());
                }
                if let Some(right) = &node.right {
                    q.push_back(right.clone());
                }
            }
        }

        level_sum
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode} root
     * @return {number}
     */
    deepestLeavesSum(root: TreeNode | null): number {
        let level: TreeNode[] = [root!];
        let levelSum = 0;

        while (level.length > 0) {
            levelSum = 0;
            const next: TreeNode[] = [];
            for (const node of level) {
                levelSum += node.val;
                if (node.left) {
                    next.push(node.left);
                }
                if (node.right) {
                    next.push(node.right);
                }
            }
            level = next;
        }

        return levelSum;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(w)$

> Where $n$ is the number of nodes in the tree and $w$ is the maximum width of the tree, which is $O(n)$ in the worst case.

---

## Common Pitfalls

### Summing Every Leaf

A leaf that is not on the last level must not be counted. In `[4,2,9,1]`, node `9` is a leaf, but node `1` sits one level deeper, so the answer is `1`, not `10`. Compare depths, not just "has no children".

### Not Resetting the Total on a Deeper Level

If you keep adding values when a deeper level appears without clearing the sum collected so far, shallower levels leak into the answer. Replace the total with the new node's value when you find a greater depth, or reset it at the start of every BFS round.

### Forgetting That the Tree Can Be a Chain

With up to $10^4$ nodes the tree can be a single path, so recursive DFS may go $10^4$ levels deep. That is past CPython's default recursion limit of `1000`, so the recursive version needs a raised limit (NeetCode's Python runner raises it for this problem), and deep recursion can also overflow a small default stack in other languages. BFS has no such limit.
