## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Prefix Sums** - Precomputing cumulative sums to query subarray sums in $O(1)$ time
- **Hash Maps** - Recording the first and last occurrence of each value for fast lookups
- **Greedy Algorithms** - Selecting only beneficial elements (positive values) to maximize a sum

---

## 1. Prefix Sum + First and Last Occurrence

### Intuition

Suppose we decide that our remaining garden starts at index $l$ and ends at index $r$ ($l < r$) where `flowers[l] == flowers[r] = v`. For every flower strictly between $l$ and $r$, we have a free choice to either keep it or remove it. To maximize the total beauty, we should greedily keep every flower with positive beauty and discard every flower with non-positive beauty.

Because adding more positive flowers between the endpoints can never decrease the sum, for any fixed endpoint beauty $v$, it is always optimal to choose the **first** occurrence $l$ and the **last** occurrence $r$ of $v$ in the array. If we build a prefix sum array `prefix` counting only positive values (`max(flowers[i], 0)`), then the sum of positive flowers strictly between $l$ and $r$ is `prefix[r] - prefix[l + 1]`. Adding the two mandatory endpoints gives `2 * v + prefix[r] - prefix[l + 1]`, which holds whether $v$ is positive, zero, or negative.

### Algorithm

1. Build an array `prefix` of length $n + 1$ with `prefix[0] = 0`, where `prefix[i + 1] = prefix[i] + max(flowers[i], 0)`.
2. While iterating through `flowers`, record the first index `first[v]` and update the last index `last[v]` for each beauty value `v`.
3. Initialize `ans` to negative infinity.
4. For each unique beauty value `v` where `first[v] < last[v]`:
    - Compute the candidate beauty `2 * v + prefix[last[v]] - prefix[first[v] + 1]`.
    - Update `ans` with the maximum value seen so far.
5. Return `ans`.

::tabs-start

```python
class Solution:
    def maximumBeauty(self, flowers: List[int]) -> int:
        n = len(flowers)
        prefix = [0] * (n + 1)
        first = {}
        last = {}

        for i, val in enumerate(flowers):
            prefix[i + 1] = prefix[i] + max(val, 0)
            if val not in first:
                first[val] = i
            last[val] = i

        ans = float('-inf')
        for val, l in first.items():
            r = last[val]
            if l < r:
                ans = max(ans, 2 * val + prefix[r] - prefix[l + 1])

        return ans
```

```java
public class Solution {
    public int maximumBeauty(int[] flowers) {
        int n = flowers.length;
        int[] prefix = new int[n + 1];
        Map<Integer, Integer> first = new HashMap<>();
        Map<Integer, Integer> last = new HashMap<>();

        for (int i = 0; i < n; i++) {
            int val = flowers[i];
            prefix[i + 1] = prefix[i] + Math.max(val, 0);
            first.putIfAbsent(val, i);
            last.put(val, i);
        }

        int ans = Integer.MIN_VALUE;
        for (Map.Entry<Integer, Integer> entry : first.entrySet()) {
            int val = entry.getKey();
            int l = entry.getValue();
            int r = last.get(val);
            if (l < r) {
                ans = Math.max(ans, 2 * val + prefix[r] - prefix[l + 1]);
            }
        }

        return ans;
    }
}
```

```cpp
class Solution {
public:
    int maximumBeauty(vector<int>& flowers) {
        int n = flowers.size();
        vector<int> prefix(n + 1, 0);
        unordered_map<int, int> first, last;

        for (int i = 0; i < n; i++) {
            int val = flowers[i];
            prefix[i + 1] = prefix[i] + max(val, 0);
            if (!first.count(val)) {
                first[val] = i;
            }
            last[val] = i;
        }

        int ans = INT_MIN;
        for (const auto& [val, l] : first) {
            int r = last[val];
            if (l < r) {
                ans = max(ans, 2 * val + prefix[r] - prefix[l + 1]);
            }
        }

        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} flowers
     * @return {number}
     */
    maximumBeauty(flowers) {
        const n = flowers.length;
        const prefix = new Array(n + 1).fill(0);
        const first = new Map();
        const last = new Map();

        for (let i = 0; i < n; i++) {
            const val = flowers[i];
            prefix[i + 1] = prefix[i] + Math.max(val, 0);
            if (!first.has(val)) {
                first.set(val, i);
            }
            last.set(val, i);
        }

        let ans = -Infinity;
        for (const [val, l] of first.entries()) {
            const r = last.get(val);
            if (l < r) {
                ans = Math.max(ans, 2 * val + prefix[r] - prefix[l + 1]);
            }
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public int MaximumBeauty(int[] flowers) {
        int n = flowers.Length;
        int[] prefix = new int[n + 1];
        var first = new Dictionary<int, int>();
        var last = new Dictionary<int, int>();

        for (int i = 0; i < n; i++) {
            int val = flowers[i];
            prefix[i + 1] = prefix[i] + Math.Max(val, 0);
            if (!first.ContainsKey(val)) {
                first[val] = i;
            }
            last[val] = i;
        }

        int ans = int.MinValue;
        foreach (var kvp in first) {
            int val = kvp.Key;
            int l = kvp.Value;
            int r = last[val];
            if (l < r) {
                ans = Math.Max(ans, 2 * val + prefix[r] - prefix[l + 1]);
            }
        }

        return ans;
    }
}
```

```go
func maximumBeauty(flowers []int) int {
    n := len(flowers)
    prefix := make([]int, n+1)
    first := make(map[int]int)
    last := make(map[int]int)

    for i, val := range flowers {
        add := val
        if add < 0 {
            add = 0
        }
        prefix[i+1] = prefix[i] + add
        if _, ok := first[val]; !ok {
            first[val] = i
        }
        last[val] = i
    }

    ans := math.MinInt
    for val, l := range first {
        r := last[val]
        if l < r {
            cand := 2*val + prefix[r] - prefix[l+1]
            if cand > ans {
                ans = cand
            }
        }
    }

    return ans
}
```

```kotlin
class Solution {
    fun maximumBeauty(flowers: IntArray): Int {
        val n = flowers.size
        val prefix = IntArray(n + 1)
        val first = HashMap<Int, Int>()
        val last = HashMap<Int, Int>()

        for (i in 0 until n) {
            val valFlower = flowers[i]
            prefix[i + 1] = prefix[i] + maxOf(valFlower, 0)
            first.putIfAbsent(valFlower, i)
            last[valFlower] = i
        }

        var ans = Int.MIN_VALUE
        for ((valFlower, l) in first) {
            val r = last[valFlower]!!
            if (l < r) {
                ans = maxOf(ans, 2 * valFlower + prefix[r] - prefix[l + 1])
            }
        }

        return ans
    }
}
```

```swift
class Solution {
    func maximumBeauty(_ flowers: [Int]) -> Int {
        let n = flowers.count
        var prefix = Array(repeating: 0, count: n + 1)
        var first = [Int: Int]()
        var last = [Int: Int]()

        for i in 0..<n {
            let val = flowers[i]
            prefix[i + 1] = prefix[i] + max(val, 0)
            if first[val] == nil {
                first[val] = i
            }
            last[val] = i
        }

        var ans = Int.min
        for (val, l) in first {
            let r = last[val]!
            if l < r {
                ans = max(ans, 2 * val + prefix[r] - prefix[l + 1])
            }
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn maximum_beauty(flowers: Vec<i32>) -> i32 {
        let n = flowers.len();
        let mut prefix = vec![0; n + 1];
        let mut first = HashMap::new();
        let mut last = HashMap::new();

        for (i, &val) in flowers.iter().enumerate() {
            prefix[i + 1] = prefix[i] + val.max(0);
            first.entry(val).or_insert(i);
            last.insert(val, i);
        }

        let mut ans = i32::MIN;
        for (val, l) in first {
            let r = last[&val];
            if l < r {
                ans = ans.max(2 * val + prefix[r] - prefix[l + 1]);
            }
        }

        ans
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} flowers
     * @return {number}
     */
    maximumBeauty(flowers: number[]): number {
        const n = flowers.length;
        const prefix: number[] = new Array(n + 1).fill(0);
        const first = new Map<number, number>();
        const last = new Map<number, number>();

        for (let i = 0; i < n; i++) {
            const val = flowers[i];
            prefix[i + 1] = prefix[i] + Math.max(val, 0);
            if (!first.has(val)) {
                first.set(val, i);
            }
            last.set(val, i);
        }

        let ans = -Infinity;
        for (const [val, l] of first.entries()) {
            const r = last.get(val)!;
            if (l < r) {
                ans = Math.max(ans, 2 * val + prefix[r] - prefix[l + 1]);
            }
        }

        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of flowers in `flowers`.

---

## 2. One-Pass Hash Map (Running Prefix Sum)

### Intuition

We do not need to store the entire `prefix` array or the `last` index map. Instead, we can maintain a single running sum `prefixSum` of all positive flowers strictly before the current index.

When we see a flower value `val` for the first time, we store `prefixSum + max(val, 0)` in a hash map `firstPrefix`, which equals the prefix sum immediately **after** that first occurrence (`prefix[l + 1]`). Whenever we encounter `val` again at any later index $r$, `prefixSum` equals `prefix[r]`, so `2 * val + prefixSum - firstPrefix[val]` directly gives the best beauty ending at $r$. By evaluating this at every repeat occurrence (including the last one), we are guaranteed to capture the optimal `(first, last)` pair in a single pass.

### Algorithm

1. Initialize an empty hash map `firstPrefix`, `prefixSum = 0`, and `ans` to negative infinity.
2. Iterate through each `val` in `flowers`:
    - If `val` is already in `firstPrefix`, update `ans = max(ans, 2 * val + prefixSum - firstPrefix[val])`.
    - Otherwise, record `firstPrefix[val] = prefixSum + max(val, 0)`.
    - Add `max(val, 0)` to `prefixSum`.
3. Return `ans`.

::tabs-start

```python
class Solution:
    def maximumBeauty(self, flowers: List[int]) -> int:
        first_prefix = {}
        prefix_sum = 0
        ans = float('-inf')

        for val in flowers:
            if val in first_prefix:
                ans = max(ans, 2 * val + prefix_sum - first_prefix[val])
            else:
                first_prefix[val] = prefix_sum + max(val, 0)
            prefix_sum += max(val, 0)

        return ans
```

```java
public class Solution {
    public int maximumBeauty(int[] flowers) {
        Map<Integer, Integer> firstPrefix = new HashMap<>();
        int prefixSum = 0;
        int ans = Integer.MIN_VALUE;

        for (int val : flowers) {
            if (firstPrefix.containsKey(val)) {
                ans = Math.max(ans, 2 * val + prefixSum - firstPrefix.get(val));
            } else {
                firstPrefix.put(val, prefixSum + Math.max(val, 0));
            }
            prefixSum += Math.max(val, 0);
        }

        return ans;
    }
}
```

```cpp
class Solution {
public:
    int maximumBeauty(vector<int>& flowers) {
        unordered_map<int, int> firstPrefix;
        int prefixSum = 0;
        int ans = INT_MIN;

        for (int val : flowers) {
            auto it = firstPrefix.find(val);
            if (it != firstPrefix.end()) {
                ans = max(ans, 2 * val + prefixSum - it->second);
            } else {
                firstPrefix[val] = prefixSum + max(val, 0);
            }
            prefixSum += max(val, 0);
        }

        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} flowers
     * @return {number}
     */
    maximumBeauty(flowers) {
        const firstPrefix = new Map();
        let prefixSum = 0;
        let ans = -Infinity;

        for (const val of flowers) {
            if (firstPrefix.has(val)) {
                ans = Math.max(ans, 2 * val + prefixSum - firstPrefix.get(val));
            } else {
                firstPrefix.set(val, prefixSum + Math.max(val, 0));
            }
            prefixSum += Math.max(val, 0);
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public int MaximumBeauty(int[] flowers) {
        var firstPrefix = new Dictionary<int, int>();
        int prefixSum = 0;
        int ans = int.MinValue;

        foreach (int val in flowers) {
            if (firstPrefix.TryGetValue(val, out int startPrefix)) {
                ans = Math.Max(ans, 2 * val + prefixSum - startPrefix);
            } else {
                firstPrefix[val] = prefixSum + Math.Max(val, 0);
            }
            prefixSum += Math.Max(val, 0);
        }

        return ans;
    }
}
```

```go
func maximumBeauty(flowers []int) int {
    firstPrefix := make(map[int]int)
    prefixSum := 0
    ans := math.MinInt

    for _, val := range flowers {
        add := val
        if add < 0 {
            add = 0
        }
        if startPrefix, ok := firstPrefix[val]; ok {
            cand := 2*val + prefixSum - startPrefix
            if cand > ans {
                ans = cand
            }
        } else {
            firstPrefix[val] = prefixSum + add
        }
        prefixSum += add
    }

    return ans
}
```

```kotlin
class Solution {
    fun maximumBeauty(flowers: IntArray): Int {
        val firstPrefix = HashMap<Int, Int>()
        var prefixSum = 0
        var ans = Int.MIN_VALUE

        for (valFlower in flowers) {
            val startPrefix = firstPrefix[valFlower]
            if (startPrefix != null) {
                ans = maxOf(ans, 2 * valFlower + prefixSum - startPrefix)
            } else {
                firstPrefix[valFlower] = prefixSum + maxOf(valFlower, 0)
            }
            prefixSum += maxOf(valFlower, 0)
        }

        return ans
    }
}
```

```swift
class Solution {
    func maximumBeauty(_ flowers: [Int]) -> Int {
        var firstPrefix = [Int: Int]()
        var prefixSum = 0
        var ans = Int.min

        for val in flowers {
            if let startPrefix = firstPrefix[val] {
                ans = max(ans, 2 * val + prefixSum - startPrefix)
            } else {
                firstPrefix[val] = prefixSum + max(val, 0)
            }
            prefixSum += max(val, 0)
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn maximum_beauty(flowers: Vec<i32>) -> i32 {
        let mut first_prefix = HashMap::new();
        let mut prefix_sum = 0;
        let mut ans = i32::MIN;

        for val in flowers {
            if let Some(&start_prefix) = first_prefix.get(&val) {
                ans = ans.max(2 * val + prefix_sum - start_prefix);
            } else {
                first_prefix.insert(val, prefix_sum + val.max(0));
            }
            prefix_sum += val.max(0);
        }

        ans
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} flowers
     * @return {number}
     */
    maximumBeauty(flowers: number[]): number {
        const firstPrefix = new Map<number, number>();
        let prefixSum = 0;
        let ans = -Infinity;

        for (const val of flowers) {
            if (firstPrefix.has(val)) {
                ans = Math.max(ans, 2 * val + prefixSum - firstPrefix.get(val)!);
            } else {
                firstPrefix.set(val, prefixSum + Math.max(val, 0));
            }
            prefixSum += Math.max(val, 0);
        }

        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(u)$

> Where $n$ is the number of flowers in `flowers` and $u \le \min(n, 20001)$ is the number of distinct beauty values.

---

## Common Pitfalls

### Initializing the Answer to Zero

If every repeated flower value is negative and there are no positive flowers between them (for example, `flowers = [-4, -8, -4]`), the maximum valid beauty is negative (`-8`). Initializing `ans = 0` would incorrectly return `0` instead of `-8`. Always initialize `ans` to negative infinity or the language's minimum integer value.

### Double-Counting Positive Endpoints or Dropping Negative Endpoints

When using a prefix sum of positive values, both endpoints `flowers[l]` and `flowers[r]` must be counted **exactly once**, regardless of their sign. If you compute `prefix[r + 1] - prefix[l]`, you accidentally drop negative endpoints (since they contributed `0` to `prefix`); if you add `2 * val` on top of `prefix[r + 1] - prefix[l]`, you double-count positive endpoints. Always compute the interior sum strictly between $l$ and $r$ as `prefix[r] - prefix[l + 1]` and then add `2 * val`.

### Updating the First Occurrence on Repeat Values

Overwriting `firstPrefix[val]` when `val` appears again shrinks the interval to later occurrences and misses larger spans that contain more positive flowers. Only insert into `firstPrefix` the first time `val` is seen.
