## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search** - Searching over a monotonic answer space to minimize the maximum load per store
- **Heap / Priority Queue** - Greedily selecting and updating the product type with the highest load per store
- **Ceiling Integer Division** - Computing $\lceil q / x \rceil$ cleanly without floating-point precision issues

---

## 1. Greedy (Max-Heap)

### Intuition

Every product type must be assigned to at least one store since `quantities[i] >= 1`, so we start by giving `1` store to each of the $m$ product types. This leaves $n - m$ extra stores to distribute.

Suppose the optimal minimized maximum load is $X$. Any product type that currently has fewer than $\lceil q_i / X \rceil$ stores has an exact average load $q_i / c_i > X$, while any product type that already has enough stores satisfies $q_i / c_i \le X$. Therefore, repeatedly awarding one extra store to the product type with the largest exact ratio $q_i / c_i$ using a max-heap is guaranteed to always help an under-allocated product type until all $n - m$ extra stores are assigned. At the end, the ceiling of the largest remaining ratio is the answer.

### Algorithm

1. Initialize a max-heap containing `(quantity, stores = 1)` for every product type, ordered by the exact ratio `quantity / stores`.
2. Repeat `n - len(quantities)` times:
   - Pop the product type with the largest ratio `quantity / stores`.
   - Increment its `stores` count by `1` and push it back into the heap.
3. Let `(q, stores)` be the maximum element remaining in the heap, and return `(q + stores - 1) // stores`.

::tabs-start

```python
class Solution:
    def minimizedMaximum(self, n: int, quantities: List[int]) -> int:
        max_heap = [(-q, q, 1) for q in quantities]
        heapq.heapify(max_heap)

        for _ in range(n - len(quantities)):
            _, q, stores = heapq.heappop(max_heap)
            stores += 1
            heapq.heappush(max_heap, (-q / stores, q, stores))

        _, q, stores = max_heap[0]
        return (q + stores - 1) // stores
```

```java
class Solution {
    public int minimizedMaximum(int n, int[] quantities) {
        PriorityQueue<int[]> maxHeap = new PriorityQueue<>(
            (a, b) -> Long.compare((long) b[0] * a[1], (long) a[0] * b[1])
        );
        for (int q : quantities) {
            maxHeap.offer(new int[] { q, 1 });
        }

        for (int i = 0; i < n - quantities.length; i++) {
            int[] top = maxHeap.poll();
            top[1]++;
            maxHeap.offer(top);
        }

        int[] top = maxHeap.peek();
        return (top[0] + top[1] - 1) / top[1];
    }
}
```

```cpp
class Solution {
public:
    int minimizedMaximum(int n, vector<int>& quantities) {
        auto cmp = [](const pair<int, int>& a, const pair<int, int>& b) {
            return 1LL * a.first * b.second < 1LL * b.first * a.second;
        };
        vector<pair<int, int>> pairs;
        pairs.reserve(quantities.size());
        for (int q : quantities) {
            pairs.emplace_back(q, 1);
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>, decltype(cmp)> maxHeap(
            cmp, move(pairs)
        );

        for (int i = 0; i < n - (int)quantities.size(); i++) {
            auto top = maxHeap.top();
            maxHeap.pop();
            top.second++;
            maxHeap.push(top);
        }

        auto top = maxHeap.top();
        return (top.first + top.second - 1) / top.second;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[]} quantities
     * @return {number}
     */
    minimizedMaximum(n, quantities) {
        const maxHeap = new PriorityQueue(
            (a, b) => b[0] * a[1] - a[0] * b[1],
        );
        for (const q of quantities) {
            maxHeap.push([q, 1]);
        }

        for (let i = 0; i < n - quantities.length; i++) {
            const top = maxHeap.pop();
            top[1]++;
            maxHeap.push(top);
        }

        const [q, stores] = maxHeap.front();
        return Math.ceil(q / stores);
    }
}
```

```csharp
public class Solution {
    public int MinimizedMaximum(int n, int[] quantities) {
        var maxHeap = new PriorityQueue<(int q, int stores), double>();
        foreach (int q in quantities) {
            maxHeap.Enqueue((q, 1), -(double)q);
        }

        for (int i = 0; i < n - quantities.Length; i++) {
            var (q, stores) = maxHeap.Dequeue();
            stores++;
            maxHeap.Enqueue((q, stores), -(double)q / stores);
        }

        var top = maxHeap.Peek();
        return (top.q + top.stores - 1) / top.stores;
    }
}
```

```go
type storeItem struct {
    qty    int
    stores int
}

type maxStoreHeap []storeItem

func (h maxStoreHeap) Len() int { return len(h) }
func (h maxStoreHeap) Less(i, j int) bool {
    return int64(h[i].qty)*int64(h[j].stores) > int64(h[j].qty)*int64(h[i].stores)
}
func (h maxStoreHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *maxStoreHeap) Push(x interface{}) { *h = append(*h, x.(storeItem)) }
func (h *maxStoreHeap) Pop() interface{} {
    old := *h
    n := len(old)
    item := old[n-1]
    *h = old[:n-1]
    return item
}

func minimizedMaximum(n int, quantities []int) int {
    h := make(maxStoreHeap, len(quantities))
    for i, q := range quantities {
        h[i] = storeItem{qty: q, stores: 1}
    }
    heap.Init(&h)

    for i := 0; i < n-len(quantities); i++ {
        h[0].stores++
        heap.Fix(&h, 0)
    }

    return (h[0].qty + h[0].stores - 1) / h[0].stores
}
```

```kotlin
class Solution {
    fun minimizedMaximum(n: Int, quantities: IntArray): Int {
        val maxHeap = PriorityQueue<IntArray> { a, b ->
            (b[0].toLong() * a[1]).compareTo(a[0].toLong() * b[1])
        }
        for (q in quantities) {
            maxHeap.offer(intArrayOf(q, 1))
        }

        for (i in 0 until n - quantities.size) {
            val top = maxHeap.poll()
            top[1]++
            maxHeap.offer(top)
        }

        val top = maxHeap.peek()
        return (top[0] + top[1] - 1) / top[1]
    }
}
```

```swift
class Solution {
    private struct StoreType: Comparable {
        let qty: Int
        var stores: Int

        static func < (lhs: StoreType, rhs: StoreType) -> Bool {
            return lhs.qty * rhs.stores < rhs.qty * lhs.stores
        }
    }

    func minimizedMaximum(_ n: Int, _ quantities: [Int]) -> Int {
        var maxHeap = Heap<StoreType>(
            quantities.map { StoreType(qty: $0, stores: 1) }
        )

        for _ in 0..<(n - quantities.count) {
            var top = maxHeap.popMax()!
            top.stores += 1
            maxHeap.insert(top)
        }

        let top = maxHeap.popMax()!
        return (top.qty + top.stores - 1) / top.stores
    }
}
```

```rust
impl Solution {
    pub fn minimized_maximum(n: i32, quantities: Vec<i32>) -> i32 {
        #[derive(Eq, PartialEq)]
        struct StoreType {
            qty: i64,
            stores: i64,
        }

        impl Ord for StoreType {
            fn cmp(&self, other: &Self) -> Ordering {
                (self.qty * other.stores).cmp(&(other.qty * self.stores))
            }
        }

        impl PartialOrd for StoreType {
            fn partial_cmp(&self, other: &Self) -> Option<Ordering> {
                Some(self.cmp(other))
            }
        }

        let m = quantities.len() as i32;
        let mut max_heap = BinaryHeap::from(
            quantities
                .into_iter()
                .map(|q| StoreType {
                    qty: q as i64,
                    stores: 1,
                })
                .collect::<Vec<_>>(),
        );

        for _ in 0..(n - m) {
            let mut top = max_heap.pop().unwrap();
            top.stores += 1;
            max_heap.push(top);
        }

        let top = max_heap.peek().unwrap();
        ((top.qty + top.stores - 1) / top.stores) as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[]} quantities
     * @return {number}
     */
    minimizedMaximum(n: number, quantities: number[]): number {
        const maxHeap = new PriorityQueue(
            (a: number[], b: number[]) => b[0] * a[1] - a[0] * b[1],
        );
        for (const q of quantities) {
            maxHeap.push([q, 1]);
        }

        for (let i = 0; i < n - quantities.length; i++) {
            const top = maxHeap.pop();
            top[1]++;
            maxHeap.push(top);
        }

        const [q, stores] = maxHeap.front();
        return Math.ceil(q / stores);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m + (n - m) \log m)$
- Space complexity: $O(m)$

> Where $m$ is the number of product types (`quantities.length`) and $n$ is the number of stores.

---

## 2. Binary Search

### Intuition

Instead of simulating store assignments one by one, we can binary search directly on the maximum number of products $x$ allowed in any store.

If each store holds at most $x$ products of a single type, then product type $i$ with quantity $q_i$ requires $\lceil q_i / x \rceil = \lfloor (q_i + x - 1) / x \rfloor$ stores. A candidate limit $x$ is feasible if and only if $\sum \lceil q_i / x \rceil \le n$. Because increasing $x$ never increases the number of stores required, the feasibility predicate is monotonic over $[1, \max(\text{quantities})]$, allowing us to find the minimum feasible $x$ in $O(m \log k)$ time and $O(1)$ extra space.

### Algorithm

1. Initialize `l = 1` and `r = max(quantities)`.
2. While `l < r`:
   - Compute `mid = l + (r - l) // 2`.
   - Count `stores = sum((q + mid - 1) // mid for q in quantities)`, breaking early if `stores > n`.
   - If `stores <= n`, set `r = mid` to try a smaller maximum load.
   - Otherwise, set `l = mid + 1`.
3. Return `l`.

::tabs-start

```python
class Solution:
    def minimizedMaximum(self, n: int, quantities: List[int]) -> int:
        l, r = 1, max(quantities)

        while l < r:
            mid = l + (r - l) // 2
            stores = 0
            for q in quantities:
                stores += (q + mid - 1) // mid
                if stores > n:
                    break

            if stores <= n:
                r = mid
            else:
                l = mid + 1

        return l
```

```java
class Solution {
    public int minimizedMaximum(int n, int[] quantities) {
        int l = 1, r = 0;
        for (int q : quantities) {
            r = Math.max(r, q);
        }

        while (l < r) {
            int mid = l + (r - l) / 2;
            int stores = 0;
            for (int q : quantities) {
                stores += (q + mid - 1) / mid;
                if (stores > n) {
                    break;
                }
            }

            if (stores <= n) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

```cpp
class Solution {
public:
    int minimizedMaximum(int n, vector<int>& quantities) {
        int l = 1, r = *max_element(quantities.begin(), quantities.end());

        while (l < r) {
            int mid = l + (r - l) / 2;
            int stores = 0;
            for (int q : quantities) {
                stores += (q + mid - 1) / mid;
                if (stores > n) {
                    break;
                }
            }

            if (stores <= n) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[]} quantities
     * @return {number}
     */
    minimizedMaximum(n, quantities) {
        let l = 1,
            r = 0;
        for (const q of quantities) {
            r = Math.max(r, q);
        }

        while (l < r) {
            const mid = l + Math.floor((r - l) / 2);
            let stores = 0;
            for (const q of quantities) {
                stores += Math.floor((q + mid - 1) / mid);
                if (stores > n) {
                    break;
                }
            }

            if (stores <= n) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

```csharp
public class Solution {
    public int MinimizedMaximum(int n, int[] quantities) {
        int l = 1, r = 0;
        foreach (int q in quantities) {
            r = Math.Max(r, q);
        }

        while (l < r) {
            int mid = l + (r - l) / 2;
            int stores = 0;
            foreach (int q in quantities) {
                stores += (q + mid - 1) / mid;
                if (stores > n) {
                    break;
                }
            }

            if (stores <= n) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

```go
func minimizedMaximum(n int, quantities []int) int {
    l, r := 1, 0
    for _, q := range quantities {
        if q > r {
            r = q
        }
    }

    for l < r {
        mid := l + (r-l)/2
        stores := 0
        for _, q := range quantities {
            stores += (q + mid - 1) / mid
            if stores > n {
                break
            }
        }

        if stores <= n {
            r = mid
        } else {
            l = mid + 1
        }
    }

    return l
}
```

```kotlin
class Solution {
    fun minimizedMaximum(n: Int, quantities: IntArray): Int {
        var l = 1
        var r = 0
        for (q in quantities) {
            if (q > r) r = q
        }

        while (l < r) {
            val mid = l + (r - l) / 2
            var stores = 0
            for (q in quantities) {
                stores += (q + mid - 1) / mid
                if (stores > n) {
                    break
                }
            }

            if (stores <= n) {
                r = mid
            } else {
                l = mid + 1
            }
        }

        return l
    }
}
```

```swift
class Solution {
    func minimizedMaximum(_ n: Int, _ quantities: [Int]) -> Int {
        var l = 1
        var r = quantities.max()!

        while l < r {
            let mid = l + (r - l) / 2
            var stores = 0
            for q in quantities {
                stores += (q + mid - 1) / mid
                if stores > n {
                    break
                }
            }

            if stores <= n {
                r = mid
            } else {
                l = mid + 1
            }
        }

        return l
    }
}
```

```rust
impl Solution {
    pub fn minimized_maximum(n: i32, quantities: Vec<i32>) -> i32 {
        let mut l = 1;
        let mut r = *quantities.iter().max().unwrap();

        while l < r {
            let mid = l + (r - l) / 2;
            let mut stores = 0;
            for &q in &quantities {
                stores += (q + mid - 1) / mid;
                if stores > n {
                    break;
                }
            }

            if stores <= n {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        l
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[]} quantities
     * @return {number}
     */
    minimizedMaximum(n: number, quantities: number[]): number {
        let l = 1,
            r = 0;
        for (const q of quantities) {
            r = Math.max(r, q);
        }

        while (l < r) {
            const mid = l + Math.floor((r - l) / 2);
            let stores = 0;
            for (const q of quantities) {
                stores += Math.floor((q + mid - 1) / mid);
                if (stores > n) {
                    break;
                }
            }

            if (stores <= n) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \log k)$
- Space complexity: $O(1)$

> Where $m$ is the number of product types (`quantities.length`) and $k$ is the maximum quantity in `quantities`.

---

## Common Pitfalls

### Overflowing Store Count Without Early Exit

When `mid = 1`, summing `(q + mid - 1) / mid` across $10^5$ product types of quantity $10^5$ reaches $10^{10}$, overflowing a 32-bit signed integer. Either break out of the loop as soon as `stores > n` (keeping `stores` bounded by `n + max(quantities) <= 200000`) or use a 64-bit integer accumulator.

### Using Floor Division Instead of Ceiling Division

A store holds at most `mid` products of one type, so a quantity of `7` with `mid = 3` needs `3` stores (`3 + 3 + 1`), not `7 // 3 = 2`. Always compute ceiling division via `(q + mid - 1) // mid` rather than `q // mid`.

### Ordering the Heap by Ceiling Instead of Exact Ratio

In the max-heap approach, ordering elements by `ceil(q / stores)` instead of the exact ratio `q / stores` can misprioritize ties and allocate stores to already-satisfied product types. Always compare the exact fractions using 64-bit cross-multiplication `q1 * s2` vs. `q2 * s1`.
