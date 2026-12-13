## Prerequisites

Before attempting this problem, you should be comfortable with:

- **String Parsing** - Converting formatted `HH:MM` timestamps into integer minute offsets
- **Sorting** - Ordering timestamps so that the closest pair appears adjacent
- **Bucket Sort & Pigeonhole Principle** - Exploiting a small fixed domain of $1440$ minutes per day to eliminate sorting

---

## 1. Sorting

### Intuition

Comparing timestamps directly as strings is awkward when computing minute differences, so we first convert each `HH:MM` entry into the number of minutes elapsed since `00:00`, namely `hours * 60 + minutes` (an integer from `0` to `1439`).

Once these minute values are sorted in ascending order, the smallest difference between any two entries must occur either between two adjacent values `minutes[i] - minutes[i - 1]` or across midnight between the latest and earliest times, which has circular distance `1440 + minutes[0] - minutes[-1]`.

### Algorithm

1. Parse every timestamp in `timePoints` into total minutes since midnight and store them in an array `minutes`.
2. Sort `minutes` in non-decreasing order.
3. Initialize `res = 1440 + minutes[0] - minutes[n - 1]` to account for the wrap-around distance across midnight.
4. Iterate `i` from `1` to `n - 1`, updating `res = min(res, minutes[i] - minutes[i - 1])`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def findMinDifference(self, timePoints: List[str]) -> int:
        minutes = sorted(int(t[:2]) * 60 + int(t[3:]) for t in timePoints)
        res = 1440 + minutes[0] - minutes[-1]
        for i in range(1, len(minutes)):
            res = min(res, minutes[i] - minutes[i - 1])
        return res
```

```java
public class Solution {
    public int findMinDifference(String[] timePoints) {
        int n = timePoints.length;
        int[] minutes = new int[n];
        for (int i = 0; i < n; i++) {
            minutes[i] = Integer.parseInt(timePoints[i].substring(0, 2)) * 60
                + Integer.parseInt(timePoints[i].substring(3));
        }
        Arrays.sort(minutes);
        int res = 1440 + minutes[0] - minutes[n - 1];
        for (int i = 1; i < n; i++) {
            res = Math.min(res, minutes[i] - minutes[i - 1]);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int findMinDifference(vector<string>& timePoints) {
        vector<int> minutes;
        minutes.reserve(timePoints.size());
        for (const string& t : timePoints) {
            minutes.push_back(stoi(t.substr(0, 2)) * 60 + stoi(t.substr(3)));
        }
        sort(minutes.begin(), minutes.end());
        int res = 1440 + minutes.front() - minutes.back();
        for (size_t i = 1; i < minutes.size(); i++) {
            res = min(res, minutes[i] - minutes[i - 1]);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} timePoints
     * @return {number}
     */
    findMinDifference(timePoints) {
        const minutes = timePoints
            .map(t => Number(t.slice(0, 2)) * 60 + Number(t.slice(3)))
            .sort((a, b) => a - b);
        let res = 1440 + minutes[0] - minutes[minutes.length - 1];
        for (let i = 1; i < minutes.length; i++) {
            res = Math.min(res, minutes[i] - minutes[i - 1]);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int FindMinDifference(string[] timePoints) {
        int n = timePoints.Length;
        int[] minutes = new int[n];
        for (int i = 0; i < n; i++) {
            minutes[i] = int.Parse(timePoints[i].Substring(0, 2)) * 60
                + int.Parse(timePoints[i].Substring(3));
        }
        Array.Sort(minutes);
        int res = 1440 + minutes[0] - minutes[n - 1];
        for (int i = 1; i < n; i++) {
            res = Math.Min(res, minutes[i] - minutes[i - 1]);
        }
        return res;
    }
}
```

```go
func findMinDifference(timePoints []string) int {
    n := len(timePoints)
    minutes := make([]int, n)
    for i, t := range timePoints {
        minutes[i] = int(t[0]-'0')*600 + int(t[1]-'0')*60 + int(t[3]-'0')*10 + int(t[4]-'0')
    }
    sort.Ints(minutes)
    res := 1440 + minutes[0] - minutes[n-1]
    for i := 1; i < n; i++ {
        if diff := minutes[i] - minutes[i-1]; diff < res {
            res = diff
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun findMinDifference(timePoints: Array<String>): Int {
        val minutes = IntArray(timePoints.size) { i ->
            timePoints[i].substring(0, 2).toInt() * 60 + timePoints[i].substring(3).toInt()
        }
        minutes.sort()
        var res = 1440 + minutes[0] - minutes[minutes.size - 1]
        for (i in 1 until minutes.size) {
            res = minOf(res, minutes[i] - minutes[i - 1])
        }
        return res
    }
}
```

```swift
class Solution {
    func findMinDifference(_ timePoints: [String]) -> Int {
        let minutes = timePoints.map { t -> Int in
            let parts = t.split(separator: ":")
            return Int(parts[0])! * 60 + Int(parts[1])!
        }.sorted()
        var res = 1440 + minutes[0] - minutes[minutes.count - 1]
        for i in 1..<minutes.count {
            res = min(res, minutes[i] - minutes[i - 1])
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn find_min_difference(timePoints: Vec<String>) -> i32 {
        let mut minutes: Vec<i32> = timePoints
            .iter()
            .map(|t| t[..2].parse::<i32>().unwrap() * 60 + t[3..].parse::<i32>().unwrap())
            .collect();
        minutes.sort_unstable();
        let mut res = 1440 + minutes[0] - minutes[minutes.len() - 1];
        for i in 1..minutes.len() {
            res = res.min(minutes[i] - minutes[i - 1]);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} timePoints
     * @return {number}
     */
    findMinDifference(timePoints: string[]): number {
        const minutes = timePoints
            .map(t => Number(t.slice(0, 2)) * 60 + Number(t.slice(3)))
            .sort((a, b) => a - b);
        let res = 1440 + minutes[0] - minutes[minutes.length - 1];
        for (let i = 1; i < minutes.length; i++) {
            res = Math.min(res, minutes[i] - minutes[i - 1]);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `timePoints`.

---

## 2. Bucket Sort

### Intuition

There are only $24 \times 60 = 1440$ distinct timestamps on a 24-hour clock. By the Pigeonhole Principle, if `timePoints` contains more than `1440` entries, at least two must be identical, so the minimum difference is immediately `0`.

Otherwise, we can mark each timestamp in a boolean bucket array `seen` of length `1440`. If any minute is already marked, we have a duplicate and return `0`. Scanning the `1440` buckets in ascending order visits the timestamps in sorted order without comparison sorting.

### Algorithm

1. If `timePoints.length > 1440`, return `0`.
2. Create a boolean array `seen` of size `1440`, initialized to `false`.
3. For each timestamp in `timePoints`:
    - Convert it to `m = hours * 60 + minutes`.
    - If `seen[m]` is already `true`, return `0`.
    - Set `seen[m] = true`.
4. Scan `m` from `0` to `1439`, tracking the `first` seen minute, the `prev` seen minute, and the minimum gap `res = 1440`:
    - Whenever `seen[m]` is `true`:
        - If `prev != -1`, update `res = min(res, m - prev)`.
        - Else record `first = m`.
        - Set `prev = m`.
5. Finally, compare `res` against the wrap-around gap `1440 - prev + first` and return the smaller value.

::tabs-start

```python
class Solution:
    def findMinDifference(self, timePoints: List[str]) -> int:
        if len(timePoints) > 1440:
            return 0

        seen = [False] * 1440
        for t in timePoints:
            m = int(t[:2]) * 60 + int(t[3:])
            if seen[m]:
                return 0
            seen[m] = True

        first = prev = -1
        res = 1440
        for m in range(1440):
            if seen[m]:
                if prev != -1:
                    res = min(res, m - prev)
                else:
                    first = m
                prev = m

        return min(res, 1440 - prev + first)
```

```java
public class Solution {
    public int findMinDifference(String[] timePoints) {
        if (timePoints.length > 1440) {
            return 0;
        }

        boolean[] seen = new boolean[1440];
        for (String t : timePoints) {
            int m = Integer.parseInt(t.substring(0, 2)) * 60
                + Integer.parseInt(t.substring(3));
            if (seen[m]) {
                return 0;
            }
            seen[m] = true;
        }

        int first = -1, prev = -1, res = 1440;
        for (int m = 0; m < 1440; m++) {
            if (seen[m]) {
                if (prev != -1) {
                    res = Math.min(res, m - prev);
                } else {
                    first = m;
                }
                prev = m;
            }
        }
        return Math.min(res, 1440 - prev + first);
    }
}
```

```cpp
class Solution {
public:
    int findMinDifference(vector<string>& timePoints) {
        if (timePoints.size() > 1440) {
            return 0;
        }

        bool seen[1440] = {false};
        for (const string& t : timePoints) {
            int m = stoi(t.substr(0, 2)) * 60 + stoi(t.substr(3));
            if (seen[m]) {
                return 0;
            }
            seen[m] = true;
        }

        int first = -1, prev = -1, res = 1440;
        for (int m = 0; m < 1440; m++) {
            if (seen[m]) {
                if (prev != -1) {
                    res = min(res, m - prev);
                } else {
                    first = m;
                }
                prev = m;
            }
        }
        return min(res, 1440 - prev + first);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} timePoints
     * @return {number}
     */
    findMinDifference(timePoints) {
        if (timePoints.length > 1440) {
            return 0;
        }

        const seen = new Array(1440).fill(false);
        for (const t of timePoints) {
            const m = Number(t.slice(0, 2)) * 60 + Number(t.slice(3));
            if (seen[m]) {
                return 0;
            }
            seen[m] = true;
        }

        let first = -1,
            prev = -1,
            res = 1440;
        for (let m = 0; m < 1440; m++) {
            if (seen[m]) {
                if (prev !== -1) {
                    res = Math.min(res, m - prev);
                } else {
                    first = m;
                }
                prev = m;
            }
        }
        return Math.min(res, 1440 - prev + first);
    }
}
```

```csharp
public class Solution {
    public int FindMinDifference(string[] timePoints) {
        if (timePoints.Length > 1440) {
            return 0;
        }

        bool[] seen = new bool[1440];
        foreach (string t in timePoints) {
            int m = int.Parse(t.Substring(0, 2)) * 60
                + int.Parse(t.Substring(3));
            if (seen[m]) {
                return 0;
            }
            seen[m] = true;
        }

        int first = -1, prev = -1, res = 1440;
        for (int m = 0; m < 1440; m++) {
            if (seen[m]) {
                if (prev != -1) {
                    res = Math.Min(res, m - prev);
                } else {
                    first = m;
                }
                prev = m;
            }
        }
        return Math.Min(res, 1440 - prev + first);
    }
}
```

```go
func findMinDifference(timePoints []string) int {
    _ = sort.Ints
    if len(timePoints) > 1440 {
        return 0
    }

    var seen [1440]bool
    for _, t := range timePoints {
        m := int(t[0]-'0')*600 + int(t[1]-'0')*60 + int(t[3]-'0')*10 + int(t[4]-'0')
        if seen[m] {
            return 0
        }
        seen[m] = true
    }

    first, prev, res := -1, -1, 1440
    for m := 0; m < 1440; m++ {
        if seen[m] {
            if prev != -1 {
                if m-prev < res {
                    res = m - prev
                }
            } else {
                first = m
            }
            prev = m
        }
    }
    if wrap := 1440 - prev + first; wrap < res {
        res = wrap
    }
    return res
}
```

```kotlin
class Solution {
    fun findMinDifference(timePoints: Array<String>): Int {
        if (timePoints.size > 1440) {
            return 0
        }

        val seen = BooleanArray(1440)
        for (t in timePoints) {
            val m = t.substring(0, 2).toInt() * 60 + t.substring(3).toInt()
            if (seen[m]) {
                return 0
            }
            seen[m] = true
        }

        var first = -1
        var prev = -1
        var res = 1440
        for (m in 0 until 1440) {
            if (seen[m]) {
                if (prev != -1) {
                    res = minOf(res, m - prev)
                } else {
                    first = m
                }
                prev = m
            }
        }
        return minOf(res, 1440 - prev + first)
    }
}
```

```swift
class Solution {
    func findMinDifference(_ timePoints: [String]) -> Int {
        if timePoints.count > 1440 {
            return 0
        }

        var seen = Array(repeating: false, count: 1440)
        for t in timePoints {
            let parts = t.split(separator: ":")
            let m = Int(parts[0])! * 60 + Int(parts[1])!
            if seen[m] {
                return 0
            }
            seen[m] = true
        }

        var first = -1, prev = -1, res = 1440
        for m in 0..<1440 {
            if seen[m] {
                if prev != -1 {
                    res = min(res, m - prev)
                } else {
                    first = m
                }
                prev = m
            }
        }
        return min(res, 1440 - prev + first)
    }
}
```

```rust
impl Solution {
    pub fn find_min_difference(timePoints: Vec<String>) -> i32 {
        if timePoints.len() > 1440 {
            return 0;
        }

        let mut seen = [false; 1440];
        for t in &timePoints {
            let m = (t[..2].parse::<usize>().unwrap()) * 60 + t[3..].parse::<usize>().unwrap();
            if seen[m] {
                return 0;
            }
            seen[m] = true;
        }

        let (mut first, mut prev, mut res) = (-1i32, -1i32, 1440i32);
        for m in 0..1440 {
            if seen[m] {
                let m_i32 = m as i32;
                if prev != -1 {
                    res = res.min(m_i32 - prev);
                } else {
                    first = m_i32;
                }
                prev = m_i32;
            }
        }
        res.min(1440 - prev + first)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} timePoints
     * @return {number}
     */
    findMinDifference(timePoints: string[]): number {
        if (timePoints.length > 1440) {
            return 0;
        }

        const seen = new Array<boolean>(1440).fill(false);
        for (const t of timePoints) {
            const m = Number(t.slice(0, 2)) * 60 + Number(t.slice(3));
            if (seen[m]) {
                return 0;
            }
            seen[m] = true;
        }

        let first = -1,
            prev = -1,
            res = 1440;
        for (let m = 0; m < 1440; m++) {
            if (seen[m]) {
                if (prev !== -1) {
                    res = Math.min(res, m - prev);
                } else {
                    first = m;
                }
                prev = m;
            }
        }
        return Math.min(res, 1440 - prev + first);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(M)$
- Space complexity: $O(M)$

> Where $M = 1440$ is the number of distinct minutes in a day. Because of the early Pigeonhole Principle check, at most $1440$ entries are parsed, giving effectively $O(1)$ time and space complexity.

---

## Common Pitfalls

### Forgetting the Wrap-Around Difference Across Midnight

Because clocks are circular, `"23:59"` and `"00:00"` are only `1` minute apart even though they sit at opposite ends of the sorted list. Always check `1440 + first - last` in addition to adjacent differences in sorted order.

### Overlooking Duplicate Timestamps in Bucket Sort

If two entries represent the exact same time, marking `seen[m] = true` without first checking whether `seen[m]` is already `true` collapses them into a single bucket and misses the `0`-minute difference. Always return `0` immediately upon encountering a minute that is already marked.
