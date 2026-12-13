## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Tree Traversals** - Exploring trees iteratively using stacks and queues to handle deep skewed trees safely
- **Lowest Common Ancestor (LCA)** - Understanding that the shortest path between two tree nodes passes through their LCA
- **Breadth First Search (BFS)** - Finding shortest paths in an unweighted graph with parent backtracking

---

## 1. Breadth First Search (Tree as Graph)

### Intuition

A binary tree is an acyclic connected graph, so there is a unique shortest path between `startValue` and `destValue`. If we record each node's `parent`, `leftChild`, and `rightChild` using node values `1..n` as direct array indices, we can run a standard BFS starting at `startValue` that moves across edges labeled `'U'` (to parent), `'L'` (to left child), and `'R'` (to right child).

Once BFS reaches `destValue`, we backtrack through the recorded predecessor node and edge label until we return to `startValue`, then reverse the collected characters to obtain the step-by-step directions.

### Algorithm

1. Collect all tree nodes iteratively into a list `nodes` to obtain `n = nodes.length`.
2. Allocate arrays `parent`, `leftChild`, and `rightChild` of size `n + 1` initialized to `0`. For each node in `nodes`, populate its children and set each child's `parent`.
3. Allocate `prevNode` and `prevDir` of size `n + 1`, set `prevNode[startValue] = -1`, and start a BFS queue with `startValue`.
4. While the queue is not empty:
   - Dequeue `curr`. If `curr == destValue`, stop.
   - For each neighbor `(nxt, dir)` among `(parent[curr], 'U')`, `(leftChild[curr], 'L')`, and `(rightChild[curr], 'R')`:
     - If `nxt != 0` and `prevNode[nxt] == 0`, set `prevNode[nxt] = curr`, `prevDir[nxt] = dir`, and enqueue `nxt`.
5. Backtrack from `v = destValue` while `v != startValue`, appending `prevDir[v]` and setting `v = prevNode[v]`.
6. Reverse the collected characters and return the resulting string.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def getDirections(self, root: Optional[TreeNode], startValue: int, destValue: int) -> str:
        nodes = [root]
        i = 0
        while i < len(nodes):
            node = nodes[i]
            if node.left:
                nodes.append(node.left)
            if node.right:
                nodes.append(node.right)
            i += 1

        n = len(nodes)
        parent = [0] * (n + 1)
        left_child = [0] * (n + 1)
        right_child = [0] * (n + 1)

        for node in nodes:
            if node.left:
                parent[node.left.val] = node.val
                left_child[node.val] = node.left.val
            if node.right:
                parent[node.right.val] = node.val
                right_child[node.val] = node.right.val

        prev_node = [0] * (n + 1)
        prev_dir = [""] * (n + 1)
        prev_node[startValue] = -1
        queue = deque([startValue])

        while queue:
            curr = queue.popleft()
            if curr == destValue:
                break
            for nxt, d in ((parent[curr], "U"), (left_child[curr], "L"), (right_child[curr], "R")):
                if nxt != 0 and prev_node[nxt] == 0:
                    prev_node[nxt] = curr
                    prev_dir[nxt] = d
                    queue.append(nxt)

        res = []
        v = destValue
        while v != startValue:
            res.append(prev_dir[v])
            v = prev_node[v]

        res.reverse()
        return "".join(res)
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
    public String getDirections(TreeNode root, int startValue, int destValue) {
        List<TreeNode> nodes = new ArrayList<>();
        nodes.add(root);
        for (int i = 0; i < nodes.size(); i++) {
            TreeNode node = nodes.get(i);
            if (node.left != null) {
                nodes.add(node.left);
            }
            if (node.right != null) {
                nodes.add(node.right);
            }
        }

        int n = nodes.size();
        int[] parent = new int[n + 1];
        int[] leftChild = new int[n + 1];
        int[] rightChild = new int[n + 1];

        for (TreeNode node : nodes) {
            if (node.left != null) {
                parent[node.left.val] = node.val;
                leftChild[node.val] = node.left.val;
            }
            if (node.right != null) {
                parent[node.right.val] = node.val;
                rightChild[node.val] = node.right.val;
            }
        }

        int[] prevNode = new int[n + 1];
        char[] prevDir = new char[n + 1];
        prevNode[startValue] = -1;

        int[] queue = new int[n];
        int head = 0, tail = 0;
        queue[tail++] = startValue;

        while (head < tail) {
            int curr = queue[head++];
            if (curr == destValue) {
                break;
            }
            int p = parent[curr];
            if (p != 0 && prevNode[p] == 0) {
                prevNode[p] = curr;
                prevDir[p] = 'U';
                queue[tail++] = p;
            }
            int l = leftChild[curr];
            if (l != 0 && prevNode[l] == 0) {
                prevNode[l] = curr;
                prevDir[l] = 'L';
                queue[tail++] = l;
            }
            int r = rightChild[curr];
            if (r != 0 && prevNode[r] == 0) {
                prevNode[r] = curr;
                prevDir[r] = 'R';
                queue[tail++] = r;
            }
        }

        StringBuilder sb = new StringBuilder();
        int v = destValue;
        while (v != startValue) {
            sb.append(prevDir[v]);
            v = prevNode[v];
        }

        return sb.reverse().toString();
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
    string getDirections(TreeNode* root, int startValue, int destValue) {
        vector<TreeNode*> nodes = {root};
        for (int i = 0; i < (int)nodes.size(); i++) {
            TreeNode* node = nodes[i];
            if (node->left) {
                nodes.push_back(node->left);
            }
            if (node->right) {
                nodes.push_back(node->right);
            }
        }

        int n = nodes.size();
        vector<int> parent(n + 1, 0), leftChild(n + 1, 0), rightChild(n + 1, 0);

        for (TreeNode* node : nodes) {
            if (node->left) {
                parent[node->left->val] = node->val;
                leftChild[node->val] = node->left->val;
            }
            if (node->right) {
                parent[node->right->val] = node->val;
                rightChild[node->val] = node->right->val;
            }
        }

        vector<int> prevNode(n + 1, 0);
        vector<char> prevDir(n + 1, 0);
        prevNode[startValue] = -1;

        queue<int> q;
        q.push(startValue);

        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            if (curr == destValue) {
                break;
            }
            int neighbors[3] = {parent[curr], leftChild[curr], rightChild[curr]};
            char dirs[3] = {'U', 'L', 'R'};
            for (int k = 0; k < 3; k++) {
                int nxt = neighbors[k];
                if (nxt != 0 && prevNode[nxt] == 0) {
                    prevNode[nxt] = curr;
                    prevDir[nxt] = dirs[k];
                    q.push(nxt);
                }
            }
        }

        string res;
        int v = destValue;
        while (v != startValue) {
            res.push_back(prevDir[v]);
            v = prevNode[v];
        }
        reverse(res.begin(), res.end());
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
     * @param {number} startValue
     * @param {number} destValue
     * @return {string}
     */
    getDirections(root, startValue, destValue) {
        const nodes = [root];
        for (let i = 0; i < nodes.length; i++) {
            const node = nodes[i];
            if (node.left) {
                nodes.push(node.left);
            }
            if (node.right) {
                nodes.push(node.right);
            }
        }

        const n = nodes.length;
        const parent = new Int32Array(n + 1);
        const leftChild = new Int32Array(n + 1);
        const rightChild = new Int32Array(n + 1);

        for (const node of nodes) {
            if (node.left) {
                parent[node.left.val] = node.val;
                leftChild[node.val] = node.left.val;
            }
            if (node.right) {
                parent[node.right.val] = node.val;
                rightChild[node.val] = node.right.val;
            }
        }

        const prevNode = new Int32Array(n + 1);
        const prevDir = new Array(n + 1);
        prevNode[startValue] = -1;

        const queue = new Int32Array(n);
        let head = 0,
            tail = 0;
        queue[tail++] = startValue;

        while (head < tail) {
            const curr = queue[head++];
            if (curr === destValue) {
                break;
            }
            const p = parent[curr];
            if (p !== 0 && prevNode[p] === 0) {
                prevNode[p] = curr;
                prevDir[p] = 'U';
                queue[tail++] = p;
            }
            const l = leftChild[curr];
            if (l !== 0 && prevNode[l] === 0) {
                prevNode[l] = curr;
                prevDir[l] = 'L';
                queue[tail++] = l;
            }
            const r = rightChild[curr];
            if (r !== 0 && prevNode[r] === 0) {
                prevNode[r] = curr;
                prevDir[r] = 'R';
                queue[tail++] = r;
            }
        }

        const res = [];
        let v = destValue;
        while (v !== startValue) {
            res.push(prevDir[v]);
            v = prevNode[v];
        }
        res.reverse();
        return res.join('');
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
    public string GetDirections(TreeNode root, int startValue, int destValue) {
        List<TreeNode> nodes = new List<TreeNode> { root };
        for (int i = 0; i < nodes.Count; i++) {
            TreeNode node = nodes[i];
            if (node.left != null) {
                nodes.Add(node.left);
            }
            if (node.right != null) {
                nodes.Add(node.right);
            }
        }

        int n = nodes.Count;
        int[] parent = new int[n + 1];
        int[] leftChild = new int[n + 1];
        int[] rightChild = new int[n + 1];

        foreach (TreeNode node in nodes) {
            if (node.left != null) {
                parent[node.left.val] = node.val;
                leftChild[node.val] = node.left.val;
            }
            if (node.right != null) {
                parent[node.right.val] = node.val;
                rightChild[node.val] = node.right.val;
            }
        }

        int[] prevNode = new int[n + 1];
        char[] prevDir = new char[n + 1];
        prevNode[startValue] = -1;

        Queue<int> queue = new Queue<int>();
        queue.Enqueue(startValue);

        while (queue.Count > 0) {
            int curr = queue.Dequeue();
            if (curr == destValue) {
                break;
            }
            int p = parent[curr];
            if (p != 0 && prevNode[p] == 0) {
                prevNode[p] = curr;
                prevDir[p] = 'U';
                queue.Enqueue(p);
            }
            int l = leftChild[curr];
            if (l != 0 && prevNode[l] == 0) {
                prevNode[l] = curr;
                prevDir[l] = 'L';
                queue.Enqueue(l);
            }
            int r = rightChild[curr];
            if (r != 0 && prevNode[r] == 0) {
                prevNode[r] = curr;
                prevDir[r] = 'R';
                queue.Enqueue(r);
            }
        }

        List<char> res = new List<char>();
        int v = destValue;
        while (v != startValue) {
            res.Add(prevDir[v]);
            v = prevNode[v];
        }
        res.Reverse();
        return new string(res.ToArray());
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
func getDirections(root *TreeNode, startValue int, destValue int) string {
    nodes := []*TreeNode{root}
    for i := 0; i < len(nodes); i++ {
        node := nodes[i]
        if node.Left != nil {
            nodes = append(nodes, node.Left)
        }
        if node.Right != nil {
            nodes = append(nodes, node.Right)
        }
    }

    n := len(nodes)
    parent := make([]int, n+1)
    leftChild := make([]int, n+1)
    rightChild := make([]int, n+1)

    for _, node := range nodes {
        if node.Left != nil {
            parent[node.Left.Val] = node.Val
            leftChild[node.Val] = node.Left.Val
        }
        if node.Right != nil {
            parent[node.Right.Val] = node.Val
            rightChild[node.Val] = node.Right.Val
        }
    }

    prevNode := make([]int, n+1)
    prevDir := make([]byte, n+1)
    prevNode[startValue] = -1

    queue := make([]int, 0, n)
    queue = append(queue, startValue)

    for head := 0; head < len(queue); head++ {
        curr := queue[head]
        if curr == destValue {
            break
        }
        if p := parent[curr]; p != 0 && prevNode[p] == 0 {
            prevNode[p] = curr
            prevDir[p] = 'U'
            queue = append(queue, p)
        }
        if l := leftChild[curr]; l != 0 && prevNode[l] == 0 {
            prevNode[l] = curr
            prevDir[l] = 'L'
            queue = append(queue, l)
        }
        if r := rightChild[curr]; r != 0 && prevNode[r] == 0 {
            prevNode[r] = curr
            prevDir[r] = 'R'
            queue = append(queue, r)
        }
    }

    res := []byte{}
    v := destValue
    for v != startValue {
        res = append(res, prevDir[v])
        v = prevNode[v]
    }
    for l, r := 0, len(res)-1; l < r; l, r = l+1, r-1 {
        res[l], res[r] = res[r], res[l]
    }
    return string(res)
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
    fun getDirections(root: TreeNode?, startValue: Int, destValue: Int): String {
        val nodes = ArrayList<TreeNode>()
        nodes.add(root!!)
        var i = 0
        while (i < nodes.size) {
            val node = nodes[i]
            node.left?.let { nodes.add(it) }
            node.right?.let { nodes.add(it) }
            i++
        }

        val n = nodes.size
        val parent = IntArray(n + 1)
        val leftChild = IntArray(n + 1)
        val rightChild = IntArray(n + 1)

        for (node in nodes) {
            node.left?.let {
                parent[it.`val`] = node.`val`
                leftChild[node.`val`] = it.`val`
            }
            node.right?.let {
                parent[it.`val`] = node.`val`
                rightChild[node.`val`] = it.`val`
            }
        }

        val prevNode = IntArray(n + 1)
        val prevDir = CharArray(n + 1)
        prevNode[startValue] = -1

        val queue = IntArray(n)
        var head = 0
        var tail = 0
        queue[tail++] = startValue

        while (head < tail) {
            val curr = queue[head++]
            if (curr == destValue) {
                break
            }
            val p = parent[curr]
            if (p != 0 && prevNode[p] == 0) {
                prevNode[p] = curr
                prevDir[p] = 'U'
                queue[tail++] = p
            }
            val l = leftChild[curr]
            if (l != 0 && prevNode[l] == 0) {
                prevNode[l] = curr
                prevDir[l] = 'L'
                queue[tail++] = l
            }
            val r = rightChild[curr]
            if (r != 0 && prevNode[r] == 0) {
                prevNode[r] = curr
                prevDir[r] = 'R'
                queue[tail++] = r
            }
        }

        val sb = StringBuilder()
        var v = destValue
        while (v != startValue) {
            sb.append(prevDir[v])
            v = prevNode[v]
        }
        return sb.reverse().toString()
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
    func getDirections(_ root: TreeNode?, _ startValue: Int, _ destValue: Int) -> String {
        var nodes = [root!]
        var i = 0
        while i < nodes.count {
            let node = nodes[i]
            if let left = node.left {
                nodes.append(left)
            }
            if let right = node.right {
                nodes.append(right)
            }
            i += 1
        }

        let n = nodes.count
        var parent = Array(repeating: 0, count: n + 1)
        var leftChild = Array(repeating: 0, count: n + 1)
        var rightChild = Array(repeating: 0, count: n + 1)

        for node in nodes {
            if let left = node.left {
                parent[left.val] = node.val
                leftChild[node.val] = left.val
            }
            if let right = node.right {
                parent[right.val] = node.val
                rightChild[node.val] = right.val
            }
        }

        var prevNode = Array(repeating: 0, count: n + 1)
        var prevDir = Array(repeating: UInt8(0), count: n + 1)
        prevNode[startValue] = -1

        var queue = [startValue]
        var head = 0
        while head < queue.count {
            let curr = queue[head]
            head += 1
            if curr == destValue {
                break
            }
            let p = parent[curr]
            if p != 0 && prevNode[p] == 0 {
                prevNode[p] = curr
                prevDir[p] = 85
                queue.append(p)
            }
            let l = leftChild[curr]
            if l != 0 && prevNode[l] == 0 {
                prevNode[l] = curr
                prevDir[l] = 76
                queue.append(l)
            }
            let r = rightChild[curr]
            if r != 0 && prevNode[r] == 0 {
                prevNode[r] = curr
                prevDir[r] = 82
                queue.append(r)
            }
        }

        var res = [UInt8]()
        var v = destValue
        while v != startValue {
            res.append(prevDir[v])
            v = prevNode[v]
        }
        return String(bytes: res.reversed(), encoding: .utf8)!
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
    pub fn get_directions(
        root: Option<Rc<RefCell<TreeNode>>>,
        start_value: i32,
        dest_value: i32,
    ) -> String {
        let mut nodes = vec![root.unwrap()];
        let mut i = 0;
        while i < nodes.len() {
            let (left, right) = {
                let n = nodes[i].borrow();
                (n.left.clone(), n.right.clone())
            };
            if let Some(child) = left {
                nodes.push(child);
            }
            if let Some(child) = right {
                nodes.push(child);
            }
            i += 1;
        }

        let n = nodes.len();
        let mut parent = vec![0usize; n + 1];
        let mut left_child = vec![0usize; n + 1];
        let mut right_child = vec![0usize; n + 1];

        for node in &nodes {
            let nb = node.borrow();
            let u = nb.val as usize;
            if let Some(left) = &nb.left {
                let v = left.borrow().val as usize;
                parent[v] = u;
                left_child[u] = v;
            }
            if let Some(right) = &nb.right {
                let v = right.borrow().val as usize;
                parent[v] = u;
                right_child[u] = v;
            }
        }

        let start = start_value as usize;
        let dest = dest_value as usize;
        let mut prev_node = vec![0usize; n + 1];
        let mut prev_dir = vec![0u8; n + 1];
        prev_node[start] = usize::MAX;

        let mut queue = VecDeque::new();
        queue.push_back(start);

        while let Some(curr) = queue.pop_front() {
            if curr == dest {
                break;
            }
            for (nxt, dir) in [
                (parent[curr], b'U'),
                (left_child[curr], b'L'),
                (right_child[curr], b'R'),
            ] {
                if nxt != 0 && prev_node[nxt] == 0 {
                    prev_node[nxt] = curr;
                    prev_dir[nxt] = dir;
                    queue.push_back(nxt);
                }
            }
        }

        let mut res = Vec::new();
        let mut v = dest;
        while v != start {
            res.push(prev_dir[v]);
            v = prev_node[v];
        }
        res.reverse();
        String::from_utf8(res).unwrap()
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
     * @param {TreeNode | null} root
     * @param {number} startValue
     * @param {number} destValue
     * @return {string}
     */
    getDirections(
        root: TreeNode | null,
        startValue: number,
        destValue: number,
    ): string {
        const nodes: TreeNode[] = [root!];
        for (let i = 0; i < nodes.length; i++) {
            const node = nodes[i];
            if (node.left) {
                nodes.push(node.left);
            }
            if (node.right) {
                nodes.push(node.right);
            }
        }

        const n = nodes.length;
        const parent = new Int32Array(n + 1);
        const leftChild = new Int32Array(n + 1);
        const rightChild = new Int32Array(n + 1);

        for (const node of nodes) {
            if (node.left) {
                parent[node.left.val] = node.val;
                leftChild[node.val] = node.left.val;
            }
            if (node.right) {
                parent[node.right.val] = node.val;
                rightChild[node.val] = node.right.val;
            }
        }

        const prevNode = new Int32Array(n + 1);
        const prevDir: string[] = new Array(n + 1);
        prevNode[startValue] = -1;

        const queue = new Int32Array(n);
        let head = 0,
            tail = 0;
        queue[tail++] = startValue;

        while (head < tail) {
            const curr = queue[head++];
            if (curr === destValue) {
                break;
            }
            const p = parent[curr];
            if (p !== 0 && prevNode[p] === 0) {
                prevNode[p] = curr;
                prevDir[p] = 'U';
                queue[tail++] = p;
            }
            const l = leftChild[curr];
            if (l !== 0 && prevNode[l] === 0) {
                prevNode[l] = curr;
                prevDir[l] = 'L';
                queue[tail++] = l;
            }
            const r = rightChild[curr];
            if (r !== 0 && prevNode[r] === 0) {
                prevNode[r] = curr;
                prevDir[r] = 'R';
                queue[tail++] = r;
            }
        }

        const res: string[] = [];
        let v = destValue;
        while (v !== startValue) {
            res.push(prevDir[v]);
            v = prevNode[v];
        }
        res.reverse();
        return res.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree.

---

## 2. Parent Pointers + Ancestor Tracking

### Intuition

Every shortest path in a tree goes strictly upward from `startValue` to the lowest common ancestor (LCA) using `'U'` steps, and then strictly downward from the LCA to `destValue` using `'L'` and `'R'` steps. We do not need a full graph BFS to find this path.

Instead, we record only each node's `parent` and the downward edge (`'L'` or `'R'`) that enters it from its parent. Walking up from `startValue` to `root`, we record the upward step count `dist[v]` for each ancestor `v`. Then we walk up from `destValue` until we hit the first node with `dist[v] >= 0`—which is guaranteed to be the LCA—collecting the downward edge labels along the way.

### Algorithm

1. Traverse the tree iteratively to collect all `n` nodes, then record `parent[child.val] = node.val` and `edge[child.val] = 'L'` or `'R'` for every parent-child link.
2. Allocate `dist` of size `n + 1` initialized to `-1`.
3. Walk upward from `v = startValue` while `v != 0`, setting `dist[v] = steps++` and `v = parent[v]`.
4. Initialize an empty buffer `down`. Walk upward from `v = destValue` while `dist[v] < 0`, appending `edge[v]` to `down` and setting `v = parent[v]`.
5. Reverse `down` and return `'U'` repeated `dist[v]` times concatenated with `down`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def getDirections(self, root: Optional[TreeNode], startValue: int, destValue: int) -> str:
        parent = {root.val: 0}
        edge = {}
        stack = [root]

        while stack:
            node = stack.pop()
            if node.left:
                parent[node.left.val] = node.val
                edge[node.left.val] = "L"
                stack.append(node.left)
            if node.right:
                parent[node.right.val] = node.val
                edge[node.right.val] = "R"
                stack.append(node.right)

        ancestors = {}
        v = startValue
        steps = 0
        while v:
            ancestors[v] = steps
            steps += 1
            v = parent[v]

        down = []
        v = destValue
        while v not in ancestors:
            down.append(edge[v])
            v = parent[v]

        return "U" * ancestors[v] + "".join(reversed(down))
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
    public String getDirections(TreeNode root, int startValue, int destValue) {
        List<TreeNode> nodes = new ArrayList<>();
        nodes.add(root);
        for (int i = 0; i < nodes.size(); i++) {
            TreeNode node = nodes.get(i);
            if (node.left != null) {
                nodes.add(node.left);
            }
            if (node.right != null) {
                nodes.add(node.right);
            }
        }

        int n = nodes.size();
        int[] parent = new int[n + 1];
        char[] edge = new char[n + 1];
        for (TreeNode node : nodes) {
            if (node.left != null) {
                parent[node.left.val] = node.val;
                edge[node.left.val] = 'L';
            }
            if (node.right != null) {
                parent[node.right.val] = node.val;
                edge[node.right.val] = 'R';
            }
        }

        int[] dist = new int[n + 1];
        Arrays.fill(dist, -1);
        int v = startValue, steps = 0;
        while (v != 0) {
            dist[v] = steps++;
            v = parent[v];
        }

        StringBuilder down = new StringBuilder();
        v = destValue;
        while (dist[v] < 0) {
            down.append(edge[v]);
            v = parent[v];
        }

        StringBuilder res = new StringBuilder(dist[v] + down.length());
        for (int i = 0; i < dist[v]; i++) {
            res.append('U');
        }
        res.append(down.reverse());
        return res.toString();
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
    string getDirections(TreeNode* root, int startValue, int destValue) {
        vector<TreeNode*> nodes = {root};
        for (int i = 0; i < (int)nodes.size(); i++) {
            TreeNode* node = nodes[i];
            if (node->left) {
                nodes.push_back(node->left);
            }
            if (node->right) {
                nodes.push_back(node->right);
            }
        }

        int n = nodes.size();
        vector<int> parent(n + 1, 0), dist(n + 1, -1);
        vector<char> edge(n + 1, 0);

        for (TreeNode* node : nodes) {
            if (node->left) {
                parent[node->left->val] = node->val;
                edge[node->left->val] = 'L';
            }
            if (node->right) {
                parent[node->right->val] = node->val;
                edge[node->right->val] = 'R';
            }
        }

        int v = startValue, steps = 0;
        while (v != 0) {
            dist[v] = steps++;
            v = parent[v];
        }

        string down;
        v = destValue;
        while (dist[v] < 0) {
            down.push_back(edge[v]);
            v = parent[v];
        }
        reverse(down.begin(), down.end());
        return string(dist[v], 'U') + down;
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
     * @param {number} startValue
     * @param {number} destValue
     * @return {string}
     */
    getDirections(root, startValue, destValue) {
        const nodes = [root];
        for (let i = 0; i < nodes.length; i++) {
            const node = nodes[i];
            if (node.left) {
                nodes.push(node.left);
            }
            if (node.right) {
                nodes.push(node.right);
            }
        }

        const n = nodes.length;
        const parent = new Int32Array(n + 1);
        const dist = new Int32Array(n + 1).fill(-1);
        const edge = new Array(n + 1);

        for (const node of nodes) {
            if (node.left) {
                parent[node.left.val] = node.val;
                edge[node.left.val] = 'L';
            }
            if (node.right) {
                parent[node.right.val] = node.val;
                edge[node.right.val] = 'R';
            }
        }

        let v = startValue,
            steps = 0;
        while (v !== 0) {
            dist[v] = steps++;
            v = parent[v];
        }

        const down = [];
        v = destValue;
        while (dist[v] < 0) {
            down.push(edge[v]);
            v = parent[v];
        }
        down.reverse();
        return 'U'.repeat(dist[v]) + down.join('');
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
    public string GetDirections(TreeNode root, int startValue, int destValue) {
        List<TreeNode> nodes = new List<TreeNode> { root };
        for (int i = 0; i < nodes.Count; i++) {
            TreeNode node = nodes[i];
            if (node.left != null) {
                nodes.Add(node.left);
            }
            if (node.right != null) {
                nodes.Add(node.right);
            }
        }

        int n = nodes.Count;
        int[] parent = new int[n + 1];
        int[] dist = new int[n + 1];
        for (int i = 0; i <= n; i++) {
            dist[i] = -1;
        }
        char[] edge = new char[n + 1];

        foreach (TreeNode node in nodes) {
            if (node.left != null) {
                parent[node.left.val] = node.val;
                edge[node.left.val] = 'L';
            }
            if (node.right != null) {
                parent[node.right.val] = node.val;
                edge[node.right.val] = 'R';
            }
        }

        int v = startValue, steps = 0;
        while (v != 0) {
            dist[v] = steps++;
            v = parent[v];
        }

        List<char> down = new List<char>();
        v = destValue;
        while (dist[v] < 0) {
            down.Add(edge[v]);
            v = parent[v];
        }
        down.Reverse();

        StringBuilder sb = new StringBuilder(dist[v] + down.Count);
        sb.Append('U', dist[v]);
        foreach (char c in down) {
            sb.Append(c);
        }
        return sb.ToString();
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
func getDirections(root *TreeNode, startValue int, destValue int) string {
    nodes := []*TreeNode{root}
    for i := 0; i < len(nodes); i++ {
        node := nodes[i]
        if node.Left != nil {
            nodes = append(nodes, node.Left)
        }
        if node.Right != nil {
            nodes = append(nodes, node.Right)
        }
    }

    n := len(nodes)
    parent := make([]int, n+1)
    dist := make([]int, n+1)
    edge := make([]byte, n+1)
    for i := range dist {
        dist[i] = -1
    }

    for _, node := range nodes {
        if node.Left != nil {
            parent[node.Left.Val] = node.Val
            edge[node.Left.Val] = 'L'
        }
        if node.Right != nil {
            parent[node.Right.Val] = node.Val
            edge[node.Right.Val] = 'R'
        }
    }

    v, steps := startValue, 0
    for v != 0 {
        dist[v] = steps
        steps++
        v = parent[v]
    }

    down := []byte{}
    v = destValue
    for dist[v] < 0 {
        down = append(down, edge[v])
        v = parent[v]
    }

    res := make([]byte, dist[v]+len(down))
    for i := 0; i < dist[v]; i++ {
        res[i] = 'U'
    }
    for i := 0; i < len(down); i++ {
        res[dist[v]+i] = down[len(down)-1-i]
    }
    return string(res)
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
    fun getDirections(root: TreeNode?, startValue: Int, destValue: Int): String {
        val nodes = ArrayList<TreeNode>()
        nodes.add(root!!)
        var i = 0
        while (i < nodes.size) {
            val node = nodes[i]
            node.left?.let { nodes.add(it) }
            node.right?.let { nodes.add(it) }
            i++
        }

        val n = nodes.size
        val parent = IntArray(n + 1)
        val dist = IntArray(n + 1) { -1 }
        val edge = CharArray(n + 1)

        for (node in nodes) {
            node.left?.let {
                parent[it.`val`] = node.`val`
                edge[it.`val`] = 'L'
            }
            node.right?.let {
                parent[it.`val`] = node.`val`
                edge[it.`val`] = 'R'
            }
        }

        var v = startValue
        var steps = 0
        while (v != 0) {
            dist[v] = steps++
            v = parent[v]
        }

        val down = StringBuilder()
        v = destValue
        while (dist[v] < 0) {
            down.append(edge[v])
            v = parent[v]
        }

        val res = StringBuilder(dist[v] + down.length)
        repeat(dist[v]) { res.append('U') }
        res.append(down.reverse())
        return res.toString()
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
    func getDirections(_ root: TreeNode?, _ startValue: Int, _ destValue: Int) -> String {
        var nodes = [root!]
        var i = 0
        while i < nodes.count {
            let node = nodes[i]
            if let left = node.left {
                nodes.append(left)
            }
            if let right = node.right {
                nodes.append(right)
            }
            i += 1
        }

        let n = nodes.count
        var parent = Array(repeating: 0, count: n + 1)
        var dist = Array(repeating: -1, count: n + 1)
        var edge = Array(repeating: UInt8(0), count: n + 1)

        for node in nodes {
            if let left = node.left {
                parent[left.val] = node.val
                edge[left.val] = 76
            }
            if let right = node.right {
                parent[right.val] = node.val
                edge[right.val] = 82
            }
        }

        var v = startValue
        var steps = 0
        while v != 0 {
            dist[v] = steps
            steps += 1
            v = parent[v]
        }

        var down = [UInt8]()
        v = destValue
        while dist[v] < 0 {
            down.append(edge[v])
            v = parent[v]
        }

        return String(repeating: "U", count: dist[v])
            + String(bytes: down.reversed(), encoding: .utf8)!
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
    pub fn get_directions(
        root: Option<Rc<RefCell<TreeNode>>>,
        start_value: i32,
        dest_value: i32,
    ) -> String {
        let mut nodes = vec![root.unwrap()];
        let mut i = 0;
        while i < nodes.len() {
            let (left, right) = {
                let n = nodes[i].borrow();
                (n.left.clone(), n.right.clone())
            };
            if let Some(child) = left {
                nodes.push(child);
            }
            if let Some(child) = right {
                nodes.push(child);
            }
            i += 1;
        }

        let n = nodes.len();
        let mut parent = vec![0usize; n + 1];
        let mut dist = vec![-1i32; n + 1];
        let mut edge = vec![0u8; n + 1];

        for node in &nodes {
            let nb = node.borrow();
            let u = nb.val as usize;
            if let Some(left) = &nb.left {
                let v = left.borrow().val as usize;
                parent[v] = u;
                edge[v] = b'L';
            }
            if let Some(right) = &nb.right {
                let v = right.borrow().val as usize;
                parent[v] = u;
                edge[v] = b'R';
            }
        }

        let mut v = start_value as usize;
        let mut steps = 0;
        while v != 0 {
            dist[v] = steps;
            steps += 1;
            v = parent[v];
        }

        let mut down = Vec::new();
        v = dest_value as usize;
        while dist[v] < 0 {
            down.push(edge[v]);
            v = parent[v];
        }
        down.reverse();
        "U".repeat(dist[v] as usize) + &String::from_utf8(down).unwrap()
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
     * @param {TreeNode | null} root
     * @param {number} startValue
     * @param {number} destValue
     * @return {string}
     */
    getDirections(
        root: TreeNode | null,
        startValue: number,
        destValue: number,
    ): string {
        const nodes: TreeNode[] = [root!];
        for (let i = 0; i < nodes.length; i++) {
            const node = nodes[i];
            if (node.left) {
                nodes.push(node.left);
            }
            if (node.right) {
                nodes.push(node.right);
            }
        }

        const n = nodes.length;
        const parent = new Int32Array(n + 1);
        const dist = new Int32Array(n + 1).fill(-1);
        const edge: string[] = new Array(n + 1);

        for (const node of nodes) {
            if (node.left) {
                parent[node.left.val] = node.val;
                edge[node.left.val] = 'L';
            }
            if (node.right) {
                parent[node.right.val] = node.val;
                edge[node.right.val] = 'R';
            }
        }

        let v = startValue,
            steps = 0;
        while (v !== 0) {
            dist[v] = steps++;
            v = parent[v];
        }

        const down: string[] = [];
        v = destValue;
        while (dist[v] < 0) {
            down.push(edge[v]);
            v = parent[v];
        }
        down.reverse();
        return 'U'.repeat(dist[v]) + down.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree.

---

## 3. Iterative DFS (Root-to-Node Paths)

### Intuition

We can avoid allocating $O(n)$ parent and edge arrays altogether by finding the path from `root` to `startValue` and the path from `root` to `destValue` directly using an iterative backtracking DFS. Both paths begin at `root`, so their longest common prefix leads directly from `root` to their lowest common ancestor (LCA).

After stripping that shared prefix, every remaining move in `startPath` corresponds to climbing one edge upward (`'U'`) from `startValue` to the LCA, and every remaining move in `destPath` descends from the LCA to `destValue`. Using an explicit stack instead of recursion keeps the traversal safe even on a skewed tree of `100,000` nodes while reducing memory to $O(h)$.

### Algorithm

1. Implement an iterative helper `findPath(root, target)` using an explicit stack of `(node, state)` entries (`state = 0`: check target and try left; `state = 1`: try right; `state = 2`: backtrack and pop the last step from `path`).
2. Call `startPath = findPath(root, startValue)` and `destPath = findPath(root, destValue)`.
3. Find the length `i` of the longest common prefix of `startPath` and `destPath`.
4. Return `'U'` repeated `startPath.length - i` times concatenated with `destPath[i..]`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def getDirections(self, root: Optional[TreeNode], startValue: int, destValue: int) -> str:
        def find_path(target: int) -> List[str]:
            path = []
            stack = [[root, 0]]
            while stack:
                node, state = stack[-1]
                if state == 0:
                    if node.val == target:
                        return path
                    stack[-1][1] = 1
                    if node.left:
                        path.append("L")
                        stack.append([node.left, 0])
                elif state == 1:
                    stack[-1][1] = 2
                    if node.right:
                        path.append("R")
                        stack.append([node.right, 0])
                else:
                    stack.pop()
                    if path:
                        path.pop()
            return path

        start_path = find_path(startValue)
        dest_path = find_path(destValue)

        i = 0
        while i < len(start_path) and i < len(dest_path) and start_path[i] == dest_path[i]:
            i += 1

        return "U" * (len(start_path) - i) + "".join(dest_path[i:])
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
    public String getDirections(TreeNode root, int startValue, int destValue) {
        StringBuilder startPath = findPath(root, startValue);
        StringBuilder destPath = findPath(root, destValue);

        int i = 0;
        while (i < startPath.length() && i < destPath.length()
                && startPath.charAt(i) == destPath.charAt(i)) {
            i++;
        }

        StringBuilder res = new StringBuilder();
        for (int k = i; k < startPath.length(); k++) {
            res.append('U');
        }
        res.append(destPath, i, destPath.length());
        return res.toString();
    }

    private StringBuilder findPath(TreeNode root, int target) {
        StringBuilder path = new StringBuilder();
        List<TreeNode> nodeStack = new ArrayList<>();
        List<Integer> stateStack = new ArrayList<>();
        nodeStack.add(root);
        stateStack.add(0);

        while (!nodeStack.isEmpty()) {
            int idx = nodeStack.size() - 1;
            TreeNode node = nodeStack.get(idx);
            int state = stateStack.get(idx);

            if (state == 0) {
                if (node.val == target) {
                    return path;
                }
                stateStack.set(idx, 1);
                if (node.left != null) {
                    path.append('L');
                    nodeStack.add(node.left);
                    stateStack.add(0);
                }
            } else if (state == 1) {
                stateStack.set(idx, 2);
                if (node.right != null) {
                    path.append('R');
                    nodeStack.add(node.right);
                    stateStack.add(0);
                }
            } else {
                nodeStack.remove(idx);
                stateStack.remove(idx);
                if (path.length() > 0) {
                    path.deleteCharAt(path.length() - 1);
                }
            }
        }

        return path;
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
    string getDirections(TreeNode* root, int startValue, int destValue) {
        string startPath = findPath(root, startValue);
        string destPath = findPath(root, destValue);

        int i = 0;
        while (i < (int)startPath.size() && i < (int)destPath.size() &&
               startPath[i] == destPath[i]) {
            i++;
        }

        return string(startPath.size() - i, 'U') + destPath.substr(i);
    }

private:
    string findPath(TreeNode* root, int target) {
        string path;
        vector<pair<TreeNode*, int>> st = {{root, 0}};

        while (!st.empty()) {
            int idx = (int)st.size() - 1;
            TreeNode* node = st[idx].first;
            int state = st[idx].second;

            if (state == 0) {
                if (node->val == target) {
                    return path;
                }
                st[idx].second = 1;
                if (node->left) {
                    path.push_back('L');
                    st.push_back({node->left, 0});
                }
            } else if (state == 1) {
                st[idx].second = 2;
                if (node->right) {
                    path.push_back('R');
                    st.push_back({node->right, 0});
                }
            } else {
                st.pop_back();
                if (!path.empty()) {
                    path.pop_back();
                }
            }
        }

        return path;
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
     * @param {number} startValue
     * @param {number} destValue
     * @return {string}
     */
    getDirections(root, startValue, destValue) {
        const findPath = (target) => {
            const path = [];
            const nodeStack = [root];
            const stateStack = [0];

            while (nodeStack.length > 0) {
                const idx = nodeStack.length - 1;
                const node = nodeStack[idx];
                const state = stateStack[idx];

                if (state === 0) {
                    if (node.val === target) {
                        return path;
                    }
                    stateStack[idx] = 1;
                    if (node.left) {
                        path.push('L');
                        nodeStack.push(node.left);
                        stateStack.push(0);
                    }
                } else if (state === 1) {
                    stateStack[idx] = 2;
                    if (node.right) {
                        path.push('R');
                        nodeStack.push(node.right);
                        stateStack.push(0);
                    }
                } else {
                    nodeStack.pop();
                    stateStack.pop();
                    if (path.length > 0) {
                        path.pop();
                    }
                }
            }

            return path;
        };

        const startPath = findPath(startValue);
        const destPath = findPath(destValue);

        let i = 0;
        while (
            i < startPath.length &&
            i < destPath.length &&
            startPath[i] === destPath[i]
        ) {
            i++;
        }

        return 'U'.repeat(startPath.length - i) + destPath.slice(i).join('');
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
    public string GetDirections(TreeNode root, int startValue, int destValue) {
        List<char> startPath = FindPath(root, startValue);
        List<char> destPath = FindPath(root, destValue);

        int i = 0;
        while (i < startPath.Count && i < destPath.Count && startPath[i] == destPath[i]) {
            i++;
        }

        StringBuilder sb = new StringBuilder(startPath.Count - i + destPath.Count - i);
        sb.Append('U', startPath.Count - i);
        for (int k = i; k < destPath.Count; k++) {
            sb.Append(destPath[k]);
        }
        return sb.ToString();
    }

    private List<char> FindPath(TreeNode root, int target) {
        List<char> path = new List<char>();
        List<TreeNode> nodeStack = new List<TreeNode> { root };
        List<int> stateStack = new List<int> { 0 };

        while (nodeStack.Count > 0) {
            int idx = nodeStack.Count - 1;
            TreeNode node = nodeStack[idx];
            int state = stateStack[idx];

            if (state == 0) {
                if (node.val == target) {
                    return path;
                }
                stateStack[idx] = 1;
                if (node.left != null) {
                    path.Add('L');
                    nodeStack.Add(node.left);
                    stateStack.Add(0);
                }
            } else if (state == 1) {
                stateStack[idx] = 2;
                if (node.right != null) {
                    path.Add('R');
                    nodeStack.Add(node.right);
                    stateStack.Add(0);
                }
            } else {
                nodeStack.RemoveAt(idx);
                stateStack.RemoveAt(idx);
                if (path.Count > 0) {
                    path.RemoveAt(path.Count - 1);
                }
            }
        }

        return path;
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
func getDirections(root *TreeNode, startValue int, destValue int) string {
    type frame struct {
        node  *TreeNode
        state int
    }

    findPath := func(target int) []byte {
        path := []byte{}
        stack := []frame{{root, 0}}

        for len(stack) > 0 {
            idx := len(stack) - 1
            node := stack[idx].node
            state := stack[idx].state

            if state == 0 {
                if node.Val == target {
                    return path
                }
                stack[idx].state = 1
                if node.Left != nil {
                    path = append(path, 'L')
                    stack = append(stack, frame{node.Left, 0})
                }
            } else if state == 1 {
                stack[idx].state = 2
                if node.Right != nil {
                    path = append(path, 'R')
                    stack = append(stack, frame{node.Right, 0})
                }
            } else {
                stack = stack[:idx]
                if len(path) > 0 {
                    path = path[:len(path)-1]
                }
            }
        }

        return path
    }

    startPath := findPath(startValue)
    destPath := findPath(destValue)

    i := 0
    for i < len(startPath) && i < len(destPath) && startPath[i] == destPath[i] {
        i++
    }

    upCount := len(startPath) - i
    res := make([]byte, upCount+len(destPath)-i)
    for k := 0; k < upCount; k++ {
        res[k] = 'U'
    }
    copy(res[upCount:], destPath[i:])
    return string(res)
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
    fun getDirections(root: TreeNode?, startValue: Int, destValue: Int): String {
        fun findPath(target: Int): StringBuilder {
            val path = StringBuilder()
            val nodeStack = ArrayList<TreeNode>()
            val stateStack = ArrayList<Int>()
            nodeStack.add(root!!)
            stateStack.add(0)

            while (nodeStack.isNotEmpty()) {
                val idx = nodeStack.size - 1
                val node = nodeStack[idx]
                val state = stateStack[idx]

                if (state == 0) {
                    if (node.`val` == target) {
                        return path
                    }
                    stateStack[idx] = 1
                    node.left?.let {
                        path.append('L')
                        nodeStack.add(it)
                        stateStack.add(0)
                    }
                } else if (state == 1) {
                    stateStack[idx] = 2
                    node.right?.let {
                        path.append('R')
                        nodeStack.add(it)
                        stateStack.add(0)
                    }
                } else {
                    nodeStack.removeAt(idx)
                    stateStack.removeAt(idx)
                    if (path.isNotEmpty()) {
                        path.deleteCharAt(path.length - 1)
                    }
                }
            }

            return path
        }

        val startPath = findPath(startValue)
        val destPath = findPath(destValue)

        var i = 0
        while (i < startPath.length && i < destPath.length && startPath[i] == destPath[i]) {
            i++
        }

        val res = StringBuilder(startPath.length - i + destPath.length - i)
        repeat(startPath.length - i) { res.append('U') }
        res.append(destPath, i, destPath.length)
        return res.toString()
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
    func getDirections(_ root: TreeNode?, _ startValue: Int, _ destValue: Int) -> String {
        func findPath(_ target: Int) -> [UInt8] {
            var path = [UInt8]()
            var stack: [(TreeNode, Int)] = [(root!, 0)]

            while !stack.isEmpty {
                let idx = stack.count - 1
                let node = stack[idx].0
                let state = stack[idx].1

                if state == 0 {
                    if node.val == target {
                        return path
                    }
                    stack[idx].1 = 1
                    if let left = node.left {
                        path.append(76)
                        stack.append((left, 0))
                    }
                } else if state == 1 {
                    stack[idx].1 = 2
                    if let right = node.right {
                        path.append(82)
                        stack.append((right, 0))
                    }
                } else {
                    stack.removeLast()
                    if !path.isEmpty {
                        path.removeLast()
                    }
                }
            }

            return path
        }

        let startPath = findPath(startValue)
        let destPath = findPath(destValue)

        var i = 0
        while i < startPath.count && i < destPath.count && startPath[i] == destPath[i] {
            i += 1
        }

        return String(repeating: "U", count: startPath.count - i)
            + String(bytes: destPath[i...], encoding: .utf8)!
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
    pub fn get_directions(
        root: Option<Rc<RefCell<TreeNode>>>,
        start_value: i32,
        dest_value: i32,
    ) -> String {
        fn find_path(root: Rc<RefCell<TreeNode>>, target: i32) -> Vec<u8> {
            let mut path = Vec::new();
            let mut stack = vec![(root, 0u8)];

            while !stack.is_empty() {
                let idx = stack.len() - 1;
                let state = stack[idx].1;

                if state == 0 {
                    let (val, left) = {
                        let n = stack[idx].0.borrow();
                        (n.val, n.left.clone())
                    };
                    if val == target {
                        return path;
                    }
                    stack[idx].1 = 1;
                    if let Some(left) = left {
                        path.push(b'L');
                        stack.push((left, 0));
                    }
                } else if state == 1 {
                    let right = stack[idx].0.borrow().right.clone();
                    stack[idx].1 = 2;
                    if let Some(right) = right {
                        path.push(b'R');
                        stack.push((right, 0));
                    }
                } else {
                    stack.pop();
                    path.pop();
                }
            }

            path
        }

        let root_node = root.unwrap();
        let start_path = find_path(root_node.clone(), start_value);
        let dest_path = find_path(root_node, dest_value);

        let mut i = 0;
        while i < start_path.len() && i < dest_path.len() && start_path[i] == dest_path[i] {
            i += 1;
        }

        "U".repeat(start_path.len() - i) + &String::from_utf8(dest_path[i..].to_vec()).unwrap()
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
     * @param {TreeNode | null} root
     * @param {number} startValue
     * @param {number} destValue
     * @return {string}
     */
    getDirections(
        root: TreeNode | null,
        startValue: number,
        destValue: number,
    ): string {
        const findPath = (target: number): string[] => {
            const path: string[] = [];
            const nodeStack: TreeNode[] = [root!];
            const stateStack: number[] = [0];

            while (nodeStack.length > 0) {
                const idx = nodeStack.length - 1;
                const node = nodeStack[idx];
                const state = stateStack[idx];

                if (state === 0) {
                    if (node.val === target) {
                        return path;
                    }
                    stateStack[idx] = 1;
                    if (node.left) {
                        path.push('L');
                        nodeStack.push(node.left);
                        stateStack.push(0);
                    }
                } else if (state === 1) {
                    stateStack[idx] = 2;
                    if (node.right) {
                        path.push('R');
                        nodeStack.push(node.right);
                        stateStack.push(0);
                    }
                } else {
                    nodeStack.pop();
                    stateStack.pop();
                    if (path.length > 0) {
                        path.pop();
                    }
                }
            }

            return path;
        };

        const startPath = findPath(startValue);
        const destPath = findPath(destValue);

        let i = 0;
        while (
            i < startPath.length &&
            i < destPath.length &&
            startPath[i] === destPath[i]
        ) {
            i++;
        }

        return 'U'.repeat(startPath.length - i) + destPath.slice(i).join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(h)$ for the explicit stack and path buffers, which is $O(n)$ in the worst case.

> Where $n$ is the number of nodes in the tree and $h$ is the height of the tree.

---

## Common Pitfalls

### Stack Overflow from Recursive DFS on Skewed Trees

With up to `100,000` nodes, a single-branch skewed tree has depth `100,000`, which causes recursion-depth or call-stack overflow in Python, Java, JavaScript, and other runtimes. Using an explicit stack or iterative traversal guarantees $O(1)$ call-stack usage regardless of tree shape.

### Quadratic String Concatenation While Building Paths

Appending characters to an immutable string one step at a time (`path = path + "L"` inside a loop or recursion) takes $O(n^2)$ time on a skewed tree of `100,000` nodes and will TLE. Always accumulate characters in a mutable buffer (`list`, `StringBuilder`, `Vec<u8>`, or `[]byte`) and convert to a string once at the end.

### Forgetting to Reverse Downward Directions

When walking upward from `destValue` to the LCA (or backtracking in BFS from `destValue` to `startValue`), edges are collected from bottom to top. Failing to reverse that segment before concatenating it after the `'U'` moves produces the downward directions in backwards order.
