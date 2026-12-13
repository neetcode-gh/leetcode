## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Tree Traversals** - Understanding preorder (root-left-right) and postorder (left-right-root) traversal orders
- **Recursion / DFS** - Dividing a tree construction problem into independent left and right subtrees
- **Hash Maps** - Mapping node values to array indices for $O(1)$ split-point lookups

---

## 1. Divide and Conquer

### Intuition

In preorder traversal, the first element of any subtree range is always its root. If the subtree has more than one node, the next element in preorder (`preorder[i1 + 1]`) is the root of its left subtree (if the current root has only one child, placing that child on the left is always valid since any consistent tree is accepted).

In postorder traversal, the left subtree appears first and ends at its own root (`preorder[i1 + 1]`). By scanning for `preorder[i1 + 1]` in the current postorder range, we determine the exact size of the left subtree and can split both arrays into disjoint index ranges for the left and right subtrees without copying subarrays.

### Algorithm

1. Define a recursive helper `build(i1, i2, j1, j2)` covering `preorder[i1..i2]` and `postorder[j1..j2]`.
2. If `i1 > i2`, return `null`.
3. Create `root` with value `preorder[i1]`. If `i1 == i2`, return `root`.
4. Scan `postorder[j1..j2 - 1]` to find the index `mid` of `preorder[i1 + 1]`.
5. Compute `leftSize = mid - j1 + 1`.
6. Recursively construct:
   - `root.left = build(i1 + 1, i1 + leftSize, j1, mid)`
   - `root.right = build(i1 + leftSize + 1, i2, mid + 1, j2 - 1)`
7. Return `root`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def constructFromPrePost(self, preorder: List[int], postorder: List[int]) -> Optional[TreeNode]:
        def build(i1: int, i2: int, j1: int, j2: int) -> Optional[TreeNode]:
            if i1 > i2:
                return None

            root = TreeNode(preorder[i1])
            if i1 == i2:
                return root

            left_val = preorder[i1 + 1]
            mid = j1
            while postorder[mid] != left_val:
                mid += 1

            left_size = mid - j1 + 1
            root.left = build(i1 + 1, i1 + left_size, j1, mid)
            root.right = build(i1 + left_size + 1, i2, mid + 1, j2 - 1)
            return root

        n = len(preorder)
        return build(0, n - 1, 0, n - 1)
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
    public TreeNode constructFromPrePost(int[] preorder, int[] postorder) {
        int n = preorder.length;
        return build(preorder, postorder, 0, n - 1, 0, n - 1);
    }

    private TreeNode build(int[] preorder, int[] postorder, int i1, int i2, int j1, int j2) {
        if (i1 > i2) {
            return null;
        }

        TreeNode root = new TreeNode(preorder[i1]);
        if (i1 == i2) {
            return root;
        }

        int leftVal = preorder[i1 + 1];
        int mid = j1;
        while (postorder[mid] != leftVal) {
            mid++;
        }

        int leftSize = mid - j1 + 1;
        root.left = build(preorder, postorder, i1 + 1, i1 + leftSize, j1, mid);
        root.right = build(preorder, postorder, i1 + leftSize + 1, i2, mid + 1, j2 - 1);
        return root;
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
    TreeNode* constructFromPrePost(vector<int>& preorder, vector<int>& postorder) {
        int n = preorder.size();
        return build(preorder, postorder, 0, n - 1, 0, n - 1);
    }

private:
    TreeNode* build(vector<int>& preorder, vector<int>& postorder, int i1, int i2, int j1, int j2) {
        if (i1 > i2) {
            return nullptr;
        }

        TreeNode* root = new TreeNode(preorder[i1]);
        if (i1 == i2) {
            return root;
        }

        int leftVal = preorder[i1 + 1];
        int mid = j1;
        while (postorder[mid] != leftVal) {
            mid++;
        }

        int leftSize = mid - j1 + 1;
        root->left = build(preorder, postorder, i1 + 1, i1 + leftSize, j1, mid);
        root->right = build(preorder, postorder, i1 + leftSize + 1, i2, mid + 1, j2 - 1);
        return root;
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
     * @param {number[]} preorder
     * @param {number[]} postorder
     * @return {TreeNode}
     */
    constructFromPrePost(preorder, postorder) {
        const build = (i1, i2, j1, j2) => {
            if (i1 > i2) {
                return null;
            }

            const root = new TreeNode(preorder[i1]);
            if (i1 === i2) {
                return root;
            }

            const leftVal = preorder[i1 + 1];
            let mid = j1;
            while (postorder[mid] !== leftVal) {
                mid++;
            }

            const leftSize = mid - j1 + 1;
            root.left = build(i1 + 1, i1 + leftSize, j1, mid);
            root.right = build(i1 + leftSize + 1, i2, mid + 1, j2 - 1);
            return root;
        };

        const n = preorder.length;
        return build(0, n - 1, 0, n - 1);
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
    public TreeNode ConstructFromPrePost(int[] preorder, int[] postorder) {
        int n = preorder.Length;
        return Build(preorder, postorder, 0, n - 1, 0, n - 1);
    }

    private TreeNode Build(int[] preorder, int[] postorder, int i1, int i2, int j1, int j2) {
        if (i1 > i2) {
            return null;
        }

        TreeNode root = new TreeNode(preorder[i1]);
        if (i1 == i2) {
            return root;
        }

        int leftVal = preorder[i1 + 1];
        int mid = j1;
        while (postorder[mid] != leftVal) {
            mid++;
        }

        int leftSize = mid - j1 + 1;
        root.left = Build(preorder, postorder, i1 + 1, i1 + leftSize, j1, mid);
        root.right = Build(preorder, postorder, i1 + leftSize + 1, i2, mid + 1, j2 - 1);
        return root;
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
func constructFromPrePost(preorder []int, postorder []int) *TreeNode {
    var build func(i1, i2, j1, j2 int) *TreeNode
    build = func(i1, i2, j1, j2 int) *TreeNode {
        if i1 > i2 {
            return nil
        }

        root := &TreeNode{Val: preorder[i1]}
        if i1 == i2 {
            return root
        }

        leftVal := preorder[i1+1]
        mid := j1
        for postorder[mid] != leftVal {
            mid++
        }

        leftSize := mid - j1 + 1
        root.Left = build(i1+1, i1+leftSize, j1, mid)
        root.Right = build(i1+leftSize+1, i2, mid+1, j2-1)
        return root
    }

    n := len(preorder)
    return build(0, n-1, 0, n-1)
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
    fun constructFromPrePost(preorder: IntArray, postorder: IntArray): TreeNode? {
        fun build(i1: Int, i2: Int, j1: Int, j2: Int): TreeNode? {
            if (i1 > i2) {
                return null
            }

            val root = TreeNode(preorder[i1])
            if (i1 == i2) {
                return root
            }

            val leftVal = preorder[i1 + 1]
            var mid = j1
            while (postorder[mid] != leftVal) {
                mid++
            }

            val leftSize = mid - j1 + 1
            root.left = build(i1 + 1, i1 + leftSize, j1, mid)
            root.right = build(i1 + leftSize + 1, i2, mid + 1, j2 - 1)
            return root
        }

        val n = preorder.size
        return build(0, n - 1, 0, n - 1)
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
    func constructFromPrePost(_ preorder: [Int], _ postorder: [Int]) -> TreeNode? {
        func build(_ i1: Int, _ i2: Int, _ j1: Int, _ j2: Int) -> TreeNode? {
            if i1 > i2 {
                return nil
            }

            let root = TreeNode(preorder[i1])
            if i1 == i2 {
                return root
            }

            let leftVal = preorder[i1 + 1]
            var mid = j1
            while postorder[mid] != leftVal {
                mid += 1
            }

            let leftSize = mid - j1 + 1
            root.left = build(i1 + 1, i1 + leftSize, j1, mid)
            root.right = build(i1 + leftSize + 1, i2, mid + 1, j2 - 1)
            return root
        }

        let n = preorder.count
        return build(0, n - 1, 0, n - 1)
    }
}
```

```rust
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct TreeNode {
//   pub val: i32,
//   pub left: Option<Rc<RefCell<TreeNode>>>,
//   pub right: Option<Rc<RefCell<TreeNode>>>,
// }
impl Solution {
    pub fn construct_from_pre_post(
        preorder: Vec<i32>,
        postorder: Vec<i32>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        fn build(
            preorder: &[i32],
            postorder: &[i32],
            i1: usize,
            i2: usize,
            j1: usize,
            j2: usize,
        ) -> Option<Rc<RefCell<TreeNode>>> {
            if i1 > i2 {
                return None;
            }

            let mut root = TreeNode::new(preorder[i1]);
            if i1 == i2 {
                return Some(Rc::new(RefCell::new(root)));
            }

            let left_val = preorder[i1 + 1];
            let mut mid = j1;
            while postorder[mid] != left_val {
                mid += 1;
            }

            let left_size = mid - j1 + 1;
            root.left = build(preorder, postorder, i1 + 1, i1 + left_size, j1, mid);
            if i1 + left_size + 1 <= i2 {
                root.right = build(preorder, postorder, i1 + left_size + 1, i2, mid + 1, j2 - 1);
            }
            Some(Rc::new(RefCell::new(root)))
        }

        let n = preorder.len();
        build(&preorder, &postorder, 0, n - 1, 0, n - 1)
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     val: number
 *     left: TreeNode | null
 *     right: TreeNode | null
 *     constructor(val?: number, left?: TreeNode | null, right?: TreeNode | null) {
 *         this.val = (val===undefined ? 0 : val)
 *         this.left = (left===undefined ? null : left)
 *         this.right = (right===undefined ? null : right)
 *     }
 * }
 */
class Solution {
    /**
     * @param {number[]} preorder
     * @param {number[]} postorder
     * @return {TreeNode | null}
     */
    constructFromPrePost(
        preorder: number[],
        postorder: number[],
    ): TreeNode | null {
        const build = (
            i1: number,
            i2: number,
            j1: number,
            j2: number,
        ): TreeNode | null => {
            if (i1 > i2) {
                return null;
            }

            const root = new TreeNode(preorder[i1]);
            if (i1 === i2) {
                return root;
            }

            const leftVal = preorder[i1 + 1];
            let mid = j1;
            while (postorder[mid] !== leftVal) {
                mid++;
            }

            const leftSize = mid - j1 + 1;
            root.left = build(i1 + 1, i1 + leftSize, j1, mid);
            root.right = build(i1 + leftSize + 1, i2, mid + 1, j2 - 1);
            return root;
        };

        const n = preorder.length;
        return build(0, n - 1, 0, n - 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(h)$ for the recursion stack, which is $O(n)$ in the worst case.

> Where $n$ is the number of nodes in the tree and $h$ is the height of the tree.

---

## 2. Divide and Conquer (Hash Map)

### Intuition

The bottleneck in the previous approach is scanning `postorder` linearly at every recursive call to locate `preorder[i1 + 1]`. Because all node values are distinct, we can precompute a hash map from each value to its index in `postorder`. This reduces each split-point lookup from $O(n)$ to $O(1)$ while keeping the exact same divide-and-conquer structure.

### Algorithm

1. Build a hash map `valToIdx` storing `valToIdx[postorder[i]] = i` for every index `i`.
2. Define a recursive helper `build(i1, i2, j1, j2)`:
   - If `i1 > i2`, return `null`.
   - Create `root = TreeNode(preorder[i1])`. If `i1 == i2`, return `root`.
   - Look up `mid = valToIdx[preorder[i1 + 1]]` and compute `leftSize = mid - j1 + 1`.
   - Set `root.left = build(i1 + 1, i1 + leftSize, j1, mid)`.
   - Set `root.right = build(i1 + leftSize + 1, i2, mid + 1, j2 - 1)`.
   - Return `root`.
3. Call `build(0, n - 1, 0, n - 1)`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def constructFromPrePost(self, preorder: List[int], postorder: List[int]) -> Optional[TreeNode]:
        val_to_idx = {val: i for i, val in enumerate(postorder)}

        def build(i1: int, i2: int, j1: int, j2: int) -> Optional[TreeNode]:
            if i1 > i2:
                return None

            root = TreeNode(preorder[i1])
            if i1 == i2:
                return root

            mid = val_to_idx[preorder[i1 + 1]]
            left_size = mid - j1 + 1
            root.left = build(i1 + 1, i1 + left_size, j1, mid)
            root.right = build(i1 + left_size + 1, i2, mid + 1, j2 - 1)
            return root

        n = len(preorder)
        return build(0, n - 1, 0, n - 1)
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
    public TreeNode constructFromPrePost(int[] preorder, int[] postorder) {
        int n = preorder.length;
        Map<Integer, Integer> valToIdx = new HashMap<>();
        for (int i = 0; i < n; i++) {
            valToIdx.put(postorder[i], i);
        }
        return build(preorder, valToIdx, 0, n - 1, 0, n - 1);
    }

    private TreeNode build(
        int[] preorder,
        Map<Integer, Integer> valToIdx,
        int i1,
        int i2,
        int j1,
        int j2
    ) {
        if (i1 > i2) {
            return null;
        }

        TreeNode root = new TreeNode(preorder[i1]);
        if (i1 == i2) {
            return root;
        }

        int mid = valToIdx.get(preorder[i1 + 1]);
        int leftSize = mid - j1 + 1;
        root.left = build(preorder, valToIdx, i1 + 1, i1 + leftSize, j1, mid);
        root.right = build(preorder, valToIdx, i1 + leftSize + 1, i2, mid + 1, j2 - 1);
        return root;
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
    TreeNode* constructFromPrePost(vector<int>& preorder, vector<int>& postorder) {
        int n = preorder.size();
        unordered_map<int, int> valToIdx;
        for (int i = 0; i < n; i++) {
            valToIdx[postorder[i]] = i;
        }
        return build(preorder, valToIdx, 0, n - 1, 0, n - 1);
    }

private:
    TreeNode* build(
        vector<int>& preorder,
        unordered_map<int, int>& valToIdx,
        int i1,
        int i2,
        int j1,
        int j2
    ) {
        if (i1 > i2) {
            return nullptr;
        }

        TreeNode* root = new TreeNode(preorder[i1]);
        if (i1 == i2) {
            return root;
        }

        int mid = valToIdx[preorder[i1 + 1]];
        int leftSize = mid - j1 + 1;
        root->left = build(preorder, valToIdx, i1 + 1, i1 + leftSize, j1, mid);
        root->right = build(preorder, valToIdx, i1 + leftSize + 1, i2, mid + 1, j2 - 1);
        return root;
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
     * @param {number[]} preorder
     * @param {number[]} postorder
     * @return {TreeNode}
     */
    constructFromPrePost(preorder, postorder) {
        const n = preorder.length;
        const valToIdx = new Map();
        for (let i = 0; i < n; i++) {
            valToIdx.set(postorder[i], i);
        }

        const build = (i1, i2, j1, j2) => {
            if (i1 > i2) {
                return null;
            }

            const root = new TreeNode(preorder[i1]);
            if (i1 === i2) {
                return root;
            }

            const mid = valToIdx.get(preorder[i1 + 1]);
            const leftSize = mid - j1 + 1;
            root.left = build(i1 + 1, i1 + leftSize, j1, mid);
            root.right = build(i1 + leftSize + 1, i2, mid + 1, j2 - 1);
            return root;
        };

        return build(0, n - 1, 0, n - 1);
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
    public TreeNode ConstructFromPrePost(int[] preorder, int[] postorder) {
        int n = preorder.Length;
        Dictionary<int, int> valToIdx = new Dictionary<int, int>();
        for (int i = 0; i < n; i++) {
            valToIdx[postorder[i]] = i;
        }
        return Build(preorder, valToIdx, 0, n - 1, 0, n - 1);
    }

    private TreeNode Build(
        int[] preorder,
        Dictionary<int, int> valToIdx,
        int i1,
        int i2,
        int j1,
        int j2
    ) {
        if (i1 > i2) {
            return null;
        }

        TreeNode root = new TreeNode(preorder[i1]);
        if (i1 == i2) {
            return root;
        }

        int mid = valToIdx[preorder[i1 + 1]];
        int leftSize = mid - j1 + 1;
        root.left = Build(preorder, valToIdx, i1 + 1, i1 + leftSize, j1, mid);
        root.right = Build(preorder, valToIdx, i1 + leftSize + 1, i2, mid + 1, j2 - 1);
        return root;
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
func constructFromPrePost(preorder []int, postorder []int) *TreeNode {
    n := len(preorder)
    valToIdx := make(map[int]int, n)
    for i, val := range postorder {
        valToIdx[val] = i
    }

    var build func(i1, i2, j1, j2 int) *TreeNode
    build = func(i1, i2, j1, j2 int) *TreeNode {
        if i1 > i2 {
            return nil
        }

        root := &TreeNode{Val: preorder[i1]}
        if i1 == i2 {
            return root
        }

        mid := valToIdx[preorder[i1+1]]
        leftSize := mid - j1 + 1
        root.Left = build(i1+1, i1+leftSize, j1, mid)
        root.Right = build(i1+leftSize+1, i2, mid+1, j2-1)
        return root
    }

    return build(0, n-1, 0, n-1)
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
    fun constructFromPrePost(preorder: IntArray, postorder: IntArray): TreeNode? {
        val n = preorder.size
        val valToIdx = HashMap<Int, Int>(n)
        for (i in 0 until n) {
            valToIdx[postorder[i]] = i
        }

        fun build(i1: Int, i2: Int, j1: Int, j2: Int): TreeNode? {
            if (i1 > i2) {
                return null
            }

            val root = TreeNode(preorder[i1])
            if (i1 == i2) {
                return root
            }

            val mid = valToIdx[preorder[i1 + 1]]!!
            val leftSize = mid - j1 + 1
            root.left = build(i1 + 1, i1 + leftSize, j1, mid)
            root.right = build(i1 + leftSize + 1, i2, mid + 1, j2 - 1)
            return root
        }

        return build(0, n - 1, 0, n - 1)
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
    func constructFromPrePost(_ preorder: [Int], _ postorder: [Int]) -> TreeNode? {
        let n = preorder.count
        var valToIdx = [Int: Int]()
        for (i, val) in postorder.enumerated() {
            valToIdx[val] = i
        }

        func build(_ i1: Int, _ i2: Int, _ j1: Int, _ j2: Int) -> TreeNode? {
            if i1 > i2 {
                return nil
            }

            let root = TreeNode(preorder[i1])
            if i1 == i2 {
                return root
            }

            let mid = valToIdx[preorder[i1 + 1]]!
            let leftSize = mid - j1 + 1
            root.left = build(i1 + 1, i1 + leftSize, j1, mid)
            root.right = build(i1 + leftSize + 1, i2, mid + 1, j2 - 1)
            return root
        }

        return build(0, n - 1, 0, n - 1)
    }
}
```

```rust
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct TreeNode {
//   pub val: i32,
//   pub left: Option<Rc<RefCell<TreeNode>>>,
//   pub right: Option<Rc<RefCell<TreeNode>>>,
// }
impl Solution {
    pub fn construct_from_pre_post(
        preorder: Vec<i32>,
        postorder: Vec<i32>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let val_to_idx: HashMap<i32, usize> = postorder
            .iter()
            .enumerate()
            .map(|(i, &val)| (val, i))
            .collect();

        fn build(
            preorder: &[i32],
            val_to_idx: &HashMap<i32, usize>,
            i1: usize,
            i2: usize,
            j1: usize,
            j2: usize,
        ) -> Option<Rc<RefCell<TreeNode>>> {
            if i1 > i2 {
                return None;
            }

            let mut root = TreeNode::new(preorder[i1]);
            if i1 == i2 {
                return Some(Rc::new(RefCell::new(root)));
            }

            let mid = val_to_idx[&preorder[i1 + 1]];
            let left_size = mid - j1 + 1;
            root.left = build(preorder, val_to_idx, i1 + 1, i1 + left_size, j1, mid);
            if i1 + left_size + 1 <= i2 {
                root.right = build(preorder, val_to_idx, i1 + left_size + 1, i2, mid + 1, j2 - 1);
            }
            Some(Rc::new(RefCell::new(root)))
        }

        let n = preorder.len();
        build(&preorder, &val_to_idx, 0, n - 1, 0, n - 1)
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     val: number
 *     left: TreeNode | null
 *     right: TreeNode | null
 *     constructor(val?: number, left?: TreeNode | null, right?: TreeNode | null) {
 *         this.val = (val===undefined ? 0 : val)
 *         this.left = (left===undefined ? null : left)
 *         this.right = (right===undefined ? null : right)
 *     }
 * }
 */
class Solution {
    /**
     * @param {number[]} preorder
     * @param {number[]} postorder
     * @return {TreeNode | null}
     */
    constructFromPrePost(
        preorder: number[],
        postorder: number[],
    ): TreeNode | null {
        const n = preorder.length;
        const valToIdx = new Map<number, number>();
        for (let i = 0; i < n; i++) {
            valToIdx.set(postorder[i], i);
        }

        const build = (
            i1: number,
            i2: number,
            j1: number,
            j2: number,
        ): TreeNode | null => {
            if (i1 > i2) {
                return null;
            }

            const root = new TreeNode(preorder[i1]);
            if (i1 === i2) {
                return root;
            }

            const mid = valToIdx.get(preorder[i1 + 1])!;
            const leftSize = mid - j1 + 1;
            root.left = build(i1 + 1, i1 + leftSize, j1, mid);
            root.right = build(i1 + leftSize + 1, i2, mid + 1, j2 - 1);
            return root;
        };

        return build(0, n - 1, 0, n - 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$ for the hash map and recursion stack.

> Where $n$ is the number of nodes in the tree.

---

## 3. Depth First Search (Two Pointers)

### Intuition

We can eliminate the hash map entirely by simulating the preorder and postorder traversals simultaneously with two advancing indices, `preIdx` and `postIdx`. When we create a node from `preorder[preIdx]`, we have finished building its entire subtree if and only if its value matches `postorder[postIdx]`, because postorder emits a node immediately after both of its children finish.

If `root.val != postorder[postIdx]`, `root` must have a left subtree, so we recurse to build `root.left`. After that call finishes, if `root.val` still does not match `postorder[postIdx]`, `root` also has a right subtree, so we recurse to build `root.right`. Once `root.val == postorder[postIdx]`, we advance `postIdx` and return `root`.

### Algorithm

1. Initialize `preIdx = 0` and `postIdx = 0`.
2. Define a recursive function `dfs()`:
   - Create `root = TreeNode(preorder[preIdx])` and increment `preIdx`.
   - If `root.val != postorder[postIdx]`, set `root.left = dfs()`.
   - If `root.val != postorder[postIdx]`, set `root.right = dfs()`.
   - Increment `postIdx` and return `root`.
3. Return `dfs()`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def constructFromPrePost(self, preorder: List[int], postorder: List[int]) -> Optional[TreeNode]:
        pre_idx = 0
        post_idx = 0

        def dfs() -> TreeNode:
            nonlocal pre_idx, post_idx
            root = TreeNode(preorder[pre_idx])
            pre_idx += 1

            if root.val != postorder[post_idx]:
                root.left = dfs()
            if root.val != postorder[post_idx]:
                root.right = dfs()

            post_idx += 1
            return root

        return dfs()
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
    private int preIdx;
    private int postIdx;

    public TreeNode constructFromPrePost(int[] preorder, int[] postorder) {
        preIdx = 0;
        postIdx = 0;
        return dfs(preorder, postorder);
    }

    private TreeNode dfs(int[] preorder, int[] postorder) {
        TreeNode root = new TreeNode(preorder[preIdx++]);

        if (root.val != postorder[postIdx]) {
            root.left = dfs(preorder, postorder);
        }
        if (root.val != postorder[postIdx]) {
            root.right = dfs(preorder, postorder);
        }

        postIdx++;
        return root;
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
    TreeNode* constructFromPrePost(vector<int>& preorder, vector<int>& postorder) {
        int preIdx = 0;
        int postIdx = 0;
        return dfs(preorder, postorder, preIdx, postIdx);
    }

private:
    TreeNode* dfs(vector<int>& preorder, vector<int>& postorder, int& preIdx, int& postIdx) {
        TreeNode* root = new TreeNode(preorder[preIdx++]);

        if (root->val != postorder[postIdx]) {
            root->left = dfs(preorder, postorder, preIdx, postIdx);
        }
        if (root->val != postorder[postIdx]) {
            root->right = dfs(preorder, postorder, preIdx, postIdx);
        }

        postIdx++;
        return root;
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
     * @param {number[]} preorder
     * @param {number[]} postorder
     * @return {TreeNode}
     */
    constructFromPrePost(preorder, postorder) {
        let preIdx = 0;
        let postIdx = 0;

        const dfs = () => {
            const root = new TreeNode(preorder[preIdx++]);

            if (root.val !== postorder[postIdx]) {
                root.left = dfs();
            }
            if (root.val !== postorder[postIdx]) {
                root.right = dfs();
            }

            postIdx++;
            return root;
        };

        return dfs();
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
    public TreeNode ConstructFromPrePost(int[] preorder, int[] postorder) {
        int preIdx = 0;
        int postIdx = 0;
        return Dfs(preorder, postorder, ref preIdx, ref postIdx);
    }

    private TreeNode Dfs(int[] preorder, int[] postorder, ref int preIdx, ref int postIdx) {
        TreeNode root = new TreeNode(preorder[preIdx++]);

        if (root.val != postorder[postIdx]) {
            root.left = Dfs(preorder, postorder, ref preIdx, ref postIdx);
        }
        if (root.val != postorder[postIdx]) {
            root.right = Dfs(preorder, postorder, ref preIdx, ref postIdx);
        }

        postIdx++;
        return root;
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
func constructFromPrePost(preorder []int, postorder []int) *TreeNode {
    preIdx, postIdx := 0, 0

    var dfs func() *TreeNode
    dfs = func() *TreeNode {
        root := &TreeNode{Val: preorder[preIdx]}
        preIdx++

        if root.Val != postorder[postIdx] {
            root.Left = dfs()
        }
        if root.Val != postorder[postIdx] {
            root.Right = dfs()
        }

        postIdx++
        return root
    }

    return dfs()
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
    fun constructFromPrePost(preorder: IntArray, postorder: IntArray): TreeNode? {
        var preIdx = 0
        var postIdx = 0

        fun dfs(): TreeNode {
            val root = TreeNode(preorder[preIdx++])

            if (root.`val` != postorder[postIdx]) {
                root.left = dfs()
            }
            if (root.`val` != postorder[postIdx]) {
                root.right = dfs()
            }

            postIdx++
            return root
        }

        return dfs()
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
    func constructFromPrePost(_ preorder: [Int], _ postorder: [Int]) -> TreeNode? {
        var preIdx = 0
        var postIdx = 0

        func dfs() -> TreeNode {
            let root = TreeNode(preorder[preIdx])
            preIdx += 1

            if root.val != postorder[postIdx] {
                root.left = dfs()
            }
            if root.val != postorder[postIdx] {
                root.right = dfs()
            }

            postIdx += 1
            return root
        }

        return dfs()
    }
}
```

```rust
// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct TreeNode {
//   pub val: i32,
//   pub left: Option<Rc<RefCell<TreeNode>>>,
//   pub right: Option<Rc<RefCell<TreeNode>>>,
// }
impl Solution {
    pub fn construct_from_pre_post(
        preorder: Vec<i32>,
        postorder: Vec<i32>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        fn dfs(
            preorder: &[i32],
            postorder: &[i32],
            pre_idx: &mut usize,
            post_idx: &mut usize,
        ) -> Option<Rc<RefCell<TreeNode>>> {
            let mut root = TreeNode::new(preorder[*pre_idx]);
            *pre_idx += 1;

            if root.val != postorder[*post_idx] {
                root.left = dfs(preorder, postorder, pre_idx, post_idx);
            }
            if root.val != postorder[*post_idx] {
                root.right = dfs(preorder, postorder, pre_idx, post_idx);
            }

            *post_idx += 1;
            Some(Rc::new(RefCell::new(root)))
        }

        let mut pre_idx = 0;
        let mut post_idx = 0;
        dfs(&preorder, &postorder, &mut pre_idx, &mut post_idx)
    }
}
```

```typescript
/**
 * Definition for a binary tree node.
 * class TreeNode {
 *     val: number
 *     left: TreeNode | null
 *     right: TreeNode | null
 *     constructor(val?: number, left?: TreeNode | null, right?: TreeNode | null) {
 *         this.val = (val===undefined ? 0 : val)
 *         this.left = (left===undefined ? null : left)
 *         this.right = (right===undefined ? null : right)
 *     }
 * }
 */
class Solution {
    /**
     * @param {number[]} preorder
     * @param {number[]} postorder
     * @return {TreeNode | null}
     */
    constructFromPrePost(
        preorder: number[],
        postorder: number[],
    ): TreeNode | null {
        let preIdx = 0;
        let postIdx = 0;

        const dfs = (): TreeNode => {
            const root = new TreeNode(preorder[preIdx++]);

            if (root.val !== postorder[postIdx]) {
                root.left = dfs();
            }
            if (root.val !== postorder[postIdx]) {
                root.right = dfs();
            }

            postIdx++;
            return root;
        };

        return dfs();
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(h)$ for the recursion stack, which is $O(n)$ in the worst case.

> Where $n$ is the number of nodes in the tree and $h$ is the height of the tree.

---

## Common Pitfalls

### Accessing `preorder[i1 + 1]` on a Single-Node Subtree

When a subtree contains only one node (`i1 == i2`), there is no left child at `i1 + 1`. Failing to return the leaf node immediately before indexing `preorder[i1 + 1]` causes an out-of-bounds error or reads an element from a sibling subtree.

### Miscalculating Subtree Index Boundaries

In divide-and-conquer solutions, `mid` is the index of the left subtree's root in `postorder`, so the left subtree size is `mid - j1 + 1` (not `mid`). Forgetting to subtract `j1` breaks every right subtree where `j1 > 0`, and forgetting to pass `j2 - 1` for the right postorder range accidentally includes the current root again.

### Treating Preorder and Postorder as Uniquely Determining the Tree

Unlike preorder + inorder, preorder + postorder does not distinguish whether a single child belongs on the left or right. Trying to infer left-vs-right placement for single-child nodes adds unnecessary complexity; always assigning a lone child to the left (and letting the right range be empty) is guaranteed to produce a valid tree.
