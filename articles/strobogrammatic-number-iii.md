## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Backtracking** - Building valid symmetric strings from the outer positions inward.
- **String Lexicographical Comparison** - Comparing decimal strings of equal length without converting to integers.
- **Combinatorics & Prefix Counting** - Counting valid strings bounded by an upper limit by matching digits from left to right.

---

## 1. Backtracking

### Intuition

A strobogrammatic number reads the same after a 180-degree rotation, which means every pair of symmetric positions `(l, r)` must come from the five valid pairs: `('0', '0')`, `('1', '1')`, `('6', '9')`, `('8', '8')`, and `('9', '6')`. Because `high` has at most 15 digits, there are at most $312{,}499$ strobogrammatic numbers across all lengths up to 15.

We can generate all valid strobogrammatic numbers for each length $n$ from `len(low)` to `len(high)` by filling positions from the outside in. Two rules prevent invalid numbers: multi-digit numbers cannot place `'0'` at index `0`, and the middle digit of an odd-length number (`l == r`) must rotate to itself (`'0'`, `'1'`, or `'8'`). Once a full string is formed, comparing it lexicographically with `low` (when `n == len(low)`) and `high` (when `n == len(high)`) tells us whether it falls inside the range.

### Algorithm

1. Initialize `answer = 0`.
2. For each length `n` from `low.length` to `high.length`:
   - Allocate a character buffer `chars` of length `n`.
   - Call a recursive helper `dfs(l, r)` starting at `(0, n - 1)`:
     - Base case (`l > r`): construct string `s` from `chars`. If `(n > len(low) or s >= low)` and `(n < len(high) or s <= high)`, increment `answer`.
     - Recursive step: iterate over the five strobogrammatic pairs `(a, b)`:
       - Skip if `l == 0` and `n > 1` and `a == '0'`.
       - Skip if `l == r` and `a != b`.
       - Set `chars[l] = a`, `chars[r] = b`, and recurse on `dfs(l + 1, r - 1)`.
3. Return `answer`.

::tabs-start

```python
class Solution:
    def strobogrammaticInRange(self, low: str, high: str) -> int:
        pairs = [("0", "0"), ("1", "1"), ("6", "9"), ("8", "8"), ("9", "6")]
        answer = 0

        for n in range(len(low), len(high) + 1):
            chars = [""] * n

            def dfs(l: int, r: int) -> None:
                nonlocal answer
                if l > r:
                    s = "".join(chars)
                    if (n > len(low) or s >= low) and (n < len(high) or s <= high):
                        answer += 1
                    return
                for a, b in pairs:
                    if l == 0 and n > 1 and a == "0":
                        continue
                    if l == r and a != b:
                        continue
                    chars[l] = a
                    chars[r] = b
                    dfs(l + 1, r - 1)

            dfs(0, n - 1)

        return answer
```

```java
class Solution {
    private static final char[][] PAIRS = {
        {'0', '0'}, {'1', '1'}, {'6', '9'}, {'8', '8'}, {'9', '6'}
    };

    public int strobogrammaticInRange(String low, String high) {
        int answer = 0;
        for (int n = low.length(); n <= high.length(); n++) {
            answer += dfs(new char[n], 0, n - 1, low, high);
        }
        return answer;
    }

    private int dfs(char[] chars, int l, int r, String low, String high) {
        int n = chars.length;
        if (l > r) {
            String s = new String(chars);
            boolean aboveLow = n > low.length() || s.compareTo(low) >= 0;
            boolean belowHigh = n < high.length() || s.compareTo(high) <= 0;
            return (aboveLow && belowHigh) ? 1 : 0;
        }
        int count = 0;
        for (char[] p : PAIRS) {
            if (l == 0 && n > 1 && p[0] == '0') continue;
            if (l == r && p[0] != p[1]) continue;
            chars[l] = p[0];
            chars[r] = p[1];
            count += dfs(chars, l + 1, r - 1, low, high);
        }
        return count;
    }
}
```

```cpp
class Solution {
    int dfs(string& s, int l, int r, const string& low, const string& high) {
        int n = s.size();
        if (l > r) {
            bool aboveLow = n > (int)low.size() || s >= low;
            bool belowHigh = n < (int)high.size() || s <= high;
            return (aboveLow && belowHigh) ? 1 : 0;
        }
        static const char leftDigits[5] = {'0', '1', '6', '8', '9'};
        static const char rightDigits[5] = {'0', '1', '9', '8', '6'};
        int count = 0;
        for (int i = 0; i < 5; i++) {
            if (l == 0 && n > 1 && leftDigits[i] == '0') continue;
            if (l == r && leftDigits[i] != rightDigits[i]) continue;
            s[l] = leftDigits[i];
            s[r] = rightDigits[i];
            count += dfs(s, l + 1, r - 1, low, high);
        }
        return count;
    }

public:
    int strobogrammaticInRange(string low, string high) {
        int answer = 0;
        for (int n = low.size(); n <= (int)high.size(); n++) {
            string s(n, '0');
            answer += dfs(s, 0, n - 1, low, high);
        }
        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} low
     * @param {string} high
     * @return {number}
     */
    strobogrammaticInRange(low, high) {
        const pairs = [
            ['0', '0'],
            ['1', '1'],
            ['6', '9'],
            ['8', '8'],
            ['9', '6'],
        ];
        let answer = 0;

        for (let n = low.length; n <= high.length; n++) {
            const chars = new Array(n);
            const dfs = (l, r) => {
                if (l > r) {
                    const s = chars.join('');
                    if (
                        (n > low.length || s >= low) &&
                        (n < high.length || s <= high)
                    ) {
                        answer++;
                    }
                    return;
                }
                for (const [a, b] of pairs) {
                    if (l === 0 && n > 1 && a === '0') continue;
                    if (l === r && a !== b) continue;
                    chars[l] = a;
                    chars[r] = b;
                    dfs(l + 1, r - 1);
                }
            };
            dfs(0, n - 1);
        }

        return answer;
    }
}
```

```csharp
public class Solution {
    private static readonly char[] LeftDigits = { '0', '1', '6', '8', '9' };
    private static readonly char[] RightDigits = { '0', '1', '9', '8', '6' };

    public int StrobogrammaticInRange(string low, string high) {
        int answer = 0;
        for (int n = low.Length; n <= high.Length; n++) {
            answer += Dfs(new char[n], 0, n - 1, low, high);
        }
        return answer;
    }

    private int Dfs(char[] chars, int l, int r, string low, string high) {
        int n = chars.Length;
        if (l > r) {
            string s = new string(chars);
            bool aboveLow = n > low.Length || string.CompareOrdinal(s, low) >= 0;
            bool belowHigh = n < high.Length || string.CompareOrdinal(s, high) <= 0;
            return (aboveLow && belowHigh) ? 1 : 0;
        }
        int count = 0;
        for (int i = 0; i < 5; i++) {
            if (l == 0 && n > 1 && LeftDigits[i] == '0') continue;
            if (l == r && LeftDigits[i] != RightDigits[i]) continue;
            chars[l] = LeftDigits[i];
            chars[r] = RightDigits[i];
            count += Dfs(chars, l + 1, r - 1, low, high);
        }
        return count;
    }
}
```

```go
func strobogrammaticInRange(low string, high string) int {
    leftDigits := "01689"
    rightDigits := "01986"
    answer := 0

    for n := len(low); n <= len(high); n++ {
        chars := make([]byte, n)
        var dfs func(l, r int)
        dfs = func(l, r int) {
            if l > r {
                s := string(chars)
                if (n > len(low) || s >= low) && (n < len(high) || s <= high) {
                    answer++
                }
                return
            }
            for i := 0; i < 5; i++ {
                if l == 0 && n > 1 && leftDigits[i] == '0' {
                    continue
                }
                if l == r && leftDigits[i] != rightDigits[i] {
                    continue
                }
                chars[l] = leftDigits[i]
                chars[r] = rightDigits[i]
                dfs(l+1, r-1)
            }
        }
        dfs(0, n-1)
    }

    return answer
}
```

```kotlin
class Solution {
    fun strobogrammaticInRange(low: String, high: String): Int {
        val leftDigits = "01689"
        val rightDigits = "01986"
        var answer = 0

        for (n in low.length..high.length) {
            val chars = CharArray(n)
            fun dfs(l: Int, r: Int) {
                if (l > r) {
                    val s = String(chars)
                    if ((n > low.length || s >= low) && (n < high.length || s <= high)) {
                        answer++
                    }
                    return
                }
                for (i in 0..4) {
                    if (l == 0 && n > 1 && leftDigits[i] == '0') continue
                    if (l == r && leftDigits[i] != rightDigits[i]) continue
                    chars[l] = leftDigits[i]
                    chars[r] = rightDigits[i]
                    dfs(l + 1, r - 1)
                }
            }
            dfs(0, n - 1)
        }

        return answer
    }
}
```

```swift
class Solution {
    func strobogrammaticInRange(_ low: String, _ high: String) -> Int {
        let leftDigits = Array("01689")
        let rightDigits = Array("01986")
        var answer = 0

        for n in low.count...high.count {
            var chars = Array(repeating: Character("0"), count: n)
            func dfs(_ l: Int, _ r: Int) {
                if l > r {
                    let s = String(chars)
                    if (n > low.count || s >= low) && (n < high.count || s <= high) {
                        answer += 1
                    }
                    return
                }
                for i in 0..<5 {
                    if l == 0 && n > 1 && leftDigits[i] == "0" { continue }
                    if l == r && leftDigits[i] != rightDigits[i] { continue }
                    chars[l] = leftDigits[i]
                    chars[r] = rightDigits[i]
                    dfs(l + 1, r - 1)
                }
            }
            dfs(0, n - 1)
        }

        return answer
    }
}
```

```rust
impl Solution {
    pub fn strobogrammatic_in_range(low: String, high: String) -> i32 {
        fn dfs(chars: &mut [u8], l: i32, r: i32, low: &str, high: &str) -> i32 {
            let n = chars.len();
            if l > r {
                let s = std::str::from_utf8(chars).unwrap();
                let above_low = n > low.len() || s >= low;
                let below_high = n < high.len() || s <= high;
                return if above_low && below_high { 1 } else { 0 };
            }
            let left_digits = b"01689";
            let right_digits = b"01986";
            let mut count = 0;
            for i in 0..5 {
                if l == 0 && n > 1 && left_digits[i] == b'0' {
                    continue;
                }
                if l == r && left_digits[i] != right_digits[i] {
                    continue;
                }
                chars[l as usize] = left_digits[i];
                chars[r as usize] = right_digits[i];
                count += dfs(chars, l + 1, r - 1, low, high);
            }
            count
        }

        let mut answer = 0;
        for n in low.len()..=high.len() {
            let mut chars = vec![b'0'; n];
            answer += dfs(&mut chars, 0, n as i32 - 1, &low, &high);
        }
        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} low
     * @param {string} high
     * @return {number}
     */
    strobogrammaticInRange(low: string, high: string): number {
        const pairs: [string, string][] = [
            ['0', '0'],
            ['1', '1'],
            ['6', '9'],
            ['8', '8'],
            ['9', '6'],
        ];
        let answer = 0;

        for (let n = low.length; n <= high.length; n++) {
            const chars: string[] = new Array(n);
            const dfs = (l: number, r: number): void => {
                if (l > r) {
                    const s = chars.join('');
                    if (
                        (n > low.length || s >= low) &&
                        (n < high.length || s <= high)
                    ) {
                        answer++;
                    }
                    return;
                }
                for (const [a, b] of pairs) {
                    if (l === 0 && n > 1 && a === '0') continue;
                    if (l === r && a !== b) continue;
                    chars[l] = a;
                    chars[r] = b;
                    dfs(l + 1, r - 1);
                }
            };
            dfs(0, n - 1);
        }

        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(L \cdot 5^{L / 2})$
- Space complexity: $O(L)$

> Where $L$ is the number of digits in `high`. For each length up to $L$, backtracking generates $O(5^{L / 2})$ candidates and spends $O(L)$ time building and comparing each completed string.

---

## 2. Combinatorial Counting

### Intuition

Instead of enumerating hundreds of thousands of strings, we can count directly in linear time with respect to the number of digits using prefix subtraction: the count in `[low, high]` equals `countUpTo(high, false) - countUpTo(low, true)`, where `strict = false` counts numbers $\le \text{limit}$ and `strict = true` counts numbers $< \text{limit}$.

For any length strictly shorter than `limit.length`, every valid strobogrammatic number is strictly smaller than `limit`. A length-1 number has `3` choices (`0, 1, 8`), while any length $k \ge 2$ has `4` choices for the outer pair (no leading zero) multiplied by `innerWays(k - 2)` where `innerWays(rem)` $= 5^{\lfloor \text{rem}/2 \rfloor} \cdot (3 \text{ if } \text{rem} \text{ is odd else } 1)$.

For numbers of the exact same length $n$ as `limit`, the first half (`0 .. (n - 1) / 2`) completely determines the second half. Scanning `l` from `0` inward toward `r = n - 1 - l`:
- Every valid digit $a < \text{limit}[l]$ immediately yields a prefix strictly smaller than `limit`, so **all** `innerWays(r - l - 1)` completions of the remaining interior are valid.
- If a valid digit matches `limit[l]`, we place its pair `(a, b)` at `(l, r)` and continue to the next inner position.
- If no valid digit equals `limit[l]`, no further candidates can match the prefix and we stop. If the entire first half matched, we simply check whether the uniquely determined full string satisfies `s < limit` (when `strict`) or `s <= limit`.

### Algorithm

1. Write `innerWays(rem)`: return `1` if `rem <= 0`, otherwise $5^{\lfloor \text{rem}/2 \rfloor} \times (3 \text{ if } \text{rem} \text{ is odd else } 1)$.
2. Write `countUpTo(limit, strict)`:
   - Let $n$ be `limit.length` and `total = 0`.
   - For each shorter length $k$ from `1` to $n - 1$, add `3` if $k = 1$, else `4 * innerWays(k - 2)`.
   - Allocate a character array `chars` of length $n$ and set `matched = true`, `l = 0`, `r = n - 1`.
   - While `l <= r`:
     - Compute `ways = innerWays(r - l - 1)` and set `found = false`.
     - For each pair `(a, b)` in `[('0','0'), ('1','1'), ('6','9'), ('8','8'), ('9','6')]`:
       - Skip leading `'0'` when `l == 0 && n > 1`, and skip `a != b` when `l == r`.
       - If `a < limit[l]`, add `ways` to `total`.
       - Else if `a == limit[l]`, assign `chars[l] = a`, `chars[r] = b`, and set `found = true`.
     - If `!found`, set `matched = false` and break.
     - Increment `l` and decrement `r`.
   - If `matched`, form string `s` from `chars`; if `(strict and s < limit)` or `(not strict and s <= limit)`, increment `total`.
   - Return `total`.
3. Return `countUpTo(high, false) - countUpTo(low, true)`.

::tabs-start

```python
class Solution:
    def strobogrammaticInRange(self, low: str, high: str) -> int:
        pairs = [("0", "0"), ("1", "1"), ("6", "9"), ("8", "8"), ("9", "6")]

        def inner_ways(rem: int) -> int:
            if rem <= 0:
                return 1
            return (5 ** (rem // 2)) * (3 if rem % 2 == 1 else 1)

        def count_up_to(limit: str, strict: bool) -> int:
            n = len(limit)
            total = 0
            for length in range(1, n):
                total += 3 if length == 1 else 4 * inner_ways(length - 2)

            chars = [""] * n
            matched = True
            l, r = 0, n - 1
            while l <= r:
                ways = inner_ways(r - l - 1)
                found = False
                for a, b in pairs:
                    if l == 0 and n > 1 and a == "0":
                        continue
                    if l == r and a != b:
                        continue
                    if a < limit[l]:
                        total += ways
                    elif a == limit[l]:
                        chars[l] = a
                        chars[r] = b
                        found = True
                if not found:
                    matched = False
                    break
                l += 1
                r -= 1

            if matched:
                s = "".join(chars)
                if (strict and s < limit) or (not strict and s <= limit):
                    total += 1
            return total

        return count_up_to(high, False) - count_up_to(low, True)
```

```java
class Solution {
    private static final char[][] PAIRS = {
        {'0', '0'}, {'1', '1'}, {'6', '9'}, {'8', '8'}, {'9', '6'}
    };

    public int strobogrammaticInRange(String low, String high) {
        return countUpTo(high, false) - countUpTo(low, true);
    }

    private int innerWays(int rem) {
        if (rem <= 0) return 1;
        int ways = 1;
        for (int i = 0; i < rem / 2; i++) {
            ways *= 5;
        }
        if (rem % 2 == 1) {
            ways *= 3;
        }
        return ways;
    }

    private int countUpTo(String limit, boolean strict) {
        int n = limit.length();
        int total = 0;
        for (int len = 1; len < n; len++) {
            total += (len == 1) ? 3 : 4 * innerWays(len - 2);
        }

        char[] chars = new char[n];
        boolean matched = true;
        int l = 0, r = n - 1;
        while (l <= r) {
            int ways = innerWays(r - l - 1);
            boolean found = false;
            char target = limit.charAt(l);
            for (char[] p : PAIRS) {
                if (l == 0 && n > 1 && p[0] == '0') continue;
                if (l == r && p[0] != p[1]) continue;
                if (p[0] < target) {
                    total += ways;
                } else if (p[0] == target) {
                    chars[l] = p[0];
                    chars[r] = p[1];
                    found = true;
                }
            }
            if (!found) {
                matched = false;
                break;
            }
            l++;
            r--;
        }

        if (matched) {
            int cmp = new String(chars).compareTo(limit);
            if ((strict && cmp < 0) || (!strict && cmp <= 0)) {
                total++;
            }
        }
        return total;
    }
}
```

```cpp
class Solution {
    int innerWays(int rem) {
        if (rem <= 0) return 1;
        int ways = 1;
        for (int i = 0; i < rem / 2; i++) {
            ways *= 5;
        }
        if (rem % 2 == 1) {
            ways *= 3;
        }
        return ways;
    }

    int countUpTo(const string& limit, bool strict) {
        static const char leftDigits[5] = {'0', '1', '6', '8', '9'};
        static const char rightDigits[5] = {'0', '1', '9', '8', '6'};
        int n = limit.size();
        int total = 0;
        for (int len = 1; len < n; len++) {
            total += (len == 1) ? 3 : 4 * innerWays(len - 2);
        }

        string chars(n, '0');
        bool matched = true;
        int l = 0, r = n - 1;
        while (l <= r) {
            int ways = innerWays(r - l - 1);
            bool found = false;
            for (int i = 0; i < 5; i++) {
                if (l == 0 && n > 1 && leftDigits[i] == '0') continue;
                if (l == r && leftDigits[i] != rightDigits[i]) continue;
                if (leftDigits[i] < limit[l]) {
                    total += ways;
                } else if (leftDigits[i] == limit[l]) {
                    chars[l] = leftDigits[i];
                    chars[r] = rightDigits[i];
                    found = true;
                }
            }
            if (!found) {
                matched = false;
                break;
            }
            l++;
            r--;
        }

        if (matched) {
            if ((strict && chars < limit) || (!strict && chars <= limit)) {
                total++;
            }
        }
        return total;
    }

public:
    int strobogrammaticInRange(string low, string high) {
        return countUpTo(high, false) - countUpTo(low, true);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} low
     * @param {string} high
     * @return {number}
     */
    strobogrammaticInRange(low, high) {
        const pairs = [
            ['0', '0'],
            ['1', '1'],
            ['6', '9'],
            ['8', '8'],
            ['9', '6'],
        ];

        const innerWays = (rem) => {
            if (rem <= 0) return 1;
            let ways = 1;
            for (let i = 0; i < Math.floor(rem / 2); i++) {
                ways *= 5;
            }
            if (rem % 2 === 1) {
                ways *= 3;
            }
            return ways;
        };

        const countUpTo = (limit, strict) => {
            const n = limit.length;
            let total = 0;
            for (let len = 1; len < n; len++) {
                total += len === 1 ? 3 : 4 * innerWays(len - 2);
            }

            const chars = new Array(n);
            let matched = true;
            let l = 0;
            let r = n - 1;
            while (l <= r) {
                const ways = innerWays(r - l - 1);
                let found = false;
                for (const [a, b] of pairs) {
                    if (l === 0 && n > 1 && a === '0') continue;
                    if (l === r && a !== b) continue;
                    if (a < limit[l]) {
                        total += ways;
                    } else if (a === limit[l]) {
                        chars[l] = a;
                        chars[r] = b;
                        found = true;
                    }
                }
                if (!found) {
                    matched = false;
                    break;
                }
                l++;
                r--;
            }

            if (matched) {
                const s = chars.join('');
                if ((strict && s < limit) || (!strict && s <= limit)) {
                    total++;
                }
            }
            return total;
        };

        return countUpTo(high, false) - countUpTo(low, true);
    }
}
```

```csharp
public class Solution {
    private static readonly char[] LeftDigits = { '0', '1', '6', '8', '9' };
    private static readonly char[] RightDigits = { '0', '1', '9', '8', '6' };

    public int StrobogrammaticInRange(string low, string high) {
        return CountUpTo(high, false) - CountUpTo(low, true);
    }

    private int InnerWays(int rem) {
        if (rem <= 0) return 1;
        int ways = 1;
        for (int i = 0; i < rem / 2; i++) {
            ways *= 5;
        }
        if (rem % 2 == 1) {
            ways *= 3;
        }
        return ways;
    }

    private int CountUpTo(string limit, bool strict) {
        int n = limit.Length;
        int total = 0;
        for (int len = 1; len < n; len++) {
            total += (len == 1) ? 3 : 4 * InnerWays(len - 2);
        }

        char[] chars = new char[n];
        bool matched = true;
        int l = 0, r = n - 1;
        while (l <= r) {
            int ways = InnerWays(r - l - 1);
            bool found = false;
            for (int i = 0; i < 5; i++) {
                if (l == 0 && n > 1 && LeftDigits[i] == '0') continue;
                if (l == r && LeftDigits[i] != RightDigits[i]) continue;
                if (LeftDigits[i] < limit[l]) {
                    total += ways;
                } else if (LeftDigits[i] == limit[l]) {
                    chars[l] = LeftDigits[i];
                    chars[r] = RightDigits[i];
                    found = true;
                }
            }
            if (!found) {
                matched = false;
                break;
            }
            l++;
            r--;
        }

        if (matched) {
            int cmp = string.CompareOrdinal(new string(chars), limit);
            if ((strict && cmp < 0) || (!strict && cmp <= 0)) {
                total++;
            }
        }
        return total;
    }
}
```

```go
func strobogrammaticInRange(low string, high string) int {
    leftDigits := "01689"
    rightDigits := "01986"

    innerWays := func(rem int) int {
        if rem <= 0 {
            return 1
        }
        ways := 1
        for i := 0; i < rem/2; i++ {
            ways *= 5
        }
        if rem%2 == 1 {
            ways *= 3
        }
        return ways
    }

    countUpTo := func(limit string, strict bool) int {
        n := len(limit)
        total := 0
        for length := 1; length < n; length++ {
            if length == 1 {
                total += 3
            } else {
                total += 4 * innerWays(length-2)
            }
        }

        chars := make([]byte, n)
        matched := true
        l, r := 0, n-1
        for l <= r {
            ways := innerWays(r - l - 1)
            found := false
            for i := 0; i < 5; i++ {
                if l == 0 && n > 1 && leftDigits[i] == '0' {
                    continue
                }
                if l == r && leftDigits[i] != rightDigits[i] {
                    continue
                }
                if leftDigits[i] < limit[l] {
                    total += ways
                } else if leftDigits[i] == limit[l] {
                    chars[l] = leftDigits[i]
                    chars[r] = rightDigits[i]
                    found = true
                }
            }
            if !found {
                matched = false
                break
            }
            l++
            r--
        }

        if matched {
            s := string(chars)
            if (strict && s < limit) || (!strict && s <= limit) {
                total++
            }
        }
        return total
    }

    return countUpTo(high, false) - countUpTo(low, true)
}
```

```kotlin
class Solution {
    fun strobogrammaticInRange(low: String, high: String): Int {
        val leftDigits = "01689"
        val rightDigits = "01986"

        fun innerWays(rem: Int): Int {
            if (rem <= 0) return 1
            var ways = 1
            repeat(rem / 2) { ways *= 5 }
            if (rem % 2 == 1) ways *= 3
            return ways
        }

        fun countUpTo(limit: String, strict: Boolean): Int {
            val n = limit.length
            var total = 0
            for (len in 1 until n) {
                total += if (len == 1) 3 else 4 * innerWays(len - 2)
            }

            val chars = CharArray(n)
            var matched = true
            var l = 0
            var r = n - 1
            while (l <= r) {
                val ways = innerWays(r - l - 1)
                var found = false
                for (i in 0..4) {
                    if (l == 0 && n > 1 && leftDigits[i] == '0') continue
                    if (l == r && leftDigits[i] != rightDigits[i]) continue
                    if (leftDigits[i] < limit[l]) {
                        total += ways
                    } else if (leftDigits[i] == limit[l]) {
                        chars[l] = leftDigits[i]
                        chars[r] = rightDigits[i]
                        found = true
                    }
                }
                if (!found) {
                    matched = false
                    break
                }
                l++
                r--
            }

            if (matched) {
                val s = String(chars)
                if ((strict && s < limit) || (!strict && s <= limit)) {
                    total++
                }
            }
            return total
        }

        return countUpTo(high, false) - countUpTo(low, true)
    }
}
```

```swift
class Solution {
    func strobogrammaticInRange(_ low: String, _ high: String) -> Int {
        let leftDigits = Array("01689")
        let rightDigits = Array("01986")

        func innerWays(_ rem: Int) -> Int {
            if rem <= 0 { return 1 }
            var ways = 1
            for _ in 0..<(rem / 2) {
                ways *= 5
            }
            if rem % 2 == 1 {
                ways *= 3
            }
            return ways
        }

        func countUpTo(_ limit: String, _ strict: Bool) -> Int {
            let lim = Array(limit)
            let n = lim.count
            var total = 0
            if n > 1 {
                for len in 1..<n {
                    total += (len == 1) ? 3 : 4 * innerWays(len - 2)
                }
            }

            var chars = Array(repeating: Character("0"), count: n)
            var matched = true
            var l = 0
            var r = n - 1
            while l <= r {
                let ways = innerWays(r - l - 1)
                var found = false
                for i in 0..<5 {
                    if l == 0 && n > 1 && leftDigits[i] == "0" { continue }
                    if l == r && leftDigits[i] != rightDigits[i] { continue }
                    if leftDigits[i] < lim[l] {
                        total += ways
                    } else if leftDigits[i] == lim[l] {
                        chars[l] = leftDigits[i]
                        chars[r] = rightDigits[i]
                        found = true
                    }
                }
                if !found {
                    matched = false
                    break
                }
                l += 1
                r -= 1
            }

            if matched {
                let s = String(chars)
                if (strict && s < limit) || (!strict && s <= limit) {
                    total += 1
                }
            }
            return total
        }

        return countUpTo(high, false) - countUpTo(low, true)
    }
}
```

```rust
impl Solution {
    pub fn strobogrammatic_in_range(low: String, high: String) -> i32 {
        fn inner_ways(rem: i32) -> i32 {
            if rem <= 0 {
                return 1;
            }
            let mut ways = 1;
            for _ in 0..(rem / 2) {
                ways *= 5;
            }
            if rem % 2 == 1 {
                ways *= 3;
            }
            ways
        }

        fn count_up_to(limit: &str, strict: bool) -> i32 {
            let left_digits = b"01689";
            let right_digits = b"01986";
            let lim = limit.as_bytes();
            let n = lim.len();
            let mut total = 0;
            for len in 1..n {
                total += if len == 1 {
                    3
                } else {
                    4 * inner_ways(len as i32 - 2)
                };
            }

            let mut chars = vec![b'0'; n];
            let mut matched = true;
            let mut l: i32 = 0;
            let mut r: i32 = n as i32 - 1;
            while l <= r {
                let ways = inner_ways(r - l - 1);
                let mut found = false;
                for i in 0..5 {
                    if l == 0 && n > 1 && left_digits[i] == b'0' {
                        continue;
                    }
                    if l == r && left_digits[i] != right_digits[i] {
                        continue;
                    }
                    if left_digits[i] < lim[l as usize] {
                        total += ways;
                    } else if left_digits[i] == lim[l as usize] {
                        chars[l as usize] = left_digits[i];
                        chars[r as usize] = right_digits[i];
                        found = true;
                    }
                }
                if !found {
                    matched = false;
                    break;
                }
                l += 1;
                r -= 1;
            }

            if matched {
                let s = std::str::from_utf8(&chars).unwrap();
                if (strict && s < limit) || (!strict && s <= limit) {
                    total += 1;
                }
            }
            total
        }

        count_up_to(&high, false) - count_up_to(&low, true)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} low
     * @param {string} high
     * @return {number}
     */
    strobogrammaticInRange(low: string, high: string): number {
        const pairs: [string, string][] = [
            ['0', '0'],
            ['1', '1'],
            ['6', '9'],
            ['8', '8'],
            ['9', '6'],
        ];

        const innerWays = (rem: number): number => {
            if (rem <= 0) return 1;
            let ways = 1;
            for (let i = 0; i < Math.floor(rem / 2); i++) {
                ways *= 5;
            }
            if (rem % 2 === 1) {
                ways *= 3;
            }
            return ways;
        };

        const countUpTo = (limit: string, strict: boolean): number => {
            const n = limit.length;
            let total = 0;
            for (let len = 1; len < n; len++) {
                total += len === 1 ? 3 : 4 * innerWays(len - 2);
            }

            const chars: string[] = new Array(n);
            let matched = true;
            let l = 0;
            let r = n - 1;
            while (l <= r) {
                const ways = innerWays(r - l - 1);
                let found = false;
                for (const [a, b] of pairs) {
                    if (l === 0 && n > 1 && a === '0') continue;
                    if (l === r && a !== b) continue;
                    if (a < limit[l]) {
                        total += ways;
                    } else if (a === limit[l]) {
                        chars[l] = a;
                        chars[r] = b;
                        found = true;
                    }
                }
                if (!found) {
                    matched = false;
                    break;
                }
                l++;
                r--;
            }

            if (matched) {
                const s = chars.join('');
                if ((strict && s < limit) || (!strict && s <= limit)) {
                    total++;
                }
            }
            return total;
        };

        return countUpTo(high, false) - countUpTo(low, true);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(L^2)$ (or $O(L)$ if powers of 5 are precomputed)
- Space complexity: $O(L)$

> Where $L$ is the number of digits in `high`. Since $L \le 15$, both the loop over shorter lengths and the prefix scan run in a handful of iterations.

---

## Common Pitfalls

### Allowing Leading Zeros or Invalid Middle Digits

Multi-digit strobogrammatic numbers such as `"00"` or `"080"` are invalid because leading zeros are forbidden, yet single-digit `"0"` **is** valid. Similarly, when `l == r` (the center of an odd-length number), only `'0'`, `'1'`, and `'8'` are allowed — `'6'` and `'9'` rotate into each other rather than themselves.

### Comparing Strings of Different Lengths Lexicographically

Lexicographical comparison only matches numeric order when two decimal strings have the **same length** (for example, `"100" < "50"` lexicographically even though $100 > 50$). Always guard `s >= low` with `s.length == low.length` (or `s.length > low.length || s >= low`), and likewise for `high`.
