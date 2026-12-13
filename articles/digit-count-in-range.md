## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Prefix Counting** - Answering a range query `[low, high]` as `count(high) - count(low - 1)`
- **Digit Dynamic Programming** - Building numbers digit by digit while tracking tight upper bounds and leading zeros
- **Base-10 Place Value** - Breaking an integer into higher digits, the current digit, and lower digits around a power of 10

---

## 1. Digit DP (Top-Down)

### Intuition

Iterating through every integer from `low` to `high` is too slow because `high` can be up to $2 \times 10^8$. Instead, use prefix subtraction: let `count(n)` be the total appearances of digit `d` across all integers in `[1, n]`, so the answer is `count(high) - count(low - 1)`.

To compute `count(n)`, build every integer up to `n` one decimal digit at a time from most significant to least significant. At each step we only need four small state variables:

- `pos`: current digit position in `n`
- `cnt`: how many times `d` has already appeared in the chosen prefix
- `tight`: whether the chosen prefix still matches `n` (which caps the next digit at `digits[pos]` instead of `9`)
- `started`: whether we have placed at least one non-zero digit yet

Tracking `started` is essential when `d == 0`: a `0` placed while `started == 0` is a leading zero and must not be counted. Once `pos` reaches the end, the completed number contributes `cnt` appearances of `d`.

### Algorithm

1. Define `count(n)`:
   - If `n <= 0`, return `0`.
   - Extract the base-10 digits of `n` into an array `digits` in most-significant-first order (length `L`).
   - Create a memoization table `memo[L][L + 1][2][2]` initialized to `-1`.
   - Define `dfs(pos, cnt, tight, started)`:
     - If `pos == L`, return `cnt`.
     - If `memo[pos][cnt][tight][started] != -1`, return it.
     - Set `limit = digits[pos]` if `tight == 1`, else `9`.
     - Sum `dfs(pos + 1, nextCnt, nextTight, nextStarted)` for every `dig` from `0` to `limit`, where:
       - `nextTight = 1` if `tight == 1` and `dig == limit`, else `0`
       - `nextStarted = 1` if `started == 1` or `dig > 0`, else `0`
       - `nextCnt = cnt + 1` if `nextStarted == 1` and `dig == d`, else `cnt`
     - Memoize and return the sum.
   - Return `dfs(0, 0, 1, 0)`.
2. Return `count(high) - count(low - 1)`.

::tabs-start

```python
class Solution:
    def digitsCount(self, d: int, low: int, high: int) -> int:
        def count(n: int) -> int:
            if n <= 0:
                return 0
            digits = []
            x = n
            while x > 0:
                digits.append(x % 10)
                x //= 10
            digits.reverse()
            L = len(digits)
            memo = [[[[-1] * 2 for _ in range(2)] for _ in range(L + 1)] for _ in range(L)]

            def dfs(pos: int, cnt: int, tight: int, started: int) -> int:
                if pos == L:
                    return cnt
                if memo[pos][cnt][tight][started] != -1:
                    return memo[pos][cnt][tight][started]

                limit = digits[pos] if tight else 9
                total = 0
                for dig in range(limit + 1):
                    next_tight = 1 if (tight and dig == limit) else 0
                    next_started = 1 if (started or dig > 0) else 0
                    next_cnt = cnt + (1 if (next_started and dig == d) else 0)
                    total += dfs(pos + 1, next_cnt, next_tight, next_started)

                memo[pos][cnt][tight][started] = total
                return total

            return dfs(0, 0, 1, 0)

        return count(high) - count(low - 1)
```

```java
class Solution {
    public int digitsCount(int d, int low, int high) {
        return count(high, d) - count(low - 1, d);
    }

    private int count(int n, int d) {
        if (n <= 0) {
            return 0;
        }
        List<Integer> list = new ArrayList<>();
        for (int x = n; x > 0; x /= 10) {
            list.add(x % 10);
        }
        int L = list.size();
        int[] digits = new int[L];
        for (int i = 0; i < L; i++) {
            digits[i] = list.get(L - 1 - i);
        }

        int[][][][] memo = new int[L][L + 1][2][2];
        for (int i = 0; i < L; i++) {
            for (int j = 0; j <= L; j++) {
                for (int t = 0; t < 2; t++) {
                    Arrays.fill(memo[i][j][t], -1);
                }
            }
        }
        return dfs(0, 0, 1, 0, d, digits, memo);
    }

    private int dfs(int pos, int cnt, int tight, int started, int d, int[] digits, int[][][][] memo) {
        if (pos == digits.length) {
            return cnt;
        }
        if (memo[pos][cnt][tight][started] != -1) {
            return memo[pos][cnt][tight][started];
        }

        int limit = (tight == 1) ? digits[pos] : 9;
        int total = 0;
        for (int dig = 0; dig <= limit; dig++) {
            int nextTight = (tight == 1 && dig == limit) ? 1 : 0;
            int nextStarted = (started == 1 || dig > 0) ? 1 : 0;
            int nextCnt = cnt + ((nextStarted == 1 && dig == d) ? 1 : 0);
            total += dfs(pos + 1, nextCnt, nextTight, nextStarted, d, digits, memo);
        }

        return memo[pos][cnt][tight][started] = total;
    }
}
```

```cpp
class Solution {
public:
    int digitsCount(int d, int low, int high) {
        return count(high, d) - count(low - 1, d);
    }

private:
    int count(int n, int d) {
        if (n <= 0) {
            return 0;
        }
        vector<int> digits;
        for (int x = n; x > 0; x /= 10) {
            digits.push_back(x % 10);
        }
        reverse(digits.begin(), digits.end());
        int L = digits.size();

        vector<vector<array<array<int, 2>, 2>>> memo(
            L, vector<array<array<int, 2>, 2>>(L + 1, {{{-1, -1}, {-1, -1}}})
        );

        function<int(int, int, int, int)> dfs = [&](int pos, int cnt, int tight, int started) -> int {
            if (pos == L) {
                return cnt;
            }
            int& res = memo[pos][cnt][tight][started];
            if (res != -1) {
                return res;
            }

            int limit = tight ? digits[pos] : 9;
            int total = 0;
            for (int dig = 0; dig <= limit; dig++) {
                int nextTight = (tight && dig == limit) ? 1 : 0;
                int nextStarted = (started || dig > 0) ? 1 : 0;
                int nextCnt = cnt + ((nextStarted && dig == d) ? 1 : 0);
                total += dfs(pos + 1, nextCnt, nextTight, nextStarted);
            }

            return res = total;
        };

        return dfs(0, 0, 1, 0);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} d
     * @param {number} low
     * @param {number} high
     * @return {number}
     */
    digitsCount(d, low, high) {
        const count = (n) => {
            if (n <= 0) {
                return 0;
            }
            const digits = [];
            for (let x = n; x > 0; x = Math.floor(x / 10)) {
                digits.push(x % 10);
            }
            digits.reverse();
            const L = digits.length;
            const memo = Array.from({ length: L }, () =>
                Array.from({ length: L + 1 }, () => [
                    [-1, -1],
                    [-1, -1],
                ]),
            );

            const dfs = (pos, cnt, tight, started) => {
                if (pos === L) {
                    return cnt;
                }
                if (memo[pos][cnt][tight][started] !== -1) {
                    return memo[pos][cnt][tight][started];
                }

                const limit = tight ? digits[pos] : 9;
                let total = 0;
                for (let dig = 0; dig <= limit; dig++) {
                    const nextTight = tight && dig === limit ? 1 : 0;
                    const nextStarted = started || dig > 0 ? 1 : 0;
                    const nextCnt = cnt + (nextStarted && dig === d ? 1 : 0);
                    total += dfs(pos + 1, nextCnt, nextTight, nextStarted);
                }

                memo[pos][cnt][tight][started] = total;
                return total;
            };

            return dfs(0, 0, 1, 0);
        };

        return count(high) - count(low - 1);
    }
}
```

```csharp
public class Solution {
    public int DigitsCount(int d, int low, int high) {
        return Count(high, d) - Count(low - 1, d);
    }

    private int Count(int n, int d) {
        if (n <= 0) {
            return 0;
        }
        var digits = new List<int>();
        for (int x = n; x > 0; x /= 10) {
            digits.Add(x % 10);
        }
        digits.Reverse();
        int L = digits.Count;

        var memo = new int[L, L + 1, 2, 2];
        for (int i = 0; i < L; i++) {
            for (int j = 0; j <= L; j++) {
                for (int t = 0; t < 2; t++) {
                    for (int s = 0; s < 2; s++) {
                        memo[i, j, t, s] = -1;
                    }
                }
            }
        }

        int Dfs(int pos, int cnt, int tight, int started) {
            if (pos == L) {
                return cnt;
            }
            if (memo[pos, cnt, tight, started] != -1) {
                return memo[pos, cnt, tight, started];
            }

            int limit = tight == 1 ? digits[pos] : 9;
            int total = 0;
            for (int dig = 0; dig <= limit; dig++) {
                int nextTight = (tight == 1 && dig == limit) ? 1 : 0;
                int nextStarted = (started == 1 || dig > 0) ? 1 : 0;
                int nextCnt = cnt + ((nextStarted == 1 && dig == d) ? 1 : 0);
                total += Dfs(pos + 1, nextCnt, nextTight, nextStarted);
            }

            return memo[pos, cnt, tight, started] = total;
        }

        return Dfs(0, 0, 1, 0);
    }
}
```

```go
func digitsCount(d int, low int, high int) int {
    count := func(n int) int {
        if n <= 0 {
            return 0
        }
        var digits []int
        for x := n; x > 0; x /= 10 {
            digits = append(digits, x%10)
        }
        for i, j := 0, len(digits)-1; i < j; i, j = i+1, j-1 {
            digits[i], digits[j] = digits[j], digits[i]
        }

        L := len(digits)
        memo := make([][][2][2]int, L)
        for i := 0; i < L; i++ {
            memo[i] = make([][2][2]int, L+1)
            for j := 0; j <= L; j++ {
                memo[i][j] = [2][2]int{{-1, -1}, {-1, -1}}
            }
        }

        var dfs func(pos, cnt, tight, started int) int
        dfs = func(pos, cnt, tight, started int) int {
            if pos == L {
                return cnt
            }
            if memo[pos][cnt][tight][started] != -1 {
                return memo[pos][cnt][tight][started]
            }

            limit := 9
            if tight == 1 {
                limit = digits[pos]
            }
            total := 0
            for dig := 0; dig <= limit; dig++ {
                nextTight := 0
                if tight == 1 && dig == limit {
                    nextTight = 1
                }
                nextStarted := started
                if dig > 0 {
                    nextStarted = 1
                }
                nextCnt := cnt
                if nextStarted == 1 && dig == d {
                    nextCnt++
                }
                total += dfs(pos+1, nextCnt, nextTight, nextStarted)
            }

            memo[pos][cnt][tight][started] = total
            return total
        }

        return dfs(0, 0, 1, 0)
    }

    return count(high) - count(low-1)
}
```

```kotlin
class Solution {
    fun digitsCount(d: Int, low: Int, high: Int): Int {
        fun count(n: Int): Int {
            if (n <= 0) {
                return 0
            }
            val list = mutableListOf<Int>()
            var x = n
            while (x > 0) {
                list.add(x % 10)
                x /= 10
            }
            list.reverse()
            val digits = list.toIntArray()
            val len = digits.size

            val memo = Array(len) { Array(len + 1) { Array(2) { IntArray(2) { -1 } } } }

            fun dfs(pos: Int, cnt: Int, tight: Int, started: Int): Int {
                if (pos == len) {
                    return cnt
                }
                if (memo[pos][cnt][tight][started] != -1) {
                    return memo[pos][cnt][tight][started]
                }

                val limit = if (tight == 1) digits[pos] else 9
                var total = 0
                for (dig in 0..limit) {
                    val nextTight = if (tight == 1 && dig == limit) 1 else 0
                    val nextStarted = if (started == 1 || dig > 0) 1 else 0
                    val nextCnt = cnt + if (nextStarted == 1 && dig == d) 1 else 0
                    total += dfs(pos + 1, nextCnt, nextTight, nextStarted)
                }

                memo[pos][cnt][tight][started] = total
                return total
            }

            return dfs(0, 0, 1, 0)
        }

        return count(high) - count(low - 1)
    }
}
```

```swift
class Solution {
    func digitsCount(_ d: Int, _ low: Int, _ high: Int) -> Int {
        func count(_ n: Int) -> Int {
            if n <= 0 {
                return 0
            }
            var digits = [Int]()
            var x = n
            while x > 0 {
                digits.append(x % 10)
                x /= 10
            }
            digits.reverse()
            let len = digits.count

            var memo = Array(
                repeating: Array(
                    repeating: Array(repeating: Array(repeating: -1, count: 2), count: 2),
                    count: len + 1
                ),
                count: len
            )

            func dfs(_ pos: Int, _ cnt: Int, _ tight: Int, _ started: Int) -> Int {
                if pos == len {
                    return cnt
                }
                if memo[pos][cnt][tight][started] != -1 {
                    return memo[pos][cnt][tight][started]
                }

                let limit = tight == 1 ? digits[pos] : 9
                var total = 0
                for dig in 0...limit {
                    let nextTight = (tight == 1 && dig == limit) ? 1 : 0
                    let nextStarted = (started == 1 || dig > 0) ? 1 : 0
                    let nextCnt = cnt + ((nextStarted == 1 && dig == d) ? 1 : 0)
                    total += dfs(pos + 1, nextCnt, nextTight, nextStarted)
                }

                memo[pos][cnt][tight][started] = total
                return total
            }

            return dfs(0, 0, 1, 0)
        }

        return count(high) - count(low - 1)
    }
}
```

```rust
impl Solution {
    pub fn digits_count(d: i32, low: i32, high: i32) -> i32 {
        fn dfs(
            pos: usize,
            cnt: usize,
            tight: usize,
            started: usize,
            d: i32,
            digits: &[i32],
            memo: &mut [Vec<[[i32; 2]; 2]>],
        ) -> i32 {
            if pos == digits.len() {
                return cnt as i32;
            }
            if memo[pos][cnt][tight][started] != -1 {
                return memo[pos][cnt][tight][started];
            }

            let limit = if tight == 1 { digits[pos] } else { 9 };
            let mut total = 0;
            for dig in 0..=limit {
                let next_tight = usize::from(tight == 1 && dig == limit);
                let next_started = usize::from(started == 1 || dig > 0);
                let next_cnt = cnt + usize::from(next_started == 1 && dig == d);
                total += dfs(pos + 1, next_cnt, next_tight, next_started, d, digits, memo);
            }

            memo[pos][cnt][tight][started] = total;
            total
        }

        let count = |n: i32| -> i32 {
            if n <= 0 {
                return 0;
            }
            let mut digits = Vec::new();
            let mut x = n;
            while x > 0 {
                digits.push(x % 10);
                x /= 10;
            }
            digits.reverse();
            let len = digits.len();
            let mut memo = vec![vec![[[-1i32; 2]; 2]; len + 1]; len];
            dfs(0, 0, 1, 0, d, &digits, &mut memo)
        };

        count(high) - count(low - 1)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} d
     * @param {number} low
     * @param {number} high
     * @return {number}
     */
    digitsCount(d: number, low: number, high: number): number {
        const count = (n: number): number => {
            if (n <= 0) {
                return 0;
            }
            const digits: number[] = [];
            for (let x = n; x > 0; x = Math.floor(x / 10)) {
                digits.push(x % 10);
            }
            digits.reverse();
            const L = digits.length;
            const memo: number[][][][] = Array.from({ length: L }, () =>
                Array.from({ length: L + 1 }, () => [
                    [-1, -1],
                    [-1, -1],
                ]),
            );

            const dfs = (
                pos: number,
                cnt: number,
                tight: number,
                started: number,
            ): number => {
                if (pos === L) {
                    return cnt;
                }
                if (memo[pos][cnt][tight][started] !== -1) {
                    return memo[pos][cnt][tight][started];
                }

                const limit = tight ? digits[pos] : 9;
                let total = 0;
                for (let dig = 0; dig <= limit; dig++) {
                    const nextTight = tight && dig === limit ? 1 : 0;
                    const nextStarted = started || dig > 0 ? 1 : 0;
                    const nextCnt = cnt + (nextStarted && dig === d ? 1 : 0);
                    total += dfs(pos + 1, nextCnt, nextTight, nextStarted);
                }

                memo[pos][cnt][tight][started] = total;
                return total;
            };

            return dfs(0, 0, 1, 0);
        };

        return count(high) - count(low - 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((\log \text{high})^2)$
- Space complexity: $O((\log \text{high})^2)$

> Let $L = O(\log_{10} \text{high})$ be the number of digits in `high`. There are $O(L^2)$ DP states `(pos, cnt, tight, started)` and each state iterates over at most $10$ digit choices.

---

## 2. Place-Value Counting (Math)

### Intuition

Instead of enumerating numbers via DP, count directly how many integers in `[1, n]` have digit `d` at each decimal place `place = 1, 10, 100, ...`. Split `n` around `place` into three parts:

- `higher = n // (place * 10)`: the prefix to the left of `place`
- `curr = (n // place) % 10`: the digit currently at `place`
- `lower = n % place`: the suffix to the right of `place`

When `d != 0`, every prefix in `0 .. higher - 1` produces a full block of `place` numbers with `d` at this position (`higher * place`). For the prefix equal to `higher`, we gain `place` more if `curr > d`, `lower + 1` more if `curr == d`, and `0` if `curr < d`.

When `d == 0`, the prefix to the left must be at least `1` so that we never count a leading zero. Thus if `higher == 0`, no valid number can have `0` at this place; otherwise prefixes `1 .. higher - 1` give `(higher - 1) * place`, and prefix `higher` adds `lower + 1` when `curr == 0` or `place` when `curr > 0`.

### Algorithm

1. Define `count(n)`:
   - Initialize `total = 0` and `place = 1` (using a 64-bit integer to prevent overflow on `place * 10`).
   - While `place <= n`:
     - Compute `higher = n / (place * 10)`, `curr = (n / place) % 10`, and `lower = n % place`.
     - If `d != 0`:
       - Add `higher * place` to `total`.
       - If `curr > d`, add `place`; else if `curr == d`, add `lower + 1`.
     - Else if `higher > 0`:
       - Add `(higher - 1) * place` to `total`.
       - Add `lower + 1` if `curr == 0`, else add `place`.
     - Multiply `place` by `10`.
   - Return `total`.
2. Return `count(high) - count(low - 1)`.

::tabs-start

```python
class Solution:
    def digitsCount(self, d: int, low: int, high: int) -> int:
        def count(n: int) -> int:
            total = 0
            place = 1
            while place <= n:
                higher = n // (place * 10)
                curr = (n // place) % 10
                lower = n % place
                if d != 0:
                    total += higher * place
                    if curr > d:
                        total += place
                    elif curr == d:
                        total += lower + 1
                elif higher > 0:
                    total += (higher - 1) * place
                    total += lower + 1 if curr == 0 else place
                place *= 10
            return total

        return count(high) - count(low - 1)
```

```java
class Solution {
    public int digitsCount(int d, int low, int high) {
        return (int) (count(high, d) - count(low - 1, d));
    }

    private long count(int n, int d) {
        long total = 0;
        for (long place = 1; place <= n; place *= 10) {
            long higher = n / (place * 10);
            long curr = (n / place) % 10;
            long lower = n % place;
            if (d != 0) {
                total += higher * place;
                if (curr > d) {
                    total += place;
                } else if (curr == d) {
                    total += lower + 1;
                }
            } else if (higher > 0) {
                total += (higher - 1) * place;
                total += (curr == 0) ? (lower + 1) : place;
            }
        }
        return total;
    }
}
```

```cpp
class Solution {
public:
    int digitsCount(int d, int low, int high) {
        return static_cast<int>(count(high, d) - count(low - 1, d));
    }

private:
    long long count(int n, int d) {
        long long total = 0;
        for (long long place = 1; place <= n; place *= 10) {
            long long higher = n / (place * 10);
            long long curr = (n / place) % 10;
            long long lower = n % place;
            if (d != 0) {
                total += higher * place;
                if (curr > d) {
                    total += place;
                } else if (curr == d) {
                    total += lower + 1;
                }
            } else if (higher > 0) {
                total += (higher - 1) * place;
                total += (curr == 0) ? (lower + 1) : place;
            }
        }
        return total;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} d
     * @param {number} low
     * @param {number} high
     * @return {number}
     */
    digitsCount(d, low, high) {
        const count = (n) => {
            let total = 0;
            for (let place = 1; place <= n; place *= 10) {
                const higher = Math.floor(n / (place * 10));
                const curr = Math.floor(n / place) % 10;
                const lower = n % place;
                if (d !== 0) {
                    total += higher * place;
                    if (curr > d) {
                        total += place;
                    } else if (curr === d) {
                        total += lower + 1;
                    }
                } else if (higher > 0) {
                    total += (higher - 1) * place;
                    total += curr === 0 ? lower + 1 : place;
                }
            }
            return total;
        };

        return count(high) - count(low - 1);
    }
}
```

```csharp
public class Solution {
    public int DigitsCount(int d, int low, int high) {
        return (int)(Count(high, d) - Count(low - 1, d));
    }

    private long Count(int n, int d) {
        long total = 0;
        for (long place = 1; place <= n; place *= 10) {
            long higher = n / (place * 10);
            long curr = (n / place) % 10;
            long lower = n % place;
            if (d != 0) {
                total += higher * place;
                if (curr > d) {
                    total += place;
                } else if (curr == d) {
                    total += lower + 1;
                }
            } else if (higher > 0) {
                total += (higher - 1) * place;
                total += (curr == 0) ? (lower + 1) : place;
            }
        }
        return total;
    }
}
```

```go
func digitsCount(d int, low int, high int) int {
    count := func(n int) int {
        total := 0
        for place := 1; place <= n; place *= 10 {
            higher := n / (place * 10)
            curr := (n / place) % 10
            lower := n % place
            if d != 0 {
                total += higher * place
                if curr > d {
                    total += place
                } else if curr == d {
                    total += lower + 1
                }
            } else if higher > 0 {
                total += (higher - 1) * place
                if curr == 0 {
                    total += lower + 1
                } else {
                    total += place
                }
            }
        }
        return total
    }

    return count(high) - count(low-1)
}
```

```kotlin
class Solution {
    fun digitsCount(d: Int, low: Int, high: Int): Int {
        fun count(n: Int): Long {
            var total = 0L
            var place = 1L
            while (place <= n) {
                val higher = n / (place * 10)
                val curr = (n / place) % 10
                val lower = n % place
                if (d != 0) {
                    total += higher * place
                    if (curr > d) {
                        total += place
                    } else if (curr == d.toLong()) {
                        total += lower + 1
                    }
                } else if (higher > 0) {
                    total += (higher - 1) * place
                    total += if (curr == 0L) lower + 1 else place
                }
                place *= 10
            }
            return total
        }

        return (count(high) - count(low - 1)).toInt()
    }
}
```

```swift
class Solution {
    func digitsCount(_ d: Int, _ low: Int, _ high: Int) -> Int {
        func count(_ n: Int) -> Int {
            var total = 0
            var place = 1
            while place <= n {
                let higher = n / (place * 10)
                let curr = (n / place) % 10
                let lower = n % place
                if d != 0 {
                    total += higher * place
                    if curr > d {
                        total += place
                    } else if curr == d {
                        total += lower + 1
                    }
                } else if higher > 0 {
                    total += (higher - 1) * place
                    total += (curr == 0) ? (lower + 1) : place
                }
                place *= 10
            }
            return total
        }

        return count(high) - count(low - 1)
    }
}
```

```rust
impl Solution {
    pub fn digits_count(d: i32, low: i32, high: i32) -> i32 {
        let d = d as i64;
        let count = |n: i64| -> i64 {
            let mut total = 0i64;
            let mut place = 1i64;
            while place <= n {
                let higher = n / (place * 10);
                let curr = (n / place) % 10;
                let lower = n % place;
                if d != 0 {
                    total += higher * place;
                    if curr > d {
                        total += place;
                    } else if curr == d {
                        total += lower + 1;
                    }
                } else if higher > 0 {
                    total += (higher - 1) * place;
                    total += if curr == 0 { lower + 1 } else { place };
                }
                place *= 10;
            }
            total
        };

        (count(high as i64) - count((low - 1) as i64)) as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} d
     * @param {number} low
     * @param {number} high
     * @return {number}
     */
    digitsCount(d: number, low: number, high: number): number {
        const count = (n: number): number => {
            let total = 0;
            for (let place = 1; place <= n; place *= 10) {
                const higher = Math.floor(n / (place * 10));
                const curr = Math.floor(n / place) % 10;
                const lower = n % place;
                if (d !== 0) {
                    total += higher * place;
                    if (curr > d) {
                        total += place;
                    } else if (curr === d) {
                        total += lower + 1;
                    }
                } else if (higher > 0) {
                    total += (higher - 1) * place;
                    total += curr === 0 ? lower + 1 : place;
                }
            }
            return total;
        };

        return count(high) - count(low - 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log \text{high})$
- Space complexity: $O(1)$

> The loop runs once per decimal digit of `high`, performing $O(1)$ arithmetic per place.

---

## Common Pitfalls

### Counting Leading Zeros When `d == 0`

Applying the non-zero formula directly to `d = 0` counts invalid leading zeros such as `005` or `010`. Always require a non-zero prefix to the left of the current digit (`started == 1` in Digit DP, or `higher > 0` with `higher - 1` full cycles in Place-Value Counting).

### Computing `count(high) - count(low)` Instead of `count(high) - count(low - 1)`

Because both endpoints `low` and `high` are inclusive, subtracting `count(low)` excludes any occurrences of `d` inside `low` itself. Always subtract `count(low - 1)` and ensure `count(0)` safely returns `0`.

### 32-Bit Integer Overflow on `place * 10`

Multiplying `place` by `10` at the highest decimal place can overflow a 32-bit signed integer when inputs approach $10^9$. Use a 64-bit integer type (`long`, `long long`, `i64`) for `place` and intermediate calculations.
