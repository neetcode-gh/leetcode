## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search Tree (BST) Properties** - Knowing that left subtrees contain smaller values and right subtrees contain larger values
- **Recursion on Trees** - Returning structured results from recursive calls and re-wiring child pointers on the way back up
- **Dummy Head Pointers** - Building two separate linked or tree structures iteratively without special-casing empty roots

---

## 1. Recursion (DFS)

### Intuition

Because the tree is a BST, comparing `root.val` with `target` immediately classifies `root` and one of its entire subtrees:
- If `root.val <= target`, then `root` and every node in `root.left` belong to the `<= target` tree. Only `root.right` may straddle `target`, so we recursively split `root.right`, attach the smaller piece back as `root.right`, and return `[root, larger]`.
- If `root.val > target`, then `root` and every node in `root.right` belong to the `> target` tree. Only `root.left` may straddle `target`, so we recursively split `root.left`, attach the larger piece back as `root.left`, and return `[smaller, root]`.

### Algorithm

1. Base case: if `root` is `null`, return `[null, null]`.
2. If `root.val <= target`:
    - Recursively call `[small, large] = splitBST(root.right, target)`.
    - Set `root.right = small`.
    - Return `[root, large]`.
3. Else (`root.val > target`):
    - Recursively call `[small, large] = splitBST(root.left, target)`.
    - Set `root.left = large`.
    - Return `[small, root]`.

::tabs-start

```python
class Solution:
    def splitBST(self, root: Optional[TreeNode], target: int) -> List[Optional[TreeNode]]:
        if root is None:
            return [None, None]
        if root.val <= target:
            small, large = self.splitBST(root.right, target)
            root.right = small
            return [root, large]
        small, large = self.splitBST(root.left, target)
        root.left = large
        return [small, root]
```

```java
class Solution {
    public List<TreeNode> splitBST(TreeNode root, int target) {
        if (root == null) {
            return Arrays.asList(null, null);
        }
        if (root.val <= target) {
            List<TreeNode> pair = splitBST(root.right, target);
            root.right = pair.get(0);
            return Arrays.asList(root, pair.get(1));
        }
        List<TreeNode> pair = splitBST(root.left, target);
        root.left = pair.get(1);
        return Arrays.asList(pair.get(0), root);
    }
}
```

```cpp
class Solution {
public:
    vector<TreeNode*> splitBST(TreeNode* root, int target) {
        if (!root) {
            return {nullptr, nullptr};
        }
        if (root->val <= target) {
            vector<TreeNode*> pair = splitBST(root->right, target);
            root->right = pair[0];
            return {root, pair[1]};
        }
        vector<TreeNode*> pair = splitBST(root->left, target);
        root->left = pair[1];
        return {pair[0], root};
    }
};
```

```javascript
class Solution {
    /**
     * @param {TreeNode} root
     * @param {number} target
     * @return {TreeNode[]}
     */
    splitBST(root, target) {
        if (root === null) {
            return [null, null];
        }
        if (root.val <= target) {
            const [small, large] = this.splitBST(root.right, target);
            root.right = small;
            return [root, large];
        }
        const [small, large] = this.splitBST(root.left, target);
        root.left = large;
        return [small, root];
    }
}
```

```csharp
public class Solution {
    public IList<TreeNode> SplitBST(TreeNode root, int target) {
        if (root == null) {
            return new List<TreeNode> { null, null };
        }
        if (root.val <= target) {
            var pair = SplitBST(root.right, target);
            root.right = pair[0];
            return new List<TreeNode> { root, pair[1] };
        }
        var other = SplitBST(root.left, target);
        root.left = other[1];
        return new List<TreeNode> { other[0], root };
    }
}
```

```go
func splitBST(root *TreeNode, target int) []*TreeNode {
    if root == nil {
        return []*TreeNode{nil, nil}
    }
    if root.Val <= target {
        pair := splitBST(root.Right, target)
        root.Right = pair[0]
        return []*TreeNode{root, pair[1]}
    }
    pair := splitBST(root.Left, target)
    root.Left = pair[1]
    return []*TreeNode{pair[0], root}
}
```

```kotlin
class Solution {
    fun splitBST(root: TreeNode?, target: Int): List<TreeNode?> {
        if (root == null) {
            return listOf(null, null)
        }
        if (root.`val` <= target) {
            val pair = splitBST(root.right, target)
            root.right = pair[0]
            return listOf(root, pair[1])
        }
        val pair = splitBST(root.left, target)
        root.left = pair[1]
        return listOf(pair[0], root)
    }
}
```

```swift
class Solution {
    func splitBST(_ root: TreeNode?, _ target: Int) -> [TreeNode?] {
        guard let root = root else {
            return [nil, nil]
        }
        if root.val <= target {
            let pair = splitBST(root.right, target)
            root.right = pair[0]
            return [root, pair[1]]
        }
        let pair = splitBST(root.left, target)
        root.left = pair[1]
        return [pair[0], root]
    }
}
```

```rust
impl Solution {
    pub fn split_bst(
        root: Option<Rc<RefCell<TreeNode>>>,
        target: i32,
    ) -> Vec<Option<Rc<RefCell<TreeNode>>>> {
        let node = match root {
            Some(node) => node,
            None => return vec![None, None],
        };
        let is_small = node.borrow().val <= target;
        if is_small {
            let right = node.borrow_mut().right.take();
            let mut pair = Self::split_bst(right, target);
            node.borrow_mut().right = pair[0].take();
            vec![Some(node), pair[1].take()]
        } else {
            let left = node.borrow_mut().left.take();
            let mut pair = Self::split_bst(left, target);
            node.borrow_mut().left = pair[1].take();
            vec![pair[0].take(), Some(node)]
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode | null} root
     * @param {number} target
     * @return {(TreeNode | null)[]}
     */
    splitBST(root: TreeNode | null, target: number): (TreeNode | null)[] {
        if (root === null) {
            return [null, null];
        }
        if (root.val <= target) {
            const [small, large] = this.splitBST(root.right, target);
            root.right = small;
            return [root, large];
        }
        const [small, large] = this.splitBST(root.left, target);
        root.left = large;
        return [small, root];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(h)$
- Space complexity: $O(h)$

> Where $h$ is the height of the BST ($O(\log n)$ for a balanced BST and $O(n)$ in the worst case for a skewed tree).

---

## 2. Iterative Two-Pointer (Optimal Space)

### Intuition

Notice that the recursive solution only follows a single root-to-leaf search path down the BST, attaching each `<= target` node as the right child of the previous `<= target` boundary node and each `> target` node as the left child of the previous `> target` boundary node. We can trace this exact path iteratively in $O(1)$ space using two dummy nodes (`smallDummy` and `largeDummy`) and two tail pointers (`smallTail` and `largeTail`). Clearing the severed child link after advancing guarantees no stale cross-tree pointer remains.

### Algorithm

1. Create dummy nodes `smallDummy` and `largeDummy`, and initialize `smallTail = smallDummy`, `largeTail = largeDummy`, and `curr = root`.
2. While `curr` is not `null`:
    - If `curr.val <= target`:
        - Attach `smallTail.right = curr` and advance `smallTail = curr`.
        - Move `curr = curr.right`.
        - Clear `smallTail.right = null`.
    - Else (`curr.val > target`):
        - Attach `largeTail.left = curr` and advance `largeTail = curr`.
        - Move `curr = curr.left`.
        - Clear `largeTail.left = null`.
3. Return `[smallDummy.right, largeDummy.left]`.

::tabs-start

```python
class Solution:
    def splitBST(self, root: Optional[TreeNode], target: int) -> List[Optional[TreeNode]]:
        small_dummy = TreeNode(0)
        large_dummy = TreeNode(0)
        small_tail = small_dummy
        large_tail = large_dummy
        curr = root

        while curr:
            if curr.val <= target:
                small_tail.right = curr
                small_tail = curr
                curr = curr.right
                small_tail.right = None
            else:
                large_tail.left = curr
                large_tail = curr
                curr = curr.left
                large_tail.left = None

        return [small_dummy.right, large_dummy.left]
```

```java
class Solution {
    public List<TreeNode> splitBST(TreeNode root, int target) {
        TreeNode smallDummy = new TreeNode(0);
        TreeNode largeDummy = new TreeNode(0);
        TreeNode smallTail = smallDummy;
        TreeNode largeTail = largeDummy;
        TreeNode curr = root;

        while (curr != null) {
            if (curr.val <= target) {
                smallTail.right = curr;
                smallTail = curr;
                curr = curr.right;
                smallTail.right = null;
            } else {
                largeTail.left = curr;
                largeTail = curr;
                curr = curr.left;
                largeTail.left = null;
            }
        }

        return Arrays.asList(smallDummy.right, largeDummy.left);
    }
}
```

```cpp
class Solution {
public:
    vector<TreeNode*> splitBST(TreeNode* root, int target) {
        TreeNode smallDummy(0);
        TreeNode largeDummy(0);
        TreeNode* smallTail = &smallDummy;
        TreeNode* largeTail = &largeDummy;
        TreeNode* curr = root;

        while (curr) {
            if (curr->val <= target) {
                smallTail->right = curr;
                smallTail = curr;
                curr = curr->right;
                smallTail->right = nullptr;
            } else {
                largeTail->left = curr;
                largeTail = curr;
                curr = curr->left;
                largeTail->left = nullptr;
            }
        }

        return {smallDummy.right, largeDummy.left};
    }
};
```

```javascript
class Solution {
    /**
     * @param {TreeNode} root
     * @param {number} target
     * @return {TreeNode[]}
     */
    splitBST(root, target) {
        const smallDummy = new TreeNode(0);
        const largeDummy = new TreeNode(0);
        let smallTail = smallDummy;
        let largeTail = largeDummy;
        let curr = root;

        while (curr !== null) {
            if (curr.val <= target) {
                smallTail.right = curr;
                smallTail = curr;
                curr = curr.right;
                smallTail.right = null;
            } else {
                largeTail.left = curr;
                largeTail = curr;
                curr = curr.left;
                largeTail.left = null;
            }
        }

        return [smallDummy.right, largeDummy.left];
    }
}
```

```csharp
public class Solution {
    public IList<TreeNode> SplitBST(TreeNode root, int target) {
        TreeNode smallDummy = new TreeNode(0);
        TreeNode largeDummy = new TreeNode(0);
        TreeNode smallTail = smallDummy;
        TreeNode largeTail = largeDummy;
        TreeNode curr = root;

        while (curr != null) {
            if (curr.val <= target) {
                smallTail.right = curr;
                smallTail = curr;
                curr = curr.right;
                smallTail.right = null;
            } else {
                largeTail.left = curr;
                largeTail = curr;
                curr = curr.left;
                largeTail.left = null;
            }
        }

        return new List<TreeNode> { smallDummy.right, largeDummy.left };
    }
}
```

```go
func splitBST(root *TreeNode, target int) []*TreeNode {
    smallDummy := &TreeNode{}
    largeDummy := &TreeNode{}
    smallTail := smallDummy
    largeTail := largeDummy
    curr := root

    for curr != nil {
        if curr.Val <= target {
            smallTail.Right = curr
            smallTail = curr
            curr = curr.Right
            smallTail.Right = nil
        } else {
            largeTail.Left = curr
            largeTail = curr
            curr = curr.Left
            largeTail.Left = nil
        }
    }

    return []*TreeNode{smallDummy.Right, largeDummy.Left}
}
```

```kotlin
class Solution {
    fun splitBST(root: TreeNode?, target: Int): List<TreeNode?> {
        val smallDummy = TreeNode(0)
        val largeDummy = TreeNode(0)
        var smallTail = smallDummy
        var largeTail = largeDummy
        var curr = root

        while (curr != null) {
            if (curr.`val` <= target) {
                smallTail.right = curr
                smallTail = curr
                curr = curr.right
                smallTail.right = null
            } else {
                largeTail.left = curr
                largeTail = curr
                curr = curr.left
                largeTail.left = null
            }
        }

        return listOf(smallDummy.right, largeDummy.left)
    }
}
```

```swift
class Solution {
    func splitBST(_ root: TreeNode?, _ target: Int) -> [TreeNode?] {
        let smallDummy = TreeNode(0)
        let largeDummy = TreeNode(0)
        var smallTail = smallDummy
        var largeTail = largeDummy
        var curr = root

        while let node = curr {
            if node.val <= target {
                smallTail.right = node
                smallTail = node
                curr = node.right
                smallTail.right = nil
            } else {
                largeTail.left = node
                largeTail = node
                curr = node.left
                largeTail.left = nil
            }
        }

        return [smallDummy.right, largeDummy.left]
    }
}
```

```rust
impl Solution {
    pub fn split_bst(
        root: Option<Rc<RefCell<TreeNode>>>,
        target: i32,
    ) -> Vec<Option<Rc<RefCell<TreeNode>>>> {
        let small_dummy = Rc::new(RefCell::new(TreeNode::new(0)));
        let large_dummy = Rc::new(RefCell::new(TreeNode::new(0)));
        let mut small_tail = small_dummy.clone();
        let mut large_tail = large_dummy.clone();
        let mut curr = root;

        while let Some(node) = curr {
            if node.borrow().val <= target {
                let next = node.borrow_mut().right.take();
                small_tail.borrow_mut().right = Some(node.clone());
                small_tail = node;
                curr = next;
            } else {
                let next = node.borrow_mut().left.take();
                large_tail.borrow_mut().left = Some(node.clone());
                large_tail = node;
                curr = next;
            }
        }

        let small_root = small_dummy.borrow_mut().right.take();
        let large_root = large_dummy.borrow_mut().left.take();
        vec![small_root, large_root]
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode | null} root
     * @param {number} target
     * @return {(TreeNode | null)[]}
     */
    splitBST(root: TreeNode | null, target: number): (TreeNode | null)[] {
        const smallDummy = new TreeNode(0);
        const largeDummy = new TreeNode(0);
        let smallTail: TreeNode = smallDummy;
        let largeTail: TreeNode = largeDummy;
        let curr: TreeNode | null = root;

        while (curr !== null) {
            if (curr.val <= target) {
                smallTail.right = curr;
                smallTail = curr;
                curr = curr.right;
                smallTail.right = null;
            } else {
                largeTail.left = curr;
                largeTail = curr;
                curr = curr.left;
                largeTail.left = null;
            }
        }

        return [smallDummy.right, largeDummy.left];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(h)$
- Space complexity: $O(1)$

> Where $h$ is the height of the BST ($O(\log n)$ for a balanced BST and $O(n)$ in the worst case for a skewed tree).

---

## Common Pitfalls

### Forgetting to Sever Stale Child Links in the Iterative Approach

When advancing `curr = curr.right` after appending `curr` to `smallTail`, leaving `smallTail.right` pointing to the old `curr.right` will cause nodes greater than `target` to stay attached to the `<= target` tree if no subsequent `<= target` node overwrites it. Always reset `smallTail.right = null` (and `largeTail.left = null` on the opposite branch).

### Using `<` Instead of `<=` for the Split Condition

The problem places all nodes with values less than or equal to `target` in the first tree and strictly greater values in the second tree. Using strict `<` sends a node whose value equals `target` into the wrong tree.

### Rebuilding Trees from Inorder Traversal

Flattening the BST into an inorder array and rebuilding two balanced BSTs destroys the original parent-child connections required by the problem statement. Splitting directly along the search path preserves every original edge whose endpoints stay in the same resulting tree.
