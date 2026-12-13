## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Fixed-Size Sliding Window** - Maintaining state across a contiguous subarray of fixed length `k` as it shifts one position at a time
- **Hash Maps** - Counting element frequencies and tracking the number of distinct keys in $O(1)$ average time
- **Frequency Arrays** - Replacing hash maps with direct-indexed arrays when element values fall within a small bounded range

---

## 1. Sliding Window (Hash Map)

### Intuition

Giving away `k` consecutive candies is equivalent to keeping every candy outside a contiguous window of length `k`. Instead of recomputing the unique flavors outside each window from scratch, we can maintain a frequency map of the **kept** candies.

We start by placing all candies after index `k - 1` into the map (corresponding to sharing the first `k` candies). As we shift the shared window one step to the right, the candy leaving the left edge of the shared window becomes kept again, while the candy entering the right edge of the shared window is given away. Updating these two counts lets us track the number of distinct kept flavors in $O(1)$ average time per step.

### Algorithm

1. Initialize an empty hash map `counts` to store the frequency of each kept flavor.
2. Iterate `i` from `k` to `n - 1` and increment `counts[candies[i]]` for every candy initially kept.
3. Set `res = len(counts)`. If `k == 0`, return `res` immediately.
4. For each `i` from `k` to `n - 1`:
    - Restore `candies[i - k]` (leaving the shared window) by incrementing `counts[candies[i - k]]`.
    - Remove `candies[i]` (entering the shared window) by decrementing `counts[candies[i]]`, deleting the key if its count reaches `0`.
    - Update `res = max(res, len(counts))`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def shareCandies(self, candies: List[int], k: int) -> int:
        counts = {}
        for i in range(k, len(candies)):
            flavor = candies[i]
            counts[flavor] = counts.get(flavor, 0) + 1

        res = len(counts)
        if k == 0:
            return res

        for i in range(k, len(candies)):
            add_flavor = candies[i - k]
            counts[add_flavor] = counts.get(add_flavor, 0) + 1

            rem_flavor = candies[i]
            counts[rem_flavor] -= 1
            if counts[rem_flavor] == 0:
                del counts[rem_flavor]

            res = max(res, len(counts))

        return res
```

```java
class Solution {
    public int shareCandies(int[] candies, int k) {
        Map<Integer, Integer> counts = new HashMap<>();
        for (int i = k; i < candies.length; i++) {
            counts.put(candies[i], counts.getOrDefault(candies[i], 0) + 1);
        }

        int res = counts.size();
        if (k == 0) {
            return res;
        }

        for (int i = k; i < candies.length; i++) {
            int addFlavor = candies[i - k];
            counts.put(addFlavor, counts.getOrDefault(addFlavor, 0) + 1);

            int remFlavor = candies[i];
            int updated = counts.get(remFlavor) - 1;
            if (updated == 0) {
                counts.remove(remFlavor);
            } else {
                counts.put(remFlavor, updated);
            }

            res = Math.max(res, counts.size());
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int shareCandies(vector<int>& candies, int k) {
        unordered_map<int, int> counts;
        int n = candies.size();
        for (int i = k; i < n; i++) {
            counts[candies[i]]++;
        }

        int res = counts.size();
        if (k == 0) {
            return res;
        }

        for (int i = k; i < n; i++) {
            counts[candies[i - k]]++;

            int remFlavor = candies[i];
            if (--counts[remFlavor] == 0) {
                counts.erase(remFlavor);
            }

            res = max(res, (int)counts.size());
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} candies
     * @param {number} k
     * @return {number}
     */
    shareCandies(candies, k) {
        const counts = new Map();
        for (let i = k; i < candies.length; i++) {
            counts.set(candies[i], (counts.get(candies[i]) || 0) + 1);
        }

        let res = counts.size;
        if (k === 0) {
            return res;
        }

        for (let i = k; i < candies.length; i++) {
            const addFlavor = candies[i - k];
            counts.set(addFlavor, (counts.get(addFlavor) || 0) + 1);

            const remFlavor = candies[i];
            const updated = counts.get(remFlavor) - 1;
            if (updated === 0) {
                counts.delete(remFlavor);
            } else {
                counts.set(remFlavor, updated);
            }

            res = Math.max(res, counts.size);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int ShareCandies(int[] candies, int k) {
        var counts = new Dictionary<int, int>();
        for (int i = k; i < candies.Length; i++) {
            counts[candies[i]] = counts.GetValueOrDefault(candies[i], 0) + 1;
        }

        int res = counts.Count;
        if (k == 0) {
            return res;
        }

        for (int i = k; i < candies.Length; i++) {
            int addFlavor = candies[i - k];
            counts[addFlavor] = counts.GetValueOrDefault(addFlavor, 0) + 1;

            int remFlavor = candies[i];
            counts[remFlavor]--;
            if (counts[remFlavor] == 0) {
                counts.Remove(remFlavor);
            }

            res = Math.Max(res, counts.Count);
        }

        return res;
    }
}
```

```go
func shareCandies(candies []int, k int) int {
    counts := make(map[int]int)
    for i := k; i < len(candies); i++ {
        counts[candies[i]]++
    }

    res := len(counts)
    if k == 0 {
        return res
    }

    for i := k; i < len(candies); i++ {
        counts[candies[i-k]]++

        remFlavor := candies[i]
        counts[remFlavor]--
        if counts[remFlavor] == 0 {
            delete(counts, remFlavor)
        }

        if len(counts) > res {
            res = len(counts)
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun shareCandies(candies: IntArray, k: Int): Int {
        val counts = HashMap<Int, Int>()
        for (i in k until candies.size) {
            counts[candies[i]] = (counts[candies[i]] ?: 0) + 1
        }

        var res = counts.size
        if (k == 0) {
            return res
        }

        for (i in k until candies.size) {
            val addFlavor = candies[i - k]
            counts[addFlavor] = (counts[addFlavor] ?: 0) + 1

            val remFlavor = candies[i]
            val updated = counts[remFlavor]!! - 1
            if (updated == 0) {
                counts.remove(remFlavor)
            } else {
                counts[remFlavor] = updated
            }

            res = maxOf(res, counts.size)
        }

        return res
    }
}
```

```swift
class Solution {
    func shareCandies(_ candies: [Int], _ k: Int) -> Int {
        var counts = [Int: Int]()
        for i in k..<candies.count {
            counts[candies[i], default: 0] += 1
        }

        var res = counts.count
        if k == 0 {
            return res
        }

        for i in k..<candies.count {
            let addFlavor = candies[i - k]
            counts[addFlavor, default: 0] += 1

            let remFlavor = candies[i]
            if let current = counts[remFlavor] {
                if current == 1 {
                    counts.removeValue(forKey: remFlavor)
                } else {
                    counts[remFlavor] = current - 1
                }
            }

            res = max(res, counts.count)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn share_candies(candies: Vec<i32>, k: i32) -> i32 {
        let k = k as usize;
        let mut counts: HashMap<i32, i32> = HashMap::new();
        for &flavor in &candies[k..] {
            *counts.entry(flavor).or_insert(0) += 1;
        }

        let mut res = counts.len();
        if k == 0 {
            return res as i32;
        }

        for i in k..candies.len() {
            *counts.entry(candies[i - k]).or_insert(0) += 1;

            let rem_flavor = candies[i];
            if let Some(c) = counts.get_mut(&rem_flavor) {
                *c -= 1;
                if *c == 0 {
                    counts.remove(&rem_flavor);
                }
            }

            res = res.max(counts.len());
        }

        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} candies
     * @param {number} k
     * @return {number}
     */
    shareCandies(candies: number[], k: number): number {
        const counts = new Map<number, number>();
        for (let i = k; i < candies.length; i++) {
            counts.set(candies[i], (counts.get(candies[i]) || 0) + 1);
        }

        let res = counts.size;
        if (k === 0) {
            return res;
        }

        for (let i = k; i < candies.length; i++) {
            const addFlavor = candies[i - k];
            counts.set(addFlavor, (counts.get(addFlavor) || 0) + 1);

            const remFlavor = candies[i];
            const updated = counts.get(remFlavor)! - 1;
            if (updated === 0) {
                counts.delete(remFlavor);
            } else {
                counts.set(remFlavor, updated);
            }

            res = Math.max(res, counts.size);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(u)$

> Where $n$ is the length of `candies` and $u \le n$ is the number of distinct flavors in `candies`.

---

## 2. Sliding Window (Frequency Array)

### Intuition

Because every flavor value is a positive integer bounded by `100000`, we can replace the hash map with a direct-indexed integer array `counts` sized to `maxFlavor + 1`. Rather than inserting and deleting keys, we maintain a `distinct` counter that increments whenever a flavor's frequency transitions from `0` to `1` and decrements whenever it drops from `1` to `0`. This eliminates hashing overhead and gives better cache locality.

### Algorithm

1. If `candies` is empty, return `0`.
2. Find `maxFlavor`, the largest value in `candies`, and allocate an integer array `counts` of length `maxFlavor + 1` initialized to `0`.
3. Initialize `distinct = 0`. For `i` from `k` to `n - 1`:
    - If `counts[candies[i]] == 0`, increment `distinct`.
    - Increment `counts[candies[i]]`.
4. Set `res = distinct`. If `k == 0`, return `res`.
5. For `i` from `k` to `n - 1`:
    - Restore `addFlavor = candies[i - k]`: if `counts[addFlavor] == 0`, increment `distinct`, then increment `counts[addFlavor]`.
    - Remove `remFlavor = candies[i]`: decrement `counts[remFlavor]`, and if it becomes `0`, decrement `distinct`.
    - Update `res = max(res, distinct)`.
6. Return `res`.

::tabs-start

```python
class Solution:
    def shareCandies(self, candies: List[int], k: int) -> int:
        if not candies:
            return 0

        max_flavor = max(candies)
        counts = [0] * (max_flavor + 1)
        distinct = 0
        for i in range(k, len(candies)):
            flavor = candies[i]
            if counts[flavor] == 0:
                distinct += 1
            counts[flavor] += 1

        res = distinct
        if k == 0:
            return res

        for i in range(k, len(candies)):
            add_flavor = candies[i - k]
            if counts[add_flavor] == 0:
                distinct += 1
            counts[add_flavor] += 1

            rem_flavor = candies[i]
            counts[rem_flavor] -= 1
            if counts[rem_flavor] == 0:
                distinct -= 1

            res = max(res, distinct)

        return res
```

```java
class Solution {
    public int shareCandies(int[] candies, int k) {
        if (candies.length == 0) {
            return 0;
        }

        int maxFlavor = 0;
        for (int flavor : candies) {
            if (flavor > maxFlavor) {
                maxFlavor = flavor;
            }
        }

        int[] counts = new int[maxFlavor + 1];
        int distinct = 0;
        for (int i = k; i < candies.length; i++) {
            if (counts[candies[i]]++ == 0) {
                distinct++;
            }
        }

        int res = distinct;
        if (k == 0) {
            return res;
        }

        for (int i = k; i < candies.length; i++) {
            if (counts[candies[i - k]]++ == 0) {
                distinct++;
            }
            if (--counts[candies[i]] == 0) {
                distinct--;
            }
            res = Math.max(res, distinct);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int shareCandies(vector<int>& candies, int k) {
        if (candies.empty()) {
            return 0;
        }

        int maxFlavor = *max_element(candies.begin(), candies.end());
        vector<int> counts(maxFlavor + 1, 0);
        int n = candies.size();
        int distinct = 0;

        for (int i = k; i < n; i++) {
            if (counts[candies[i]]++ == 0) {
                distinct++;
            }
        }

        int res = distinct;
        if (k == 0) {
            return res;
        }

        for (int i = k; i < n; i++) {
            if (counts[candies[i - k]]++ == 0) {
                distinct++;
            }
            if (--counts[candies[i]] == 0) {
                distinct--;
            }
            res = max(res, distinct);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} candies
     * @param {number} k
     * @return {number}
     */
    shareCandies(candies, k) {
        if (candies.length === 0) {
            return 0;
        }

        let maxFlavor = 0;
        for (const flavor of candies) {
            if (flavor > maxFlavor) {
                maxFlavor = flavor;
            }
        }

        const counts = new Int32Array(maxFlavor + 1);
        let distinct = 0;
        for (let i = k; i < candies.length; i++) {
            if (counts[candies[i]]++ === 0) {
                distinct++;
            }
        }

        let res = distinct;
        if (k === 0) {
            return res;
        }

        for (let i = k; i < candies.length; i++) {
            if (counts[candies[i - k]]++ === 0) {
                distinct++;
            }
            if (--counts[candies[i]] === 0) {
                distinct--;
            }
            res = Math.max(res, distinct);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int ShareCandies(int[] candies, int k) {
        if (candies.Length == 0) {
            return 0;
        }

        int maxFlavor = 0;
        foreach (int flavor in candies) {
            if (flavor > maxFlavor) {
                maxFlavor = flavor;
            }
        }

        int[] counts = new int[maxFlavor + 1];
        int distinct = 0;
        for (int i = k; i < candies.Length; i++) {
            if (counts[candies[i]]++ == 0) {
                distinct++;
            }
        }

        int res = distinct;
        if (k == 0) {
            return res;
        }

        for (int i = k; i < candies.Length; i++) {
            if (counts[candies[i - k]]++ == 0) {
                distinct++;
            }
            if (--counts[candies[i]] == 0) {
                distinct--;
            }
            res = Math.Max(res, distinct);
        }

        return res;
    }
}
```

```go
func shareCandies(candies []int, k int) int {
    if len(candies) == 0 {
        return 0
    }

    maxFlavor := 0
    for _, flavor := range candies {
        if flavor > maxFlavor {
            maxFlavor = flavor
        }
    }

    counts := make([]int, maxFlavor+1)
    distinct := 0
    for i := k; i < len(candies); i++ {
        if counts[candies[i]] == 0 {
            distinct++
        }
        counts[candies[i]]++
    }

    res := distinct
    if k == 0 {
        return res
    }

    for i := k; i < len(candies); i++ {
        addFlavor := candies[i-k]
        if counts[addFlavor] == 0 {
            distinct++
        }
        counts[addFlavor]++

        remFlavor := candies[i]
        counts[remFlavor]--
        if counts[remFlavor] == 0 {
            distinct--
        }

        if distinct > res {
            res = distinct
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun shareCandies(candies: IntArray, k: Int): Int {
        if (candies.isEmpty()) {
            return 0
        }

        var maxFlavor = 0
        for (flavor in candies) {
            if (flavor > maxFlavor) {
                maxFlavor = flavor
            }
        }

        val counts = IntArray(maxFlavor + 1)
        var distinct = 0
        for (i in k until candies.size) {
            if (counts[candies[i]]++ == 0) {
                distinct++
            }
        }

        var res = distinct
        if (k == 0) {
            return res
        }

        for (i in k until candies.size) {
            if (counts[candies[i - k]]++ == 0) {
                distinct++
            }
            if (--counts[candies[i]] == 0) {
                distinct--
            }
            res = maxOf(res, distinct)
        }

        return res
    }
}
```

```swift
class Solution {
    func shareCandies(_ candies: [Int], _ k: Int) -> Int {
        if candies.isEmpty {
            return 0
        }

        var maxFlavor = 0
        for flavor in candies {
            if flavor > maxFlavor {
                maxFlavor = flavor
            }
        }

        var counts = [Int](repeating: 0, count: maxFlavor + 1)
        var distinct = 0
        for i in k..<candies.count {
            let flavor = candies[i]
            if counts[flavor] == 0 {
                distinct += 1
            }
            counts[flavor] += 1
        }

        var res = distinct
        if k == 0 {
            return res
        }

        for i in k..<candies.count {
            let addFlavor = candies[i - k]
            if counts[addFlavor] == 0 {
                distinct += 1
            }
            counts[addFlavor] += 1

            let remFlavor = candies[i]
            counts[remFlavor] -= 1
            if counts[remFlavor] == 0 {
                distinct -= 1
            }

            res = max(res, distinct)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn share_candies(candies: Vec<i32>, k: i32) -> i32 {
        if candies.is_empty() {
            return 0;
        }

        let k = k as usize;
        let max_flavor = *candies.iter().max().unwrap() as usize;
        let mut counts = vec![0; max_flavor + 1];
        let mut distinct = 0;

        for &flavor in &candies[k..] {
            let f = flavor as usize;
            if counts[f] == 0 {
                distinct += 1;
            }
            counts[f] += 1;
        }

        let mut res = distinct;
        if k == 0 {
            return res;
        }

        for i in k..candies.len() {
            let add_flavor = candies[i - k] as usize;
            if counts[add_flavor] == 0 {
                distinct += 1;
            }
            counts[add_flavor] += 1;

            let rem_flavor = candies[i] as usize;
            counts[rem_flavor] -= 1;
            if counts[rem_flavor] == 0 {
                distinct -= 1;
            }

            res = res.max(distinct);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} candies
     * @param {number} k
     * @return {number}
     */
    shareCandies(candies: number[], k: number): number {
        if (candies.length === 0) {
            return 0;
        }

        let maxFlavor = 0;
        for (const flavor of candies) {
            if (flavor > maxFlavor) {
                maxFlavor = flavor;
            }
        }

        const counts = new Int32Array(maxFlavor + 1);
        let distinct = 0;
        for (let i = k; i < candies.length; i++) {
            if (counts[candies[i]]++ === 0) {
                distinct++;
            }
        }

        let res = distinct;
        if (k === 0) {
            return res;
        }

        for (let i = k; i < candies.length; i++) {
            if (counts[candies[i - k]]++ === 0) {
                distinct++;
            }
            if (--counts[candies[i]] === 0) {
                distinct--;
            }
            res = Math.max(res, distinct);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(m)$

> Where $n$ is the length of `candies` and $m$ is the maximum flavor value in `candies`.

---

## Common Pitfalls

### Tracking the Shared Window Instead of the Kept Candies

A common mistake is counting unique flavors inside the window of length `k` and trying to subtract that from the total number of unique flavors. That fails because a flavor inside the shared window may also appear outside it, so sharing it does not reduce your distinct count unless you give away every copy of that flavor. Always maintain frequencies of the kept candies outside the window.

### Forgetting to Handle `k == 0` or Empty Input

When `candies` is empty, calling `max(candies)` or indexing into the array causes a runtime error. Similarly, when `k == 0`, no candy is shared and the answer is simply the total number of distinct flavors; handling `k == 0` early avoids degenerate index arithmetic where `i - k` equals `i`.

### Leaving Zero-Count Entries in the Hash Map

When using `counts.size` (or `len(counts)`) to measure the number of distinct kept flavors, decrementing a flavor's count to `0` without deleting its key inflates the reported size. Always remove a key as soon as its count reaches `0`, or track a separate `distinct` counter.
