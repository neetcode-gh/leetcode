## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting with Custom Comparators** - Ordering pairs by a primary key such as price
- **Prefix Maximums** - Maintaining the running maximum across a sorted prefix
- **Binary Search (Upper Bound)** - Finding the rightmost element whose key does not exceed a target value
- **Offline Query Processing & Two Pointers** - Sorting queries with their original indices to answer them in a single linear sweep

---

## 1. Sorting + Prefix Maximum + Binary Search

### Intuition

For any budget `q`, we are allowed to choose any item whose price is at most `q`, and we want the largest beauty among those items. Notice that a cheaper item can have higher beauty than a more expensive one, so knowing the most expensive affordable item is not enough on its own.

If we sort all items by price ascending and precompute a prefix maximum array `maxBeauty`, then `maxBeauty[i]` holds the greatest beauty among all items at indices `0` through `i`. Now each query reduces to finding the rightmost item with `price <= q` via binary search and reading its corresponding prefix maximum in $O(1)$ time.

### Algorithm

1. Sort `items` in ascending order by price (`item[0]`).
2. Build an array `maxBeauty` of length `n` where `maxBeauty[i]` stores the maximum beauty among `items[0..i]`.
3. For each query `q` in `queries`:
    - Use binary search to find the first index `l` where `items[l][0] > q` (upper bound).
    - If `l == 0`, no item has `price <= q`, so the answer is `0`.
    - Otherwise, the answer is `maxBeauty[l - 1]`.
4. Return the collected answers in the original query order.

::tabs-start

```python
class Solution:
    def maximumBeauty(self, items: List[List[int]], queries: List[int]) -> List[int]:
        items.sort(key=lambda x: x[0])
        n = len(items)
        max_beauty = [0] * n
        best = 0
        for i, (_, beauty) in enumerate(items):
            if beauty > best:
                best = beauty
            max_beauty[i] = best

        res = []
        for q in queries:
            l, r = 0, n
            while l < r:
                mid = (l + r) // 2
                if items[mid][0] <= q:
                    l = mid + 1
                else:
                    r = mid
            res.append(max_beauty[l - 1] if l > 0 else 0)

        return res
```

```java
public class Solution {
    public int[] maximumBeauty(int[][] items, int[] queries) {
        Arrays.sort(items, (a, b) -> Integer.compare(a[0], b[0]));
        int n = items.length;
        int[] maxBeauty = new int[n];
        int best = 0;
        for (int i = 0; i < n; i++) {
            best = Math.max(best, items[i][1]);
            maxBeauty[i] = best;
        }

        int[] res = new int[queries.length];
        for (int i = 0; i < queries.length; i++) {
            int q = queries[i];
            int l = 0, r = n;
            while (l < r) {
                int mid = l + (r - l) / 2;
                if (items[mid][0] <= q) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            res[i] = l == 0 ? 0 : maxBeauty[l - 1];
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> maximumBeauty(vector<vector<int>>& items, vector<int>& queries) {
        sort(items.begin(), items.end());
        int n = items.size();
        vector<int> maxBeauty(n);
        int best = 0;
        for (int i = 0; i < n; i++) {
            best = max(best, items[i][1]);
            maxBeauty[i] = best;
        }

        vector<int> res;
        res.reserve(queries.size());
        for (int q : queries) {
            int l = 0, r = n;
            while (l < r) {
                int mid = l + (r - l) / 2;
                if (items[mid][0] <= q) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            res.push_back(l == 0 ? 0 : maxBeauty[l - 1]);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} items
     * @param {number[]} queries
     * @return {number[]}
     */
    maximumBeauty(items, queries) {
        items.sort((a, b) => a[0] - b[0]);
        const n = items.length;
        const maxBeauty = new Array(n);
        let best = 0;
        for (let i = 0; i < n; i++) {
            if (items[i][1] > best) {
                best = items[i][1];
            }
            maxBeauty[i] = best;
        }

        const res = new Array(queries.length);
        for (let i = 0; i < queries.length; i++) {
            const q = queries[i];
            let l = 0;
            let r = n;
            while (l < r) {
                const mid = l + Math.floor((r - l) / 2);
                if (items[mid][0] <= q) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            res[i] = l === 0 ? 0 : maxBeauty[l - 1];
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] MaximumBeauty(int[][] items, int[] queries) {
        Array.Sort(items, (a, b) => a[0].CompareTo(b[0]));
        int n = items.Length;
        int[] maxBeauty = new int[n];
        int best = 0;
        for (int i = 0; i < n; i++) {
            best = Math.Max(best, items[i][1]);
            maxBeauty[i] = best;
        }

        int[] res = new int[queries.Length];
        for (int i = 0; i < queries.Length; i++) {
            int q = queries[i];
            int l = 0, r = n;
            while (l < r) {
                int mid = l + (r - l) / 2;
                if (items[mid][0] <= q) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            res[i] = l == 0 ? 0 : maxBeauty[l - 1];
        }

        return res;
    }
}
```

```go
func maximumBeauty(items [][]int, queries []int) []int {
    sort.Slice(items, func(i, j int) bool {
        return items[i][0] < items[j][0]
    })

    n := len(items)
    maxBeauty := make([]int, n)
    best := 0
    for i, item := range items {
        if item[1] > best {
            best = item[1]
        }
        maxBeauty[i] = best
    }

    res := make([]int, len(queries))
    for i, q := range queries {
        l, r := 0, n
        for l < r {
            mid := l + (r-l)/2
            if items[mid][0] <= q {
                l = mid + 1
            } else {
                r = mid
            }
        }
        if l > 0 {
            res[i] = maxBeauty[l-1]
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maximumBeauty(items: Array<IntArray>, queries: IntArray): IntArray {
        items.sortBy { it[0] }
        val n = items.size
        val maxBeauty = IntArray(n)
        var best = 0
        for (i in 0 until n) {
            if (items[i][1] > best) {
                best = items[i][1]
            }
            maxBeauty[i] = best
        }

        val res = IntArray(queries.size)
        for (i in queries.indices) {
            val q = queries[i]
            var l = 0
            var r = n
            while (l < r) {
                val mid = l + (r - l) / 2
                if (items[mid][0] <= q) {
                    l = mid + 1
                } else {
                    r = mid
                }
            }
            res[i] = if (l == 0) 0 else maxBeauty[l - 1]
        }

        return res
    }
}
```

```swift
class Solution {
    func maximumBeauty(_ items: [[Int]], _ queries: [Int]) -> [Int] {
        let sortedItems = items.sorted { $0[0] < $1[0] }
        let n = sortedItems.count
        var maxBeauty = Array(repeating: 0, count: n)
        var best = 0
        for i in 0..<n {
            best = max(best, sortedItems[i][1])
            maxBeauty[i] = best
        }

        var res = Array(repeating: 0, count: queries.count)
        for i in 0..<queries.count {
            let q = queries[i]
            var l = 0
            var r = n
            while l < r {
                let mid = l + (r - l) / 2
                if sortedItems[mid][0] <= q {
                    l = mid + 1
                } else {
                    r = mid
                }
            }
            res[i] = l == 0 ? 0 : maxBeauty[l - 1]
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_beauty(mut items: Vec<Vec<i32>>, queries: Vec<i32>) -> Vec<i32> {
        items.sort_unstable_by_key(|item| item[0]);
        let n = items.len();
        let mut max_beauty = Vec::with_capacity(n);
        let mut best = 0;
        for item in &items {
            best = best.max(item[1]);
            max_beauty.push(best);
        }

        queries
            .into_iter()
            .map(|q| {
                let (mut l, mut r) = (0, n);
                while l < r {
                    let mid = l + (r - l) / 2;
                    if items[mid][0] <= q {
                        l = mid + 1;
                    } else {
                        r = mid;
                    }
                }
                if l == 0 { 0 } else { max_beauty[l - 1] }
            })
            .collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} items
     * @param {number[]} queries
     * @return {number[]}
     */
    maximumBeauty(items: number[][], queries: number[]): number[] {
        items.sort((a, b) => a[0] - b[0]);
        const n = items.length;
        const maxBeauty: number[] = new Array(n);
        let best = 0;
        for (let i = 0; i < n; i++) {
            if (items[i][1] > best) {
                best = items[i][1];
            }
            maxBeauty[i] = best;
        }

        const res: number[] = new Array(queries.length);
        for (let i = 0; i < queries.length; i++) {
            const q = queries[i];
            let l = 0;
            let r = n;
            while (l < r) {
                const mid = l + Math.floor((r - l) / 2);
                if (items[mid][0] <= q) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            res[i] = l === 0 ? 0 : maxBeauty[l - 1];
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + q) \log n)$
- Space complexity: $O(n)$ auxiliary space (excluding the output array of size $O(q)$)

> Where $n$ is the number of items and $q$ is the number of queries.

---

## 2. Sorting + Two Pointers (Offline Queries)

### Intuition

All queries are given upfront, so we do not have to answer them in their original order. If we sort both the items by price and the queries by budget (while remembering each query's original index), the set of affordable items only grows as we move from one query to the next.

A single pointer over `items` and a running `maxBeauty` variable can therefore answer every query in one linear pass without any binary searches.

### Algorithm

1. Sort `items` in ascending order by price (`item[0]`).
2. Pair each query with its original index `(queries[i], i)` and sort these pairs in ascending order by budget.
3. Initialize `res` of length `queries.length`, an item pointer `j = 0`, and `maxBeauty = 0`.
4. Iterate through each sorted `(budget, idx)`:
    - While `j < items.length` and `items[j][0] <= budget`, update `maxBeauty = max(maxBeauty, items[j][1])` and increment `j`.
    - Store `res[idx] = maxBeauty`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def maximumBeauty(self, items: List[List[int]], queries: List[int]) -> List[int]:
        items.sort(key=lambda x: x[0])
        indexed_queries = sorted((q, i) for i, q in enumerate(queries))

        res = [0] * len(queries)
        max_beauty = 0
        j = 0
        n = len(items)

        for budget, idx in indexed_queries:
            while j < n and items[j][0] <= budget:
                if items[j][1] > max_beauty:
                    max_beauty = items[j][1]
                j += 1
            res[idx] = max_beauty

        return res
```

```java
public class Solution {
    public int[] maximumBeauty(int[][] items, int[] queries) {
        Arrays.sort(items, (a, b) -> Integer.compare(a[0], b[0]));

        int qLen = queries.length;
        int[][] indexedQueries = new int[qLen][2];
        for (int i = 0; i < qLen; i++) {
            indexedQueries[i][0] = queries[i];
            indexedQueries[i][1] = i;
        }
        Arrays.sort(indexedQueries, (a, b) -> Integer.compare(a[0], b[0]));

        int[] res = new int[qLen];
        int maxBeauty = 0;
        int j = 0;

        for (int[] query : indexedQueries) {
            int budget = query[0];
            int idx = query[1];
            while (j < items.length && items[j][0] <= budget) {
                maxBeauty = Math.max(maxBeauty, items[j][1]);
                j++;
            }
            res[idx] = maxBeauty;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> maximumBeauty(vector<vector<int>>& items, vector<int>& queries) {
        sort(items.begin(), items.end());

        int qLen = queries.size();
        vector<pair<int, int>> indexedQueries(qLen);
        for (int i = 0; i < qLen; i++) {
            indexedQueries[i] = {queries[i], i};
        }
        sort(indexedQueries.begin(), indexedQueries.end());

        vector<int> res(qLen);
        int maxBeauty = 0;
        int j = 0;
        int n = items.size();

        for (const auto& [budget, idx] : indexedQueries) {
            while (j < n && items[j][0] <= budget) {
                maxBeauty = max(maxBeauty, items[j][1]);
                j++;
            }
            res[idx] = maxBeauty;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} items
     * @param {number[]} queries
     * @return {number[]}
     */
    maximumBeauty(items, queries) {
        items.sort((a, b) => a[0] - b[0]);
        const indexedQueries = queries
            .map((q, i) => [q, i])
            .sort((a, b) => a[0] - b[0]);

        const res = new Array(queries.length);
        let maxBeauty = 0;
        let j = 0;

        for (const [budget, idx] of indexedQueries) {
            while (j < items.length && items[j][0] <= budget) {
                if (items[j][1] > maxBeauty) {
                    maxBeauty = items[j][1];
                }
                j++;
            }
            res[idx] = maxBeauty;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] MaximumBeauty(int[][] items, int[] queries) {
        Array.Sort(items, (a, b) => a[0].CompareTo(b[0]));

        int qLen = queries.Length;
        int[][] indexedQueries = new int[qLen][];
        for (int i = 0; i < qLen; i++) {
            indexedQueries[i] = new int[] { queries[i], i };
        }
        Array.Sort(indexedQueries, (a, b) => a[0].CompareTo(b[0]));

        int[] res = new int[qLen];
        int maxBeauty = 0;
        int j = 0;

        foreach (int[] query in indexedQueries) {
            int budget = query[0];
            int idx = query[1];
            while (j < items.Length && items[j][0] <= budget) {
                maxBeauty = Math.Max(maxBeauty, items[j][1]);
                j++;
            }
            res[idx] = maxBeauty;
        }

        return res;
    }
}
```

```go
func maximumBeauty(items [][]int, queries []int) []int {
    sort.Slice(items, func(i, j int) bool {
        return items[i][0] < items[j][0]
    })

    qLen := len(queries)
    indexedQueries := make([][2]int, qLen)
    for i, q := range queries {
        indexedQueries[i] = [2]int{q, i}
    }
    sort.Slice(indexedQueries, func(i, j int) bool {
        return indexedQueries[i][0] < indexedQueries[j][0]
    })

    res := make([]int, qLen)
    maxBeauty := 0
    j := 0

    for _, query := range indexedQueries {
        budget, idx := query[0], query[1]
        for j < len(items) && items[j][0] <= budget {
            if items[j][1] > maxBeauty {
                maxBeauty = items[j][1]
            }
            j++
        }
        res[idx] = maxBeauty
    }

    return res
}
```

```kotlin
class Solution {
    fun maximumBeauty(items: Array<IntArray>, queries: IntArray): IntArray {
        items.sortBy { it[0] }

        val qLen = queries.size
        val indexedQueries = Array(qLen) { i -> intArrayOf(queries[i], i) }
        indexedQueries.sortBy { it[0] }

        val res = IntArray(qLen)
        var maxBeauty = 0
        var j = 0

        for (query in indexedQueries) {
            val budget = query[0]
            val idx = query[1]
            while (j < items.size && items[j][0] <= budget) {
                if (items[j][1] > maxBeauty) {
                    maxBeauty = items[j][1]
                }
                j++
            }
            res[idx] = maxBeauty
        }

        return res
    }
}
```

```swift
class Solution {
    func maximumBeauty(_ items: [[Int]], _ queries: [Int]) -> [Int] {
        let sortedItems = items.sorted { $0[0] < $1[0] }
        let indexedQueries = queries.enumerated().sorted { $0.element < $1.element }

        var res = Array(repeating: 0, count: queries.count)
        var maxBeauty = 0
        var j = 0

        for (idx, budget) in indexedQueries {
            while j < sortedItems.count && sortedItems[j][0] <= budget {
                maxBeauty = max(maxBeauty, sortedItems[j][1])
                j += 1
            }
            res[idx] = maxBeauty
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_beauty(mut items: Vec<Vec<i32>>, queries: Vec<i32>) -> Vec<i32> {
        items.sort_unstable_by_key(|item| item[0]);

        let q_len = queries.len();
        let mut indexed_queries: Vec<(i32, usize)> = queries
            .into_iter()
            .enumerate()
            .map(|(i, q)| (q, i))
            .collect();
        indexed_queries.sort_unstable_by_key(|&(budget, _)| budget);

        let mut res = vec![0; q_len];
        let mut max_beauty = 0;
        let mut j = 0;

        for (budget, idx) in indexed_queries {
            while j < items.len() && items[j][0] <= budget {
                max_beauty = max_beauty.max(items[j][1]);
                j += 1;
            }
            res[idx] = max_beauty;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} items
     * @param {number[]} queries
     * @return {number[]}
     */
    maximumBeauty(items: number[][], queries: number[]): number[] {
        items.sort((a, b) => a[0] - b[0]);
        const indexedQueries: [number, number][] = queries.map((q, i) => [q, i]);
        indexedQueries.sort((a, b) => a[0] - b[0]);

        const res: number[] = new Array(queries.length);
        let maxBeauty = 0;
        let j = 0;

        for (const [budget, idx] of indexedQueries) {
            while (j < items.length && items[j][0] <= budget) {
                if (items[j][1] > maxBeauty) {
                    maxBeauty = items[j][1];
                }
                j++;
            }
            res[idx] = maxBeauty;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n + q \log q)$
- Space complexity: $O(q)$ auxiliary space for storing indexed queries (plus sorting space, excluding the output array)

> Where $n$ is the number of items and $q$ is the number of queries.

---

## Common Pitfalls

### Forgetting That Multiple Items Can Share the Same Price

Several items may have the exact same price but different beauties. If your binary search stops at the first matching price (lower bound) instead of the last item with `price <= q` (upper bound), you can miss a higher-beauty item at that same price. Always find the rightmost item with `price <= q` and read its prefix maximum.

### Assuming Higher Price Implies Higher Beauty

An expensive item can have a lower beauty than a cheaper item. Returning `items[idx][1]` directly after binary search will fail whenever a cheaper item has greater beauty; always track the prefix maximum beauty across all prices up to `idx`.

### Returning Results in Sorted Query Order

In the offline two-pointers approach, sorting `queries` directly loses the original query positions. Always pair each query with its original index and write each answer back to `res[origIndex]`.
