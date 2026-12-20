## Prerequisites

- **Dynamic Programming** — Combining prefixes that have the same possible continuations
- **Modular Arithmetic** — Keeping large counts within a fixed range

---

## 1. Digit Dynamic Programming

### Intuition

The bounds can contain 100 digits, so we need to count whole groups of numbers at once. First consider a single bound. Build numbers one digit at a time from left to right, padding shorter numbers with leading zeros.

Two details determine which digits can come next.

- **The last digit** determines the stepping rule. After a `4`, for example, only `3` or `5` is legal.
- **The tight flag** records whether the prefix still matches the bound. A matching prefix can use digits only up to the next digit of the bound. A smaller prefix may use any digit allowed by the stepping rule.

We can combine all prefixes with the same two details by storing their count in `dp[tight][last]`. Use `10` as a special last digit for an empty prefix. A zero in this state is just padding. After the number starts, a zero is a real digit that can only be followed by `1`.

At the end, the prefixes with a clear tight flag are strictly below the bound. Those with a set flag equal it. This lets us count numbers up to and including `high` and subtract the count strictly below `low` without subtracting one from a long decimal string.

For the range `[8, 21]`, there are twelve stepping numbers through `21`, namely the nine positive single digits and `10`, `12` and `21`. Seven are below `8`, leaving five in the range.

### Algorithm

1. For a given bound, start with `dp[1][10] = 1`. The empty prefix matches the bound so far.
2. For each position, create a fresh table and try all digits up to the current limit for each state.
3. If the number has started, skip digits whose difference from the last digit is anything other than one.
4. Keep the tight flag set only if it was already set and we matched this digit of the bound. Keep the empty state only when appending a padding zero.
5. Add the old count to the new state modulo $10^9 + 7$.
6. Sum the completed, nonempty states for each bound. Include matching states only for `high`. Subtract the lower count from the upper count modulo $10^9 + 7$.

::tabs-start

```python
class Solution:
    def countSteppingNumbers(self, low: str, high: str) -> int:
        mod = 1_000_000_007

        def count(bound, inclusive):
            dp = [[0] * 11 for _ in range(2)]
            dp[1][10] = 1
            for ch in bound:
                nxt = [[0] * 11 for _ in range(2)]
                for tight in range(2):
                    limit = int(ch) if tight else 9
                    for last, ways in enumerate(dp[tight]):
                        for d in range(limit + 1):
                            if last != 10 and abs(last - d) != 1:
                                continue
                            t = int(tight and d == limit)
                            k = 10 if last == 10 and d == 0 else d
                            nxt[t][k] = (nxt[t][k] + ways) % mod
                dp = nxt
            return (sum(dp[0][:10]) + (sum(dp[1][:10]) if inclusive else 0)) % mod

        return (count(high, True) - count(low, False)) % mod
```

```java
class Solution {
    public int countSteppingNumbers(String low, String high) {
    return (count(high, true) - count(low, false) + 1000000007) % 1000000007;
        }

        private int count(String bound, boolean inclusive) {
        int mod = 1000000007;
        int[][] dp = new int[2][11];
        dp[1][10] = 1;
        for (char ch : bound.toCharArray()) {
            int[][] next = new int[2][11];
            for (int tight = 0; tight <= 1; tight++) {
                int limit = tight == 1 ? ch - '0' : 9;
                for (int last = 0; last <= 10; last++) {
                    for (int d = 0; d <= limit; d++) {
                        if (last != 10 && Math.abs(last - d) != 1) continue;
                        int t = tight == 1 && d == limit ? 1 : 0;
                        int k = last == 10 && d == 0 ? 10 : d;
                        next[t][k] = (next[t][k] + dp[tight][last]) % mod;
                    }
                }
            }
            dp = next;
        }
        int result = 0;
        for (int d = 0; d < 10; d++) {
            result = (result + dp[0][d]) % mod;
            if (inclusive) result = (result + dp[1][d]) % mod;
        }
        return result;
    }
}
```

```cpp
class Solution {
public:
int countSteppingNumbers(string low, string high) {
        return (count(high, true) - count(low, false) + 1000000007) % 1000000007;
    }

        int count(const string& bound, bool inclusive) {
        int mod = 1000000007;
        array<array<int, 11>, 2> dp{};
        dp[1][10] = 1;
        for (char ch : bound) {
            array<array<int, 11>, 2> next{};
            for (int tight = 0; tight <= 1; tight++) {
                int limit = tight == 1 ? ch - '0' : 9;
                for (int last = 0; last <= 10; last++) {
                    for (int d = 0; d <= limit; d++) {
                        if (last != 10 && abs(last - d) != 1) continue;
                        int t = tight == 1 && d == limit ? 1 : 0;
                        int k = last == 10 && d == 0 ? 10 : d;
                        next[t][k] = (next[t][k] + dp[tight][last]) % mod;
                    }
                }
            }
            dp = next;
        }
        int result = 0;
        for (int d = 0; d < 10; d++) {
            result = (result + dp[0][d]) % mod;
            if (inclusive) result = (result + dp[1][d]) % mod;
        }
        return result;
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
    countSteppingNumbers(low, high) {
        const mod = 1000000007;
        function count(bound, inclusive) {
            let dp = [Array(11).fill(0), Array(11).fill(0)];
            dp[1][10] = 1;
            for (const ch of bound) {
                const next = [Array(11).fill(0), Array(11).fill(0)];
                for (let tight = 0; tight <= 1; tight++) {
                    const limit = tight ? Number(ch) : 9;
                    for (let last = 0; last <= 10; last++) {
                        for (let d = 0; d <= limit; d++) {
                            if (last !== 10 && Math.abs(last - d) !== 1)
                                continue;
                            const t = tight && d === limit ? 1 : 0;
                            const k = last === 10 && d === 0 ? 10 : d;
                            next[t][k] = (next[t][k] + dp[tight][last]) % mod;
                        }
                    }
                }
                dp = next;
            }
            let result = 0;
            for (let d = 0; d < 10; d++) {
                result = (result + dp[0][d]) % mod;
                if (inclusive) result = (result + dp[1][d]) % mod;
            }
            return result;
        }
        return (count(high, true) - count(low, false) + mod) % mod;
    }
}
```

```csharp
public class Solution {
    public int CountSteppingNumbers(string low, string high) {
    return (count(high, true) - count(low, false) + 1000000007) % 1000000007;
        }

        private int count(string bound, bool inclusive) {
        int mod = 1000000007;
        int[,] dp = new int[2,11];
        dp[1, 10] = 1;
        foreach (char ch in bound) {
            int[,] next = new int[2,11];
            for (int tight = 0; tight <= 1; tight++) {
                int limit = tight == 1 ? ch - '0' : 9;
                for (int last = 0; last <= 10; last++) {
                    for (int d = 0; d <= limit; d++) {
                        if (last != 10 && Math.Abs(last - d) != 1) continue;
                        int t = tight == 1 && d == limit ? 1 : 0;
                        int k = last == 10 && d == 0 ? 10 : d;
                        next[t, k] = (next[t, k] + dp[tight, last]) % mod;
                    }
                }
            }
            dp = next;
        }
        int result = 0;
        for (int d = 0; d < 10; d++) {
            result = (result + dp[0, d]) % mod;
            if (inclusive) result = (result + dp[1, d]) % mod;
        }
        return result;
    }
}
```

```go
func countSteppingNumbers(low string, high string) int {
    const mod = 1000000007
    count := func(bound string, inclusive bool) int {
        var dp [2][11]int
        dp[1][10] = 1
        for _, ch := range bound {
            var next [2][11]int
            for tight := 0; tight <= 1; tight++ {
                limit := 9
                if tight == 1 { limit = int(ch - '0') }
                for last, ways := range dp[tight] {
                    for d := 0; d <= limit; d++ {
                        if last != 10 && last != d+1 && last != d-1 { continue }
                        t, k := 0, d
                        if tight == 1 && d == limit { t = 1 }
                        if last == 10 && d == 0 { k = 10 }
                        next[t][k] = (next[t][k] + ways) % mod
                    }
                }
            }
            dp = next
        }
        result := 0
        for d := 0; d < 10; d++ {
            result = (result + dp[0][d]) % mod
            if inclusive { result = (result + dp[1][d]) % mod }
        }
        return result
    }
    return (count(high, true) - count(low, false) + mod) % mod
}
```

```kotlin
class Solution {
    fun countSteppingNumbers(low: String, high: String): Int {
        val mod = 1_000_000_007
        fun count(bound: String, inclusive: Boolean): Int {
            var dp = Array(2) { IntArray(11) }
            dp[1][10] = 1
            for (ch in bound) {
                val next = Array(2) { IntArray(11) }
                for (tight in 0..1) {
                    val limit = if (tight == 1) ch - '0' else 9
                    for (last in 0..10) {
                        for (d in 0..limit) {
                            if (last != 10 && kotlin.math.abs(last - d) != 1) continue
                            val t = if (tight == 1 && d == limit) 1 else 0
                            val k = if (last == 10 && d == 0) 10 else d
                            next[t][k] = (next[t][k] + dp[tight][last]) % mod
                        }
                    }
                }
                dp = next
            }
            var result = 0
            for (d in 0..9) {
                result = (result + dp[0][d]) % mod
                if (inclusive) result = (result + dp[1][d]) % mod
            }
            return result
        }
        return (count(high, true) - count(low, false) + mod) % mod
    }
}
```

```swift
class Solution {
    func countSteppingNumbers(_ low: String, _ high: String) -> Int {
        let mod = 1_000_000_007
        func count(_ bound: String, _ inclusive: Bool) -> Int {
            let zeros = Array(repeating: 0, count: 11)
            var dp = [zeros, zeros]
            dp[1][10] = 1
            for ch in bound.utf8 {
                var next = [zeros, zeros]
                for tight in 0...1 {
                    let limit = tight == 1 ? Int(ch - 48) : 9
                    for last in 0...10 {
                        for d in 0...limit {
                            if last != 10 && abs(last - d) != 1 { continue }
                            let t = tight == 1 && d == limit ? 1 : 0
                            let k = last == 10 && d == 0 ? 10 : d
                            next[t][k] = (next[t][k] + dp[tight][last]) % mod
                        }
                    }
                }
                dp = next
            }
            var result = 0
            for d in 0..<10 {
                result = (result + dp[0][d]) % mod
                if inclusive { result = (result + dp[1][d]) % mod }
            }
            return result
        }
        return (count(high, true) - count(low, false) + mod) % mod
    }
}
```

```rust
impl Solution {
    pub fn count_stepping_numbers(low: String, high: String) -> i32 {
        const MOD: i32 = 1_000_000_007;
        fn count(bound: &str, inclusive: bool) -> i32 {
            let mut dp = [[0; 11]; 2];
            dp[1][10] = 1;
            for ch in bound.bytes() {
                let mut next = [[0; 11]; 2];
                for tight in 0..=1 {
                    let limit = if tight == 1 { (ch - b'0') as usize } else { 9 };
                    for last in 0_usize..=10 {
                        for d in 0..=limit {
                            if last != 10 && last.abs_diff(d) != 1 { continue; }
                            let t = (tight == 1 && d == limit) as usize;
                            let k = if last == 10 && d == 0 { 10 } else { d };
                            next[t][k] = (next[t][k] + dp[tight][last]) % MOD;
                        }
                    }
                }
                dp = next;
            }
            let mut result = 0;
            for d in 0..10 {
                result = (result + dp[0][d]) % MOD;
                if inclusive { result = (result + dp[1][d]) % MOD; }
            }
            result
        }
        (count(&high, true) - count(&low, false) + MOD) % MOD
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
    countSteppingNumbers(low: string, high: string): number {
        const mod = 1000000007;
        function count(bound: string, inclusive: boolean) {
            let dp = [Array(11).fill(0), Array(11).fill(0)];
            dp[1][10] = 1;
            for (const ch of bound) {
                const next = [Array(11).fill(0), Array(11).fill(0)];
                for (let tight = 0; tight <= 1; tight++) {
                    const limit = tight ? Number(ch) : 9;
                    for (let last = 0; last <= 10; last++) {
                        for (let d = 0; d <= limit; d++) {
                            if (last !== 10 && Math.abs(last - d) !== 1)
                                continue;
                            const t = tight && d === limit ? 1 : 0;
                            const k = last === 10 && d === 0 ? 10 : d;
                            next[t][k] = (next[t][k] + dp[tight][last]) % mod;
                        }
                    }
                }
                dp = next;
            }
            let result = 0;
            for (let d = 0; d < 10; d++) {
                result = (result + dp[0][d]) % mod;
                if (inclusive) result = (result + dp[1][d]) % mod;
            }
            return result;
        }
        return (count(high, true) - count(low, false) + mod) % mod;
    }
}
```

::tabs-end

### Time & Space Complexity

- Each digit has 22 states and at most 10 transitions per state. For $d$ digits in the longer bound, the running time is $O(d)$.
- The two rolling tables use $O(1)$ extra space. Java also allocates an $O(d)$ character array when it calls `toCharArray()`.

---

## Common Pitfalls

### Treating Padding as a Real Zero

If `007` had to step from the second zero to the seven, the algorithm would reject a valid single-digit number. Stay in the empty state until the first nonzero digit and exclude the all-zero state at the end.

### Dropping the Lower Endpoint

Subtracting every stepping number through `low` would lose `low` itself when it qualifies. For `low = high = "12"` the answer must be one.
