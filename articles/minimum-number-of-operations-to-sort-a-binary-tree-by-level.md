## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Trees & Breadth-First Search (BFS)** - Traversing a binary tree level by level using a queue or level list
- **Sorting & Hash Maps** - Comparing an array against its sorted target while tracking element indices
- **Permutation Cycles** - Understanding that sorting a cycle of length $L$ with arbitrary swaps takes $L - 1$ swaps

---

## 1. BFS + Sorting & Hash Map

### Intuition

Since swaps can only occur between nodes at the same depth, each level of the binary tree is completely independent. For a single level's array of distinct values, we want the minimum number of arbitrary swaps needed to match its sorted order.

If we sort a copy of the level's values to know the target value at every index, we can greedily fix positions from left to right. Whenever the current element does not match the target value, we swap it directly with wherever the target value currently lives (looked up in $O(1)$ using a hash map) and update the map accordingly. Each such swap puts at least one element into its final position, achieving the minimum number of swaps.

### Algorithm

1. If `root` is `null`, return `0`. Initialize a BFS queue (or list) with `root` and `res = 0`.
2. For each level:
   - Extract the values of all nodes at the current level into an array `vals`, and collect their non-null children for the next level.
   - Create a sorted copy `target` of `vals`, and build a hash map `pos` mapping each value to its current index in `vals`.
   - Iterate `i` from `0` to `vals.length - 1`:
     - If `vals[i] != target[i]`:
       - Increment `res`.
       - Find `curPos = pos[target[i]]`.
       - Update `pos[vals[i]] = curPos` and `pos[target[i]] = i`.
       - Swap `vals[i]` and `vals[curPos]`.
3. Return `res`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def minimumOperations(self, root: Optional[TreeNode]) -> int:
        if not root:
            return 0

        res = 0
        q = deque([root])

        while q:
            level_size = len(q)
            vals = []
            for _ in range(level_size):
                node = q.popleft()
                vals.append(node.val)
                if node.left:
                    q.append(node.left)
                if node.right:
                    q.append(node.right)

            target = sorted(vals)
            pos = {val: i for i, val in enumerate(vals)}

            for i in range(len(vals)):
                if vals[i] != target[i]:
                    res += 1
                    cur_pos = pos[target[i]]
                    pos[vals[i]] = cur_pos
                    pos[target[i]] = i
                    vals[i], vals[cur_pos] = vals[cur_pos], vals[i]

        return res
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
    public int minimumOperations(TreeNode root) {
        if (root == null) {
            return 0;
        }

        int res = 0;
        Queue<TreeNode> q = new ArrayDeque<>();
        q.offer(root);

        while (!q.isEmpty()) {
            int size = q.size();
            int[] vals = new int[size];
            Map<Integer, Integer> pos = new HashMap<>();

            for (int i = 0; i < size; i++) {
                TreeNode node = q.poll();
                vals[i] = node.val;
                pos.put(node.val, i);
                if (node.left != null) {
                    q.offer(node.left);
                }
                if (node.right != null) {
                    q.offer(node.right);
                }
            }

            int[] target = vals.clone();
            Arrays.sort(target);

            for (int i = 0; i < size; i++) {
                if (vals[i] != target[i]) {
                    res++;
                    int curPos = pos.get(target[i]);
                    pos.put(vals[i], curPos);
                    pos.put(target[i], i);
                    int tmp = vals[i];
                    vals[i] = vals[curPos];
                    vals[curPos] = tmp;
                }
            }
        }

        return res;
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
    int minimumOperations(TreeNode* root) {
        if (!root) {
            return 0;
        }

        int res = 0;
        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            int size = q.size();
            vector<int> vals(size);
            unordered_map<int, int> pos;

            for (int i = 0; i < size; i++) {
                TreeNode* node = q.front();
                q.pop();
                vals[i] = node->val;
                pos[node->val] = i;
                if (node->left) {
                    q.push(node->left);
                }
                if (node->right) {
                    q.push(node->right);
                }
            }

            vector<int> target = vals;
            sort(target.begin(), target.end());

            for (int i = 0; i < size; i++) {
                if (vals[i] != target[i]) {
                    res++;
                    int curPos = pos[target[i]];
                    pos[vals[i]] = curPos;
                    pos[target[i]] = i;
                    swap(vals[i], vals[curPos]);
                }
            }
        }

        return res;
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
    minimumOperations(root) {
        if (!root) {
            return 0;
        }

        let res = 0;
        let level = [root];

        while (level.length > 0) {
            const vals = [];
            const next = [];
            const pos = new Map();

            for (let i = 0; i < level.length; i++) {
                const node = level[i];
                vals.push(node.val);
                pos.set(node.val, i);
                if (node.left) {
                    next.push(node.left);
                }
                if (node.right) {
                    next.push(node.right);
                }
            }

            const target = [...vals].sort((a, b) => a - b);

            for (let i = 0; i < vals.length; i++) {
                if (vals[i] !== target[i]) {
                    res++;
                    const curPos = pos.get(target[i]);
                    pos.set(vals[i], curPos);
                    pos.set(target[i], i);
                    [vals[i], vals[curPos]] = [vals[curPos], vals[i]];
                }
            }

            level = next;
        }

        return res;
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
    public int MinimumOperations(TreeNode root) {
        if (root == null) {
            return 0;
        }

        int res = 0;
        Queue<TreeNode> q = new Queue<TreeNode>();
        q.Enqueue(root);

        while (q.Count > 0) {
            int size = q.Count;
            int[] vals = new int[size];
            Dictionary<int, int> pos = new Dictionary<int, int>(size);

            for (int i = 0; i < size; i++) {
                TreeNode node = q.Dequeue();
                vals[i] = node.val;
                pos[node.val] = i;
                if (node.left != null) {
                    q.Enqueue(node.left);
                }
                if (node.right != null) {
                    q.Enqueue(node.right);
                }
            }

            int[] target = (int[])vals.Clone();
            Array.Sort(target);

            for (int i = 0; i < size; i++) {
                if (vals[i] != target[i]) {
                    res++;
                    int curPos = pos[target[i]];
                    pos[vals[i]] = curPos;
                    pos[target[i]] = i;
                    int tmp = vals[i];
                    vals[i] = vals[curPos];
                    vals[curPos] = tmp;
                }
            }
        }

        return res;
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
func minimumOperations(root *TreeNode) int {
    if root == nil {
        return 0
    }

    res := 0
    level := []*TreeNode{root}

    for len(level) > 0 {
        size := len(level)
        vals := make([]int, size)
        pos := make(map[int]int, size)
        next := []*TreeNode{}

        for i, node := range level {
            vals[i] = node.Val
            pos[node.Val] = i
            if node.Left != nil {
                next = append(next, node.Left)
            }
            if node.Right != nil {
                next = append(next, node.Right)
            }
        }

        target := make([]int, size)
        copy(target, vals)
        sort.Ints(target)

        for i := 0; i < size; i++ {
            if vals[i] != target[i] {
                res++
                curPos := pos[target[i]]
                pos[vals[i]] = curPos
                pos[target[i]] = i
                vals[i], vals[curPos] = vals[curPos], vals[i]
            }
        }

        level = next
    }

    return res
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
    fun minimumOperations(root: TreeNode?): Int {
        if (root == null) {
            return 0
        }

        var res = 0
        var level = listOf(root)

        while (level.isNotEmpty()) {
            val size = level.size
            val vals = IntArray(size)
            val pos = HashMap<Int, Int>(size)
            val next = mutableListOf<TreeNode>()

            for (i in 0 until size) {
                val node = level[i]
                vals[i] = node.`val`
                pos[node.`val`] = i
                node.left?.let { next.add(it) }
                node.right?.let { next.add(it) }
            }

            val target = vals.copyOf()
            target.sort()

            for (i in 0 until size) {
                if (vals[i] != target[i]) {
                    res++
                    val curPos = pos[target[i]]!!
                    pos[vals[i]] = curPos
                    pos[target[i]] = i
                    val tmp = vals[i]
                    vals[i] = vals[curPos]
                    vals[curPos] = tmp
                }
            }

            level = next
        }

        return res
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
    func minimumOperations(_ root: TreeNode?) -> Int {
        guard let root = root else {
            return 0
        }

        var res = 0
        var level = [root]

        while !level.isEmpty {
            let size = level.count
            var vals = [Int]()
            vals.reserveCapacity(size)
            var pos = [Int: Int](minimumCapacity: size)
            var next = [TreeNode]()

            for (i, node) in level.enumerated() {
                vals.append(node.val)
                pos[node.val] = i
                if let left = node.left {
                    next.append(left)
                }
                if let right = node.right {
                    next.append(right)
                }
            }

            let target = vals.sorted()

            for i in 0..<size {
                if vals[i] != target[i] {
                    res += 1
                    let curPos = pos[target[i]]!
                    pos[vals[i]] = curPos
                    pos[target[i]] = i
                    vals.swapAt(i, curPos)
                }
            }

            level = next
        }

        return res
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
use std::collections::HashMap;
use std::rc::Rc;

impl Solution {
    pub fn minimum_operations(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        let Some(root) = root else {
            return 0;
        };

        let mut res = 0;
        let mut level = vec![root];

        while !level.is_empty() {
            let size = level.len();
            let mut vals = Vec::with_capacity(size);
            let mut pos = HashMap::with_capacity(size);
            let mut next = Vec::new();

            for (i, node) in level.into_iter().enumerate() {
                let n = node.borrow();
                vals.push(n.val);
                pos.insert(n.val, i);
                if let Some(left) = n.left.clone() {
                    next.push(left);
                }
                if let Some(right) = n.right.clone() {
                    next.push(right);
                }
            }

            let mut target = vals.clone();
            target.sort_unstable();

            for i in 0..size {
                if vals[i] != target[i] {
                    res += 1;
                    let cur_pos = pos[&target[i]];
                    pos.insert(vals[i], cur_pos);
                    pos.insert(target[i], i);
                    vals.swap(i, cur_pos);
                }
            }

            level = next;
        }

        res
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
    minimumOperations(root: TreeNode | null): number {
        if (!root) {
            return 0;
        }

        let res = 0;
        let level: TreeNode[] = [root];

        while (level.length > 0) {
            const vals: number[] = [];
            const next: TreeNode[] = [];
            const pos = new Map<number, number>();

            for (let i = 0; i < level.length; i++) {
                const node = level[i];
                vals.push(node.val);
                pos.set(node.val, i);
                if (node.left) {
                    next.push(node.left);
                }
                if (node.right) {
                    next.push(node.right);
                }
            }

            const target = [...vals].sort((a, b) => a - b);

            for (let i = 0; i < vals.length; i++) {
                if (vals[i] !== target[i]) {
                    res++;
                    const curPos = pos.get(target[i])!;
                    pos.set(vals[i], curPos);
                    pos.set(target[i], i);
                    [vals[i], vals[curPos]] = [vals[curPos], vals[i]];
                }
            }

            level = next;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the binary tree. Sorting level $d$ of width $m_d$ takes $O(m_d \log m_d)$, and $\sum m_d \log m_d \le n \log n$.

---

## 2. BFS + Cycle Decomposition

### Intuition

Instead of physically swapping values and maintaining a hash map, we can view sorting a level as a permutation of indices. If we pair each node's value with its original index `(val, originalIdx)` and sort these pairs by `val`, then index `i` in the sorted array tells us which original index `order[i]` belongs at position `i`.

Every permutation decomposes into disjoint cycles. A cycle of length $L$ takes exactly $L - 1$ swaps to sort, because each swap can place one element into its final position until the last two elements settle together. Tracing every unvisited cycle with a simple boolean array eliminates hash map overhead and performs no value mutations.

### Algorithm

1. If `root` is `null`, return `0`. Initialize `level = [root]` and `res = 0`.
2. While `level` is non-empty:
   - Build a list of `(node.val, i)` pairs for all nodes in `level`, and collect all non-null children into `next`.
   - Sort the pairs in ascending order of value.
   - Allocate a `visited` boolean array of length `level.length`.
   - For each index `i` from `0` to `level.length - 1`:
     - If `visited[i]` is already `true` or `order[i].index == i`, skip it.
     - Otherwise, follow `j = order[j].index` while `!visited[j]`, marking each visited index and counting `cycleLen`.
     - Add `cycleLen - 1` to `res`.
   - Set `level = next`.
3. Return `res`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def minimumOperations(self, root: Optional[TreeNode]) -> int:
        if not root:
            return 0

        res = 0
        level = [root]

        while level:
            order = sorted(range(len(level)), key=lambda i: level[i].val)
            visited = [False] * len(order)

            for i in range(len(order)):
                if visited[i] or order[i] == i:
                    continue
                cycle_len = 0
                j = i
                while not visited[j]:
                    visited[j] = True
                    j = order[j]
                    cycle_len += 1
                res += cycle_len - 1

            level = [
                child
                for node in level
                for child in (node.left, node.right)
                if child
            ]

        return res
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
    public int minimumOperations(TreeNode root) {
        if (root == null) {
            return 0;
        }

        int res = 0;
        List<TreeNode> level = new ArrayList<>();
        level.add(root);

        while (!level.isEmpty()) {
            int size = level.size();
            int[][] order = new int[size][2];
            List<TreeNode> next = new ArrayList<>();

            for (int i = 0; i < size; i++) {
                TreeNode node = level.get(i);
                order[i][0] = node.val;
                order[i][1] = i;
                if (node.left != null) {
                    next.add(node.left);
                }
                if (node.right != null) {
                    next.add(node.right);
                }
            }

            Arrays.sort(order, Comparator.comparingInt(a -> a[0]));
            boolean[] visited = new boolean[size];

            for (int i = 0; i < size; i++) {
                if (visited[i] || order[i][1] == i) {
                    continue;
                }
                int cycleLen = 0;
                int j = i;
                while (!visited[j]) {
                    visited[j] = true;
                    j = order[j][1];
                    cycleLen++;
                }
                res += cycleLen - 1;
            }

            level = next;
        }

        return res;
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
    int minimumOperations(TreeNode* root) {
        if (!root) {
            return 0;
        }

        int res = 0;
        vector<TreeNode*> level = {root};

        while (!level.empty()) {
            int size = level.size();
            vector<pair<int, int>> order(size);
            vector<TreeNode*> next;

            for (int i = 0; i < size; i++) {
                TreeNode* node = level[i];
                order[i] = {node->val, i};
                if (node->left) {
                    next.push_back(node->left);
                }
                if (node->right) {
                    next.push_back(node->right);
                }
            }

            sort(order.begin(), order.end());
            vector<bool> visited(size, false);

            for (int i = 0; i < size; i++) {
                if (visited[i] || order[i].second == i) {
                    continue;
                }
                int cycleLen = 0;
                int j = i;
                while (!visited[j]) {
                    visited[j] = true;
                    j = order[j].second;
                    cycleLen++;
                }
                res += cycleLen - 1;
            }

            level = move(next);
        }

        return res;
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
    minimumOperations(root) {
        if (!root) {
            return 0;
        }

        let res = 0;
        let level = [root];

        while (level.length > 0) {
            const size = level.length;
            const order = [];
            const next = [];

            for (let i = 0; i < size; i++) {
                const node = level[i];
                order.push([node.val, i]);
                if (node.left) {
                    next.push(node.left);
                }
                if (node.right) {
                    next.push(node.right);
                }
            }

            order.sort((a, b) => a[0] - b[0]);
            const visited = new Array(size).fill(false);

            for (let i = 0; i < size; i++) {
                if (visited[i] || order[i][1] === i) {
                    continue;
                }
                let cycleLen = 0;
                let j = i;
                while (!visited[j]) {
                    visited[j] = true;
                    j = order[j][1];
                    cycleLen++;
                }
                res += cycleLen - 1;
            }

            level = next;
        }

        return res;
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
    public int MinimumOperations(TreeNode root) {
        if (root == null) {
            return 0;
        }

        int res = 0;
        List<TreeNode> level = new List<TreeNode> { root };

        while (level.Count > 0) {
            int size = level.Count;
            (int val, int idx)[] order = new (int, int)[size];
            List<TreeNode> next = new List<TreeNode>();

            for (int i = 0; i < size; i++) {
                TreeNode node = level[i];
                order[i] = (node.val, i);
                if (node.left != null) {
                    next.Add(node.left);
                }
                if (node.right != null) {
                    next.Add(node.right);
                }
            }

            Array.Sort(order, (a, b) => a.val.CompareTo(b.val));
            bool[] visited = new bool[size];

            for (int i = 0; i < size; i++) {
                if (visited[i] || order[i].idx == i) {
                    continue;
                }
                int cycleLen = 0;
                int j = i;
                while (!visited[j]) {
                    visited[j] = true;
                    j = order[j].idx;
                    cycleLen++;
                }
                res += cycleLen - 1;
            }

            level = next;
        }

        return res;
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
func minimumOperations(root *TreeNode) int {
    if root == nil {
        return 0
    }

    res := 0
    level := []*TreeNode{root}

    for len(level) > 0 {
        size := len(level)
        order := make([][2]int, size)
        next := []*TreeNode{}

        for i, node := range level {
            order[i] = [2]int{node.Val, i}
            if node.Left != nil {
                next = append(next, node.Left)
            }
            if node.Right != nil {
                next = append(next, node.Right)
            }
        }

        sort.Slice(order, func(i, j int) bool {
            return order[i][0] < order[j][0]
        })

        visited := make([]bool, size)
        for i := 0; i < size; i++ {
            if visited[i] || order[i][1] == i {
                continue
            }
            cycleLen := 0
            j := i
            for !visited[j] {
                visited[j] = true
                j = order[j][1]
                cycleLen++
            }
            res += cycleLen - 1
        }

        level = next
    }

    return res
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
    fun minimumOperations(root: TreeNode?): Int {
        if (root == null) {
            return 0
        }

        var res = 0
        var level = listOf(root)

        while (level.isNotEmpty()) {
            val size = level.size
            val order = Array(size) { i -> intArrayOf(level[i].`val`, i) }
            val next = mutableListOf<TreeNode>()

            for (node in level) {
                node.left?.let { next.add(it) }
                node.right?.let { next.add(it) }
            }

            order.sortBy { it[0] }
            val visited = BooleanArray(size)

            for (i in 0 until size) {
                if (visited[i] || order[i][1] == i) {
                    continue
                }
                var cycleLen = 0
                var j = i
                while (!visited[j]) {
                    visited[j] = true
                    j = order[j][1]
                    cycleLen++
                }
                res += cycleLen - 1
            }

            level = next
        }

        return res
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
    func minimumOperations(_ root: TreeNode?) -> Int {
        guard let root = root else {
            return 0
        }

        var res = 0
        var level = [root]

        while !level.isEmpty {
            let size = level.count
            var order = [(Int, Int)]()
            order.reserveCapacity(size)
            var next = [TreeNode]()

            for (i, node) in level.enumerated() {
                order.append((node.val, i))
                if let left = node.left {
                    next.append(left)
                }
                if let right = node.right {
                    next.append(right)
                }
            }

            order.sort { $0.0 < $1.0 }
            var visited = Array(repeating: false, count: size)

            for i in 0..<size {
                if visited[i] || order[i].1 == i {
                    continue
                }
                var cycleLen = 0
                var j = i
                while !visited[j] {
                    visited[j] = true
                    j = order[j].1
                    cycleLen += 1
                }
                res += cycleLen - 1
            }

            level = next
        }

        return res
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
    pub fn minimum_operations(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        let Some(root) = root else {
            return 0;
        };

        let mut res = 0;
        let mut level = vec![root];

        while !level.is_empty() {
            let size = level.len();
            let mut order = Vec::with_capacity(size);
            let mut next = Vec::new();

            for (i, node) in level.into_iter().enumerate() {
                let n = node.borrow();
                order.push((n.val, i));
                if let Some(left) = n.left.clone() {
                    next.push(left);
                }
                if let Some(right) = n.right.clone() {
                    next.push(right);
                }
            }

            order.sort_unstable();
            let mut visited = vec![false; size];

            for i in 0..size {
                if visited[i] || order[i].1 == i {
                    continue;
                }
                let mut cycle_len = 0;
                let mut j = i;
                while !visited[j] {
                    visited[j] = true;
                    j = order[j].1;
                    cycle_len += 1;
                }
                res += cycle_len - 1;
            }

            level = next;
        }

        res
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
    minimumOperations(root: TreeNode | null): number {
        if (!root) {
            return 0;
        }

        let res = 0;
        let level: TreeNode[] = [root];

        while (level.length > 0) {
            const size = level.length;
            const order: [number, number][] = [];
            const next: TreeNode[] = [];

            for (let i = 0; i < size; i++) {
                const node = level[i];
                order.push([node.val, i]);
                if (node.left) {
                    next.push(node.left);
                }
                if (node.right) {
                    next.push(node.right);
                }
            }

            order.sort((a, b) => a[0] - b[0]);
            const visited: boolean[] = new Array(size).fill(false);

            for (let i = 0; i < size; i++) {
                if (visited[i] || order[i][1] === i) {
                    continue;
                }
                let cycleLen = 0;
                let j = i;
                while (!visited[j]) {
                    visited[j] = true;
                    j = order[j][1];
                    cycleLen++;
                }
                res += cycleLen - 1;
            }

            level = next;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the binary tree.

---

## Common Pitfalls

### Counting Inversions Instead of Arbitrary Swaps

Inversions count the minimum number of *adjacent* swaps needed to sort an array, not arbitrary swaps. Because this problem allows swapping any two nodes on the same level regardless of distance, you must count swaps via greedy placement or cycle decomposition (`cycleLen - 1`), not inversions.

### Forgetting to Update the Hash Map After Swapping

In the hash map approach, swapping `vals[i]` with `vals[curPos]` moves `vals[i]` to `curPos`. If you forget to update `pos[vals[i]] = curPos` before performing the swap, later lookups for that value will point to the stale index `i` and overcount operations.

### Confusing Subtree Swaps with Value Swaps

The problem states that only node values are swapped while the tree structure stays fixed. Swapping child pointers or reordering nodes in the BFS queue would alter which nodes belong to subsequent levels and produce wrong answers.
