## Prerequisites

- **Depth-first search** — Visit the children of a node before returning to its parent.
- **Backtracking** — Undo the current choice when leaving a branch.

---

## 1. Backtracking With a Running Remainder

### Intuition

Subtract each visited value from the amount still needed. The remainder tells us whether a path has the right sum. Even if it becomes zero, we must reach a leaf before recording a result. Negative values mean an overshoot can still lead to a match.

Maintain one path of values. A child temporarily extends its parent’s path and removes its contribution when returning. Only a matching leaf needs a separate copy.

### Walkthrough

With root `6` and target `10`, we need `4` more. Visiting `3` and then `1` completes the sum at a leaf, so we record `[6,3,1]`. We undo those choices before exploring `4` on the other side. The remainder is zero there, but `4` has a child. Following that child, `0`, gives the second path `[6,4,0]`.

### Algorithm

1. Start with an empty path and a remainder equal to `targetSum`.
2. On entry to a node, append its value and subtract it from the remainder.
3. Copy the path into the answer only at a leaf with a zero remainder.
4. Explore both children with the updated remainder and remove the current value before returning.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def pathSum(self, root: Optional[TreeNode], targetSum: int) -> List[List[int]]:
        result, path = [], []

        def visit(node, remaining):
            if not node:
                return
            path.append(node.val)
            remaining -= node.val
            if not node.left and not node.right and remaining == 0:
                result.append(path.copy())
            visit(node.left, remaining)
            visit(node.right, remaining)
            path.pop()

        visit(root, targetSum)
        return result
```

```java
/**
 * public static class TreeNode {
 *     int val;
 *     TreeNode left, right;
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
    public List<List<Integer>> pathSum(TreeNode root, int targetSum) {
        List<List<Integer>> result = new ArrayList<>();
        visit(root, targetSum, new ArrayList<>(), result);
        return result;
    }

    private void visit(TreeNode node, int remaining, List<Integer> path, List<List<Integer>> result) {
        if (node == null) return;
        path.add(node.val);
        remaining -= node.val;
        if (node.left == null && node.right == null && remaining == 0) {
            result.add(new ArrayList<>(path));
        }
        visit(node.left, remaining, path, result);
        visit(node.right, remaining, path, result);
        path.remove(path.size() - 1);
    }
}
```

```cpp
/**
 * struct TreeNode {
 *     int val;
 *     TreeNode* left;
 *     TreeNode* right;
 *     TreeNode(int val = 0, TreeNode* left = nullptr, TreeNode* right = nullptr)
 *         : val(val), left(left), right(right) {}
 * };
 */
class Solution {
public:
    vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
        vector<vector<int>> result;
        vector<int> path;
        function<void(TreeNode*, int)> visit = [&](TreeNode* node, int remaining) {
            if (!node) return;
            path.push_back(node->val);
            remaining -= node->val;
            if (!node->left && !node->right && remaining == 0) result.push_back(path);
            visit(node->left, remaining);
            visit(node->right, remaining);
            path.pop_back();
        };
        visit(root, targetSum);
        return result;
    }
};
```

```javascript
/**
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
     * @param {number} targetSum
     * @return {number[][]}
     */
    pathSum(root, targetSum) {
        const result = [],
            path = [];
        function visit(node, remaining) {
            if (!node) return;
            path.push(node.val);
            remaining -= node.val;
            if (!node.left && !node.right && remaining === 0)
                result.push([...path]);
            visit(node.left, remaining);
            visit(node.right, remaining);
            path.pop();
        }
        visit(root, targetSum);
        return result;
    }
}
```

```csharp
/**
 * public class TreeNode {
 *     public int val;
 *     public TreeNode left, right;
 *     public TreeNode(int val = 0, TreeNode left = null, TreeNode right = null) {
 *         this.val = val;
 *         this.left = left;
 *         this.right = right;
 *     }
 * }
 */
public class Solution {
    public IList<IList<int>> PathSum(TreeNode root, int targetSum) {
        var result = new List<IList<int>>();
        Visit(root, targetSum, new List<int>(), result);
        return result;
    }

    private void Visit(TreeNode node, int remaining, List<int> path, List<IList<int>> result) {
        if (node == null) return;
        path.Add(node.val);
        remaining -= node.val;
        if (node.left == null && node.right == null && remaining == 0) {
            result.Add(new List<int>(path));
        }
        Visit(node.left, remaining, path, result);
        Visit(node.right, remaining, path, result);
        path.RemoveAt(path.Count - 1);
    }
}
```

```go
/**
 * type TreeNode struct {
 *     Val int
 *     Left *TreeNode
 *     Right *TreeNode
 * }
 */
func pathSum(root *TreeNode, targetSum int) [][]int {
	result := [][]int{}
	path := []int{}
	var visit func(*TreeNode, int)
	visit = func(node *TreeNode, remaining int) {
		if node == nil {
			return
		}
		path = append(path, node.Val)
		remaining -= node.Val
		if node.Left == nil && node.Right == nil && remaining == 0 {
			result = append(result, append([]int{}, path...))
		}
		visit(node.Left, remaining)
		visit(node.Right, remaining)
		path = path[:len(path)-1]
	}
	visit(root, targetSum)
	return result
}
```

```kotlin
/**
 * class TreeNode(var `val`: Int) {
 *     var left: TreeNode? = null
 *     var right: TreeNode? = null
 * }
 */
class Solution {
    fun pathSum(root: TreeNode?, targetSum: Int): List<List<Int>> {
        val result = mutableListOf<List<Int>>()
        val path = mutableListOf<Int>()
        fun visit(node: TreeNode?, remaining: Int) {
            if (node == null) return
            path.add(node.`val`)
            val rest = remaining - node.`val`
            if (node.left == null && node.right == null && rest == 0) {
                result.add(path.toList())
            }
            visit(node.left, rest)
            visit(node.right, rest)
            path.removeAt(path.lastIndex)
        }
        visit(root, targetSum)
        return result
    }
}
```

```swift
/**
 * public class TreeNode {
 *     public var val: Int
 *     public var left: TreeNode?
 *     public var right: TreeNode?
 *     public init(_ val: Int = 0, _ left: TreeNode? = nil, _ right: TreeNode? = nil) {
 *         self.val = val
 *         self.left = left
 *         self.right = right
 *     }
 * }
 */
class Solution {
    func pathSum(_ root: TreeNode?, _ targetSum: Int) -> [[Int]] {
        var result = [[Int]](), path = [Int]()
        func visit(_ node: TreeNode?, _ remaining: Int) {
            guard let node = node else { return }
            path.append(node.val)
            let rest = remaining - node.val
            if node.left == nil && node.right == nil && rest == 0 {
                result.append(path)
            }
            visit(node.left, rest)
            visit(node.right, rest)
            path.removeLast()
        }
        visit(root, targetSum)
        return result
    }
}
```

```rust
/**
 * #[derive(PartialEq, Eq, Clone, Debug)]
 * pub struct TreeNode {
 *     pub val: i32,
 *     pub left: Option<Rc<RefCell<TreeNode>>>,
 *     pub right: Option<Rc<RefCell<TreeNode>>>,
 * }
 * impl TreeNode {
 *     pub fn new(val: i32) -> Self {
 *         Self { val, left: None, right: None }
 *     }
 * }
 */
impl Solution {
    pub fn path_sum(root: Option<Rc<RefCell<TreeNode>>>, target_sum: i32) -> Vec<Vec<i32>> {
        fn visit(
            node: &Option<Rc<RefCell<TreeNode>>>,
            remaining: i32,
            path: &mut Vec<i32>,
            result: &mut Vec<Vec<i32>>,
        ) {
            if let Some(node) = node {
                let node = node.borrow();
                let rest = remaining - node.val;
                path.push(node.val);
                if node.left.is_none() && node.right.is_none() && rest == 0 {
                    result.push(path.clone());
                }
                visit(&node.left, rest, path, result);
                visit(&node.right, rest, path, result);
                path.pop();
            }
        }
        let mut result = Vec::new();
        visit(&root, target_sum, &mut vec![], &mut result);
        result
    }
}
```

```typescript
/**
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
     * @param {number} targetSum
     * @return {number[][]}
     */
    pathSum(root: TreeNode | null, targetSum: number): number[][] {
        const result: number[][] = [],
            path: number[] = [];
        function visit(node: TreeNode | null, remaining: number) {
            if (!node) return;
            path.push(node.val);
            remaining -= node.val;
            if (!node.left && !node.right && remaining === 0)
                result.push([...path]);
            visit(node.left, remaining);
            visit(node.right, remaining);
            path.pop();
        }
        visit(root, targetSum);
        return result;
    }
}
```

::tabs-end

### Time & Space Complexity

- **Time complexity:** $O(n + L)$ where $L$ is the total length of the returned paths. Each node is visited once and each result is copied once.
- **Space complexity:** $O(h)$ for the recursion stack and current path of a tree with height $h$, plus $O(L)$ for the result.

---

## Common Pitfalls

Storing the same mutable list at each leaf causes later backtracking to change earlier results. Save a snapshot. Keep identical sequences when they come from distinct leaves.

A chain can be 5,000 nodes deep. The NeetCode Python runner sets the recursion limit to 10,000. When running locally with a smaller limit, use an explicit stack with entry and exit events so each exit removes the corresponding value from the path.
