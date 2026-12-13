## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search Trees (BST)** - Understanding how BST insertion places keys relative to their inorder predecessor and successor
- **Segment Trees** - Performing $O(\log n)$ point updates and range minimum/maximum queries
- **Doubly Linked Lists** - Removing elements in $O(1)$ time while maintaining adjacent neighbors
- **Monotonic Stack / Cartesian Trees** - Building a tree from value order and priority order in linear time

---

## 1. Segment Tree (Predecessor & Successor)

### Intuition

Directly simulating BST insertions takes $O(n^2)$ time when `order` is sorted, which times out for $n = 10^5$. Instead, observe where a newly inserted value `x` attaches in a BST: it must become a child of either its immediate **predecessor** `pred` (the largest already-inserted value smaller than `x`) or its immediate **successor** `succ` (the smallest already-inserted value larger than `x`). Between `pred` and `succ`, one is necessarily an ancestor of the other, so the deeper one has an empty child slot facing `x` and becomes `x`'s parent. Thus `depth[x] = max(depth[pred], depth[succ]) + 1`, and we can query `pred` and `succ` in $O(\log n)$ time using an iterative segment tree tracking the maximum and minimum inserted values in each range.

### Algorithm

1. Let `n = order.length`. Initialize `depth` of size `n + 2` to `0` (so sentinels `0` and `n + 1` have depth `0`).
2. Build two iterative segment trees over 0-based indices `0..n - 1` (representing values `1..n`):
   - `maxTree` initialized to `0` to query the largest inserted value in `[1, x - 1]`.
   - `minTree` initialized to `n + 1` to query the smallest inserted value in `[x + 1, n]`.
3. For each `x` in `order`:
   - Query `pred = queryMax(0, x - 1)` and `succ = queryMin(x, n)`.
   - Set `depth[x] = max(depth[pred], depth[succ]) + 1` and update `answer = max(answer, depth[x])`.
   - Update position `x - 1` to `x` in both `maxTree` and `minTree`.
4. Return `answer`.

::tabs-start

```python
class Solution:
    def maxDepthBST(self, order: List[int]) -> int:
        n = len(order)
        size = 1 << (n - 1).bit_length()
        inf = n + 1
        max_tree = [0] * (2 * size)
        min_tree = [inf] * (2 * size)
        depth = [0] * (n + 2)
        answer = 0

        for x in order:
            r = x - 1 + size
            pred = 0
            while r & (r - 1):
                if r & 1:
                    val = max_tree[r - 1]
                    if val:
                        pred = val
                        break
                r >>= 1

            l = x + size
            succ = inf
            while l & (l - 1):
                if l & 1:
                    val = min_tree[l]
                    if val < inf:
                        succ = val
                        break
                    l += 1
                l >>= 1

            dp = depth[pred]
            ds = depth[succ]
            d = (dp if dp > ds else ds) + 1
            depth[x] = d
            if d > answer:
                answer = d

            pos = x - 1 + size
            max_tree[pos] = x
            pos >>= 1
            while pos and max_tree[pos] < x:
                max_tree[pos] = x
                pos >>= 1

            pos = x - 1 + size
            min_tree[pos] = x
            pos >>= 1
            while pos and min_tree[pos] > x:
                min_tree[pos] = x
                pos >>= 1

        return answer
```

```java
class Solution {
    public int maxDepthBST(int[] order) {
        int n = order.length;
        int[] maxTree = new int[2 * n];
        int[] minTree = new int[2 * n];
        Arrays.fill(minTree, n + 1);
        int[] depth = new int[n + 2];
        int answer = 0;

        for (int x : order) {
            int pred = queryMax(maxTree, n, 0, x - 1);
            int succ = queryMin(minTree, n, x, n);
            depth[x] = Math.max(depth[pred], depth[succ]) + 1;
            answer = Math.max(answer, depth[x]);
            update(maxTree, minTree, n, x - 1, x);
        }

        return answer;
    }

    private int queryMax(int[] maxTree, int n, int l, int r) {
        l += n;
        r += n;
        int res = 0;
        while (l < r) {
            if ((l & 1) == 1) {
                res = Math.max(res, maxTree[l++]);
            }
            if ((r & 1) == 1) {
                res = Math.max(res, maxTree[--r]);
            }
            l >>= 1;
            r >>= 1;
        }
        return res;
    }

    private int queryMin(int[] minTree, int n, int l, int r) {
        l += n;
        r += n;
        int res = n + 1;
        while (l < r) {
            if ((l & 1) == 1) {
                res = Math.min(res, minTree[l++]);
            }
            if ((r & 1) == 1) {
                res = Math.min(res, minTree[--r]);
            }
            l >>= 1;
            r >>= 1;
        }
        return res;
    }

    private void update(int[] maxTree, int[] minTree, int n, int idx, int val) {
        int pos = idx + n;
        maxTree[pos] = val;
        minTree[pos] = val;
        for (pos >>= 1; pos > 0; pos >>= 1) {
            maxTree[pos] = Math.max(maxTree[pos << 1], maxTree[(pos << 1) | 1]);
            minTree[pos] = Math.min(minTree[pos << 1], minTree[(pos << 1) | 1]);
        }
    }
}
```

```cpp
class Solution {
public:
    int maxDepthBST(vector<int>& order) {
        int n = order.size();
        vector<int> maxTree(2 * n, 0);
        vector<int> minTree(2 * n, n + 1);
        vector<int> depth(n + 2, 0);
        int answer = 0;

        auto queryMax = [&](int l, int r) {
            l += n;
            r += n;
            int res = 0;
            while (l < r) {
                if (l & 1) res = max(res, maxTree[l++]);
                if (r & 1) res = max(res, maxTree[--r]);
                l >>= 1;
                r >>= 1;
            }
            return res;
        };

        auto queryMin = [&](int l, int r) {
            l += n;
            r += n;
            int res = n + 1;
            while (l < r) {
                if (l & 1) res = min(res, minTree[l++]);
                if (r & 1) res = min(res, minTree[--r]);
                l >>= 1;
                r >>= 1;
            }
            return res;
        };

        auto update = [&](int idx, int val) {
            int pos = idx + n;
            maxTree[pos] = val;
            minTree[pos] = val;
            for (pos >>= 1; pos > 0; pos >>= 1) {
                maxTree[pos] = max(maxTree[pos << 1], maxTree[(pos << 1) | 1]);
                minTree[pos] = min(minTree[pos << 1], minTree[(pos << 1) | 1]);
            }
        };

        for (int x : order) {
            int pred = queryMax(0, x - 1);
            int succ = queryMin(x, n);
            depth[x] = max(depth[pred], depth[succ]) + 1;
            answer = max(answer, depth[x]);
            update(x - 1, x);
        }

        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} order
     * @return {number}
     */
    maxDepthBST(order) {
        const n = order.length;
        const maxTree = new Int32Array(2 * n);
        const minTree = new Int32Array(2 * n).fill(n + 1);
        const depth = new Int32Array(n + 2);
        let answer = 0;

        const queryMax = (l, r) => {
            l += n;
            r += n;
            let res = 0;
            while (l < r) {
                if (l & 1) res = Math.max(res, maxTree[l++]);
                if (r & 1) res = Math.max(res, maxTree[--r]);
                l >>= 1;
                r >>= 1;
            }
            return res;
        };

        const queryMin = (l, r) => {
            l += n;
            r += n;
            let res = n + 1;
            while (l < r) {
                if (l & 1) res = Math.min(res, minTree[l++]);
                if (r & 1) res = Math.min(res, minTree[--r]);
                l >>= 1;
                r >>= 1;
            }
            return res;
        };

        const update = (idx, val) => {
            let pos = idx + n;
            maxTree[pos] = val;
            minTree[pos] = val;
            for (pos >>= 1; pos > 0; pos >>= 1) {
                maxTree[pos] = Math.max(maxTree[pos << 1], maxTree[(pos << 1) | 1]);
                minTree[pos] = Math.min(minTree[pos << 1], minTree[(pos << 1) | 1]);
            }
        };

        for (const x of order) {
            const pred = queryMax(0, x - 1);
            const succ = queryMin(x, n);
            depth[x] = Math.max(depth[pred], depth[succ]) + 1;
            if (depth[x] > answer) answer = depth[x];
            update(x - 1, x);
        }

        return answer;
    }
}
```

```csharp
public class Solution {
    public int MaxDepthBST(int[] order) {
        int n = order.Length;
        int[] maxTree = new int[2 * n];
        int[] minTree = new int[2 * n];
        for (int i = 0; i < 2 * n; i++) {
            minTree[i] = n + 1;
        }
        int[] depth = new int[n + 2];
        int answer = 0;

        foreach (int x in order) {
            int pred = QueryMax(maxTree, n, 0, x - 1);
            int succ = QueryMin(minTree, n, x, n);
            depth[x] = Math.Max(depth[pred], depth[succ]) + 1;
            answer = Math.Max(answer, depth[x]);
            Update(maxTree, minTree, n, x - 1, x);
        }

        return answer;
    }

    private int QueryMax(int[] maxTree, int n, int l, int r) {
        l += n;
        r += n;
        int res = 0;
        while (l < r) {
            if ((l & 1) == 1) {
                res = Math.Max(res, maxTree[l++]);
            }
            if ((r & 1) == 1) {
                res = Math.Max(res, maxTree[--r]);
            }
            l >>= 1;
            r >>= 1;
        }
        return res;
    }

    private int QueryMin(int[] minTree, int n, int l, int r) {
        l += n;
        r += n;
        int res = n + 1;
        while (l < r) {
            if ((l & 1) == 1) {
                res = Math.Min(res, minTree[l++]);
            }
            if ((r & 1) == 1) {
                res = Math.Min(res, minTree[--r]);
            }
            l >>= 1;
            r >>= 1;
        }
        return res;
    }

    private void Update(int[] maxTree, int[] minTree, int n, int idx, int val) {
        int pos = idx + n;
        maxTree[pos] = val;
        minTree[pos] = val;
        for (pos >>= 1; pos > 0; pos >>= 1) {
            maxTree[pos] = Math.Max(maxTree[pos << 1], maxTree[(pos << 1) | 1]);
            minTree[pos] = Math.Min(minTree[pos << 1], minTree[(pos << 1) | 1]);
        }
    }
}
```

```go
func maxDepthBST(order []int) int {
    n := len(order)
    maxTree := make([]int, 2*n)
    minTree := make([]int, 2*n)
    for i := range minTree {
        minTree[i] = n + 1
    }
    depth := make([]int, n+2)
    answer := 0

    queryMax := func(l, r int) int {
        l += n
        r += n
        res := 0
        for l < r {
            if l&1 == 1 {
                if maxTree[l] > res {
                    res = maxTree[l]
                }
                l++
            }
            if r&1 == 1 {
                r--
                if maxTree[r] > res {
                    res = maxTree[r]
                }
            }
            l >>= 1
            r >>= 1
        }
        return res
    }

    queryMin := func(l, r int) int {
        l += n
        r += n
        res := n + 1
        for l < r {
            if l&1 == 1 {
                if minTree[l] < res {
                    res = minTree[l]
                }
                l++
            }
            if r&1 == 1 {
                r--
                if minTree[r] < res {
                    res = minTree[r]
                }
            }
            l >>= 1
            r >>= 1
        }
        return res
    }

    update := func(idx, val int) {
        pos := idx + n
        maxTree[pos] = val
        minTree[pos] = val
        for pos >>= 1; pos > 0; pos >>= 1 {
            left, right := pos<<1, (pos<<1)|1
            if maxTree[left] > maxTree[right] {
                maxTree[pos] = maxTree[left]
            } else {
                maxTree[pos] = maxTree[right]
            }
            if minTree[left] < minTree[right] {
                minTree[pos] = minTree[left]
            } else {
                minTree[pos] = minTree[right]
            }
        }
    }

    for _, x := range order {
        pred := queryMax(0, x-1)
        succ := queryMin(x, n)
        d := depth[pred]
        if depth[succ] > d {
            d = depth[succ]
        }
        depth[x] = d + 1
        if depth[x] > answer {
            answer = depth[x]
        }
        update(x-1, x)
    }

    return answer
}
```

```kotlin
class Solution {
    fun maxDepthBST(order: IntArray): Int {
        val n = order.size
        val maxTree = IntArray(2 * n)
        val minTree = IntArray(2 * n) { n + 1 }
        val depth = IntArray(n + 2)
        var answer = 0

        fun queryMax(left: Int, right: Int): Int {
            var l = left + n
            var r = right + n
            var res = 0
            while (l < r) {
                if ((l and 1) == 1) res = maxOf(res, maxTree[l++])
                if ((r and 1) == 1) res = maxOf(res, maxTree[--r])
                l = l shr 1
                r = r shr 1
            }
            return res
        }

        fun queryMin(left: Int, right: Int): Int {
            var l = left + n
            var r = right + n
            var res = n + 1
            while (l < r) {
                if ((l and 1) == 1) res = minOf(res, minTree[l++])
                if ((r and 1) == 1) res = minOf(res, minTree[--r])
                l = l shr 1
                r = r shr 1
            }
            return res
        }

        fun update(idx: Int, value: Int) {
            var pos = idx + n
            maxTree[pos] = value
            minTree[pos] = value
            pos = pos shr 1
            while (pos > 0) {
                maxTree[pos] = maxOf(maxTree[pos shl 1], maxTree[(pos shl 1) or 1])
                minTree[pos] = minOf(minTree[pos shl 1], minTree[(pos shl 1) or 1])
                pos = pos shr 1
            }
        }

        for (x in order) {
            val pred = queryMax(0, x - 1)
            val succ = queryMin(x, n)
            depth[x] = maxOf(depth[pred], depth[succ]) + 1
            answer = maxOf(answer, depth[x])
            update(x - 1, x)
        }

        return answer
    }
}
```

```swift
class Solution {
    func maxDepthBST(_ order: [Int]) -> Int {
        let n = order.count
        var maxTree = [Int](repeating: 0, count: 2 * n)
        var minTree = [Int](repeating: n + 1, count: 2 * n)
        var depth = [Int](repeating: 0, count: n + 2)
        var answer = 0

        func queryMax(_ left: Int, _ right: Int) -> Int {
            var l = left + n
            var r = right + n
            var res = 0
            while l < r {
                if (l & 1) == 1 {
                    res = max(res, maxTree[l])
                    l += 1
                }
                if (r & 1) == 1 {
                    r -= 1
                    res = max(res, maxTree[r])
                }
                l >>= 1
                r >>= 1
            }
            return res
        }

        func queryMin(_ left: Int, _ right: Int) -> Int {
            var l = left + n
            var r = right + n
            var res = n + 1
            while l < r {
                if (l & 1) == 1 {
                    res = min(res, minTree[l])
                    l += 1
                }
                if (r & 1) == 1 {
                    r -= 1
                    res = min(res, minTree[r])
                }
                l >>= 1
                r >>= 1
            }
            return res
        }

        func update(_ idx: Int, _ val: Int) {
            var pos = idx + n
            maxTree[pos] = val
            minTree[pos] = val
            pos >>= 1
            while pos > 0 {
                maxTree[pos] = max(maxTree[pos << 1], maxTree[(pos << 1) | 1])
                minTree[pos] = min(minTree[pos << 1], minTree[(pos << 1) | 1])
                pos >>= 1
            }
        }

        for x in order {
            let pred = queryMax(0, x - 1)
            let succ = queryMin(x, n)
            depth[x] = max(depth[pred], depth[succ]) + 1
            answer = max(answer, depth[x])
            update(x - 1, x)
        }

        return answer
    }
}
```

```rust
impl Solution {
    pub fn max_depth_bst(order: Vec<i32>) -> i32 {
        let n = order.len();
        let mut max_tree = vec![0usize; 2 * n];
        let mut min_tree = vec![n + 1; 2 * n];
        let mut depth = vec![0i32; n + 2];
        let mut answer = 0;

        for &val in &order {
            let x = val as usize;

            let (mut l, mut r, mut pred) = (n, x - 1 + n, 0usize);
            while l < r {
                if l & 1 == 1 {
                    pred = pred.max(max_tree[l]);
                    l += 1;
                }
                if r & 1 == 1 {
                    r -= 1;
                    pred = pred.max(max_tree[r]);
                }
                l >>= 1;
                r >>= 1;
            }

            let (mut l, mut r, mut succ) = (x + n, n + n, n + 1);
            while l < r {
                if l & 1 == 1 {
                    succ = succ.min(min_tree[l]);
                    l += 1;
                }
                if r & 1 == 1 {
                    r -= 1;
                    succ = succ.min(min_tree[r]);
                }
                l >>= 1;
                r >>= 1;
            }

            depth[x] = depth[pred].max(depth[succ]) + 1;
            answer = answer.max(depth[x]);

            let mut pos = x - 1 + n;
            max_tree[pos] = x;
            min_tree[pos] = x;
            pos >>= 1;
            while pos > 0 {
                max_tree[pos] = max_tree[pos << 1].max(max_tree[(pos << 1) | 1]);
                min_tree[pos] = min_tree[pos << 1].min(min_tree[(pos << 1) | 1]);
                pos >>= 1;
            }
        }

        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} order
     * @return {number}
     */
    maxDepthBST(order: number[]): number {
        const n = order.length;
        const maxTree = new Int32Array(2 * n);
        const minTree = new Int32Array(2 * n).fill(n + 1);
        const depth = new Int32Array(n + 2);
        let answer = 0;

        const queryMax = (l: number, r: number): number => {
            l += n;
            r += n;
            let res = 0;
            while (l < r) {
                if (l & 1) res = Math.max(res, maxTree[l++]);
                if (r & 1) res = Math.max(res, maxTree[--r]);
                l >>= 1;
                r >>= 1;
            }
            return res;
        };

        const queryMin = (l: number, r: number): number => {
            l += n;
            r += n;
            let res = n + 1;
            while (l < r) {
                if (l & 1) res = Math.min(res, minTree[l++]);
                if (r & 1) res = Math.min(res, minTree[--r]);
                l >>= 1;
                r >>= 1;
            }
            return res;
        };

        const update = (idx: number, val: number): void => {
            let pos = idx + n;
            maxTree[pos] = val;
            minTree[pos] = val;
            for (pos >>= 1; pos > 0; pos >>= 1) {
                maxTree[pos] = Math.max(maxTree[pos << 1], maxTree[(pos << 1) | 1]);
                minTree[pos] = Math.min(minTree[pos << 1], minTree[(pos << 1) | 1]);
            }
        };

        for (const x of order) {
            const pred = queryMax(0, x - 1);
            const succ = queryMin(x, n);
            depth[x] = Math.max(depth[pred], depth[succ]) + 1;
            if (depth[x] > answer) answer = depth[x];
            update(x - 1, x);
        }

        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `order`.

---

## 2. Reverse Traversal with Doubly Linked List

### Intuition

Instead of querying predecessor and successor in $O(\log n)$ time as we insert values forward, we can start with all values `1..n` linked in sorted order and process `order` in **reverse**. When we reach `v = order[i]` going backward, every value inserted after `v` has already been unlinked, so `prev[v]` and `next[v]` are `v`'s exact predecessor and successor at the time `v` was inserted. Whichever of those two neighbors has the larger insertion index (`rank`) was inserted later and is therefore deeper in the tree, making it `v`'s exact parent.

### Algorithm

1. Record `rank[v] = i` for each `v = order[i]`, setting sentinel values `rank[0] = -1` and `rank[n + 1] = -1`.
2. Initialize an array-based doubly linked list over `1..n` with `prev[v] = v - 1` and `next[v] = v + 1`, plus `parent` and `depth` arrays of size `n + 1` initialized to `0`.
3. Iterate `i` from `n - 1` down to `0`:
   - Let `v = order[i]`, `L = prev[v]`, and `R = next[v]`.
   - If `rank[L] > rank[R]`, set `parent[v] = L`; else if `rank[R] >= 0`, set `parent[v] = R`.
   - Remove `v` from the list: `next[L] = R` and `prev[R] = L`.
4. Iterate `v` forward through `order`, setting `depth[v] = depth[parent[v]] + 1` (parents always precede children) and tracking the maximum depth.
5. Return the maximum depth.

::tabs-start

```python
class Solution:
    def maxDepthBST(self, order: List[int]) -> int:
        n = len(order)
        rank = [-1] * (n + 2)
        for i, v in enumerate(order):
            rank[v] = i

        prev_node = [i - 1 for i in range(n + 2)]
        next_node = [i + 1 for i in range(n + 2)]
        parent = [0] * (n + 1)

        for i in range(n - 1, -1, -1):
            v = order[i]
            left = prev_node[v]
            right = next_node[v]
            if rank[left] > rank[right]:
                parent[v] = left
            elif rank[right] >= 0:
                parent[v] = right
            next_node[left] = right
            prev_node[right] = left

        depth = [0] * (n + 1)
        answer = 0
        for v in order:
            depth[v] = depth[parent[v]] + 1
            if depth[v] > answer:
                answer = depth[v]

        return answer
```

```java
class Solution {
    public int maxDepthBST(int[] order) {
        int n = order.length;
        int[] rank = new int[n + 2];
        rank[0] = -1;
        rank[n + 1] = -1;
        for (int i = 0; i < n; i++) {
            rank[order[i]] = i;
        }

        int[] prev = new int[n + 2];
        int[] next = new int[n + 2];
        for (int v = 1; v <= n; v++) {
            prev[v] = v - 1;
            next[v] = v + 1;
        }

        int[] parent = new int[n + 1];
        for (int i = n - 1; i >= 0; i--) {
            int v = order[i];
            int left = prev[v];
            int right = next[v];
            if (rank[left] > rank[right]) {
                parent[v] = left;
            } else if (rank[right] >= 0) {
                parent[v] = right;
            }
            next[left] = right;
            prev[right] = left;
        }

        int[] depth = new int[n + 1];
        int answer = 0;
        for (int v : order) {
            depth[v] = depth[parent[v]] + 1;
            answer = Math.max(answer, depth[v]);
        }

        return answer;
    }
}
```

```cpp
class Solution {
public:
    int maxDepthBST(vector<int>& order) {
        int n = order.size();
        vector<int> rank(n + 2, -1);
        for (int i = 0; i < n; i++) {
            rank[order[i]] = i;
        }

        vector<int> prevNode(n + 2), nextNode(n + 2);
        for (int v = 1; v <= n; v++) {
            prevNode[v] = v - 1;
            nextNode[v] = v + 1;
        }

        vector<int> parent(n + 1, 0);
        for (int i = n - 1; i >= 0; i--) {
            int v = order[i];
            int left = prevNode[v];
            int right = nextNode[v];
            if (rank[left] > rank[right]) {
                parent[v] = left;
            } else if (rank[right] >= 0) {
                parent[v] = right;
            }
            nextNode[left] = right;
            prevNode[right] = left;
        }

        vector<int> depth(n + 1, 0);
        int answer = 0;
        for (int v : order) {
            depth[v] = depth[parent[v]] + 1;
            answer = max(answer, depth[v]);
        }

        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} order
     * @return {number}
     */
    maxDepthBST(order) {
        const n = order.length;
        const rank = new Int32Array(n + 2).fill(-1);
        for (let i = 0; i < n; i++) {
            rank[order[i]] = i;
        }

        const prev = new Int32Array(n + 2);
        const next = new Int32Array(n + 2);
        for (let v = 1; v <= n; v++) {
            prev[v] = v - 1;
            next[v] = v + 1;
        }

        const parent = new Int32Array(n + 1);
        for (let i = n - 1; i >= 0; i--) {
            const v = order[i];
            const left = prev[v];
            const right = next[v];
            if (rank[left] > rank[right]) {
                parent[v] = left;
            } else if (rank[right] >= 0) {
                parent[v] = right;
            }
            next[left] = right;
            prev[right] = left;
        }

        const depth = new Int32Array(n + 1);
        let answer = 0;
        for (const v of order) {
            depth[v] = depth[parent[v]] + 1;
            if (depth[v] > answer) {
                answer = depth[v];
            }
        }

        return answer;
    }
}
```

```csharp
public class Solution {
    public int MaxDepthBST(int[] order) {
        int n = order.Length;
        int[] rank = new int[n + 2];
        rank[0] = -1;
        rank[n + 1] = -1;
        for (int i = 0; i < n; i++) {
            rank[order[i]] = i;
        }

        int[] prev = new int[n + 2];
        int[] next = new int[n + 2];
        for (int v = 1; v <= n; v++) {
            prev[v] = v - 1;
            next[v] = v + 1;
        }

        int[] parent = new int[n + 1];
        for (int i = n - 1; i >= 0; i--) {
            int v = order[i];
            int left = prev[v];
            int right = next[v];
            if (rank[left] > rank[right]) {
                parent[v] = left;
            } else if (rank[right] >= 0) {
                parent[v] = right;
            }
            next[left] = right;
            prev[right] = left;
        }

        int[] depth = new int[n + 1];
        int answer = 0;
        foreach (int v in order) {
            depth[v] = depth[parent[v]] + 1;
            answer = Math.Max(answer, depth[v]);
        }

        return answer;
    }
}
```

```go
func maxDepthBST(order []int) int {
    n := len(order)
    rank := make([]int, n+2)
    rank[0] = -1
    rank[n+1] = -1
    for i, v := range order {
        rank[v] = i
    }

    prev := make([]int, n+2)
    next := make([]int, n+2)
    for v := 1; v <= n; v++ {
        prev[v] = v - 1
        next[v] = v + 1
    }

    parent := make([]int, n+1)
    for i := n - 1; i >= 0; i-- {
        v := order[i]
        left := prev[v]
        right := next[v]
        if rank[left] > rank[right] {
            parent[v] = left
        } else if rank[right] >= 0 {
            parent[v] = right
        }
        next[left] = right
        prev[right] = left
    }

    depth := make([]int, n+1)
    answer := 0
    for _, v := range order {
        depth[v] = depth[parent[v]] + 1
        if depth[v] > answer {
            answer = depth[v]
        }
    }

    return answer
}
```

```kotlin
class Solution {
    fun maxDepthBST(order: IntArray): Int {
        val n = order.size
        val rank = IntArray(n + 2) { -1 }
        for (i in order.indices) {
            rank[order[i]] = i
        }

        val prev = IntArray(n + 2) { it - 1 }
        val next = IntArray(n + 2) { it + 1 }
        val parent = IntArray(n + 1)

        for (i in n - 1 downTo 0) {
            val v = order[i]
            val left = prev[v]
            val right = next[v]
            if (rank[left] > rank[right]) {
                parent[v] = left
            } else if (rank[right] >= 0) {
                parent[v] = right
            }
            next[left] = right
            prev[right] = left
        }

        val depth = IntArray(n + 1)
        var answer = 0
        for (v in order) {
            depth[v] = depth[parent[v]] + 1
            answer = maxOf(answer, depth[v])
        }

        return answer
    }
}
```

```swift
class Solution {
    func maxDepthBST(_ order: [Int]) -> Int {
        let n = order.count
        var rank = [Int](repeating: -1, count: n + 2)
        for (i, v) in order.enumerated() {
            rank[v] = i
        }

        var prev = [Int](repeating: 0, count: n + 2)
        var next = [Int](repeating: 0, count: n + 2)
        for v in 1...n {
            prev[v] = v - 1
            next[v] = v + 1
        }

        var parent = [Int](repeating: 0, count: n + 1)
        for i in stride(from: n - 1, through: 0, by: -1) {
            let v = order[i]
            let left = prev[v]
            let right = next[v]
            if rank[left] > rank[right] {
                parent[v] = left
            } else if rank[right] >= 0 {
                parent[v] = right
            }
            next[left] = right
            prev[right] = left
        }

        var depth = [Int](repeating: 0, count: n + 1)
        var answer = 0
        for v in order {
            depth[v] = depth[parent[v]] + 1
            answer = max(answer, depth[v])
        }

        return answer
    }
}
```

```rust
impl Solution {
    pub fn max_depth_bst(order: Vec<i32>) -> i32 {
        let n = order.len();
        let mut rank = vec![-1i32; n + 2];
        for (i, &v) in order.iter().enumerate() {
            rank[v as usize] = i as i32;
        }

        let mut prev = vec![0usize; n + 2];
        let mut next = vec![0usize; n + 2];
        for v in 1..=n {
            prev[v] = v - 1;
            next[v] = v + 1;
        }

        let mut parent = vec![0usize; n + 1];
        for &val in order.iter().rev() {
            let v = val as usize;
            let left = prev[v];
            let right = next[v];
            if rank[left] > rank[right] {
                parent[v] = left;
            } else if rank[right] >= 0 {
                parent[v] = right;
            }
            next[left] = right;
            prev[right] = left;
        }

        let mut depth = vec![0i32; n + 1];
        let mut answer = 0;
        for &val in &order {
            let v = val as usize;
            depth[v] = depth[parent[v]] + 1;
            answer = answer.max(depth[v]);
        }

        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} order
     * @return {number}
     */
    maxDepthBST(order: number[]): number {
        const n = order.length;
        const rank = new Int32Array(n + 2).fill(-1);
        for (let i = 0; i < n; i++) {
            rank[order[i]] = i;
        }

        const prev = new Int32Array(n + 2);
        const next = new Int32Array(n + 2);
        for (let v = 1; v <= n; v++) {
            prev[v] = v - 1;
            next[v] = v + 1;
        }

        const parent = new Int32Array(n + 1);
        for (let i = n - 1; i >= 0; i--) {
            const v = order[i];
            const left = prev[v];
            const right = next[v];
            if (rank[left] > rank[right]) {
                parent[v] = left;
            } else if (rank[right] >= 0) {
                parent[v] = right;
            }
            next[left] = right;
            prev[right] = left;
        }

        const depth = new Int32Array(n + 1);
        let answer = 0;
        for (const v of order) {
            depth[v] = depth[parent[v]] + 1;
            if (depth[v] > answer) {
                answer = depth[v];
            }
        }

        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `order`.

---

## 3. Monotonic Stack (Cartesian Tree)

### Intuition

A BST constructed by inserting a permutation of `1..n` satisfies two simultaneous invariants: its inorder sequence is `1, 2, ..., n` (BST property), and every parent has a smaller insertion index `rank` than both of its children (min-heap property). That uniquely defines the **min-Cartesian tree** over the array `rank[1..n]`, which can be constructed in linear time with a single monotonic stack sweep over values `1..n`.

### Algorithm

1. Compute `rank[v] = i` for each `v = order[i]`, and initialize `parent` and `depth` arrays of size `n + 1` to `0`.
2. Maintain an empty stack of values with strictly increasing `rank`.
3. For each value `v` from `1` to `n`:
   - Set `last = 0`.
   - While the stack is non-empty and `rank[stack.top] > rank[v]`, pop into `last`.
   - If the stack is still non-empty, set `parent[v] = stack.top` (`v` becomes the right child of the current stack top).
   - If `last != 0`, set `parent[last] = v` (`last` becomes the left child of `v`).
   - Push `v` onto the stack.
4. Iterate `v` in `order`: set `depth[v] = depth[parent[v]] + 1` and update `answer = max(answer, depth[v])`.
5. Return `answer`.

::tabs-start

```python
class Solution:
    def maxDepthBST(self, order: List[int]) -> int:
        n = len(order)
        rank = [0] * (n + 1)
        for i, v in enumerate(order):
            rank[v] = i

        parent = [0] * (n + 1)
        stack = []
        for v in range(1, n + 1):
            last = 0
            while stack and rank[stack[-1]] > rank[v]:
                last = stack.pop()
            if stack:
                parent[v] = stack[-1]
            if last:
                parent[last] = v
            stack.append(v)

        depth = [0] * (n + 1)
        answer = 0
        for v in order:
            depth[v] = depth[parent[v]] + 1
            if depth[v] > answer:
                answer = depth[v]

        return answer
```

```java
class Solution {
    public int maxDepthBST(int[] order) {
        int n = order.length;
        int[] rank = new int[n + 1];
        for (int i = 0; i < n; i++) {
            rank[order[i]] = i;
        }

        int[] parent = new int[n + 1];
        int[] stack = new int[n];
        int size = 0;
        for (int v = 1; v <= n; v++) {
            int last = 0;
            while (size > 0 && rank[stack[size - 1]] > rank[v]) {
                last = stack[--size];
            }
            if (size > 0) {
                parent[v] = stack[size - 1];
            }
            if (last != 0) {
                parent[last] = v;
            }
            stack[size++] = v;
        }

        int[] depth = new int[n + 1];
        int answer = 0;
        for (int v : order) {
            depth[v] = depth[parent[v]] + 1;
            answer = Math.max(answer, depth[v]);
        }

        return answer;
    }
}
```

```cpp
class Solution {
public:
    int maxDepthBST(vector<int>& order) {
        int n = order.size();
        vector<int> rank(n + 1), parent(n + 1, 0), depth(n + 1, 0), stack;
        for (int i = 0; i < n; i++) {
            rank[order[i]] = i;
        }

        for (int v = 1; v <= n; v++) {
            int last = 0;
            while (!stack.empty() && rank[stack.back()] > rank[v]) {
                last = stack.back();
                stack.pop_back();
            }
            if (!stack.empty()) {
                parent[v] = stack.back();
            }
            if (last != 0) {
                parent[last] = v;
            }
            stack.push_back(v);
        }

        int answer = 0;
        for (int v : order) {
            depth[v] = depth[parent[v]] + 1;
            answer = max(answer, depth[v]);
        }

        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} order
     * @return {number}
     */
    maxDepthBST(order) {
        const n = order.length;
        const rank = new Int32Array(n + 1);
        for (let i = 0; i < n; i++) {
            rank[order[i]] = i;
        }

        const parent = new Int32Array(n + 1);
        const stack = [];
        for (let v = 1; v <= n; v++) {
            let last = 0;
            while (stack.length > 0 && rank[stack[stack.length - 1]] > rank[v]) {
                last = stack.pop();
            }
            if (stack.length > 0) {
                parent[v] = stack[stack.length - 1];
            }
            if (last !== 0) {
                parent[last] = v;
            }
            stack.push(v);
        }

        const depth = new Int32Array(n + 1);
        let answer = 0;
        for (const v of order) {
            depth[v] = depth[parent[v]] + 1;
            if (depth[v] > answer) {
                answer = depth[v];
            }
        }

        return answer;
    }
}
```

```csharp
public class Solution {
    public int MaxDepthBST(int[] order) {
        int n = order.Length;
        int[] rank = new int[n + 1];
        for (int i = 0; i < n; i++) {
            rank[order[i]] = i;
        }

        int[] parent = new int[n + 1];
        int[] stack = new int[n];
        int size = 0;
        for (int v = 1; v <= n; v++) {
            int last = 0;
            while (size > 0 && rank[stack[size - 1]] > rank[v]) {
                last = stack[--size];
            }
            if (size > 0) {
                parent[v] = stack[size - 1];
            }
            if (last != 0) {
                parent[last] = v;
            }
            stack[size++] = v;
        }

        int[] depth = new int[n + 1];
        int answer = 0;
        foreach (int v in order) {
            depth[v] = depth[parent[v]] + 1;
            answer = Math.Max(answer, depth[v]);
        }

        return answer;
    }
}
```

```go
func maxDepthBST(order []int) int {
    n := len(order)
    rank := make([]int, n+1)
    for i, v := range order {
        rank[v] = i
    }

    parent := make([]int, n+1)
    stack := make([]int, 0, n)
    for v := 1; v <= n; v++ {
        last := 0
        for len(stack) > 0 && rank[stack[len(stack)-1]] > rank[v] {
            last = stack[len(stack)-1]
            stack = stack[:len(stack)-1]
        }
        if len(stack) > 0 {
            parent[v] = stack[len(stack)-1]
        }
        if last != 0 {
            parent[last] = v
        }
        stack = append(stack, v)
    }

    depth := make([]int, n+1)
    answer := 0
    for _, v := range order {
        depth[v] = depth[parent[v]] + 1
        if depth[v] > answer {
            answer = depth[v]
        }
    }

    return answer
}
```

```kotlin
class Solution {
    fun maxDepthBST(order: IntArray): Int {
        val n = order.size
        val rank = IntArray(n + 1)
        for (i in order.indices) {
            rank[order[i]] = i
        }

        val parent = IntArray(n + 1)
        val stack = IntArray(n)
        var size = 0
        for (v in 1..n) {
            var last = 0
            while (size > 0 && rank[stack[size - 1]] > rank[v]) {
                last = stack[--size]
            }
            if (size > 0) {
                parent[v] = stack[size - 1]
            }
            if (last != 0) {
                parent[last] = v
            }
            stack[size++] = v
        }

        val depth = IntArray(n + 1)
        var answer = 0
        for (v in order) {
            depth[v] = depth[parent[v]] + 1
            answer = maxOf(answer, depth[v])
        }

        return answer
    }
}
```

```swift
class Solution {
    func maxDepthBST(_ order: [Int]) -> Int {
        let n = order.count
        var rank = [Int](repeating: 0, count: n + 1)
        for (i, v) in order.enumerated() {
            rank[v] = i
        }

        var parent = [Int](repeating: 0, count: n + 1)
        var stack: [Int] = []
        stack.reserveCapacity(n)
        for v in 1...n {
            var last = 0
            while let top = stack.last, rank[top] > rank[v] {
                last = stack.removeLast()
            }
            if let top = stack.last {
                parent[v] = top
            }
            if last != 0 {
                parent[last] = v
            }
            stack.append(v)
        }

        var depth = [Int](repeating: 0, count: n + 1)
        var answer = 0
        for v in order {
            depth[v] = depth[parent[v]] + 1
            answer = max(answer, depth[v])
        }

        return answer
    }
}
```

```rust
impl Solution {
    pub fn max_depth_bst(order: Vec<i32>) -> i32 {
        let n = order.len();
        let mut rank = vec![0usize; n + 1];
        for (i, &v) in order.iter().enumerate() {
            rank[v as usize] = i;
        }

        let mut parent = vec![0usize; n + 1];
        let mut stack: Vec<usize> = Vec::with_capacity(n);
        for v in 1..=n {
            let mut last = 0;
            while let Some(&top) = stack.last() {
                if rank[top] > rank[v] {
                    last = stack.pop().unwrap();
                } else {
                    break;
                }
            }
            if let Some(&top) = stack.last() {
                parent[v] = top;
            }
            if last != 0 {
                parent[last] = v;
            }
            stack.push(v);
        }

        let mut depth = vec![0i32; n + 1];
        let mut answer = 0;
        for &val in &order {
            let v = val as usize;
            depth[v] = depth[parent[v]] + 1;
            answer = answer.max(depth[v]);
        }

        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} order
     * @return {number}
     */
    maxDepthBST(order: number[]): number {
        const n = order.length;
        const rank = new Int32Array(n + 1);
        for (let i = 0; i < n; i++) {
            rank[order[i]] = i;
        }

        const parent = new Int32Array(n + 1);
        const stack: number[] = [];
        for (let v = 1; v <= n; v++) {
            let last = 0;
            while (stack.length > 0 && rank[stack[stack.length - 1]] > rank[v]) {
                last = stack.pop()!;
            }
            if (stack.length > 0) {
                parent[v] = stack[stack.length - 1];
            }
            if (last !== 0) {
                parent[last] = v;
            }
            stack.push(v);
        }

        const depth = new Int32Array(n + 1);
        let answer = 0;
        for (const v of order) {
            depth[v] = depth[parent[v]] + 1;
            if (depth[v] > answer) {
                answer = depth[v];
            }
        }

        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `order`.

---

## Common Pitfalls

### Simulating BST Insertion Directly

Building a linked BST node-by-node takes $O(n^2)$ time on sorted or reverse-sorted permutations like `[1, 2, ..., n]`, which exceeds the time limit when $n = 10^5$. You must determine each node's depth or parent without walking down the tree from the root.

### Computing Depths in Value Order Instead of Insertion Order

In Approaches 2 and 3, `depth[v] = depth[parent[v]] + 1` relies on `parent[v]` already having its depth computed. Iterating `v` from `1` to `n` breaks this dependency because a parent's value can be larger than its child's value; always compute depths in the original `order` sequence so every parent is processed before its children.

### Off-by-One Depth Definition

The problem defines depth as the number of **nodes** (not edges) on the longest root-to-leaf path, so a single-node tree `[1]` has depth `1`, not `0`. Make sure the sentinel depth for `parent = 0` is `0` so the root gets `depth[root] = 1`.
