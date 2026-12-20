## Prerequisites

- **Rooted Trees** - Identify a node's parent, children, and descendants.
- **Dynamic Programming on Trees** - Combine completed paths from child subtrees.
- **Topological Order** - Process every child before its parent.

---

## 1. Combine Paths From the Leaves Up

### Intuition

Every path has a highest node in the rooted tree. From that node, the path may extend down into two different child subtrees. It may also end at the highest node itself. To connect the path to a parent, however, we can pass up only one downward branch.

Let `down[u]` be the number of nodes in the longest valid downward path starting at `u`. Initially each node has a path of length one. When we process a finished child `u` of `p`, we can connect them if their letters differ. At that moment, `down[p]` includes the parent and its best branch among the children processed earlier. Joining it to `down[u]` gives a path of length `down[p] + down[u]`.

Consider `parent = [-1,0,0,1,2]` and `s = "abcad"`. The branches `1 → 3` and `2 → 4` each have length two. The first branch we connect to the root gives `down[0] = 3`. Connecting the other yields a path of length five, `3 → 1 → 0 → 2 → 4`. The repeated `a` is allowed because its two occurrences are separated by `b`.

A node is ready to pass its result upward once all children have been processed. Counting unprocessed children lets us visit the tree from the leaves up without risking a deep recursion stack.

### Algorithm

1. Count each node's children in `pending`. Put all leaves into a stack. Initialize every `down` entry and the global best length to one.
2. Pop a node `u` and look up its parent `p`. Skip the root because it has no parent.
3. If their characters differ, update the global best with `down[p] + down[u]`. Then update `down[p]` with the larger of its current value and `1 + down[u]`.
4. Decrement `pending[p]` whether or not the edge was usable. Push `p` when its count reaches zero.
5. Continue until the stack is empty and return the global best.

::tabs-start

```python
class Solution:
    def longestPath(self, parent: List[int], s: str) -> int:
        n = len(parent)
        pending = [0] * n
        for p in parent[1:]:
            pending[p] += 1
        leaves = [u for u in range(n) if pending[u] == 0]
        down = [1] * n
        best = 1
        while leaves:
            u = leaves.pop()
            p = parent[u]
            if p == -1:
                continue
            if s[u] != s[p]:
                best = max(best, down[p] + down[u])
                down[p] = max(down[p], down[u] + 1)
            pending[p] -= 1
            if pending[p] == 0:
                leaves.append(p)
        return best
```

```java
class Solution {
    public int longestPath(int[] parent, String s) {
        int n = parent.length;
        int[] pending = new int[n], down = new int[n];
        Arrays.fill(down, 1);
        Deque<Integer> leaves = new ArrayDeque<>();
        for (int u = 1; u < n; u++) pending[parent[u]]++;
        for (int u = 0; u < n; u++) {
            if (pending[u] == 0) leaves.push(u);
        }
        int best = 1;
        while (!leaves.isEmpty()) {
            int u = leaves.pop(), p = parent[u];
            if (p == -1) continue;
            if (s.charAt(u) != s.charAt(p)) {
                best = Math.max(best, down[p] + down[u]);
                down[p] = Math.max(down[p], down[u] + 1);
            }
            if (--pending[p] == 0) leaves.push(p);
        }
        return best;
    }
}
```

```cpp
class Solution {
public:
    int longestPath(vector<int>& parent, string s) {
        int n = parent.size();
        vector<int> pending(n), down(n, 1), leaves;
        for (int u = 1; u < n; ++u) ++pending[parent[u]];
        for (int u = 0; u < n; ++u) {
            if (!pending[u]) leaves.push_back(u);
        }
        int best = 1;
        while (!leaves.empty()) {
            int u = leaves.back(), p = parent[u];
            leaves.pop_back();
            if (p == -1) continue;
            if (s[u] != s[p]) {
                best = max(best, down[p] + down[u]);
                down[p] = max(down[p], down[u] + 1);
            }
            if (--pending[p] == 0) leaves.push_back(p);
        }
        return best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} parent
     * @param {string} s
     * @return {number}
     */
    longestPath(parent, s) {
        const n = parent.length;
        const pending = new Int32Array(n);
        const down = new Int32Array(n).fill(1);
        const leaves = [];
        for (let u = 1; u < n; u++) pending[parent[u]]++;
        for (let u = 0; u < n; u++) {
            if (pending[u] === 0) leaves.push(u);
        }
        let best = 1;
        while (leaves.length) {
            const u = leaves.pop();
            const p = parent[u];
            if (p === -1) continue;
            if (s[u] !== s[p]) {
                best = Math.max(best, down[p] + down[u]);
                down[p] = Math.max(down[p], down[u] + 1);
            }
            if (--pending[p] === 0) leaves.push(p);
        }
        return best;
    }
}
```

```csharp
public class Solution {
    public int LongestPath(int[] parent, string s) {
        int n = parent.Length;
        int[] pending = new int[n];
        int[] down = Enumerable.Repeat(1, n).ToArray();
        var leaves = new Stack<int>();
        for (int u = 1; u < n; u++) pending[parent[u]]++;
        for (int u = 0; u < n; u++) {
            if (pending[u] == 0) leaves.Push(u);
        }
        int best = 1;
        while (leaves.Count > 0) {
            int u = leaves.Pop(), p = parent[u];
            if (p == -1) continue;
            if (s[u] != s[p]) {
                best = Math.Max(best, down[p] + down[u]);
                down[p] = Math.Max(down[p], down[u] + 1);
            }
            if (--pending[p] == 0) leaves.Push(p);
        }
        return best;
    }
}
```

```go
func longestPath(parent []int, s string) int {
    n := len(parent)
    pending, down := make([]int, n), make([]int, n)
    leaves := []int{}
    for _, p := range parent[1:] {
        pending[p]++
    }
    for u := range parent {
        down[u] = 1
        if pending[u] == 0 {
            leaves = append(leaves, u)
        }
    }
    best := 1
    for len(leaves) > 0 {
        u := leaves[len(leaves)-1]
        leaves = leaves[:len(leaves)-1]
        p := parent[u]
        if p == -1 {
            continue
        }
        if s[u] != s[p] {
            if down[p]+down[u] > best {
                best = down[p] + down[u]
            }
            if down[u]+1 > down[p] {
                down[p] = down[u] + 1
            }
        }
        pending[p]--
        if pending[p] == 0 {
            leaves = append(leaves, p)
        }
    }
    return best
}
```

```kotlin
class Solution {
    fun longestPath(parent: IntArray, s: String): Int {
        val n = parent.size
        val pending = IntArray(n)
        val down = IntArray(n) { 1 }
        val leaves = mutableListOf<Int>()
        for (u in 1 until n) pending[parent[u]]++
        for (u in 0 until n) {
            if (pending[u] == 0) leaves.add(u)
        }
        var best = 1
        while (leaves.isNotEmpty()) {
            val u = leaves.removeAt(leaves.lastIndex)
            val p = parent[u]
            if (p == -1) continue
            if (s[u] != s[p]) {
                best = maxOf(best, down[p] + down[u])
                down[p] = maxOf(down[p], down[u] + 1)
            }
            pending[p]--
            if (pending[p] == 0) leaves.add(p)
        }
        return best
    }
}
```

```swift
class Solution {
    func longestPath(_ parent: [Int], _ s: String) -> Int {
        let n = parent.count
        let chars = Array(s.utf8)
        var pending = Array(repeating: 0, count: n)
        var down = Array(repeating: 1, count: n)
        for p in parent.dropFirst() { pending[p] += 1 }
        var leaves = parent.indices.filter { pending[$0] == 0 }
        var best = 1
        while let u = leaves.popLast() {
            let p = parent[u]
            if p == -1 { continue }
            if chars[u] != chars[p] {
                best = max(best, down[p] + down[u])
                down[p] = max(down[p], down[u] + 1)
            }
            pending[p] -= 1
            if pending[p] == 0 { leaves.append(p) }
        }
        return best
    }
}
```

```rust
impl Solution {
    pub fn longest_path(parent: Vec<i32>, s: String) -> i32 {
        let s = s.as_bytes();
        let n = parent.len();
        let mut pending = vec![0; n];
        let mut down = vec![1; n];
        for &p in &parent[1..] {
            pending[p as usize] += 1;
        }
        let mut leaves: Vec<_> = (0..n).filter(|&u| pending[u] == 0).collect();
        let mut best = 1;
        while let Some(u) = leaves.pop() {
            if parent[u] == -1 { continue; }
            let p = parent[u] as usize;
            if s[u] != s[p] {
                best = best.max(down[p] + down[u]);
                down[p] = down[p].max(down[u] + 1);
            }
            pending[p] -= 1;
            if pending[p] == 0 { leaves.push(p); }
        }
        best
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} parent
     * @param {string} s
     * @return {number}
     */
    longestPath(parent: number[], s: string): number {
        const n = parent.length;
        const pending = new Int32Array(n);
        const down = new Int32Array(n).fill(1);
        const leaves = [];
        for (let u = 1; u < n; u++) pending[parent[u]]++;
        for (let u = 0; u < n; u++) {
            if (pending[u] === 0) leaves.push(u);
        }
        let best = 1;
        while (leaves.length) {
            const u = leaves.pop();
            const p = parent[u];
            if (p === -1) continue;
            if (s[u] !== s[p]) {
                best = Math.max(best, down[p] + down[u]);
                down[p] = Math.max(down[p], down[u] + 1);
            }
            if (--pending[p] === 0) leaves.push(p);
        }
        return best;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity is $O(n)$ because each node is pushed and popped once and each edge is examined once during the upward pass.
- Space complexity is $O(n)$ for the two arrays and the stack.

> Here $n$ is the number of nodes.

---

## Common Pitfalls

### Updating the Parent Before Combining Branches

If we first let `down[p]` include the current child and then add `down[u]`, we may count that child twice. Compute the combined length before updating the parent's downward path.

### Skipping Bookkeeping for Equal Letters

A blocked edge still connects a parent to one of its children. Always decrement the parent's pending count so a blocked edge cannot prevent us from processing the rest of the tree.
