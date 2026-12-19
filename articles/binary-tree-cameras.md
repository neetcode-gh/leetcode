## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Tree Structure** - Knowing a node's left and right children and that a camera also covers the parent
- **Depth-First Search (DFS)** - Visiting the children before the parent (post-order)
- **Tree Dynamic Programming** - Returning several "states" for each subtree and combining them at the parent
- **Greedy Algorithms** - Making a locally best choice that is provably safe

---

## 1. Tree Dynamic Programming

### Intuition

A camera covers a node, its parent and its children. So whether a node is covered depends only on three things: the node itself, its children and its parent. That is a natural fit for a DP in which each subtree reports its best cost for a few different situations, and the parent combines them.

For a node, consider the subtree below it (the node included) and ask for the minimum number of cameras so that every node in the subtree is covered, except that the node itself may rely on its parent. There are three situations:

- `withCam`: the node has a camera.
- `covered`: the node has no camera, but at least one child has one, so the node is covered from below.
- `uncovered`: the node has no camera and no child has one. Every node below is covered, but this node must be covered by its parent's camera.

How each is built from the children:

- `withCam = 1 + best(left) + best(right)`, where `best` is the minimum of the child's three values. The camera at this node covers both children, so any child state is allowed.
- `covered`: no camera here, so both children must be fine without help from this node, so each must be `withCam` or `covered`, and at least one must be `withCam`.
- `uncovered = left.covered + right.covered`: with no camera in either child, both children must be covered by their own children.

An empty child has no camera, is already covered and costs nothing, so it reports `withCam = INF` (impossible), `covered = 0` and `uncovered = 0`. At the root there is no parent, so the answer is `min(withCam, covered)`.

### Algorithm

1. Use a large value `INF` for impossible states.
2. Define `dfs(node)` returning `(withCam, covered, uncovered)`:
    - For an empty node return `(INF, 0, 0)`.
    - Compute the triples for the left and right children.
    - `withCam = 1 + min(left)` + `min(right)`, where `min(x)` is the smallest of the three values.
    - `covered = min(left.withCam + min(right.withCam, right.covered), left.covered + right.withCam)`.
    - `uncovered = left.covered + right.covered`.
3. Run `dfs(root)` and return `min(withCam, covered)`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def minCameraCover(self, root: Optional[TreeNode]) -> int:
        INF = 10**6

        def dfs(node):
            if not node:
                return INF, 0, 0

            lw, lc, lu = dfs(node.left)
            rw, rc, ru = dfs(node.right)

            withCam = 1 + min(lw, lc, lu) + min(rw, rc, ru)
            covered = min(lw + min(rw, rc), lc + rw)
            uncovered = lc + rc
            return withCam, covered, uncovered

        withCam, covered, _ = dfs(root)
        return min(withCam, covered)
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
    private static final int INF = 1_000_000;

    public int minCameraCover(TreeNode root) {
        int[] res = dfs(root);
        return Math.min(res[0], res[1]);
    }

    private int[] dfs(TreeNode node) {
        if (node == null) {
            return new int[] {INF, 0, 0};
        }

        int[] left = dfs(node.left);
        int[] right = dfs(node.right);

        int withCam = 1 + Math.min(left[0], Math.min(left[1], left[2]))
                        + Math.min(right[0], Math.min(right[1], right[2]));
        int covered = Math.min(left[0] + Math.min(right[0], right[1]), left[1] + right[0]);
        int uncovered = left[1] + right[1];
        return new int[] {withCam, covered, uncovered};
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
    int minCameraCover(TreeNode* root) {
        auto [withCam, covered, uncovered] = dfs(root);
        return min(withCam, covered);
    }

private:
    static constexpr int INF = 1000000;

    tuple<int, int, int> dfs(TreeNode* node) {
        if (!node) {
            return {INF, 0, 0};
        }

        auto [lw, lc, lu] = dfs(node->left);
        auto [rw, rc, ru] = dfs(node->right);

        int withCam = 1 + min({lw, lc, lu}) + min({rw, rc, ru});
        int covered = min(lw + min(rw, rc), lc + rw);
        int uncovered = lc + rc;
        return {withCam, covered, uncovered};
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
    minCameraCover(root) {
        const INF = 1000000;

        const dfs = node => {
            if (node === null) {
                return [INF, 0, 0];
            }

            const [lw, lc, lu] = dfs(node.left);
            const [rw, rc, ru] = dfs(node.right);

            const withCam = 1 + Math.min(lw, lc, lu) + Math.min(rw, rc, ru);
            const covered = Math.min(lw + Math.min(rw, rc), lc + rw);
            const uncovered = lc + rc;
            return [withCam, covered, uncovered];
        };

        const [withCam, covered] = dfs(root);
        return Math.min(withCam, covered);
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
    private const int INF = 1000000;

    public int MinCameraCover(TreeNode root) {
        var (withCam, covered, _) = Dfs(root);
        return Math.Min(withCam, covered);
    }

    private (int withCam, int covered, int uncovered) Dfs(TreeNode node) {
        if (node == null) {
            return (INF, 0, 0);
        }

        var (lw, lc, lu) = Dfs(node.left);
        var (rw, rc, ru) = Dfs(node.right);

        int withCam = 1 + Math.Min(lw, Math.Min(lc, lu)) + Math.Min(rw, Math.Min(rc, ru));
        int covered = Math.Min(lw + Math.Min(rw, rc), lc + rw);
        int uncovered = lc + rc;
        return (withCam, covered, uncovered);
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

func minCameraCover(root *TreeNode) int {
    const INF = 1000000

    var dfs func(node *TreeNode) (int, int, int)
    dfs = func(node *TreeNode) (int, int, int) {
        if node == nil {
            return INF, 0, 0
        }

        lw, lc, lu := dfs(node.Left)
        rw, rc, ru := dfs(node.Right)

        withCam := 1 + min(lw, lc, lu) + min(rw, rc, ru)
        covered := min(lw+min(rw, rc), lc+rw)
        uncovered := lc + rc
        return withCam, covered, uncovered
    }

    withCam, covered, _ := dfs(root)
    return min(withCam, covered)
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
    private val INF = 1_000_000

    fun minCameraCover(root: TreeNode?): Int {
        val res = dfs(root)
        return minOf(res[0], res[1])
    }

    private fun dfs(node: TreeNode?): IntArray {
        if (node == null) {
            return intArrayOf(INF, 0, 0)
        }

        val left = dfs(node.left)
        val right = dfs(node.right)

        val withCam = 1 + minOf(left[0], left[1], left[2]) + minOf(right[0], right[1], right[2])
        val covered = minOf(left[0] + minOf(right[0], right[1]), left[1] + right[0])
        val uncovered = left[1] + right[1]
        return intArrayOf(withCam, covered, uncovered)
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
    private let INF = 1_000_000

    func minCameraCover(_ root: TreeNode?) -> Int {
        let (withCam, covered, _) = dfs(root)
        return min(withCam, covered)
    }

    private func dfs(_ node: TreeNode?) -> (Int, Int, Int) {
        guard let node = node else {
            return (INF, 0, 0)
        }

        let (lw, lc, lu) = dfs(node.left)
        let (rw, rc, ru) = dfs(node.right)

        let withCam = 1 + min(lw, lc, lu) + min(rw, rc, ru)
        let covered = min(lw + min(rw, rc), lc + rw)
        let uncovered = lc + rc
        return (withCam, covered, uncovered)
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

use std::rc::Rc;
use std::cell::RefCell;

impl Solution {
    pub fn min_camera_cover(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        let (with_cam, covered, _) = Self::dfs(&root);
        with_cam.min(covered)
    }

    fn dfs(node: &Option<Rc<RefCell<TreeNode>>>) -> (i32, i32, i32) {
        const INF: i32 = 1_000_000;
        let node = match node {
            Some(node) => node.borrow(),
            None => return (INF, 0, 0),
        };

        let (lw, lc, lu) = Self::dfs(&node.left);
        let (rw, rc, ru) = Self::dfs(&node.right);

        let with_cam = 1 + lw.min(lc).min(lu) + rw.min(rc).min(ru);
        let covered = (lw + rw.min(rc)).min(lc + rw);
        let uncovered = lc + rc;
        (with_cam, covered, uncovered)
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
     * @return {number}
     */
    minCameraCover(root: TreeNode | null): number {
        const INF = 1000000;

        const dfs = (node: TreeNode | null): [number, number, number] => {
            if (node === null) {
                return [INF, 0, 0];
            }

            const [lw, lc, lu] = dfs(node.left);
            const [rw, rc, ru] = dfs(node.right);

            const withCam = 1 + Math.min(lw, lc, lu) + Math.min(rw, rc, ru);
            const covered = Math.min(lw + Math.min(rw, rc), lc + rw);
            const uncovered = lc + rc;
            return [withCam, covered, uncovered];
        };

        const [withCam, covered] = dfs(root);
        return Math.min(withCam, covered);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree. The space is the recursion stack, which is $O(h)$ for a tree of height $h$ and $O(n)$ in the worst case.

---

## 2. Greedy

### Intuition

The DP keeps three numbers per node, but a greedy rule can do the same job with a single state. The key observation is about leaves: a leaf's only neighbor is its parent, so a camera on the leaf covers just two nodes, while a camera on its parent covers the leaf, the parent, the grandparent and the sibling. Putting the camera on the leaf is never better, so we place cameras on parents of uncovered nodes, working from the bottom up.

Each node reports one of three states to its parent:

- `NOT_MONITORED`: no camera here and no child has one, so the parent must cover this node.
- `HAS_CAMERA`: there is a camera on this node.
- `MONITORED`: no camera here, but a child's camera covers it.

An empty child counts as `MONITORED`, so leaves come back as `NOT_MONITORED` and force a camera onto their parents. For a node with the children's states known:

- If any child is `NOT_MONITORED`, a camera must go here, and the node reports `HAS_CAMERA`.
- Otherwise, if any child has a camera, the node is covered and reports `MONITORED`.
- Otherwise both children are `MONITORED` without help from this node, so this node reports `NOT_MONITORED` and leaves the decision to its parent.

At the end, if the root is still `NOT_MONITORED`, there is no parent to help, so one extra camera is placed on the root.

### Algorithm

1. Set `cameras = 0`.
2. Define `dfs(node)` returning one of the three states:
    - An empty node returns `MONITORED`.
    - Compute `left` and `right`.
    - If either is `NOT_MONITORED`, increment `cameras` and return `HAS_CAMERA`.
    - If either is `HAS_CAMERA`, return `MONITORED`.
    - Otherwise return `NOT_MONITORED`.
3. If `dfs(root)` is `NOT_MONITORED`, add one more camera.
4. Return `cameras`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def minCameraCover(self, root: Optional[TreeNode]) -> int:
        NOT_MONITORED, HAS_CAMERA, MONITORED = 0, 1, 2
        cameras = 0

        def dfs(node):
            nonlocal cameras
            if not node:
                return MONITORED
            left = dfs(node.left)
            right = dfs(node.right)
            if left == NOT_MONITORED or right == NOT_MONITORED:
                cameras += 1
                return HAS_CAMERA
            if left == HAS_CAMERA or right == HAS_CAMERA:
                return MONITORED
            return NOT_MONITORED

        if dfs(root) == NOT_MONITORED:
            cameras += 1
        return cameras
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
    private static final int NOT_MONITORED = 0;
    private static final int HAS_CAMERA = 1;
    private static final int MONITORED = 2;

    private int cameras;

    public int minCameraCover(TreeNode root) {
        cameras = 0;
        if (dfs(root) == NOT_MONITORED) {
            cameras++;
        }
        return cameras;
    }

    private int dfs(TreeNode node) {
        if (node == null) {
            return MONITORED;
        }
        int left = dfs(node.left);
        int right = dfs(node.right);
        if (left == NOT_MONITORED || right == NOT_MONITORED) {
            cameras++;
            return HAS_CAMERA;
        }
        if (left == HAS_CAMERA || right == HAS_CAMERA) {
            return MONITORED;
        }
        return NOT_MONITORED;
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
    int minCameraCover(TreeNode* root) {
        cameras = 0;
        if (dfs(root) == NOT_MONITORED) {
            cameras++;
        }
        return cameras;
    }

private:
    static constexpr int NOT_MONITORED = 0;
    static constexpr int HAS_CAMERA = 1;
    static constexpr int MONITORED = 2;

    int cameras = 0;

    int dfs(TreeNode* node) {
        if (node == nullptr) {
            return MONITORED;
        }
        int left = dfs(node->left);
        int right = dfs(node->right);
        if (left == NOT_MONITORED || right == NOT_MONITORED) {
            cameras++;
            return HAS_CAMERA;
        }
        if (left == HAS_CAMERA || right == HAS_CAMERA) {
            return MONITORED;
        }
        return NOT_MONITORED;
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
    minCameraCover(root) {
        const NOT_MONITORED = 0;
        const HAS_CAMERA = 1;
        const MONITORED = 2;
        let cameras = 0;

        const dfs = node => {
            if (node === null) {
                return MONITORED;
            }
            const left = dfs(node.left);
            const right = dfs(node.right);
            if (left === NOT_MONITORED || right === NOT_MONITORED) {
                cameras++;
                return HAS_CAMERA;
            }
            if (left === HAS_CAMERA || right === HAS_CAMERA) {
                return MONITORED;
            }
            return NOT_MONITORED;
        };

        if (dfs(root) === NOT_MONITORED) {
            cameras++;
        }
        return cameras;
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
    private const int NotMonitored = 0;
    private const int HasCamera = 1;
    private const int Monitored = 2;

    private int cameras;

    public int MinCameraCover(TreeNode root) {
        cameras = 0;
        if (Dfs(root) == NotMonitored) {
            cameras++;
        }
        return cameras;
    }

    private int Dfs(TreeNode node) {
        if (node == null) {
            return Monitored;
        }
        int left = Dfs(node.left);
        int right = Dfs(node.right);
        if (left == NotMonitored || right == NotMonitored) {
            cameras++;
            return HasCamera;
        }
        if (left == HasCamera || right == HasCamera) {
            return Monitored;
        }
        return NotMonitored;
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

func minCameraCover(root *TreeNode) int {
    const (
        notMonitored = iota
        hasCamera
        monitored
    )
    cameras := 0
    var dfs func(node *TreeNode) int
    dfs = func(node *TreeNode) int {
        if node == nil {
            return monitored
        }
        left, right := dfs(node.Left), dfs(node.Right)
        if left == notMonitored || right == notMonitored {
            cameras++
            return hasCamera
        }
        if left == hasCamera || right == hasCamera {
            return monitored
        }
        return notMonitored
    }
    if dfs(root) == notMonitored {
        cameras++
    }
    return cameras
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
    private val notMonitored = 0
    private val hasCamera = 1
    private val monitored = 2

    private var cameras = 0

    fun minCameraCover(root: TreeNode?): Int {
        cameras = 0
        if (dfs(root) == notMonitored) {
            cameras++
        }
        return cameras
    }

    private fun dfs(node: TreeNode?): Int {
        if (node == null) {
            return monitored
        }
        val left = dfs(node.left)
        val right = dfs(node.right)
        if (left == notMonitored || right == notMonitored) {
            cameras++
            return hasCamera
        }
        if (left == hasCamera || right == hasCamera) {
            return monitored
        }
        return notMonitored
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
    private enum State {
        case notMonitored, hasCamera, monitored
    }

    private var cameras = 0

    func minCameraCover(_ root: TreeNode?) -> Int {
        cameras = 0
        if dfs(root) == .notMonitored {
            cameras += 1
        }
        return cameras
    }

    private func dfs(_ node: TreeNode?) -> State {
        guard let node = node else {
            return .monitored
        }
        let left = dfs(node.left)
        let right = dfs(node.right)
        if left == .notMonitored || right == .notMonitored {
            cameras += 1
            return .hasCamera
        }
        if left == .hasCamera || right == .hasCamera {
            return .monitored
        }
        return .notMonitored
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

use std::rc::Rc;
use std::cell::RefCell;

#[derive(PartialEq)]
enum State {
    NotMonitored,
    HasCamera,
    Monitored,
}

impl Solution {
    pub fn min_camera_cover(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        let mut cameras = 0;
        if Self::dfs(&root, &mut cameras) == State::NotMonitored {
            cameras += 1;
        }
        cameras
    }

    fn dfs(node: &Option<Rc<RefCell<TreeNode>>>, cameras: &mut i32) -> State {
        let node = match node {
            Some(node) => node.borrow(),
            None => return State::Monitored,
        };
        let left = Self::dfs(&node.left, cameras);
        let right = Self::dfs(&node.right, cameras);
        if left == State::NotMonitored || right == State::NotMonitored {
            *cameras += 1;
            return State::HasCamera;
        }
        if left == State::HasCamera || right == State::HasCamera {
            return State::Monitored;
        }
        State::NotMonitored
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
     * @return {number}
     */
    minCameraCover(root: TreeNode | null): number {
        const NOT_MONITORED = 0;
        const HAS_CAMERA = 1;
        const MONITORED = 2;
        let cameras = 0;

        const dfs = (node: TreeNode | null): number => {
            if (node === null) {
                return MONITORED;
            }
            const left = dfs(node.left);
            const right = dfs(node.right);
            if (left === NOT_MONITORED || right === NOT_MONITORED) {
                cameras++;
                return HAS_CAMERA;
            }
            if (left === HAS_CAMERA || right === HAS_CAMERA) {
                return MONITORED;
            }
            return NOT_MONITORED;
        };

        if (dfs(root) === NOT_MONITORED) {
            cameras++;
        }
        return cameras;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree. The space is the recursion stack, which is $O(h)$ for a tree of height $h$ and $O(n)$ in the worst case.

---

## Common Pitfalls

### Forgetting the Root Has No Parent

After the DFS, the root can still be `NOT_MONITORED` because it has no parent to cover it. For a tree with a single node, or a root whose children are both monitored without cameras, you must add one more camera. Without this final check the answer is one too small.

### Placing Cameras on Leaves

A camera on a leaf covers only the leaf and its parent. A camera on the leaf's parent covers at least as much, so the greedy approach places cameras one level above the leaves. Starting from the leaves and putting cameras on them can give a larger count than necessary.

### Treating Empty Children as Unmonitored

A missing child needs no coverage, so it must count as `MONITORED`. If it returned `NOT_MONITORED`, every node with a missing child would be given a camera. In the DP the same idea appears as an empty child costing `0` but being unable to hold a camera.

### Mixing Up "Covered by a Child" and "Covered by the Parent"

In the DP, the states `covered` and `uncovered` look similar but differ in who monitors the node. `uncovered` still needs its parent's camera, so a parent can only use it by placing a camera. Treating it as already satisfied undercounts the cameras.
