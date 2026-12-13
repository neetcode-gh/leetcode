## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Trees & Breadth-First Search (BFS)** - Computing per-level aggregates during level-order traversal
- **Sorting** - Ordering collected level sums to select the $k$-th largest element
- **Heaps (Priority Queues)** - Maintaining the top $k$ largest values with a size-$k$ min-heap

---

## 1. BFS + Sorting

### Intuition

To find the $k$-th largest level sum, we first need the sum of node values at every depth of the tree. Breadth-first search naturally groups nodes by depth, allowing us to sum one level at a time in a single pass.

Once all level sums are collected in a list, we check whether the tree has at least $k$ levels. If not, we return `-1`. Otherwise, we sort the sums in descending order and return the element at index `k - 1`. Because up to $10^5$ nodes can each have value $10^6$, level sums can reach $10^{11}$ and must be stored in 64-bit integers.

### Algorithm

1. If `root` is `null`, return `-1`. Initialize a BFS queue (or level list) with `root` and an empty list `sums` of 64-bit integers.
2. While the queue is non-empty:
   - Sum the values of all nodes at the current level into a 64-bit integer `levelSum`, enqueuing each node's non-null left and right children.
   - Append `levelSum` to `sums`.
3. If `sums.length < k`, return `-1`.
4. Sort `sums` in descending order and return `sums[k - 1]`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def kthLargestLevelSum(self, root: Optional[TreeNode], k: int) -> int:
        if not root:
            return -1

        sums = []
        q = deque([root])

        while q:
            level_sum = 0
            for _ in range(len(q)):
                node = q.popleft()
                level_sum += node.val
                if node.left:
                    q.append(node.left)
                if node.right:
                    q.append(node.right)
            sums.append(level_sum)

        if len(sums) < k:
            return -1

        sums.sort(reverse=True)
        return sums[k - 1]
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
    public long kthLargestLevelSum(TreeNode root, int k) {
        if (root == null) {
            return -1;
        }

        List<Long> sums = new ArrayList<>();
        Queue<TreeNode> q = new ArrayDeque<>();
        q.offer(root);

        while (!q.isEmpty()) {
            int size = q.size();
            long levelSum = 0;
            for (int i = 0; i < size; i++) {
                TreeNode node = q.poll();
                levelSum += node.val;
                if (node.left != null) {
                    q.offer(node.left);
                }
                if (node.right != null) {
                    q.offer(node.right);
                }
            }
            sums.add(levelSum);
        }

        if (sums.size() < k) {
            return -1;
        }

        sums.sort(Collections.reverseOrder());
        return sums.get(k - 1);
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
    long long kthLargestLevelSum(TreeNode* root, int k) {
        if (!root) {
            return -1;
        }

        vector<long long> sums;
        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            int size = q.size();
            long long levelSum = 0;
            for (int i = 0; i < size; i++) {
                TreeNode* node = q.front();
                q.pop();
                levelSum += node->val;
                if (node->left) {
                    q.push(node->left);
                }
                if (node->right) {
                    q.push(node->right);
                }
            }
            sums.push_back(levelSum);
        }

        if ((int)sums.size() < k) {
            return -1;
        }

        sort(sums.rbegin(), sums.rend());
        return sums[k - 1];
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
     * @param {number} k
     * @return {number}
     */
    kthLargestLevelSum(root, k) {
        if (!root) {
            return -1;
        }

        const sums = [];
        let level = [root];

        while (level.length > 0) {
            let levelSum = 0;
            const next = [];
            for (const node of level) {
                levelSum += node.val;
                if (node.left) {
                    next.push(node.left);
                }
                if (node.right) {
                    next.push(node.right);
                }
            }
            sums.push(levelSum);
            level = next;
        }

        if (sums.length < k) {
            return -1;
        }

        sums.sort((a, b) => b - a);
        return sums[k - 1];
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
    public long KthLargestLevelSum(TreeNode root, int k) {
        if (root == null) {
            return -1;
        }

        List<long> sums = new List<long>();
        Queue<TreeNode> q = new Queue<TreeNode>();
        q.Enqueue(root);

        while (q.Count > 0) {
            int size = q.Count;
            long levelSum = 0;
            for (int i = 0; i < size; i++) {
                TreeNode node = q.Dequeue();
                levelSum += node.val;
                if (node.left != null) {
                    q.Enqueue(node.left);
                }
                if (node.right != null) {
                    q.Enqueue(node.right);
                }
            }
            sums.Add(levelSum);
        }

        if (sums.Count < k) {
            return -1;
        }

        sums.Sort((a, b) => b.CompareTo(a));
        return sums[k - 1];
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
func kthLargestLevelSum(root *TreeNode, k int) int64 {
    if root == nil {
        return -1
    }

    sums := []int64{}
    level := []*TreeNode{root}

    for len(level) > 0 {
        var levelSum int64
        next := []*TreeNode{}
        for _, node := range level {
            levelSum += int64(node.Val)
            if node.Left != nil {
                next = append(next, node.Left)
            }
            if node.Right != nil {
                next = append(next, node.Right)
            }
        }
        sums = append(sums, levelSum)
        level = next
    }

    if len(sums) < k {
        return -1
    }

    sort.Slice(sums, func(i, j int) bool {
        return sums[i] > sums[j]
    })
    return sums[k-1]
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
    fun kthLargestLevelSum(root: TreeNode?, k: Int): Long {
        if (root == null) {
            return -1L
        }

        val sums = mutableListOf<Long>()
        var level = listOf(root)

        while (level.isNotEmpty()) {
            var levelSum = 0L
            val next = mutableListOf<TreeNode>()
            for (node in level) {
                levelSum += node.`val`.toLong()
                node.left?.let { next.add(it) }
                node.right?.let { next.add(it) }
            }
            sums.add(levelSum)
            level = next
        }

        if (sums.size < k) {
            return -1L
        }

        sums.sortDescending()
        return sums[k - 1]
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
    func kthLargestLevelSum(_ root: TreeNode?, _ k: Int) -> Int64 {
        guard let root = root else {
            return -1
        }

        var sums = [Int64]()
        var level = [root]

        while !level.isEmpty {
            var levelSum: Int64 = 0
            var next = [TreeNode]()
            for node in level {
                levelSum += Int64(node.val)
                if let left = node.left {
                    next.append(left)
                }
                if let right = node.right {
                    next.append(right)
                }
            }
            sums.append(levelSum)
            level = next
        }

        if sums.count < k {
            return -1
        }

        sums.sort(by: >)
        return sums[k - 1]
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
    pub fn kth_largest_level_sum(root: Option<Rc<RefCell<TreeNode>>>, k: i32) -> i64 {
        let Some(root) = root else {
            return -1;
        };

        let mut sums = Vec::new();
        let mut level = vec![root];

        while !level.is_empty() {
            let mut level_sum: i64 = 0;
            let mut next = Vec::new();
            for node in level {
                let n = node.borrow();
                level_sum += n.val as i64;
                if let Some(left) = n.left.clone() {
                    next.push(left);
                }
                if let Some(right) = n.right.clone() {
                    next.push(right);
                }
            }
            sums.push(level_sum);
            level = next;
        }

        let k = k as usize;
        if sums.len() < k {
            return -1;
        }

        sums.sort_unstable_by(|a, b| b.cmp(a));
        sums[k - 1]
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
     * @param {number} k
     * @return {number}
     */
    kthLargestLevelSum(root: TreeNode | null, k: number): number {
        if (!root) {
            return -1;
        }

        const sums: number[] = [];
        let level: TreeNode[] = [root];

        while (level.length > 0) {
            let levelSum = 0;
            const next: TreeNode[] = [];
            for (const node of level) {
                levelSum += node.val;
                if (node.left) {
                    next.push(node.left);
                }
                if (node.right) {
                    next.push(node.right);
                }
            }
            sums.push(levelSum);
            level = next;
        }

        if (sums.length < k) {
            return -1;
        }

        sums.sort((a, b) => b - a);
        return sums[k - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + h \log h)$
- Space complexity: $O(w + h)$

> Where $n$ is the number of nodes, $h$ is the height (number of levels) of the tree, and $w$ is the maximum width of any level. Both $w$ and $h$ are bounded by $O(n)$.

---

## 2. BFS + Min-Heap

### Intuition

We do not need to store and sort all $h$ level sums when we only care about the $k$-th largest. As BFS produces each level's sum, we can maintain a min-heap of size at most $k$ holding the $k$ largest sums seen so far.

Whenever the heap grows to $k + 1$ elements, we evict the smallest sum at the root of the heap. After traversing every level, if the heap contains fewer than $k$ elements, the tree had fewer than $k$ levels and we return `-1`. Otherwise, the top of the min-heap is the smallest of the $k$ largest sums—which is exactly the $k$-th largest sum.

### Algorithm

1. If `root` is `null`, return `-1`. Initialize a BFS queue with `root` and an empty min-heap `minHeap` of 64-bit integers.
2. While the queue is non-empty:
   - Compute `levelSum` for all nodes at the current depth and enqueue their non-null children.
   - Push `levelSum` onto `minHeap`.
   - If `minHeap.size() > k`, pop the smallest element from `minHeap`.
3. If `minHeap.size() < k`, return `-1`.
4. Return the top element of `minHeap`.

::tabs-start

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def kthLargestLevelSum(self, root: Optional[TreeNode], k: int) -> int:
        if not root:
            return -1

        min_heap = []
        q = deque([root])

        while q:
            level_sum = 0
            for _ in range(len(q)):
                node = q.popleft()
                level_sum += node.val
                if node.left:
                    q.append(node.left)
                if node.right:
                    q.append(node.right)

            heapq.heappush(min_heap, level_sum)
            if len(min_heap) > k:
                heapq.heappop(min_heap)

        return min_heap[0] if len(min_heap) == k else -1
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
    public long kthLargestLevelSum(TreeNode root, int k) {
        if (root == null) {
            return -1;
        }

        PriorityQueue<Long> minHeap = new PriorityQueue<>();
        Queue<TreeNode> q = new ArrayDeque<>();
        q.offer(root);

        while (!q.isEmpty()) {
            int size = q.size();
            long levelSum = 0;
            for (int i = 0; i < size; i++) {
                TreeNode node = q.poll();
                levelSum += node.val;
                if (node.left != null) {
                    q.offer(node.left);
                }
                if (node.right != null) {
                    q.offer(node.right);
                }
            }

            minHeap.offer(levelSum);
            if (minHeap.size() > k) {
                minHeap.poll();
            }
        }

        return minHeap.size() < k ? -1 : minHeap.peek();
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
    long long kthLargestLevelSum(TreeNode* root, int k) {
        if (!root) {
            return -1;
        }

        priority_queue<long long, vector<long long>, greater<long long>> minHeap;
        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            int size = q.size();
            long long levelSum = 0;
            for (int i = 0; i < size; i++) {
                TreeNode* node = q.front();
                q.pop();
                levelSum += node->val;
                if (node->left) {
                    q.push(node->left);
                }
                if (node->right) {
                    q.push(node->right);
                }
            }

            minHeap.push(levelSum);
            if ((int)minHeap.size() > k) {
                minHeap.pop();
            }
        }

        return (int)minHeap.size() < k ? -1 : minHeap.top();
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
     * @param {number} k
     * @return {number}
     */
    kthLargestLevelSum(root, k) {
        if (!root) {
            return -1;
        }

        const minHeap = new MinPriorityQueue();
        let level = [root];

        while (level.length > 0) {
            let levelSum = 0;
            const next = [];
            for (const node of level) {
                levelSum += node.val;
                if (node.left) {
                    next.push(node.left);
                }
                if (node.right) {
                    next.push(node.right);
                }
            }

            minHeap.enqueue(levelSum);
            if (minHeap.size() > k) {
                minHeap.dequeue();
            }
            level = next;
        }

        return minHeap.size() < k ? -1 : minHeap.front();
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
    public long KthLargestLevelSum(TreeNode root, int k) {
        if (root == null) {
            return -1;
        }

        PriorityQueue<long, long> minHeap = new PriorityQueue<long, long>();
        Queue<TreeNode> q = new Queue<TreeNode>();
        q.Enqueue(root);

        while (q.Count > 0) {
            int size = q.Count;
            long levelSum = 0;
            for (int i = 0; i < size; i++) {
                TreeNode node = q.Dequeue();
                levelSum += node.val;
                if (node.left != null) {
                    q.Enqueue(node.left);
                }
                if (node.right != null) {
                    q.Enqueue(node.right);
                }
            }

            minHeap.Enqueue(levelSum, levelSum);
            if (minHeap.Count > k) {
                minHeap.Dequeue();
            }
        }

        return minHeap.Count < k ? -1 : minHeap.Peek();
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
func kthLargestLevelSum(root *TreeNode, k int) int64 {
    if root == nil {
        return -1
    }

    minHeap := &Int64Heap{}
    heap.Init(minHeap)
    level := []*TreeNode{root}

    for len(level) > 0 {
        var levelSum int64
        next := []*TreeNode{}
        for _, node := range level {
            levelSum += int64(node.Val)
            if node.Left != nil {
                next = append(next, node.Left)
            }
            if node.Right != nil {
                next = append(next, node.Right)
            }
        }

        heap.Push(minHeap, levelSum)
        if minHeap.Len() > k {
            heap.Pop(minHeap)
        }
        level = next
    }

    if minHeap.Len() < k {
        return -1
    }
    return (*minHeap)[0]
}

type Int64Heap []int64

func (h Int64Heap) Len() int           { return len(h) }
func (h Int64Heap) Less(i, j int) bool { return h[i] < h[j] }
func (h Int64Heap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *Int64Heap) Push(x any)        { *h = append(*h, x.(int64)) }
func (h *Int64Heap) Pop() any {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[0 : n-1]
    return x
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
    fun kthLargestLevelSum(root: TreeNode?, k: Int): Long {
        if (root == null) {
            return -1L
        }

        val minHeap = PriorityQueue<Long>()
        var level = listOf(root)

        while (level.isNotEmpty()) {
            var levelSum = 0L
            val next = mutableListOf<TreeNode>()
            for (node in level) {
                levelSum += node.`val`.toLong()
                node.left?.let { next.add(it) }
                node.right?.let { next.add(it) }
            }

            minHeap.offer(levelSum)
            if (minHeap.size > k) {
                minHeap.poll()
            }
            level = next
        }

        return if (minHeap.size < k) -1L else minHeap.peek()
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
    func kthLargestLevelSum(_ root: TreeNode?, _ k: Int) -> Int64 {
        guard let root = root else {
            return -1
        }

        var minHeap = Heap<Int64>()
        var level = [root]

        while !level.isEmpty {
            var levelSum: Int64 = 0
            var next = [TreeNode]()
            for node in level {
                levelSum += Int64(node.val)
                if let left = node.left {
                    next.append(left)
                }
                if let right = node.right {
                    next.append(right)
                }
            }

            minHeap.insert(levelSum)
            if minHeap.count > k {
                _ = minHeap.popMin()
            }
            level = next
        }

        return minHeap.count < k ? -1 : minHeap.min!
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
use std::cmp::Reverse;
use std::collections::BinaryHeap;
use std::rc::Rc;

impl Solution {
    pub fn kth_largest_level_sum(root: Option<Rc<RefCell<TreeNode>>>, k: i32) -> i64 {
        let Some(root) = root else {
            return -1;
        };

        let k = k as usize;
        let mut min_heap = BinaryHeap::new();
        let mut level = vec![root];

        while !level.is_empty() {
            let mut level_sum: i64 = 0;
            let mut next = Vec::new();
            for node in level {
                let n = node.borrow();
                level_sum += n.val as i64;
                if let Some(left) = n.left.clone() {
                    next.push(left);
                }
                if let Some(right) = n.right.clone() {
                    next.push(right);
                }
            }

            min_heap.push(Reverse(level_sum));
            if min_heap.len() > k {
                min_heap.pop();
            }
            level = next;
        }

        if min_heap.len() < k {
            -1
        } else {
            min_heap.peek().unwrap().0
        }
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
     * @param {number} k
     * @return {number}
     */
    kthLargestLevelSum(root: TreeNode | null, k: number): number {
        if (!root) {
            return -1;
        }

        const minHeap = new MinPriorityQueue();
        let level: TreeNode[] = [root];

        while (level.length > 0) {
            let levelSum = 0;
            const next: TreeNode[] = [];
            for (const node of level) {
                levelSum += node.val;
                if (node.left) {
                    next.push(node.left);
                }
                if (node.right) {
                    next.push(node.right);
                }
            }

            minHeap.enqueue(levelSum);
            if (minHeap.size() > k) {
                minHeap.dequeue();
            }
            level = next;
        }

        return minHeap.size() < k ? -1 : minHeap.front();
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + h \log k)$
- Space complexity: $O(w + k)$

> Where $n$ is the number of nodes, $h$ is the height (number of levels) of the tree, $w$ is the maximum width of any level, and $k$ is the target rank.

---

## Common Pitfalls

### 32-Bit Integer Overflow

With up to $10^5$ nodes and values up to $10^6$, a single level sum can reach $10^{11}$, which overflows a 32-bit signed integer (`int`). Always accumulate `levelSum` in a 64-bit integer (`long`, `long long`, `int64`, `i64`, `Int64`) before pushing or storing it.

### Deduplicating Equal Level Sums

The problem states that equal level sums occupy separate positions in the ranking (for example, sums `[6, 6]` with `k = 2` should return `6`, not `-1`). Avoid placing sums into a set or deduplicating them before finding the $k$-th largest.

### Using a Max-Heap of Size `k` Instead of a Min-Heap

To keep the $k$ largest sums while discarding smaller ones, you need quick access to the *smallest* element among the current top $k$. Using a max-heap would accidentally evict the largest sums instead.
