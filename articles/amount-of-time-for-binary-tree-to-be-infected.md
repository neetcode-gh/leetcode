## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Trees** - Nodes only point downward, so reaching a parent needs extra bookkeeping
- **Graphs and BFS** - Spreading outward from a source one step per minute is a level-by-level BFS
- **Depth First Search (DFS)** - Combining heights returned from the left and right subtrees

---

## 1. Convert to Graph and Breadth First Search

### Intuition

The infection spreads to a node's parent as well as its children, but a tree node only knows its children. If we turn the tree into an undirected graph, the spread becomes a plain BFS from the `start` node: everything one edge away is infected after minute `1`, everything two edges away after minute `2`, and so on.

So the answer is the number of BFS levels needed to reach every node, which is the distance from `start` to the farthest node. We build the adjacency lists with an iterative traversal, then run BFS counting one minute per level. Starting the counter at `-1` makes the first level (the `start` node alone, infected at minute `0`) cost nothing.

### Algorithm

1. Traverse the tree with a stack. For every parent-child pair, add each value to the other's adjacency list.
2. Create a `visited` set containing `start` and a queue containing `start`. Set `minutes = -1`.
3. While the queue is not empty:
    - Process all nodes currently in the queue (one level).
    - For each neighbor not yet visited, mark it visited and add it to the queue.
    - Increase `minutes` by `1`.
4. Return `minutes`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right

class Solution:
    def amountOfTime(self, root: Optional[TreeNode], start: int) -> int:
        graph = defaultdict(list)
        stack = [root]
        while stack:
            node = stack.pop()
            for child in (node.left, node.right):
                if child:
                    graph[node.val].append(child.val)
                    graph[child.val].append(node.val)
                    stack.append(child)

        visited = {start}
        queue = deque([start])
        minutes = -1
        while queue:
            for _ in range(len(queue)):
                node = queue.popleft()
                for neighbor in graph[node]:
                    if neighbor not in visited:
                        visited.add(neighbor)
                        queue.append(neighbor)
            minutes += 1

        return minutes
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
    public int amountOfTime(TreeNode root, int start) {
        Map<Integer, List<Integer>> graph = new HashMap<>();
        Deque<TreeNode> stack = new ArrayDeque<>();
        stack.push(root);
        while (!stack.isEmpty()) {
            TreeNode node = stack.pop();
            for (TreeNode child : new TreeNode[]{node.left, node.right}) {
                if (child != null) {
                    graph.computeIfAbsent(node.val, k -> new ArrayList<>()).add(child.val);
                    graph.computeIfAbsent(child.val, k -> new ArrayList<>()).add(node.val);
                    stack.push(child);
                }
            }
        }

        Set<Integer> visited = new HashSet<>();
        visited.add(start);
        Queue<Integer> queue = new LinkedList<>();
        queue.offer(start);
        int minutes = -1;
        while (!queue.isEmpty()) {
            for (int i = queue.size(); i > 0; i--) {
                int node = queue.poll();
                for (int neighbor : graph.getOrDefault(node, new ArrayList<>())) {
                    if (visited.add(neighbor)) {
                        queue.offer(neighbor);
                    }
                }
            }
            minutes++;
        }

        return minutes;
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
    int amountOfTime(TreeNode* root, int start) {
        unordered_map<int, vector<int>> graph;
        stack<TreeNode*> stk;
        stk.push(root);
        while (!stk.empty()) {
            TreeNode* node = stk.top();
            stk.pop();
            for (TreeNode* child : {node->left, node->right}) {
                if (child) {
                    graph[node->val].push_back(child->val);
                    graph[child->val].push_back(node->val);
                    stk.push(child);
                }
            }
        }

        unordered_set<int> visited{start};
        queue<int> q;
        q.push(start);
        int minutes = -1;
        while (!q.empty()) {
            for (int i = q.size(); i > 0; i--) {
                int node = q.front();
                q.pop();
                for (int neighbor : graph[node]) {
                    if (visited.insert(neighbor).second) {
                        q.push(neighbor);
                    }
                }
            }
            minutes++;
        }

        return minutes;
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
     * @param {number} start
     * @return {number}
     */
    amountOfTime(root, start) {
        const graph = new Map();
        const addEdge = (a, b) => {
            if (!graph.has(a)) graph.set(a, []);
            graph.get(a).push(b);
        };

        const stack = [root];
        while (stack.length) {
            const node = stack.pop();
            for (const child of [node.left, node.right]) {
                if (child) {
                    addEdge(node.val, child.val);
                    addEdge(child.val, node.val);
                    stack.push(child);
                }
            }
        }

        const visited = new Set([start]);
        let queue = [start];
        let minutes = -1;
        while (queue.length) {
            const next = [];
            for (const node of queue) {
                for (const neighbor of graph.get(node) || []) {
                    if (!visited.has(neighbor)) {
                        visited.add(neighbor);
                        next.push(neighbor);
                    }
                }
            }
            queue = next;
            minutes++;
        }

        return minutes;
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
    public int AmountOfTime(TreeNode root, int start) {
        var graph = new Dictionary<int, List<int>>();
        var stack = new Stack<TreeNode>();
        stack.Push(root);
        while (stack.Count > 0) {
            TreeNode node = stack.Pop();
            foreach (TreeNode child in new[] { node.left, node.right }) {
                if (child != null) {
                    if (!graph.ContainsKey(node.val)) graph[node.val] = new List<int>();
                    if (!graph.ContainsKey(child.val)) graph[child.val] = new List<int>();
                    graph[node.val].Add(child.val);
                    graph[child.val].Add(node.val);
                    stack.Push(child);
                }
            }
        }

        var visited = new HashSet<int> { start };
        var queue = new Queue<int>();
        queue.Enqueue(start);
        int minutes = -1;
        while (queue.Count > 0) {
            for (int i = queue.Count; i > 0; i--) {
                int node = queue.Dequeue();
                if (!graph.ContainsKey(node)) continue;
                foreach (int neighbor in graph[node]) {
                    if (visited.Add(neighbor)) {
                        queue.Enqueue(neighbor);
                    }
                }
            }
            minutes++;
        }

        return minutes;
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
func amountOfTime(root *TreeNode, start int) int {
    graph := map[int][]int{}
    stack := []*TreeNode{root}
    for len(stack) > 0 {
        node := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        for _, child := range []*TreeNode{node.Left, node.Right} {
            if child != nil {
                graph[node.Val] = append(graph[node.Val], child.Val)
                graph[child.Val] = append(graph[child.Val], node.Val)
                stack = append(stack, child)
            }
        }
    }

    visited := map[int]bool{start: true}
    queue := []int{start}
    minutes := -1
    for len(queue) > 0 {
        var next []int
        for _, node := range queue {
            for _, neighbor := range graph[node] {
                if !visited[neighbor] {
                    visited[neighbor] = true
                    next = append(next, neighbor)
                }
            }
        }
        queue = next
        minutes++
    }

    return minutes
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
    fun amountOfTime(root: TreeNode?, start: Int): Int {
        val graph = HashMap<Int, MutableList<Int>>()
        val stack = ArrayDeque<TreeNode>()
        stack.addLast(root!!)
        while (stack.isNotEmpty()) {
            val node = stack.removeLast()
            for (child in listOf(node.left, node.right)) {
                if (child != null) {
                    graph.getOrPut(node.`val`) { mutableListOf() }.add(child.`val`)
                    graph.getOrPut(child.`val`) { mutableListOf() }.add(node.`val`)
                    stack.addLast(child)
                }
            }
        }

        val visited = hashSetOf(start)
        val queue = ArrayDeque<Int>()
        queue.addLast(start)
        var minutes = -1
        while (queue.isNotEmpty()) {
            repeat(queue.size) {
                val node = queue.removeFirst()
                for (neighbor in graph[node] ?: emptyList<Int>()) {
                    if (visited.add(neighbor)) {
                        queue.addLast(neighbor)
                    }
                }
            }
            minutes++
        }

        return minutes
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
    func amountOfTime(_ root: TreeNode?, _ start: Int) -> Int {
        var graph = [Int: [Int]]()
        var stack = [TreeNode]()
        if let root = root {
            stack.append(root)
        }
        while let node = stack.popLast() {
            for child in [node.left, node.right] {
                if let child = child {
                    graph[node.val, default: []].append(child.val)
                    graph[child.val, default: []].append(node.val)
                    stack.append(child)
                }
            }
        }

        var visited: Set<Int> = [start]
        var queue = [start]
        var minutes = -1
        while !queue.isEmpty {
            var next = [Int]()
            for node in queue {
                for neighbor in graph[node] ?? [] {
                    if visited.insert(neighbor).inserted {
                        next.append(neighbor)
                    }
                }
            }
            queue = next
            minutes += 1
        }

        return minutes
    }
}
```

```rust
impl Solution {
    pub fn amount_of_time(root: Option<Rc<RefCell<TreeNode>>>, start: i32) -> i32 {
        let mut graph: HashMap<i32, Vec<i32>> = HashMap::new();
        let mut stack: Vec<Rc<RefCell<TreeNode>>> = root.into_iter().collect();
        while let Some(node) = stack.pop() {
            let node = node.borrow();
            for child in [&node.left, &node.right] {
                if let Some(child) = child {
                    let c = child.borrow().val;
                    graph.entry(node.val).or_default().push(c);
                    graph.entry(c).or_default().push(node.val);
                    stack.push(child.clone());
                }
            }
        }

        let mut visited: HashSet<i32> = HashSet::new();
        visited.insert(start);
        let mut queue = vec![start];
        let mut minutes = -1;
        while !queue.is_empty() {
            let mut next = Vec::new();
            for node in &queue {
                if let Some(neighbors) = graph.get(node) {
                    for &neighbor in neighbors {
                        if visited.insert(neighbor) {
                            next.push(neighbor);
                        }
                    }
                }
            }
            queue = next;
            minutes += 1;
        }

        minutes
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode} root
     * @param {number} start
     * @return {number}
     */
    amountOfTime(root: TreeNode | null, start: number): number {
        const graph = new Map<number, number[]>();
        const addEdge = (a: number, b: number): void => {
            if (!graph.has(a)) graph.set(a, []);
            graph.get(a)!.push(b);
        };

        const stack: TreeNode[] = [root!];
        while (stack.length) {
            const node = stack.pop()!;
            for (const child of [node.left, node.right]) {
                if (child) {
                    addEdge(node.val, child.val);
                    addEdge(child.val, node.val);
                    stack.push(child);
                }
            }
        }

        const visited = new Set<number>([start]);
        let queue: number[] = [start];
        let minutes = -1;
        while (queue.length) {
            const next: number[] = [];
            for (const node of queue) {
                for (const neighbor of graph.get(node) || []) {
                    if (!visited.has(neighbor)) {
                        visited.add(neighbor);
                        next.push(neighbor);
                    }
                }
            }
            queue = next;
            minutes++;
        }

        return minutes;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree.

---

## 2. Depth First Search (One Pass)

### Intuition

We can skip building the graph. The farthest node from `start` is reached either by going down from `start`, or by going up to some ancestor and then down a different branch. A single post-order DFS can find both.

Each call returns a signed number. A non-negative value `h` means the subtree does not contain `start` and has height `h`. A negative value `-d` means the subtree does contain `start`, and `start` is `d - 1` edges below the subtree root, so `d` is the number of nodes on the path from the root down to `start`.

At a node, look at the values from its two children:
- If the node is `start`, the infection can still go down, so the candidate answer is the larger child height.
- If neither child contains `start`, this node is not on the path to `start`, so just return its height `max(left, right) + 1`.
- If one child contains `start`, the distance from `start` up to this node is `abs(negative)`, and from here the infection can go down the other child for `positive` more edges. That candidate is `abs(left) + abs(right)`. Return the negative value one step further from `start`.

The answer is the largest candidate seen.

### Algorithm

1. Set `res = 0` and run `dfs(root)`, which returns `0` for a null node.
2. In `dfs(node)`, compute `left` and `right` from the children.
3. If `node.val == start`, set `res = max(left, right)` and return `-1`.
4. Otherwise, if both `left >= 0` and `right >= 0`, return `max(left, right) + 1`.
5. Otherwise one side holds `start`, so set `res = max(res, abs(left) + abs(right))` and return `min(left, right) - 1`.
6. After the DFS, return `res`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right

class Solution:
    def amountOfTime(self, root: Optional[TreeNode], start: int) -> int:
        sys.setrecursionlimit(200000)
        res = 0

        def dfs(node):
            nonlocal res
            if not node:
                return 0

            left = dfs(node.left)
            right = dfs(node.right)

            if node.val == start:
                res = max(left, right)
                return -1

            if left >= 0 and right >= 0:
                return max(left, right) + 1

            res = max(res, abs(left) + abs(right))
            return min(left, right) - 1

        dfs(root)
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
    private int res;

    public int amountOfTime(TreeNode root, int start) {
        res = 0;
        dfs(root, start);
        return res;
    }

    private int dfs(TreeNode node, int start) {
        if (node == null) {
            return 0;
        }

        int left = dfs(node.left, start);
        int right = dfs(node.right, start);

        if (node.val == start) {
            res = Math.max(left, right);
            return -1;
        }

        if (left >= 0 && right >= 0) {
            return Math.max(left, right) + 1;
        }

        res = Math.max(res, Math.abs(left) + Math.abs(right));
        return Math.min(left, right) - 1;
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
    int amountOfTime(TreeNode* root, int start) {
        res = 0;
        dfs(root, start);
        return res;
    }

private:
    int res;

    int dfs(TreeNode* node, int start) {
        if (!node) {
            return 0;
        }

        int left = dfs(node->left, start);
        int right = dfs(node->right, start);

        if (node->val == start) {
            res = max(left, right);
            return -1;
        }

        if (left >= 0 && right >= 0) {
            return max(left, right) + 1;
        }

        res = max(res, abs(left) + abs(right));
        return min(left, right) - 1;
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
     * @param {number} start
     * @return {number}
     */
    amountOfTime(root, start) {
        let res = 0;

        const dfs = (node) => {
            if (!node) {
                return 0;
            }

            const left = dfs(node.left);
            const right = dfs(node.right);

            if (node.val === start) {
                res = Math.max(left, right);
                return -1;
            }

            if (left >= 0 && right >= 0) {
                return Math.max(left, right) + 1;
            }

            res = Math.max(res, Math.abs(left) + Math.abs(right));
            return Math.min(left, right) - 1;
        };

        dfs(root);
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
    private int res;

    public int AmountOfTime(TreeNode root, int start) {
        res = 0;
        Dfs(root, start);
        return res;
    }

    private int Dfs(TreeNode node, int start) {
        if (node == null) {
            return 0;
        }

        int left = Dfs(node.left, start);
        int right = Dfs(node.right, start);

        if (node.val == start) {
            res = Math.Max(left, right);
            return -1;
        }

        if (left >= 0 && right >= 0) {
            return Math.Max(left, right) + 1;
        }

        res = Math.Max(res, Math.Abs(left) + Math.Abs(right));
        return Math.Min(left, right) - 1;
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
func amountOfTime(root *TreeNode, start int) int {
    res := 0

    var dfs func(node *TreeNode) int
    dfs = func(node *TreeNode) int {
        if node == nil {
            return 0
        }

        left := dfs(node.Left)
        right := dfs(node.Right)

        if node.Val == start {
            res = max(left, right)
            return -1
        }

        if left >= 0 && right >= 0 {
            return max(left, right) + 1
        }

        res = max(res, abs(left)+abs(right))
        return min(left, right) - 1
    }

    dfs(root)
    return res
}

func abs(x int) int {
    if x < 0 {
        return -x
    }
    return x
}

func max(a, b int) int {
    if a > b {
        return a
    }
    return b
}

func min(a, b int) int {
    if a < b {
        return a
    }
    return b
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
    fun amountOfTime(root: TreeNode?, start: Int): Int {
        var res = 0

        fun dfs(node: TreeNode?): Int {
            if (node == null) return 0

            val left = dfs(node.left)
            val right = dfs(node.right)

            if (node.`val` == start) {
                res = maxOf(left, right)
                return -1
            }

            if (left >= 0 && right >= 0) {
                return maxOf(left, right) + 1
            }

            res = maxOf(res, Math.abs(left) + Math.abs(right))
            return minOf(left, right) - 1
        }

        dfs(root)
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
    func amountOfTime(_ root: TreeNode?, _ start: Int) -> Int {
        var res = 0

        func dfs(_ node: TreeNode?) -> Int {
            guard let node = node else { return 0 }

            let left = dfs(node.left)
            let right = dfs(node.right)

            if node.val == start {
                res = max(left, right)
                return -1
            }

            if left >= 0 && right >= 0 {
                return max(left, right) + 1
            }

            res = max(res, abs(left) + abs(right))
            return min(left, right) - 1
        }

        _ = dfs(root)
        return res
    }
}
```

```rust
impl Solution {
    pub fn amount_of_time(root: Option<Rc<RefCell<TreeNode>>>, start: i32) -> i32 {
        let mut res = 0;
        Self::dfs(&root, start, &mut res);
        res
    }

    fn dfs(node: &Option<Rc<RefCell<TreeNode>>>, start: i32, res: &mut i32) -> i32 {
        match node {
            None => 0,
            Some(n) => {
                let n = n.borrow();
                let left = Self::dfs(&n.left, start, res);
                let right = Self::dfs(&n.right, start, res);

                if n.val == start {
                    *res = left.max(right);
                    return -1;
                }

                if left >= 0 && right >= 0 {
                    return left.max(right) + 1;
                }

                *res = (*res).max(left.abs() + right.abs());
                left.min(right) - 1
            }
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {TreeNode} root
     * @param {number} start
     * @return {number}
     */
    amountOfTime(root: TreeNode | null, start: number): number {
        let res = 0;

        const dfs = (node: TreeNode | null): number => {
            if (!node) {
                return 0;
            }

            const left = dfs(node.left);
            const right = dfs(node.right);

            if (node.val === start) {
                res = Math.max(left, right);
                return -1;
            }

            if (left >= 0 && right >= 0) {
                return Math.max(left, right) + 1;
            }

            res = Math.max(res, Math.abs(left) + Math.abs(right));
            return Math.min(left, right) - 1;
        };

        dfs(root);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(h)$

> Where $n$ is the number of nodes in the tree and $h$ is its height. The recursion stack uses $O(h)$ space, which is $O(n)$ for a skewed tree.

---

## Common Pitfalls

### Forgetting That the Infection Moves Up

Only measuring the height below `start` gives wrong answers whenever the farthest node is reached through an ancestor. In `[1,5,3,null,4,10,6,9,2]` with `start = 3`, the answer `4` comes from walking up to `1` and then down through `5` and `4`.

### Starting the Minute Counter at Zero

The `start` node is infected at minute `0`, so the first BFS level should not cost a minute. With a single node the answer is `0`, so starting `minutes` at `0` and incrementing after every level would return `1`. Start at `-1`, or only count a minute when new nodes are added.

### Mixing Up the Heights When Merging at an Ancestor

In the one-pass DFS, add the two sides with `abs(left) + abs(right)` only when one child holds `start`. If neither does, the node is just an ordinary subtree root and you must return its height instead of updating the answer.

### Recursing Through a Deep Tree

The tree can have up to `10^5` nodes in a single path, so the one-pass DFS can recurse `10^5` levels deep. That is far past CPython's default recursion limit of `1000`, so the Python solution raises the limit first. In other languages a recursion that deep can overflow a small default call stack, and the BFS approach avoids recursion entirely.
