## Prerequisites

- **Tree traversal** — Visit nodes and inspect their left and right children.
- **Breadth-first search** — Visit all vertices at one distance before advancing to the next.

---

## 1. Build an Undirected Tree and Search by Layers

### Intuition

The target may be far below the root. Walking downward from it misses parents and siblings. Because the values are unique, each one can serve as a vertex ID. Add both directions for each parent-child edge, then perform a breadth-first search from the target.

When a layer starts, its nodes are exactly the unprocessed vertices at the current distance. Tracking visited nodes prevents us from walking back toward the target.

### Walkthrough

With `5` as the target in the first example, the first layer is `[5]`. After one step, we reach its parent `9` and its children `1` and `6`. The next layer contains `14` from `9`, `2` from `1`, and `4` and `8` from `6`. These four values answer the query for `k = 2`.

### Algorithm

1. Traverse the tree and create an adjacency list in both directions.
2. Start with a layer containing only the target. Mark it visited.
3. Repeat up to `k` times. Make the next layer by adding every unvisited neighbor of the current layer, marking it as you add it.
4. Return the current layer. Stop early with an empty result if no vertices remain.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def distanceK(self, root: Optional[TreeNode], target: Optional[TreeNode], k: int) -> List[int]:
        graph = defaultdict(list)

        def build(node):
            for child in (node.left, node.right):
                if child:
                    graph[node.val].append(child.val)
                    graph[child.val].append(node.val)
                    build(child)

        build(root)
        layer = [target.val]
        seen = {target.val}
        for _ in range(k):
            if not layer:
                break
            following = []
            for u in layer:
                for v in graph[u]:
                    if v not in seen:
                        seen.add(v)
                        following.append(v)
            layer = following
        return layer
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
    public List<Integer> distanceK(TreeNode root, TreeNode target, int k) {
        List<List<Integer>> graph = new ArrayList<>();
        for (int i = 0; i <= 500; i++) graph.add(new ArrayList<>());
        build(root, graph);
        List<Integer> layer = new ArrayList<>();
        layer.add(target.val);
        boolean[] seen = new boolean[501];
        seen[target.val] = true;
        while (k-- > 0 && !layer.isEmpty()) {
            List<Integer> next = new ArrayList<>();
            for (int u : layer) {
                for (int v : graph.get(u)) {
                    if (seen[v]) continue;
                    seen[v] = true;
                    next.add(v);
                }
            }
            layer = next;
        }
        return layer;
    }

    private void build(TreeNode node, List<List<Integer>> graph) {
        for (TreeNode child : new TreeNode[] {node.left, node.right}) {
            if (child == null) continue;
            graph.get(node.val).add(child.val);
            graph.get(child.val).add(node.val);
            build(child, graph);
        }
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
    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
        vector<vector<int>> graph(501);
        function<void(TreeNode*)> build = [&](TreeNode* node) {
            for (auto child : {node->left, node->right}) {
                if (!child) continue;
                graph[node->val].push_back(child->val);
                graph[child->val].push_back(node->val);
                build(child);
            }
        };
        build(root);
        vector<int> layer{target->val};
        vector<bool> seen(501);
        seen[target->val] = true;
        while (k-- > 0 && !layer.empty()) {
            vector<int> next;
            for (int u : layer) {
                for (int v : graph[u]) {
                    if (seen[v]) continue;
                    seen[v] = true;
                    next.push_back(v);
                }
            }
            layer.swap(next);
        }
        return layer;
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
     * @param {TreeNode} target
     * @param {number} k
     * @return {number[]}
     */
    distanceK(root, target, k) {
        const graph = Array.from({ length: 501 }, () => []);
        function build(node) {
            if (!node) return;
            for (const child of [node.left, node.right]) {
                if (!child) continue;
                graph[node.val].push(child.val);
                graph[child.val].push(node.val);
                build(child);
            }
        }
        build(root);
        if (!target) return [];
        let layer = [target.val];
        const seen = new Set(layer);
        while (k-- > 0 && layer.length) {
            const next = [];
            for (const u of layer) {
                for (const v of graph[u]) {
                    if (seen.has(v)) continue;
                    seen.add(v);
                    next.push(v);
                }
            }
            layer = next;
        }
        return layer;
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
    public IList<int> DistanceK(TreeNode root, TreeNode target, int k) {
        List<List<int>> graph = new List<List<int>>();
        for (int i = 0; i <= 500; i++) graph.Add(new List<int>());
        Build(root, graph);
        List<int> layer = new List<int>();
        layer.Add(target.val);
        bool[] seen = new bool[501];
        seen[target.val] = true;
        while (k-- > 0 && layer.Count != 0) {
            List<int> next = new List<int>();
            foreach (int u in layer) {
                foreach (int v in graph[u]) {
                    if (seen[v]) continue;
                    seen[v] = true;
                    next.Add(v);
                }
            }
            layer = next;
        }
        return layer;
    }

    private void Build(TreeNode node, List<List<int>> graph) {
        foreach (TreeNode child in new TreeNode[] {node.left, node.right}) {
            if (child == null) continue;
            graph[node.val].Add(child.val);
            graph[child.val].Add(node.val);
            Build(child, graph);
        }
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
func distanceK(root *TreeNode, target *TreeNode, k int) []int {
	graph := make([][]int, 501)
	var build func(*TreeNode)
	build = func(node *TreeNode) {
		for _, child := range []*TreeNode{node.Left, node.Right} {
			if child == nil {
				continue
			}
			graph[node.Val] = append(graph[node.Val], child.Val)
			graph[child.Val] = append(graph[child.Val], node.Val)
			build(child)
		}
	}
	build(root)
	layer := []int{target.Val}
	seen := make([]bool, 501)
	seen[target.Val] = true
	for ; k > 0 && len(layer) > 0; k-- {
		next := []int{}
		for _, u := range layer {
			for _, v := range graph[u] {
				if seen[v] {
					continue
				}
				seen[v] = true
				next = append(next, v)
			}
		}
		layer = next
	}
	return layer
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
    fun distanceK(root: TreeNode?, target: TreeNode?, k: Int): List<Int> {
        val graph = Array(501) { mutableListOf<Int>() }
        fun build(node: TreeNode) {
            for (child in listOfNotNull(node.left, node.right)) {
                graph[node.`val`].add(child.`val`)
                graph[child.`val`].add(node.`val`)
                build(child)
            }
        }
        build(root!!)
        var layer = mutableListOf(target!!.`val`)
        val seen = mutableSetOf(target.`val`)
        repeat(k) {
            if (layer.isEmpty()) return emptyList()
            val next = mutableListOf<Int>()
            for (u in layer) {
                for (v in graph[u]) if (seen.add(v)) next.add(v)
            }
            layer = next
        }
        return layer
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
    func distanceK(_ root: TreeNode?, _ target: TreeNode?, _ k: Int) -> [Int] {
        var graph = [[Int]](repeating: [], count: 501)
        func build(_ node: TreeNode) {
            for case let child? in [node.left, node.right] {
                graph[node.val].append(child.val)
                graph[child.val].append(node.val)
                build(child)
            }
        }
        build(root!)
        var layer = [target!.val]
        var seen = Set(layer)
        for _ in 0..<k {
            if layer.isEmpty { break }
            var next = [Int]()
            for u in layer {
                for v in graph[u] where seen.insert(v).inserted { next.append(v) }
            }
            layer = next
        }
        return layer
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
    pub fn distance_k(
        root: Option<Rc<RefCell<TreeNode>>>,
        target: Option<Rc<RefCell<TreeNode>>>,
        k: i32,
    ) -> Vec<i32> {
        fn build(node: &Rc<RefCell<TreeNode>>, graph: &mut [Vec<i32>]) {
            let node = node.borrow();
            for child in [&node.left, &node.right].iter().filter_map(|c| c.as_ref()) {
                let v = child.borrow().val;
                graph[node.val as usize].push(v);
                graph[v as usize].push(node.val);
                build(child, graph);
            }
        }
        let mut graph = vec![vec![]; 501];
        build(&root.unwrap(), &mut graph);
        let start = target.unwrap().borrow().val;
        let mut layer = vec![start];
        let mut seen = HashSet::from([start]);
        for _ in 0..k {
            if layer.is_empty() {
                break;
            }
            let mut next = vec![];
            for u in layer {
                for &v in &graph[u as usize] {
                    if seen.insert(v) {
                        next.push(v);
                    }
                }
            }
            layer = next;
        }
        layer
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
     * @param {TreeNode | null} target
     * @param {number} k
     * @return {number[]}
     */
    distanceK(
        root: TreeNode | null,
        target: TreeNode | null,
        k: number,
    ): number[] {
        const graph: number[][] = Array.from({ length: 501 }, () => []);
        function build(node: TreeNode | null) {
            if (!node) return;
            for (const child of [node.left, node.right]) {
                if (!child) continue;
                graph[node.val].push(child.val);
                graph[child.val].push(node.val);
                build(child);
            }
        }
        build(root);
        if (!target) return [];
        let layer = [target.val];
        const seen = new Set(layer);
        while (k-- > 0 && layer.length) {
            const next: number[] = [];
            for (const u of layer) {
                for (const v of graph[u]) {
                    if (seen.has(v)) continue;
                    seen.add(v);
                    next.push(v);
                }
            }
            layer = next;
        }
        return layer;
    }
}
```

::tabs-end

### Time & Space Complexity

- **Time complexity:** $O(n)$ since each search visits each node at most once and we stop when the layer is empty.
- **Space complexity:** $O(n)$ for the adjacency lists, traversal stack, visited set and layers.

---

## Common Pitfalls

A search that skips the starting layer gives an incorrect answer at `k = 0`. The target itself is the only node at distance zero.
