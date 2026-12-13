## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Tree Representation with Parent Arrays** - Converting a `parent` array into children lists or tracking child counts per node
- **Postorder Traversal** - Computing subtree aggregates (sum and node count) bottom-up after processing all children
- **Topological Sort (Kahn's Algorithm)** - Processing tree nodes from leaves to root using in-degrees and a queue

---

## 1. Iterative Postorder DFS

### Intuition

To decide whether a subtree should be deleted, we need both the total sum of values in that subtree and the number of surviving nodes inside it. A bottom-up postorder traversal ensures every child's subtree is evaluated before its parent. If a node's subtree sum equals `0`, we set its surviving node count to `0`; since its sum is already `0`, propagating `(0, 0)` upward naturally excludes the deleted subtree from its parent.

Because the tree can have depth up to $10^4$, an iterative traversal avoids recursion stack limits while keeping the logic simple: collect nodes in top-down order from root `0`, then process them in reverse so every child is handled before its parent.

### Algorithm

1. Build an adjacency list `children` where `children[parent[i]]` stores `i` for every `i` from `1` to `nodes - 1`.
2. Perform a stack-based traversal starting from root `0` to record nodes in `order` (every parent appears before its children).
3. Initialize `subSum` as a copy of `value` and `subCount` as an array of `1`s of length `nodes`.
4. Iterate through `order` in reverse:
   - For each child `c` of `u`, add `subSum[c]` to `subSum[u]` and `subCount[c]` to `subCount[u]`.
   - If `subSum[u] == 0`, set `subCount[u] = 0`.
5. Return `subCount[0]`.

::tabs-start

```python
class Solution:
    def deleteTreeNodes(self, nodes: int, parent: List[int], value: List[int]) -> int:
        children = [[] for _ in range(nodes)]
        for i in range(1, nodes):
            children[parent[i]].append(i)

        order = []
        stack = [0]
        while stack:
            u = stack.pop()
            order.append(u)
            for c in children[u]:
                stack.append(c)

        sub_sum = value[:]
        sub_count = [1] * nodes
        for u in reversed(order):
            for c in children[u]:
                sub_sum[u] += sub_sum[c]
                sub_count[u] += sub_count[c]
            if sub_sum[u] == 0:
                sub_count[u] = 0

        return sub_count[0]
```

```java
class Solution {
    public int deleteTreeNodes(int nodes, int[] parent, int[] value) {
        List<List<Integer>> children = new ArrayList<>(nodes);
        for (int i = 0; i < nodes; i++) {
            children.add(new ArrayList<>());
        }
        for (int i = 1; i < nodes; i++) {
            children.get(parent[i]).add(i);
        }

        int[] order = new int[nodes];
        int idx = 0;
        Deque<Integer> stack = new ArrayDeque<>();
        stack.push(0);
        while (!stack.isEmpty()) {
            int u = stack.pop();
            order[idx++] = u;
            for (int c : children.get(u)) {
                stack.push(c);
            }
        }

        int[] subSum = value.clone();
        int[] subCount = new int[nodes];
        Arrays.fill(subCount, 1);

        for (int i = idx - 1; i >= 0; i--) {
            int u = order[i];
            for (int c : children.get(u)) {
                subSum[u] += subSum[c];
                subCount[u] += subCount[c];
            }
            if (subSum[u] == 0) {
                subCount[u] = 0;
            }
        }

        return subCount[0];
    }
}
```

```cpp
class Solution {
public:
    int deleteTreeNodes(int nodes, vector<int>& parent, vector<int>& value) {
        vector<vector<int>> children(nodes);
        for (int i = 1; i < nodes; i++) {
            children[parent[i]].push_back(i);
        }

        vector<int> order;
        order.reserve(nodes);
        vector<int> stack = {0};
        while (!stack.empty()) {
            int u = stack.back();
            stack.pop_back();
            order.push_back(u);
            for (int c : children[u]) {
                stack.push_back(c);
            }
        }

        vector<int> subSum = value;
        vector<int> subCount(nodes, 1);

        for (int i = (int)order.size() - 1; i >= 0; i--) {
            int u = order[i];
            for (int c : children[u]) {
                subSum[u] += subSum[c];
                subCount[u] += subCount[c];
            }
            if (subSum[u] == 0) {
                subCount[u] = 0;
            }
        }

        return subCount[0];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} nodes
     * @param {number[]} parent
     * @param {number[]} value
     * @return {number}
     */
    deleteTreeNodes(nodes, parent, value) {
        const children = Array.from({ length: nodes }, () => []);
        for (let i = 1; i < nodes; i++) {
            children[parent[i]].push(i);
        }

        const order = [];
        const stack = [0];
        while (stack.length > 0) {
            const u = stack.pop();
            order.push(u);
            for (const c of children[u]) {
                stack.push(c);
            }
        }

        const subSum = value.slice();
        const subCount = new Array(nodes).fill(1);

        for (let i = order.length - 1; i >= 0; i--) {
            const u = order[i];
            for (const c of children[u]) {
                subSum[u] += subSum[c];
                subCount[u] += subCount[c];
            }
            if (subSum[u] === 0) {
                subCount[u] = 0;
            }
        }

        return subCount[0];
    }
}
```

```csharp
public class Solution {
    public int DeleteTreeNodes(int nodes, int[] parent, int[] value) {
        List<int>[] children = new List<int>[nodes];
        for (int i = 0; i < nodes; i++) {
            children[i] = new List<int>();
        }
        for (int i = 1; i < nodes; i++) {
            children[parent[i]].Add(i);
        }

        int[] order = new int[nodes];
        int idx = 0;
        Stack<int> stack = new Stack<int>();
        stack.Push(0);
        while (stack.Count > 0) {
            int u = stack.Pop();
            order[idx++] = u;
            foreach (int c in children[u]) {
                stack.Push(c);
            }
        }

        int[] subSum = (int[])value.Clone();
        int[] subCount = new int[nodes];
        Array.Fill(subCount, 1);

        for (int i = idx - 1; i >= 0; i--) {
            int u = order[i];
            foreach (int c in children[u]) {
                subSum[u] += subSum[c];
                subCount[u] += subCount[c];
            }
            if (subSum[u] == 0) {
                subCount[u] = 0;
            }
        }

        return subCount[0];
    }
}
```

```go
func deleteTreeNodes(nodes int, parent []int, value []int) int {
    children := make([][]int, nodes)
    for i := 1; i < nodes; i++ {
        children[parent[i]] = append(children[parent[i]], i)
    }

    order := make([]int, 0, nodes)
    stack := []int{0}
    for len(stack) > 0 {
        u := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        order = append(order, u)
        for _, c := range children[u] {
            stack = append(stack, c)
        }
    }

    subSum := append([]int(nil), value...)
    subCount := make([]int, nodes)
    for i := range subCount {
        subCount[i] = 1
    }

    for i := len(order) - 1; i >= 0; i-- {
        u := order[i]
        for _, c := range children[u] {
            subSum[u] += subSum[c]
            subCount[u] += subCount[c]
        }
        if subSum[u] == 0 {
            subCount[u] = 0
        }
    }

    return subCount[0]
}
```

```kotlin
class Solution {
    fun deleteTreeNodes(nodes: Int, parent: IntArray, value: IntArray): Int {
        val children = Array(nodes) { mutableListOf<Int>() }
        for (i in 1 until nodes) {
            children[parent[i]].add(i)
        }

        val order = IntArray(nodes)
        var idx = 0
        val stack = java.util.ArrayDeque<Int>()
        stack.push(0)
        while (stack.isNotEmpty()) {
            val u = stack.pop()
            order[idx++] = u
            for (c in children[u]) {
                stack.push(c)
            }
        }

        val subSum = value.copyOf()
        val subCount = IntArray(nodes) { 1 }

        for (i in idx - 1 downTo 0) {
            val u = order[i]
            for (c in children[u]) {
                subSum[u] += subSum[c]
                subCount[u] += subCount[c]
            }
            if (subSum[u] == 0) {
                subCount[u] = 0
            }
        }

        return subCount[0]
    }
}
```

```swift
class Solution {
    func deleteTreeNodes(_ nodes: Int, _ parent: [Int], _ value: [Int]) -> Int {
        var children = Array(repeating: [Int](), count: nodes)
        for i in 1..<nodes {
            children[parent[i]].append(i)
        }

        var order = [Int]()
        order.reserveCapacity(nodes)
        var stack = [0]
        while let u = stack.popLast() {
            order.append(u)
            for c in children[u] {
                stack.append(c)
            }
        }

        var subSum = value
        var subCount = Array(repeating: 1, count: nodes)

        for u in order.reversed() {
            for c in children[u] {
                subSum[u] += subSum[c]
                subCount[u] += subCount[c]
            }
            if subSum[u] == 0 {
                subCount[u] = 0
            }
        }

        return subCount[0]
    }
}
```

```rust
impl Solution {
    pub fn delete_tree_nodes(nodes: i32, parent: Vec<i32>, value: Vec<i32>) -> i32 {
        let n = nodes as usize;
        let mut children = vec![vec![]; n];
        for i in 1..n {
            children[parent[i] as usize].push(i);
        }

        let mut order = Vec::with_capacity(n);
        let mut stack = vec![0usize];
        while let Some(u) = stack.pop() {
            order.push(u);
            for &c in &children[u] {
                stack.push(c);
            }
        }

        let mut sub_sum = value;
        let mut sub_count = vec![1; n];

        for &u in order.iter().rev() {
            for &c in &children[u] {
                sub_sum[u] += sub_sum[c];
                sub_count[u] += sub_count[c];
            }
            if sub_sum[u] == 0 {
                sub_count[u] = 0;
            }
        }

        sub_count[0]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} nodes
     * @param {number[]} parent
     * @param {number[]} value
     * @return {number}
     */
    deleteTreeNodes(nodes: number, parent: number[], value: number[]): number {
        const children: number[][] = Array.from({ length: nodes }, () => []);
        for (let i = 1; i < nodes; i++) {
            children[parent[i]].push(i);
        }

        const order: number[] = [];
        const stack: number[] = [0];
        while (stack.length > 0) {
            const u = stack.pop()!;
            order.push(u);
            for (const c of children[u]) {
                stack.push(c);
            }
        }

        const subSum: number[] = value.slice();
        const subCount: number[] = new Array(nodes).fill(1);

        for (let i = order.length - 1; i >= 0; i--) {
            const u = order[i];
            for (const c of children[u]) {
                subSum[u] += subSum[c];
                subCount[u] += subCount[c];
            }
            if (subSum[u] === 0) {
                subCount[u] = 0;
            }
        }

        return subCount[0];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree.

---

## 2. Topological Sort (Kahn's Algorithm)

### Intuition

Instead of building a children adjacency list, we can work directly with the `parent` array from the leaves upward. Each node only needs to know how many unprocessed children it still has (`childCount`). Leaves start with `childCount[i] == 0` and can be evaluated immediately; once a node finishes, it folds its subtree sum and surviving node count into its parent and decrements the parent's pending child count.

When a parent's pending child count reaches `0`, all of its children have been folded in, so it is ready to be processed in the queue. This removes the need for a graph structure while remaining linear in time and space.

### Algorithm

1. Initialize `childCount` of size `nodes` with `0`s and increment `childCount[parent[i]]` for every `i` from `1` to `nodes - 1`.
2. Initialize `subSum` as a copy of `value` and `subCount` as an array of `1`s.
3. Enqueue all nodes `i` where `childCount[i] == 0` (the leaves).
4. While the queue is not empty:
   - Dequeue node `u`.
   - If `subSum[u] == 0`, set `subCount[u] = 0`.
   - Let `p = parent[u]`. If `p != -1`:
     - Add `subSum[u]` to `subSum[p]` and `subCount[u]` to `subCount[p]`.
     - Decrement `childCount[p]`; if it reaches `0`, enqueue `p`.
5. Return `subCount[0]`.

::tabs-start

```python
class Solution:
    def deleteTreeNodes(self, nodes: int, parent: List[int], value: List[int]) -> int:
        child_count = [0] * nodes
        for i in range(1, nodes):
            child_count[parent[i]] += 1

        sub_sum = value[:]
        sub_count = [1] * nodes
        queue = deque(i for i in range(nodes) if child_count[i] == 0)

        while queue:
            u = queue.popleft()
            if sub_sum[u] == 0:
                sub_count[u] = 0
            p = parent[u]
            if p != -1:
                sub_sum[p] += sub_sum[u]
                sub_count[p] += sub_count[u]
                child_count[p] -= 1
                if child_count[p] == 0:
                    queue.append(p)

        return sub_count[0]
```

```java
class Solution {
    public int deleteTreeNodes(int nodes, int[] parent, int[] value) {
        int[] childCount = new int[nodes];
        for (int i = 1; i < nodes; i++) {
            childCount[parent[i]]++;
        }

        int[] subSum = value.clone();
        int[] subCount = new int[nodes];
        Arrays.fill(subCount, 1);

        Deque<Integer> queue = new ArrayDeque<>();
        for (int i = 0; i < nodes; i++) {
            if (childCount[i] == 0) {
                queue.offer(i);
            }
        }

        while (!queue.isEmpty()) {
            int u = queue.poll();
            if (subSum[u] == 0) {
                subCount[u] = 0;
            }
            int p = parent[u];
            if (p != -1) {
                subSum[p] += subSum[u];
                subCount[p] += subCount[u];
                if (--childCount[p] == 0) {
                    queue.offer(p);
                }
            }
        }

        return subCount[0];
    }
}
```

```cpp
class Solution {
public:
    int deleteTreeNodes(int nodes, vector<int>& parent, vector<int>& value) {
        vector<int> childCount(nodes, 0);
        for (int i = 1; i < nodes; i++) {
            childCount[parent[i]]++;
        }

        vector<int> subSum = value;
        vector<int> subCount(nodes, 1);
        queue<int> q;
        for (int i = 0; i < nodes; i++) {
            if (childCount[i] == 0) {
                q.push(i);
            }
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (subSum[u] == 0) {
                subCount[u] = 0;
            }
            int p = parent[u];
            if (p != -1) {
                subSum[p] += subSum[u];
                subCount[p] += subCount[u];
                if (--childCount[p] == 0) {
                    q.push(p);
                }
            }
        }

        return subCount[0];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} nodes
     * @param {number[]} parent
     * @param {number[]} value
     * @return {number}
     */
    deleteTreeNodes(nodes, parent, value) {
        const childCount = new Array(nodes).fill(0);
        for (let i = 1; i < nodes; i++) {
            childCount[parent[i]]++;
        }

        const subSum = value.slice();
        const subCount = new Array(nodes).fill(1);
        const queue = [];
        for (let i = 0; i < nodes; i++) {
            if (childCount[i] === 0) {
                queue.push(i);
            }
        }

        for (let head = 0; head < queue.length; head++) {
            const u = queue[head];
            if (subSum[u] === 0) {
                subCount[u] = 0;
            }
            const p = parent[u];
            if (p !== -1) {
                subSum[p] += subSum[u];
                subCount[p] += subCount[u];
                childCount[p]--;
                if (childCount[p] === 0) {
                    queue.push(p);
                }
            }
        }

        return subCount[0];
    }
}
```

```csharp
public class Solution {
    public int DeleteTreeNodes(int nodes, int[] parent, int[] value) {
        int[] childCount = new int[nodes];
        for (int i = 1; i < nodes; i++) {
            childCount[parent[i]]++;
        }

        int[] subSum = (int[])value.Clone();
        int[] subCount = new int[nodes];
        Array.Fill(subCount, 1);

        Queue<int> queue = new Queue<int>();
        for (int i = 0; i < nodes; i++) {
            if (childCount[i] == 0) {
                queue.Enqueue(i);
            }
        }

        while (queue.Count > 0) {
            int u = queue.Dequeue();
            if (subSum[u] == 0) {
                subCount[u] = 0;
            }
            int p = parent[u];
            if (p != -1) {
                subSum[p] += subSum[u];
                subCount[p] += subCount[u];
                if (--childCount[p] == 0) {
                    queue.Enqueue(p);
                }
            }
        }

        return subCount[0];
    }
}
```

```go
func deleteTreeNodes(nodes int, parent []int, value []int) int {
    childCount := make([]int, nodes)
    for i := 1; i < nodes; i++ {
        childCount[parent[i]]++
    }

    subSum := append([]int(nil), value...)
    subCount := make([]int, nodes)
    queue := make([]int, 0, nodes)
    for i := 0; i < nodes; i++ {
        subCount[i] = 1
        if childCount[i] == 0 {
            queue = append(queue, i)
        }
    }

    for head := 0; head < len(queue); head++ {
        u := queue[head]
        if subSum[u] == 0 {
            subCount[u] = 0
        }
        p := parent[u]
        if p != -1 {
            subSum[p] += subSum[u]
            subCount[p] += subCount[u]
            childCount[p]--
            if childCount[p] == 0 {
                queue = append(queue, p)
            }
        }
    }

    return subCount[0]
}
```

```kotlin
class Solution {
    fun deleteTreeNodes(nodes: Int, parent: IntArray, value: IntArray): Int {
        val childCount = IntArray(nodes)
        for (i in 1 until nodes) {
            childCount[parent[i]]++
        }

        val subSum = value.copyOf()
        val subCount = IntArray(nodes) { 1 }
        val queue = java.util.ArrayDeque<Int>()
        for (i in 0 until nodes) {
            if (childCount[i] == 0) {
                queue.add(i)
            }
        }

        while (queue.isNotEmpty()) {
            val u = queue.remove()
            if (subSum[u] == 0) {
                subCount[u] = 0
            }
            val p = parent[u]
            if (p != -1) {
                subSum[p] += subSum[u]
                subCount[p] += subCount[u]
                if (--childCount[p] == 0) {
                    queue.add(p)
                }
            }
        }

        return subCount[0]
    }
}
```

```swift
class Solution {
    func deleteTreeNodes(_ nodes: Int, _ parent: [Int], _ value: [Int]) -> Int {
        var childCount = Array(repeating: 0, count: nodes)
        for i in 1..<nodes {
            childCount[parent[i]] += 1
        }

        var subSum = value
        var subCount = Array(repeating: 1, count: nodes)
        var queue = [Int]()
        queue.reserveCapacity(nodes)
        for i in 0..<nodes {
            if childCount[i] == 0 {
                queue.append(i)
            }
        }

        var head = 0
        while head < queue.count {
            let u = queue[head]
            head += 1
            if subSum[u] == 0 {
                subCount[u] = 0
            }
            let p = parent[u]
            if p != -1 {
                subSum[p] += subSum[u]
                subCount[p] += subCount[u]
                childCount[p] -= 1
                if childCount[p] == 0 {
                    queue.append(p)
                }
            }
        }

        return subCount[0]
    }
}
```

```rust
impl Solution {
    pub fn delete_tree_nodes(nodes: i32, parent: Vec<i32>, value: Vec<i32>) -> i32 {
        let n = nodes as usize;
        let mut child_count = vec![0; n];
        for i in 1..n {
            child_count[parent[i] as usize] += 1;
        }

        let mut sub_sum = value;
        let mut sub_count = vec![1; n];
        let mut queue: VecDeque<usize> = (0..n).filter(|&i| child_count[i] == 0).collect();

        while let Some(u) = queue.pop_front() {
            if sub_sum[u] == 0 {
                sub_count[u] = 0;
            }
            if parent[u] != -1 {
                let p = parent[u] as usize;
                sub_sum[p] += sub_sum[u];
                sub_count[p] += sub_count[u];
                child_count[p] -= 1;
                if child_count[p] == 0 {
                    queue.push_back(p);
                }
            }
        }

        sub_count[0]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} nodes
     * @param {number[]} parent
     * @param {number[]} value
     * @return {number}
     */
    deleteTreeNodes(nodes: number, parent: number[], value: number[]): number {
        const childCount: number[] = new Array(nodes).fill(0);
        for (let i = 1; i < nodes; i++) {
            childCount[parent[i]]++;
        }

        const subSum: number[] = value.slice();
        const subCount: number[] = new Array(nodes).fill(1);
        const queue: number[] = [];
        for (let i = 0; i < nodes; i++) {
            if (childCount[i] === 0) {
                queue.push(i);
            }
        }

        for (let head = 0; head < queue.length; head++) {
            const u = queue[head];
            if (subSum[u] === 0) {
                subCount[u] = 0;
            }
            const p = parent[u];
            if (p !== -1) {
                subSum[p] += subSum[u];
                subCount[p] += subCount[u];
                childCount[p]--;
                if (childCount[p] === 0) {
                    queue.push(p);
                }
            }
        }

        return subCount[0];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in the tree.

---

## Common Pitfalls

### Assuming `parent[i] < i`

Node labels are not guaranteed to be topologically ordered: a child can have a smaller index than its parent (for example, `parent[1] = 12`). Iterating backwards from `nodes - 1` down to `0` will process parents before their children and compute wrong subtree sums; always use a real tree traversal or Kahn's algorithm.

### Subtracting Deleted Subtree Counts Twice

If a zero-sum subtree sits inside another zero-sum subtree, counting deleted nodes globally can double-count the inner subtree. Tracking the number of surviving nodes bottom-up and resetting `subCount[u] = 0` whenever `subSum[u] == 0` avoids overlap completely.

### Ignoring Deep Skewed Trees

With up to $10^4$ nodes, a single chain of nodes has depth $10^4$, which exceeds Python's default recursion limit and can risk stack overflow in other languages. Using an iterative postorder traversal or Kahn's topological sort handles any tree shape safely.
