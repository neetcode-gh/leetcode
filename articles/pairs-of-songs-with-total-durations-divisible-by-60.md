## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Modular Arithmetic** - A sum is divisible by `60` exactly when the two remainders add up to `0` or `60`
- **Frequency Counting** - Tracking how many earlier songs have each remainder
- **Counting Pairs in One Pass** - Adding the matches seen so far for each new element instead of checking all pairs

---

## 1. Brute Force

### Intuition

The most direct approach is to check every pair of songs `(i, j)` with `i < j` and count the pairs whose total length is divisible by `60`. There are about $n^2 / 2$ pairs, and each check is a single addition and a modulo.

### Algorithm

1. Initialize `res = 0`.
2. For each `i` from `0` to `n - 1`, and for each `j` from `i + 1` to `n - 1`:
    - If `(time[i] + time[j]) % 60 == 0`, increment `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def numPairsDivisibleBy60(self, time: List[int]) -> int:
        n = len(time)
        res = 0

        for i in range(n):
            for j in range(i + 1, n):
                if (time[i] + time[j]) % 60 == 0:
                    res += 1

        return res
```

```java
public class Solution {
    public int numPairsDivisibleBy60(int[] time) {
        int n = time.length;
        int res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if ((time[i] + time[j]) % 60 == 0) {
                    res++;
                }
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int numPairsDivisibleBy60(vector<int>& time) {
        int n = time.size();
        int res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if ((time[i] + time[j]) % 60 == 0) {
                    res++;
                }
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} time
     * @return {number}
     */
    numPairsDivisibleBy60(time) {
        const n = time.length;
        let res = 0;

        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                if ((time[i] + time[j]) % 60 === 0) {
                    res++;
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumPairsDivisibleBy60(int[] time) {
        int n = time.Length;
        int res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if ((time[i] + time[j]) % 60 == 0) {
                    res++;
                }
            }
        }

        return res;
    }
}
```

```go
func numPairsDivisibleBy60(time []int) int {
    n := len(time)
    res := 0

    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            if (time[i]+time[j])%60 == 0 {
                res++
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun numPairsDivisibleBy60(time: IntArray): Int {
        val n = time.size
        var res = 0

        for (i in 0 until n) {
            for (j in i + 1 until n) {
                if ((time[i] + time[j]) % 60 == 0) {
                    res++
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func numPairsDivisibleBy60(_ time: [Int]) -> Int {
        let n = time.count
        var res = 0

        for i in 0..<n {
            var j = i + 1
            while j < n {
                if (time[i] + time[j]) % 60 == 0 {
                    res += 1
                }
                j += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn num_pairs_divisible_by60(time: Vec<i32>) -> i32 {
        let n = time.len();
        let mut res = 0;

        for i in 0..n {
            for j in (i + 1)..n {
                if (time[i] + time[j]) % 60 == 0 {
                    res += 1;
                }
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} time
     * @return {number}
     */
    numPairsDivisibleBy60(time: number[]): number {
        const n = time.length;
        let res = 0;

        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                if ((time[i] + time[j]) % 60 === 0) {
                    res++;
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(1)$

> Where $n$ is the length of `time`.

---

## 2. Remainder Counting

### Intuition

Whether `time[i] + time[j]` is divisible by `60` depends only on the remainders of the two values. If a song has remainder `r`, it needs a partner with remainder `(60 - r) % 60`. The `% 60` handles `r = 0`, whose partner is also remainder `0`, not `60`.

So we scan left to right with an array `cnt` of size `60`, where `cnt[r]` is how many earlier songs had remainder `r`. For each song, every earlier song with the matching remainder forms one valid pair, so we add `cnt[(60 - r) % 60]` to the answer, and then record the current song in `cnt[r]`. Counting the current song only after the lookup makes sure a song never pairs with itself, and each pair is counted exactly once.

### Algorithm

1. Create `cnt` of size `60`, filled with `0`, and set `res = 0`.
2. For each `t` in `time`:
    - Let `r = t % 60`.
    - Add `cnt[(60 - r) % 60]` to `res`.
    - Increment `cnt[r]`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def numPairsDivisibleBy60(self, time: List[int]) -> int:
        cnt = [0] * 60
        res = 0

        for t in time:
            r = t % 60
            res += cnt[(60 - r) % 60]
            cnt[r] += 1

        return res
```

```java
public class Solution {
    public int numPairsDivisibleBy60(int[] time) {
        int[] cnt = new int[60];
        int res = 0;

        for (int t : time) {
            int r = t % 60;
            res += cnt[(60 - r) % 60];
            cnt[r]++;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int numPairsDivisibleBy60(vector<int>& time) {
        vector<int> cnt(60, 0);
        int res = 0;

        for (int t : time) {
            int r = t % 60;
            res += cnt[(60 - r) % 60];
            cnt[r]++;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} time
     * @return {number}
     */
    numPairsDivisibleBy60(time) {
        const cnt = new Array(60).fill(0);
        let res = 0;

        for (const t of time) {
            const r = t % 60;
            res += cnt[(60 - r) % 60];
            cnt[r]++;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumPairsDivisibleBy60(int[] time) {
        int[] cnt = new int[60];
        int res = 0;

        foreach (int t in time) {
            int r = t % 60;
            res += cnt[(60 - r) % 60];
            cnt[r]++;
        }

        return res;
    }
}
```

```go
func numPairsDivisibleBy60(time []int) int {
    cnt := make([]int, 60)
    res := 0

    for _, t := range time {
        r := t % 60
        res += cnt[(60-r)%60]
        cnt[r]++
    }

    return res
}
```

```kotlin
class Solution {
    fun numPairsDivisibleBy60(time: IntArray): Int {
        val cnt = IntArray(60)
        var res = 0

        for (t in time) {
            val r = t % 60
            res += cnt[(60 - r) % 60]
            cnt[r]++
        }

        return res
    }
}
```

```swift
class Solution {
    func numPairsDivisibleBy60(_ time: [Int]) -> Int {
        var cnt = [Int](repeating: 0, count: 60)
        var res = 0

        for t in time {
            let r = t % 60
            res += cnt[(60 - r) % 60]
            cnt[r] += 1
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn num_pairs_divisible_by60(time: Vec<i32>) -> i32 {
        let mut cnt = [0i32; 60];
        let mut res = 0;

        for &t in &time {
            let r = (t % 60) as usize;
            res += cnt[(60 - r) % 60];
            cnt[r] += 1;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} time
     * @return {number}
     */
    numPairsDivisibleBy60(time: number[]): number {
        const cnt: number[] = new Array(60).fill(0);
        let res = 0;

        for (const t of time) {
            const r = t % 60;
            res += cnt[(60 - r) % 60];
            cnt[r]++;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `time`. The remainder array always has `60` entries.

---

## Common Pitfalls

### Looking Up `60 - r` Instead of `(60 - r) % 60`

When `r = 0` (for example a song of length `60`), the partner remainder is `0`, not `60`. Indexing `cnt[60]` goes out of bounds, and even with a larger array it would look for the wrong remainder. Use `(60 - r) % 60`.

### Counting the Current Song Before the Lookup

If you increment `cnt[r]` first, a song whose remainder is its own partner (remainder `0` or `30`) counts itself as a match. Look up the partner count first, then record the current song.

### Storing the Count in Too Small a Type

The answer can be as large as about $n^2 / 2$ when many songs share a compatible remainder, so it is not bounded by `n`. For the given limit of $6 \cdot 10^4$ songs, that is about $1.8 \cdot 10^9$, which still fits in a 32-bit signed integer, but only barely, so do not store the count in a smaller type.
