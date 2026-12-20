## Prerequisites

- **Sorting** - Put the values in increasing order.
- **Arrays** - Visit every pair of neighboring elements.

---

## 1. Sort and Compare Neighbors

### Intuition

Suppose we pick values $a$ and $c$ and there is some $b$ between them. Since $a < b < c$, both $b-a$ and $c-b$ are strictly smaller than $c-a$. The pair $[a,c]$ cannot have the minimum difference.

This observation reduces the search to neighboring values in a sorted array. There are only $n-1$ such pairs. Scanning them from left to right also gives the order required for the answer.

For `arr = [8,2,10,-3,4,6]`, sorting gives `[-3,2,4,6,8,10]`. The gaps are `[5,2,2,2,2]`. Every gap after the first equals the minimum, so we return `[[2,4],[4,6],[6,8],[8,10]]`.

### Algorithm

1. Sort `arr` in ascending order.
2. Compute the smallest difference `arr[i] - arr[i - 1]` over all indices starting at `1`.
3. Scan these indices again. Whenever the difference equals the minimum, append `[arr[i - 1], arr[i]]` to the answer.
4. Return the collected pairs.

::tabs-start

```python
class Solution:
    def minimumAbsDifference(self, arr: List[int]) -> List[List[int]]:
        arr.sort()
        gap = min(arr[i] - arr[i - 1] for i in range(1, len(arr)))
        return [[a, b] for a, b in zip(arr, arr[1:]) if b - a == gap]
```

```java
class Solution {
    public List<List<Integer>> minimumAbsDifference(int[] arr) {
        Arrays.sort(arr);
        int gap = Integer.MAX_VALUE;
        for (int i = 1; i < arr.length; i++) {
            gap = Math.min(gap, arr[i] - arr[i - 1]);
        }
        List<List<Integer>> pairs = new ArrayList<>();
        for (int i = 1; i < arr.length; i++) {
            if (arr[i] - arr[i - 1] == gap) {
                pairs.add(Arrays.asList(arr[i - 1], arr[i]));
            }
        }
        return pairs;
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> minimumAbsDifference(vector<int>& arr) {
        sort(arr.begin(), arr.end());
        int gap = INT_MAX;
        for (int i = 1; i < arr.size(); ++i) {
            gap = min(gap, arr[i] - arr[i - 1]);
        }
        vector<vector<int>> pairs;
        for (int i = 1; i < arr.size(); ++i) {
            if (arr[i] - arr[i - 1] == gap) {
                pairs.push_back({arr[i - 1], arr[i]});
            }
        }
        return pairs;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number[][]}
     */
    minimumAbsDifference(arr) {
        arr.sort((a, b) => a - b);
        let gap = Infinity;
        for (let i = 1; i < arr.length; i++) {
            gap = Math.min(gap, arr[i] - arr[i - 1]);
        }
        const pairs = [];
        for (let i = 1; i < arr.length; i++) {
            if (arr[i] - arr[i - 1] === gap) {
                pairs.push([arr[i - 1], arr[i]]);
            }
        }
        return pairs;
    }
}
```

```csharp
public class Solution {
    public IList<IList<int>> MinimumAbsDifference(int[] arr) {
        Array.Sort(arr);
        int gap = int.MaxValue;
        for (int i = 1; i < arr.Length; i++) {
            gap = Math.Min(gap, arr[i] - arr[i - 1]);
        }
        var pairs = new List<IList<int>>();
        for (int i = 1; i < arr.Length; i++) {
            if (arr[i] - arr[i - 1] == gap) {
                pairs.Add(new int[] { arr[i - 1], arr[i] });
            }
        }
        return pairs;
    }
}
```

```go
func minimumAbsDifference(arr []int) [][]int {
    sort.Ints(arr)
    gap := arr[1] - arr[0]
    for i := 2; i < len(arr); i++ {
        if d := arr[i] - arr[i-1]; d < gap {
            gap = d
        }
    }
    pairs := [][]int{}
    for i := 1; i < len(arr); i++ {
        if arr[i]-arr[i-1] == gap {
            pairs = append(pairs, []int{arr[i-1], arr[i]})
        }
    }
    return pairs
}
```

```kotlin
class Solution {
    fun minimumAbsDifference(arr: IntArray): List<List<Int>> {
        arr.sort()
        var gap = Int.MAX_VALUE
        for (i in 1 until arr.size) {
            gap = minOf(gap, arr[i] - arr[i - 1])
        }
        val pairs = mutableListOf<List<Int>>()
        for (i in 1 until arr.size) {
            if (arr[i] - arr[i - 1] == gap) {
                pairs.add(listOf(arr[i - 1], arr[i]))
            }
        }
        return pairs
    }
}
```

```swift
class Solution {
    func minimumAbsDifference(_ arr: [Int]) -> [[Int]] {
        let a = arr.sorted()
        var gap = Int.max
        for i in 1..<a.count {
            gap = min(gap, a[i] - a[i - 1])
        }
        var pairs = [[Int]]()
        for i in 1..<a.count {
            if a[i] - a[i - 1] == gap {
                pairs.append([a[i - 1], a[i]])
            }
        }
        return pairs
    }
}
```

```rust
impl Solution {
    pub fn minimum_abs_difference(arr: Vec<i32>) -> Vec<Vec<i32>> {
        let mut arr = arr;
        arr.sort_unstable();
        let gap = arr.windows(2).map(|a| a[1] - a[0]).min().unwrap();
        arr.windows(2)
            .filter(|a| a[1] - a[0] == gap)
            .map(|a| a.to_vec())
            .collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number[][]}
     */
    minimumAbsDifference(arr: number[]): number[][] {
        arr.sort((a, b) => a - b);
        let gap = Infinity;
        for (let i = 1; i < arr.length; i++) {
            gap = Math.min(gap, arr[i] - arr[i - 1]);
        }
        const pairs = [];
        for (let i = 1; i < arr.length; i++) {
            if (arr[i] - arr[i - 1] === gap) {
                pairs.push([arr[i - 1], arr[i]]);
            }
        }
        return pairs;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity is $O(n \log n)$ for sorting, followed by two linear scans.
- Space complexity is $O(n)$ including the returned pairs. Auxiliary space depends on the sorting implementation and can also reach $O(n)$.

> Here $n$ is the length of `arr`.

---

## Common Pitfalls

### Skipping Overlapping Pairs

In `[2,4,6]`, the value `4` belongs to both answers. Advance by one position after a match so the second pair is checked too.

### Keeping Pairs From an Earlier Minimum

A smaller gap near the end can invalidate every pair found so far. Computing the final minimum before collecting pairs avoids having to clear the answer mid-scan.
