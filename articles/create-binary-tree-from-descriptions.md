## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Trees** - Creating `TreeNode` instances and wiring `left` and `right` child references
- **Hash Maps and Hash Sets** - Tracking created nodes by value and identifying which nodes have a parent
- **Breadth-First Search (BFS)** - Constructing a tree top-down level by level from a root using a queue

---

## 1. Adjacency Map + Breadth-First Search

### Intuition

The descriptions can appear in any order, so we do not know which node is the root until we have examined all parent-child relationships. Because every node value is unique and the descriptions form a single valid binary tree, the root is the only node that appears as a parent and never appears as a child.

We can split construction into two clear phases: first, record each parent's left and right child values in hash maps while tracking all child values in a hash set; second, locate the root (the parent absent from the child set) and build the `TreeNode` hierarchy top-down using Breadth-First Search (BFS).

### Algorithm

1. Initialize two hash maps `leftChild` and `rightChild`, plus a hash set `children`.
2. For each `[parent, child, isLeft]` in `descriptions`:
    - If `isLeft == 1`, set `leftChild[parent] = child`; otherwise set `rightChild[parent] = child`.
    - Add `child` to `children`.
3. Find `rootVal` by scanning `descriptions` for the first `parent` not present in `children`.
4. Create `root = TreeNode(rootVal)` and push `root` into a BFS queue.
5. While the queue is not empty:
    - Pop `node`.
    - If `node.val` is in `leftChild`, create `node.left = TreeNode(leftChild[node.val])` and enqueue `node.left`.
    - If `node.val` is in `rightChild`, create `node.right = TreeNode(rightChild[node.val])` and enqueue `node.right`.
6. Return `root`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def createBinaryTree(self, descriptions: List[List[int]]) -> Optional[TreeNode]:
        left_child = {}
        right_child = {}
        children = set()

        for parent, child, is_left in descriptions:
            if is_left:
                left_child[parent] = child
            else:
                right_child[parent] = child
            children.add(child)

        root_val = 0
        for parent, _, _ in descriptions:
            if parent not in children:
                root_val = parent
                break

        root = TreeNode(root_val)
        queue = deque([root])
        while queue:
            node = queue.popleft()
            if node.val in left_child:
                node.left = TreeNode(left_child[node.val])
                queue.append(node.left)
            if node.val in right_child:
                node.right = TreeNode(right_child[node.val])
                queue.append(node.right)
        return root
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
class Solution {
    public TreeNode createBinaryTree(int[][] descriptions) {
        Map<Integer, Integer> leftChild = new HashMap<>();
        Map<Integer, Integer> rightChild = new HashMap<>();
        Set<Integer> children = new HashSet<>();

        for (int[] d : descriptions) {
            if (d[2] == 1) {
                leftChild.put(d[0], d[1]);
            } else {
                rightChild.put(d[0], d[1]);
            }
            children.add(d[1]);
        }

        int rootVal = 0;
        for (int[] d : descriptions) {
            if (!children.contains(d[0])) {
                rootVal = d[0];
                break;
            }
        }

        TreeNode root = new TreeNode(rootVal);
        Deque<TreeNode> queue = new ArrayDeque<>();
        queue.offer(root);
        while (!queue.isEmpty()) {
            TreeNode node = queue.poll();
            if (leftChild.containsKey(node.val)) {
                node.left = new TreeNode(leftChild.get(node.val));
                queue.offer(node.left);
            }
            if (rightChild.containsKey(node.val)) {
                node.right = new TreeNode(rightChild.get(node.val));
                queue.offer(node.right);
            }
        }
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
    TreeNode* createBinaryTree(vector<vector<int>>& descriptions) {
        unordered_map<int, int> leftChild;
        unordered_map<int, int> rightChild;
        unordered_set<int> children;

        for (const auto& d : descriptions) {
            if (d[2] == 1) {
                leftChild[d[0]] = d[1];
            } else {
                rightChild[d[0]] = d[1];
            }
            children.insert(d[1]);
        }

        int rootVal = 0;
        for (const auto& d : descriptions) {
            if (!children.count(d[0])) {
                rootVal = d[0];
                break;
            }
        }

        TreeNode* root = new TreeNode(rootVal);
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            TreeNode* node = q.front();
            q.pop();
            auto itL = leftChild.find(node->val);
            if (itL != leftChild.end()) {
                node->left = new TreeNode(itL->second);
                q.push(node->left);
            }
            auto itR = rightChild.find(node->val);
            if (itR != rightChild.end()) {
                node->right = new TreeNode(itR->second);
                q.push(node->right);
            }
        }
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
     * @param {number[][]} descriptions
     * @return {TreeNode}
     */
    createBinaryTree(descriptions) {
        const leftChild = new Map();
        const rightChild = new Map();
        const children = new Set();

        for (const [parent, child, isLeft] of descriptions) {
            if (isLeft === 1) {
                leftChild.set(parent, child);
            } else {
                rightChild.set(parent, child);
            }
            children.add(child);
        }

        let rootVal = 0;
        for (const [parent] of descriptions) {
            if (!children.has(parent)) {
                rootVal = parent;
                break;
            }
        }

        const root = new TreeNode(rootVal);
        const queue = [root];
        let head = 0;
        while (head < queue.length) {
            const node = queue[head++];
            if (leftChild.has(node.val)) {
                node.left = new TreeNode(leftChild.get(node.val));
                queue.push(node.left);
            }
            if (rightChild.has(node.val)) {
                node.right = new TreeNode(rightChild.get(node.val));
                queue.push(node.right);
            }
        }
        return root;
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
    public TreeNode CreateBinaryTree(int[][] descriptions) {
        var leftChild = new Dictionary<int, int>();
        var rightChild = new Dictionary<int, int>();
        var children = new HashSet<int>();

        foreach (int[] d in descriptions) {
            if (d[2] == 1) {
                leftChild[d[0]] = d[1];
            } else {
                rightChild[d[0]] = d[1];
            }
            children.Add(d[1]);
        }

        int rootVal = 0;
        foreach (int[] d in descriptions) {
            if (!children.Contains(d[0])) {
                rootVal = d[0];
                break;
            }
        }

        TreeNode root = new TreeNode(rootVal);
        var queue = new Queue<TreeNode>();
        queue.Enqueue(root);
        while (queue.Count > 0) {
            TreeNode node = queue.Dequeue();
            if (leftChild.TryGetValue(node.val, out int lVal)) {
                node.left = new TreeNode(lVal);
                queue.Enqueue(node.left);
            }
            if (rightChild.TryGetValue(node.val, out int rVal)) {
                node.right = new TreeNode(rVal);
                queue.Enqueue(node.right);
            }
        }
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
func createBinaryTree(descriptions [][]int) *TreeNode {
    leftChild := make(map[int]int)
    rightChild := make(map[int]int)
    children := make(map[int]bool)

    for _, d := range descriptions {
        if d[2] == 1 {
            leftChild[d[0]] = d[1]
        } else {
            rightChild[d[0]] = d[1]
        }
        children[d[1]] = true
    }

    rootVal := 0
    for _, d := range descriptions {
        if !children[d[0]] {
            rootVal = d[0]
            break
        }
    }

    root := &TreeNode{Val: rootVal}
    queue := []*TreeNode{root}
    for head := 0; head < len(queue); head++ {
        node := queue[head]
        if lVal, ok := leftChild[node.Val]; ok {
            node.Left = &TreeNode{Val: lVal}
            queue = append(queue, node.Left)
        }
        if rVal, ok := rightChild[node.Val]; ok {
            node.Right = &TreeNode{Val: rVal}
            queue = append(queue, node.Right)
        }
    }
    return root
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
    fun createBinaryTree(descriptions: Array<IntArray>): TreeNode? {
        val leftChild = HashMap<Int, Int>()
        val rightChild = HashMap<Int, Int>()
        val children = HashSet<Int>()

        for (d in descriptions) {
            if (d[2] == 1) {
                leftChild[d[0]] = d[1]
            } else {
                rightChild[d[0]] = d[1]
            }
            children.add(d[1])
        }

        var rootVal = 0
        for (d in descriptions) {
            if (d[0] !in children) {
                rootVal = d[0]
                break
            }
        }

        val root = TreeNode(rootVal)
        val queue = mutableListOf(root)
        var head = 0
        while (head < queue.size) {
            val node = queue[head++]
            leftChild[node.`val`]?.let { lVal ->
                node.left = TreeNode(lVal)
                queue.add(node.left!!)
            }
            rightChild[node.`val`]?.let { rVal ->
                node.right = TreeNode(rVal)
                queue.add(node.right!!)
            }
        }
        return root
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
    func createBinaryTree(_ descriptions: [[Int]]) -> TreeNode? {
        var leftChild = [Int: Int]()
        var rightChild = [Int: Int]()
        var children = Set<Int>()

        for d in descriptions {
            if d[2] == 1 {
                leftChild[d[0]] = d[1]
            } else {
                rightChild[d[0]] = d[1]
            }
            children.insert(d[1])
        }

        var rootVal = 0
        for d in descriptions {
            if !children.contains(d[0]) {
                rootVal = d[0]
                break
            }
        }

        let root = TreeNode(rootVal)
        var queue = [root]
        var head = 0
        while head < queue.count {
            let node = queue[head]
            head += 1
            if let lVal = leftChild[node.val] {
                let leftNode = TreeNode(lVal)
                node.left = leftNode
                queue.append(leftNode)
            }
            if let rVal = rightChild[node.val] {
                let rightNode = TreeNode(rVal)
                node.right = rightNode
                queue.append(rightNode)
            }
        }
        return root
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
use std::cell::RefCell;
use std::collections::{HashMap, HashSet, VecDeque};
use std::rc::Rc;

impl Solution {
    pub fn create_binary_tree(descriptions: Vec<Vec<i32>>) -> Option<Rc<RefCell<TreeNode>>> {
        let mut left_child = HashMap::new();
        let mut right_child = HashMap::new();
        let mut children = HashSet::new();

        for d in &descriptions {
            if d[2] == 1 {
                left_child.insert(d[0], d[1]);
            } else {
                right_child.insert(d[0], d[1]);
            }
            children.insert(d[1]);
        }

        let mut root_val = 0;
        for d in &descriptions {
            if !children.contains(&d[0]) {
                root_val = d[0];
                break;
            }
        }

        let root = Rc::new(RefCell::new(TreeNode::new(root_val)));
        let mut queue = VecDeque::new();
        queue.push_back(root.clone());

        while let Some(node) = queue.pop_front() {
            let val = node.borrow().val;
            if let Some(&l_val) = left_child.get(&val) {
                let child = Rc::new(RefCell::new(TreeNode::new(l_val)));
                node.borrow_mut().left = Some(child.clone());
                queue.push_back(child);
            }
            if let Some(&r_val) = right_child.get(&val) {
                let child = Rc::new(RefCell::new(TreeNode::new(r_val)));
                node.borrow_mut().right = Some(child.clone());
                queue.push_back(child);
            }
        }
        Some(root)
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
     * @param {number[][]} descriptions
     * @return {TreeNode}
     */
    createBinaryTree(descriptions: number[][]): TreeNode | null {
        const leftChild = new Map<number, number>();
        const rightChild = new Map<number, number>();
        const children = new Set<number>();

        for (const [parent, child, isLeft] of descriptions) {
            if (isLeft === 1) {
                leftChild.set(parent, child);
            } else {
                rightChild.set(parent, child);
            }
            children.add(child);
        }

        let rootVal = 0;
        for (const [parent] of descriptions) {
            if (!children.has(parent)) {
                rootVal = parent;
                break;
            }
        }

        const root = new TreeNode(rootVal);
        const queue: TreeNode[] = [root];
        let head = 0;
        while (head < queue.length) {
            const node = queue[head++];
            if (leftChild.has(node.val)) {
                node.left = new TreeNode(leftChild.get(node.val)!);
                queue.push(node.left);
            }
            if (rightChild.has(node.val)) {
                node.right = new TreeNode(rightChild.get(node.val)!);
                queue.push(node.right);
            }
        }
        return root;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `descriptions` (the tree has $n + 1$ nodes).

---

## 2. Direct Node Map + Child Set

### Intuition

We do not need intermediate adjacency maps or a second BFS traversal to wire the tree. Because each node value is unique, we can keep a single hash map `nodes` mapping each integer value directly to its `TreeNode` object.

As we process each `[parent, child, isLeft]` entry, we look up (or lazily create) both `nodes[parent]` and `nodes[child]`, attach the child pointer immediately, and record `child` in a `children` set. After this single pass over `descriptions`, the entire tree is already built, and we simply return the unique node in `nodes` whose value never appeared in `children`.

### Algorithm

1. Initialize a hash map `nodes` (value to `TreeNode`) and a hash set `children`.
2. For each `[parent, child, isLeft]` in `descriptions`:
    - If `parent` is not in `nodes`, create `nodes[parent] = TreeNode(parent)`.
    - If `child` is not in `nodes`, create `nodes[child] = TreeNode(child)`.
    - If `isLeft == 1`, set `nodes[parent].left = nodes[child]`; otherwise set `nodes[parent].right = nodes[child]`.
    - Add `child` to `children`.
3. Iterate over `nodes` and return the node whose key is not in `children`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def createBinaryTree(self, descriptions: List[List[int]]) -> Optional[TreeNode]:
        nodes = {}
        children = set()

        for parent, child, is_left in descriptions:
            if parent not in nodes:
                nodes[parent] = TreeNode(parent)
            if child not in nodes:
                nodes[child] = TreeNode(child)
            if is_left:
                nodes[parent].left = nodes[child]
            else:
                nodes[parent].right = nodes[child]
            children.add(child)

        for val, node in nodes.items():
            if val not in children:
                return node
        return None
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
class Solution {
    public TreeNode createBinaryTree(int[][] descriptions) {
        Map<Integer, TreeNode> nodes = new HashMap<>();
        Set<Integer> children = new HashSet<>();

        for (int[] d : descriptions) {
            int p = d[0], c = d[1];
            nodes.putIfAbsent(p, new TreeNode(p));
            nodes.putIfAbsent(c, new TreeNode(c));
            if (d[2] == 1) {
                nodes.get(p).left = nodes.get(c);
            } else {
                nodes.get(p).right = nodes.get(c);
            }
            children.add(c);
        }

        for (Map.Entry<Integer, TreeNode> entry : nodes.entrySet()) {
            if (!children.contains(entry.getKey())) {
                return entry.getValue();
            }
        }
        return null;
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
    TreeNode* createBinaryTree(vector<vector<int>>& descriptions) {
        unordered_map<int, TreeNode*> nodes;
        unordered_set<int> children;

        for (const auto& d : descriptions) {
            int p = d[0], c = d[1];
            if (!nodes.count(p)) {
                nodes[p] = new TreeNode(p);
            }
            if (!nodes.count(c)) {
                nodes[c] = new TreeNode(c);
            }
            if (d[2] == 1) {
                nodes[p]->left = nodes[c];
            } else {
                nodes[p]->right = nodes[c];
            }
            children.insert(c);
        }

        for (const auto& [val, node] : nodes) {
            if (!children.count(val)) {
                return node;
            }
        }
        return nullptr;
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
     * @param {number[][]} descriptions
     * @return {TreeNode}
     */
    createBinaryTree(descriptions) {
        const nodes = new Map();
        const children = new Set();

        for (const [p, c, isLeft] of descriptions) {
            if (!nodes.has(p)) {
                nodes.set(p, new TreeNode(p));
            }
            if (!nodes.has(c)) {
                nodes.set(c, new TreeNode(c));
            }
            if (isLeft === 1) {
                nodes.get(p).left = nodes.get(c);
            } else {
                nodes.get(p).right = nodes.get(c);
            }
            children.add(c);
        }

        for (const [val, node] of nodes) {
            if (!children.has(val)) {
                return node;
            }
        }
        return null;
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
    public TreeNode CreateBinaryTree(int[][] descriptions) {
        var nodes = new Dictionary<int, TreeNode>();
        var children = new HashSet<int>();

        foreach (int[] d in descriptions) {
            int p = d[0], c = d[1];
            if (!nodes.ContainsKey(p)) {
                nodes[p] = new TreeNode(p);
            }
            if (!nodes.ContainsKey(c)) {
                nodes[c] = new TreeNode(c);
            }
            if (d[2] == 1) {
                nodes[p].left = nodes[c];
            } else {
                nodes[p].right = nodes[c];
            }
            children.Add(c);
        }

        foreach (var entry in nodes) {
            if (!children.Contains(entry.Key)) {
                return entry.Value;
            }
        }
        return null;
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
func createBinaryTree(descriptions [][]int) *TreeNode {
    nodes := make(map[int]*TreeNode)
    children := make(map[int]bool)

    for _, d := range descriptions {
        p, c := d[0], d[1]
        if nodes[p] == nil {
            nodes[p] = &TreeNode{Val: p}
        }
        if nodes[c] == nil {
            nodes[c] = &TreeNode{Val: c}
        }
        if d[2] == 1 {
            nodes[p].Left = nodes[c]
        } else {
            nodes[p].Right = nodes[c]
        }
        children[c] = true
    }

    for val, node := range nodes {
        if !children[val] {
            return node
        }
    }
    return nil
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
    fun createBinaryTree(descriptions: Array<IntArray>): TreeNode? {
        val nodes = HashMap<Int, TreeNode>()
        val children = HashSet<Int>()

        for (d in descriptions) {
            val p = d[0]
            val c = d[1]
            val parent = nodes.getOrPut(p) { TreeNode(p) }
            val child = nodes.getOrPut(c) { TreeNode(c) }
            if (d[2] == 1) {
                parent.left = child
            } else {
                parent.right = child
            }
            children.add(c)
        }

        for ((valKey, node) in nodes) {
            if (valKey !in children) {
                return node
            }
        }
        return null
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
    func createBinaryTree(_ descriptions: [[Int]]) -> TreeNode? {
        var nodes = [Int: TreeNode]()
        var children = Set<Int>()

        for d in descriptions {
            let p = d[0]
            let c = d[1]
            let parent = nodes[p] ?? TreeNode(p)
            nodes[p] = parent
            let child = nodes[c] ?? TreeNode(c)
            nodes[c] = child
            if d[2] == 1 {
                parent.left = child
            } else {
                parent.right = child
            }
            children.insert(c)
        }

        for (val, node) in nodes {
            if !children.contains(val) {
                return node
            }
        }
        return nil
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
use std::cell::RefCell;
use std::collections::{HashMap, HashSet};
use std::rc::Rc;

impl Solution {
    pub fn create_binary_tree(descriptions: Vec<Vec<i32>>) -> Option<Rc<RefCell<TreeNode>>> {
        let mut nodes: HashMap<i32, Rc<RefCell<TreeNode>>> = HashMap::new();
        let mut children = HashSet::new();

        for d in descriptions {
            let (p, c, is_left) = (d[0], d[1], d[2]);
            let parent = nodes
                .entry(p)
                .or_insert_with(|| Rc::new(RefCell::new(TreeNode::new(p))))
                .clone();
            let child = nodes
                .entry(c)
                .or_insert_with(|| Rc::new(RefCell::new(TreeNode::new(c))))
                .clone();
            if is_left == 1 {
                parent.borrow_mut().left = Some(child);
            } else {
                parent.borrow_mut().right = Some(child);
            }
            children.insert(c);
        }

        for (val, node) in nodes {
            if !children.contains(&val) {
                return Some(node);
            }
        }
        None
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
     * @param {number[][]} descriptions
     * @return {TreeNode}
     */
    createBinaryTree(descriptions: number[][]): TreeNode | null {
        const nodes = new Map<number, TreeNode>();
        const children = new Set<number>();

        for (const [p, c, isLeft] of descriptions) {
            if (!nodes.has(p)) {
                nodes.set(p, new TreeNode(p));
            }
            if (!nodes.has(c)) {
                nodes.set(c, new TreeNode(c));
            }
            if (isLeft === 1) {
                nodes.get(p)!.left = nodes.get(c)!;
            } else {
                nodes.get(p)!.right = nodes.get(c)!;
            }
            children.add(c);
        }

        for (const [val, node] of nodes) {
            if (!children.has(val)) {
                return node;
            }
        }
        return null;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `descriptions` (the tree has $n + 1$ nodes).

---

## Common Pitfalls

### Overwriting Previously Created Nodes

A node can appear as a `parent` in one entry before it appears as a `child` in a later entry (or vice versa). Always check whether `nodes` already contains a value before allocating a new `TreeNode`, or you will silently discard previously attached children.

### Assuming the First Description Contains the Root

The `descriptions` array is not sorted top-down, so `descriptions[0][0]` is rarely the root of the tree. You must track every value that appears as a `child` across all descriptions and choose the unique node that never appears as a child.

### Reversing `isLeft` Values

Remember that `isLeft == 1` indicates the **left** child and `isLeft == 0` indicates the **right** child. Swapping these branches mirrors the entire tree and fails level-order validation.
