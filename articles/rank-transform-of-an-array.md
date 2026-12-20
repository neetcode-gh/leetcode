## Prerequisites

- **Sorting** - Process distinct values from smallest to largest.
- **Hash Maps** - Associate each original value with its rank.

---

## 1. Sort and Assign Ranks

### Intuition

A value's rank is one plus the number of **distinct** values smaller than it. Every copy of the same number therefore needs the same answer. We can compute that answer once per value and look it up wherever the value occurs.

Consider `arr = [7,-4,7,0,-1]`. In increasing order, the distinct values are `[-4,-1,0,7]`. They receive ranks `1`, `2`, `3`, and `4` respectively. Reading the original array again gives `[4,1,4,3,2]`. The two copies of `7` both receive rank `4`.

### Algorithm

1. Make a sorted copy of the values. Removing duplicates before sorting is optional.
2. Scan the sorted values. For each value without a rank, assign it one plus the current number of entries in the rank map.
3. Visit the original positions in order and replace each value with its rank.
4. Return the resulting array. An empty input naturally yields an empty result.

::tabs-start

```python
class Solution:
    def arrayRankTransform(self, arr: List[int]) -> List[int]:
        rank = {v: i for i, v in enumerate(sorted(set(arr)), 1)}
        return [rank[v] for v in arr]
```

```java
class Solution {
    public int[] arrayRankTransform(int[] arr) {
        int[] sorted = arr.clone();
        Arrays.sort(sorted);
        Map<Integer, Integer> rank = new HashMap<>();
        for (int v : sorted) {
            rank.putIfAbsent(v, rank.size() + 1);
        }
        for (int i = 0; i < arr.length; i++) {
            arr[i] = rank.get(arr[i]);
        }
        return arr;
    }
}
```

```cpp
class Solution {
public:
    vector<int> arrayRankTransform(vector<int>& arr) {
        vector<int> sorted = arr;
        sort(sorted.begin(), sorted.end());
        unordered_map<int, int> rank;
        for (int v : sorted) {
            rank.emplace(v, rank.size() + 1);
        }
        for (int& v : arr) v = rank.at(v);
        return arr;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number[]}
     */
    arrayRankTransform(arr) {
        const sorted = [...new Set(arr)].sort((a, b) => a - b);
        const rank = new Map();
        sorted.forEach((v, i) => rank.set(v, i + 1));
        return arr.map(v => rank.get(v));
    }
}
```

```csharp
public class Solution {
    public int[] ArrayRankTransform(int[] arr) {
        int[] sorted = (int[])arr.Clone();
        Array.Sort(sorted);
        var rank = new Dictionary<int, int>();
        foreach (int v in sorted) {
            if (!rank.ContainsKey(v)) rank[v] = rank.Count + 1;
        }
        for (int i = 0; i < arr.Length; i++) {
            arr[i] = rank[arr[i]];
        }
        return arr;
    }
}
```

```go
func arrayRankTransform(arr []int) []int {
    sorted := append([]int(nil), arr...)
    sort.Ints(sorted)
    rank := make(map[int]int)
    for _, v := range sorted {
        if rank[v] == 0 {
            rank[v] = len(rank) + 1
        }
    }
    for i, v := range arr {
        arr[i] = rank[v]
    }
    return arr
}
```

```kotlin
class Solution {
    fun arrayRankTransform(arr: IntArray): IntArray {
        val rank = mutableMapOf<Int, Int>()
        for (v in arr.sorted()) {
            rank.putIfAbsent(v, rank.size + 1)
        }
        return IntArray(arr.size) { rank.getValue(arr[it]) }
    }
}
```

```swift
class Solution {
    func arrayRankTransform(_ arr: [Int]) -> [Int] {
        let sorted = Set(arr).sorted()
        var rank = [Int: Int]()
        for (i, value) in sorted.enumerated() {
            rank[value] = i + 1
        }
        return arr.map { rank[$0]! }
    }
}
```

```rust
impl Solution {
    pub fn array_rank_transform(arr: Vec<i32>) -> Vec<i32> {
        let mut sorted = arr.clone();
        sorted.sort_unstable();
        sorted.dedup();
        let rank: HashMap<i32, i32> = sorted.into_iter().enumerate()
            .map(|(i, x)| (x, i as i32 + 1)).collect();
        arr.iter().map(|v| rank[v]).collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number[]}
     */
    arrayRankTransform(arr: number[]): number[] {
        const sorted = [...new Set(arr)].sort((a, b) => a - b);
        const rank = new Map();
        sorted.forEach((v, i) => rank.set(v, i + 1));
        return arr.map(v => rank.get(v));
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity is $O(n \log n)$ in the worst case for sorting. The hash map requires $O(n)$ expected work across all lookups and insertions.
- Space complexity is $O(n)$ for the sorted values and rank map.

> Here $n$ is the length of `arr`. Deduplicating first can reduce the sorting step to $O(d \log d)$ for $d$ distinct values.

---

## Common Pitfalls

### Leaving Gaps in the Ranks

Assigning each sorted position its one-based index would give `[5,5,9]` the ranks `[1,2,3]`. Advance the rank only when the value changes, giving `[1,1,2]`.

### Losing the Original Order

If we sort the only copy of the array, we lose the order in which ranks must be returned. Keep a separate sorted collection until the map is complete.
