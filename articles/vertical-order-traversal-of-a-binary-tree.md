## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Tree Traversals (DFS and BFS)** - Visiting every node while keeping track of extra information such as depth
- **Sorting with Multiple Keys** - Ordering tuples by column, then row, then value
- **Hash Maps** - Grouping values by a key such as the column index
- **Coordinates in a Tree** - Understanding that moving left decreases the column by one and moving right increases it by one

---

## 1. DFS and Sorting

### Intuition

Every node has a well-defined position `(row, col)`, and the answer is just the nodes sorted by that position. So we can do exactly what the statement says: walk the tree once, record `(col, row, val)` for every node, and sort the records.

Sorting the tuples by column first, then row, then value gives precisely the required order: left column to right column, top to bottom inside a column, and smaller values first when two nodes share the same cell.

After sorting, a new group starts whenever the column changes, so we scan the sorted list and open a new list each time we see a column different from the previous one.

### Algorithm

1. Run a DFS from the root at `(row, col) = (0, 0)`.
    - For each node append `(col, row, val)` to a list.
    - Visit the left child at `(row + 1, col - 1)` and the right child at `(row + 1, col + 1)`.
2. Sort the list of tuples.
3. Scan the sorted list:
    - If this is the first entry or its column differs from the previous entry, start a new column list in the result.
    - Append the value to the last column list.
4. Return the result.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def verticalTraversal(self, root: Optional[TreeNode]) -> List[List[int]]:
        nodes = []

        def dfs(node, row, col):
            if not node:
                return
            nodes.append((col, row, node.val))
            dfs(node.left, row + 1, col - 1)
            dfs(node.right, row + 1, col + 1)

        dfs(root, 0, 0)
        nodes.sort()

        res = []
        prevCol = None
        for col, row, val in nodes:
            if col != prevCol:
                res.append([])
                prevCol = col
            res[-1].append(val)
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
    public List<List<Integer>> verticalTraversal(TreeNode root) {
        List<int[]> nodes = new ArrayList<>();
        dfs(root, 0, 0, nodes);
        nodes.sort((a, b) -> {
            if (a[0] != b[0]) return Integer.compare(a[0], b[0]);
            if (a[1] != b[1]) return Integer.compare(a[1], b[1]);
            return Integer.compare(a[2], b[2]);
        });

        List<List<Integer>> res = new ArrayList<>();
        for (int i = 0; i < nodes.size(); i++) {
            if (i == 0 || nodes.get(i)[0] != nodes.get(i - 1)[0]) {
                res.add(new ArrayList<>());
            }
            res.get(res.size() - 1).add(nodes.get(i)[2]);
        }
        return res;
    }

    private void dfs(TreeNode node, int row, int col, List<int[]> nodes) {
        if (node == null) {
            return;
        }
        nodes.add(new int[] {col, row, node.val});
        dfs(node.left, row + 1, col - 1, nodes);
        dfs(node.right, row + 1, col + 1, nodes);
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
    vector<vector<int>> verticalTraversal(TreeNode* root) {
        vector<tuple<int, int, int>> nodes;
        dfs(root, 0, 0, nodes);
        sort(nodes.begin(), nodes.end());

        vector<vector<int>> res;
        for (size_t i = 0; i < nodes.size(); i++) {
            if (i == 0 || get<0>(nodes[i]) != get<0>(nodes[i - 1])) {
                res.push_back({});
            }
            res.back().push_back(get<2>(nodes[i]));
        }
        return res;
    }

private:
    void dfs(TreeNode* node, int row, int col, vector<tuple<int, int, int>>& nodes) {
        if (!node) {
            return;
        }
        nodes.emplace_back(col, row, node->val);
        dfs(node->left, row + 1, col - 1, nodes);
        dfs(node->right, row + 1, col + 1, nodes);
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
     * @return {number[][]}
     */
    verticalTraversal(root) {
        const nodes = [];
        const dfs = (node, row, col) => {
            if (node === null) {
                return;
            }
            nodes.push([col, row, node.val]);
            dfs(node.left, row + 1, col - 1);
            dfs(node.right, row + 1, col + 1);
        };

        dfs(root, 0, 0);
        nodes.sort((a, b) => a[0] - b[0] || a[1] - b[1] || a[2] - b[2]);

        const res = [];
        for (let i = 0; i < nodes.length; i++) {
            if (i === 0 || nodes[i][0] !== nodes[i - 1][0]) {
                res.push([]);
            }
            res[res.length - 1].push(nodes[i][2]);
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
    public IList<IList<int>> VerticalTraversal(TreeNode root) {
        var nodes = new List<(int col, int row, int val)>();
        Dfs(root, 0, 0, nodes);
        nodes.Sort();

        var res = new List<IList<int>>();
        for (int i = 0; i < nodes.Count; i++) {
            if (i == 0 || nodes[i].col != nodes[i - 1].col) {
                res.Add(new List<int>());
            }
            res[res.Count - 1].Add(nodes[i].val);
        }
        return res;
    }

    private void Dfs(TreeNode node, int row, int col, List<(int col, int row, int val)> nodes) {
        if (node == null) {
            return;
        }
        nodes.Add((col, row, node.val));
        Dfs(node.left, row + 1, col - 1, nodes);
        Dfs(node.right, row + 1, col + 1, nodes);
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

func verticalTraversal(root *TreeNode) [][]int {
    var nodes [][3]int
    var dfs func(node *TreeNode, row, col int)
    dfs = func(node *TreeNode, row, col int) {
        if node == nil {
            return
        }
        nodes = append(nodes, [3]int{col, row, node.Val})
        dfs(node.Left, row+1, col-1)
        dfs(node.Right, row+1, col+1)
    }

    dfs(root, 0, 0)
    sort.Slice(nodes, func(i, j int) bool {
        a, b := nodes[i], nodes[j]
        if a[0] != b[0] {
            return a[0] < b[0]
        }
        if a[1] != b[1] {
            return a[1] < b[1]
        }
        return a[2] < b[2]
    })

    res := [][]int{}
    for i, node := range nodes {
        if i == 0 || node[0] != nodes[i-1][0] {
            res = append(res, []int{})
        }
        res[len(res)-1] = append(res[len(res)-1], node[2])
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
    fun verticalTraversal(root: TreeNode?): List<List<Int>> {
        val nodes = ArrayList<IntArray>()

        fun dfs(node: TreeNode?, row: Int, col: Int) {
            if (node == null) {
                return
            }
            nodes.add(intArrayOf(col, row, node.`val`))
            dfs(node.left, row + 1, col - 1)
            dfs(node.right, row + 1, col + 1)
        }

        dfs(root, 0, 0)
        nodes.sortWith(compareBy<IntArray>({ it[0] }, { it[1] }, { it[2] }))

        val res = ArrayList<MutableList<Int>>()
        for (i in nodes.indices) {
            if (i == 0 || nodes[i][0] != nodes[i - 1][0]) {
                res.add(ArrayList())
            }
            res[res.size - 1].add(nodes[i][2])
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
    func verticalTraversal(_ root: TreeNode?) -> [[Int]] {
        var nodes: [(col: Int, row: Int, val: Int)] = []

        func dfs(_ node: TreeNode?, _ row: Int, _ col: Int) {
            guard let node = node else {
                return
            }
            nodes.append((col, row, node.val))
            dfs(node.left, row + 1, col - 1)
            dfs(node.right, row + 1, col + 1)
        }

        dfs(root, 0, 0)
        nodes.sort { ($0.col, $0.row, $0.val) < ($1.col, $1.row, $1.val) }

        var res: [[Int]] = []
        for i in 0..<nodes.count {
            if i == 0 || nodes[i].col != nodes[i - 1].col {
                res.append([])
            }
            res[res.count - 1].append(nodes[i].val)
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
    pub fn vertical_traversal(root: Option<Rc<RefCell<TreeNode>>>) -> Vec<Vec<i32>> {
        fn dfs(node: &Option<Rc<RefCell<TreeNode>>>, row: i32, col: i32, nodes: &mut Vec<(i32, i32, i32)>) {
            if let Some(node) = node {
                let node = node.borrow();
                nodes.push((col, row, node.val));
                dfs(&node.left, row + 1, col - 1, nodes);
                dfs(&node.right, row + 1, col + 1, nodes);
            }
        }

        let mut nodes = Vec::new();
        dfs(&root, 0, 0, &mut nodes);
        nodes.sort();

        let mut res: Vec<Vec<i32>> = Vec::new();
        for (i, &(col, _, val)) in nodes.iter().enumerate() {
            if i == 0 || col != nodes[i - 1].0 {
                res.push(Vec::new());
            }
            res.last_mut().unwrap().push(val);
        }
        res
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
     * @return {number[][]}
     */
    verticalTraversal(root: TreeNode | null): number[][] {
        const nodes: [number, number, number][] = [];
        const dfs = (node: TreeNode | null, row: number, col: number): void => {
            if (node === null) {
                return;
            }
            nodes.push([col, row, node.val]);
            dfs(node.left, row + 1, col - 1);
            dfs(node.right, row + 1, col + 1);
        };

        dfs(root, 0, 0);
        nodes.sort((a, b) => a[0] - b[0] || a[1] - b[1] || a[2] - b[2]);

        const res: number[][] = [];
        for (let i = 0; i < nodes.length; i++) {
            if (i === 0 || nodes[i][0] !== nodes[i - 1][0]) {
                res.push([]);
            }
            res[res.length - 1].push(nodes[i][2]);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree.

---

## 2. BFS with a Hash Map

### Intuition

Sorting everything at once treats the row as just another sort key, but a level-order traversal already hands us the nodes row by row. If we process one level at a time and append each node to its column's list, every column list ends up in top-to-bottom order for free.

The only thing left is the tie rule: two nodes in the same row and column must be ordered by value. Nodes in the same row are all in the same level, so we collect a level's `(col, val)` pairs and sort just that level before appending. Pairs with equal columns come out ordered by value, and different columns do not interfere with each other.

A hash map from column to list of values stores the result. At the end we read the columns in increasing order.

### Algorithm

1. Create a map `columns` from column index to a list of values, and a queue holding `(node, col)` starting with `(root, 0)`.
2. While the queue is not empty:
    - Take exactly the nodes currently in the queue (one level) and record `(col, val)` for each, pushing their children with columns `col - 1` and `col + 1`.
    - Sort the level's pairs.
    - Append each value to `columns[col]`.
3. Visit the column indices in increasing order and collect their lists as the result.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def verticalTraversal(self, root: Optional[TreeNode]) -> List[List[int]]:
        columns = defaultdict(list)
        q = deque([(root, 0)])

        while q:
            level = []
            for _ in range(len(q)):
                node, col = q.popleft()
                level.append((col, node.val))
                if node.left:
                    q.append((node.left, col - 1))
                if node.right:
                    q.append((node.right, col + 1))

            level.sort()
            for col, val in level:
                columns[col].append(val)

        return [columns[col] for col in sorted(columns)]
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
    public List<List<Integer>> verticalTraversal(TreeNode root) {
        TreeMap<Integer, List<Integer>> columns = new TreeMap<>();
        Queue<TreeNode> nodeQ = new LinkedList<>();
        Queue<Integer> colQ = new LinkedList<>();
        nodeQ.add(root);
        colQ.add(0);

        while (!nodeQ.isEmpty()) {
            List<int[]> level = new ArrayList<>();
            for (int i = nodeQ.size(); i > 0; i--) {
                TreeNode node = nodeQ.poll();
                int col = colQ.poll();
                level.add(new int[] {col, node.val});
                if (node.left != null) {
                    nodeQ.add(node.left);
                    colQ.add(col - 1);
                }
                if (node.right != null) {
                    nodeQ.add(node.right);
                    colQ.add(col + 1);
                }
            }

            level.sort((a, b) -> a[0] != b[0] ? Integer.compare(a[0], b[0]) : Integer.compare(a[1], b[1]));
            for (int[] entry : level) {
                columns.computeIfAbsent(entry[0], k -> new ArrayList<>()).add(entry[1]);
            }
        }

        return new ArrayList<>(columns.values());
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
    vector<vector<int>> verticalTraversal(TreeNode* root) {
        map<int, vector<int>> columns;
        queue<pair<TreeNode*, int>> q;
        q.push({root, 0});

        while (!q.empty()) {
            vector<pair<int, int>> level;
            for (int i = q.size(); i > 0; i--) {
                auto [node, col] = q.front();
                q.pop();
                level.push_back({col, node->val});
                if (node->left) q.push({node->left, col - 1});
                if (node->right) q.push({node->right, col + 1});
            }

            sort(level.begin(), level.end());
            for (auto& [col, val] : level) {
                columns[col].push_back(val);
            }
        }

        vector<vector<int>> res;
        for (auto& [col, vals] : columns) {
            res.push_back(vals);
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
     * @return {number[][]}
     */
    verticalTraversal(root) {
        const columns = new Map();
        let queue = [[root, 0]];

        while (queue.length > 0) {
            const next = [];
            const level = [];
            for (const [node, col] of queue) {
                level.push([col, node.val]);
                if (node.left) next.push([node.left, col - 1]);
                if (node.right) next.push([node.right, col + 1]);
            }

            level.sort((a, b) => a[0] - b[0] || a[1] - b[1]);
            for (const [col, val] of level) {
                if (!columns.has(col)) columns.set(col, []);
                columns.get(col).push(val);
            }
            queue = next;
        }

        const keys = [...columns.keys()].sort((a, b) => a - b);
        return keys.map(col => columns.get(col));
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
    public IList<IList<int>> VerticalTraversal(TreeNode root) {
        var columns = new SortedDictionary<int, List<int>>();
        var q = new Queue<(TreeNode node, int col)>();
        q.Enqueue((root, 0));

        while (q.Count > 0) {
            var level = new List<(int col, int val)>();
            for (int i = q.Count; i > 0; i--) {
                var (node, col) = q.Dequeue();
                level.Add((col, node.val));
                if (node.left != null) q.Enqueue((node.left, col - 1));
                if (node.right != null) q.Enqueue((node.right, col + 1));
            }

            level.Sort();
            foreach (var (col, val) in level) {
                if (!columns.ContainsKey(col)) columns[col] = new List<int>();
                columns[col].Add(val);
            }
        }

        var res = new List<IList<int>>();
        foreach (var vals in columns.Values) {
            res.Add(vals);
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

func verticalTraversal(root *TreeNode) [][]int {
    type entry struct {
        node *TreeNode
        col  int
    }

    columns := map[int][]int{}
    queue := []entry{{root, 0}}

    for len(queue) > 0 {
        var next []entry
        level := [][2]int{}
        for _, e := range queue {
            level = append(level, [2]int{e.col, e.node.Val})
            if e.node.Left != nil {
                next = append(next, entry{e.node.Left, e.col - 1})
            }
            if e.node.Right != nil {
                next = append(next, entry{e.node.Right, e.col + 1})
            }
        }

        sort.Slice(level, func(i, j int) bool {
            if level[i][0] != level[j][0] {
                return level[i][0] < level[j][0]
            }
            return level[i][1] < level[j][1]
        })
        for _, p := range level {
            columns[p[0]] = append(columns[p[0]], p[1])
        }
        queue = next
    }

    keys := []int{}
    for col := range columns {
        keys = append(keys, col)
    }
    sort.Ints(keys)

    res := [][]int{}
    for _, col := range keys {
        res = append(res, columns[col])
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
    fun verticalTraversal(root: TreeNode?): List<List<Int>> {
        val columns = sortedMapOf<Int, MutableList<Int>>()
        val queue = ArrayDeque<Pair<TreeNode, Int>>()
        queue.add(Pair(root!!, 0))

        while (queue.isNotEmpty()) {
            val level = ArrayList<Pair<Int, Int>>()
            repeat(queue.size) {
                val (node, col) = queue.removeFirst()
                level.add(Pair(col, node.`val`))
                node.left?.let { queue.add(Pair(it, col - 1)) }
                node.right?.let { queue.add(Pair(it, col + 1)) }
            }

            level.sortWith(compareBy({ it.first }, { it.second }))
            for ((col, v) in level) {
                columns.getOrPut(col) { ArrayList() }.add(v)
            }
        }

        return columns.values.toList()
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
    func verticalTraversal(_ root: TreeNode?) -> [[Int]] {
        var columns = [Int: [Int]]()
        var queue: [(TreeNode, Int)] = []
        if let root = root {
            queue.append((root, 0))
        }

        while !queue.isEmpty {
            var next: [(TreeNode, Int)] = []
            var level: [(Int, Int)] = []
            for (node, col) in queue {
                level.append((col, node.val))
                if let left = node.left {
                    next.append((left, col - 1))
                }
                if let right = node.right {
                    next.append((right, col + 1))
                }
            }

            level.sort { ($0.0, $0.1) < ($1.0, $1.1) }
            for (col, val) in level {
                columns[col, default: []].append(val)
            }
            queue = next
        }

        return columns.keys.sorted().map { columns[$0]! }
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

use std::collections::BTreeMap;

impl Solution {
    pub fn vertical_traversal(root: Option<Rc<RefCell<TreeNode>>>) -> Vec<Vec<i32>> {
        let mut columns: BTreeMap<i32, Vec<i32>> = BTreeMap::new();
        let mut queue: Vec<(Rc<RefCell<TreeNode>>, i32)> = Vec::new();
        if let Some(node) = root {
            queue.push((node, 0));
        }

        while !queue.is_empty() {
            let mut next = Vec::new();
            let mut level: Vec<(i32, i32)> = Vec::new();
            for (node, col) in queue {
                let node = node.borrow();
                level.push((col, node.val));
                if let Some(left) = &node.left {
                    next.push((Rc::clone(left), col - 1));
                }
                if let Some(right) = &node.right {
                    next.push((Rc::clone(right), col + 1));
                }
            }

            level.sort();
            for (col, val) in level {
                columns.entry(col).or_default().push(val);
            }
            queue = next;
        }

        columns.into_values().collect()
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
     * @return {number[][]}
     */
    verticalTraversal(root: TreeNode | null): number[][] {
        const columns = new Map<number, number[]>();
        let queue: [TreeNode, number][] = root ? [[root, 0]] : [];

        while (queue.length > 0) {
            const next: [TreeNode, number][] = [];
            const level: [number, number][] = [];
            for (const [node, col] of queue) {
                level.push([col, node.val]);
                if (node.left) next.push([node.left, col - 1]);
                if (node.right) next.push([node.right, col + 1]);
            }

            level.sort((a, b) => a[0] - b[0] || a[1] - b[1]);
            for (const [col, val] of level) {
                if (!columns.has(col)) columns.set(col, []);
                columns.get(col)!.push(val);
            }
            queue = next;
        }

        const keys = [...columns.keys()].sort((a, b) => a - b);
        return keys.map(col => columns.get(col)!);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree.

---

## Common Pitfalls

### Hitting Python's Recursion Limit

A chain of 1,000 nodes can exceed Python's default recursion limit in the DFS approach. The NeetCode driver calls `sys.setrecursionlimit(10000)` before the traversal. To run DFS locally, import `sys` and make the same call. The BFS approach uses a queue and needs no recursion.

### Ordering Ties by Visit Order Instead of by Value

Two nodes in the same row and column must appear in increasing order of value, regardless of whether a DFS or BFS reached them first. In `[8,4,12,2,9,6,14]`, both `9` and `6` sit at `(2, 0)` and `6` must come first even though `9` is found first. Always include the value in the sort key.

### Sorting by Value Within a Column

It is tempting to sort each column purely by value. That breaks the top-to-bottom rule: in `[5,3,7,null,4,6]`, column `0` must be `[5,4,6]` (row 0, then the two nodes in row 2), not `[4,5,6]`. Sort by row first and use the value only to break ties.

### Using a Plain DFS Without Tracking Rows

A DFS visits nodes in an order unrelated to depth, so appending to column lists as you go puts a deep node before a shallow one. Either record the row and sort, or use BFS so rows arrive in order.

### Forgetting Columns Can Be Negative

Columns to the left of the root have negative indices. Use a map keyed by column (or an offset) and read the keys in sorted order instead of indexing into an array from `0`.
