## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Depth-First Search (DFS) / Backtracking** - Generating numbers built exclusively from a restricted digit set while pruning values greater than `n`
- **Strobogrammatic Numbers** - Recognizing numbers that remain identical after a 180-degree rotation
- **Digit-by-Digit Counting (Combinatorics)** - Counting valid numbers less than or equal to an upper bound `n` without enumerating each one

---

## 1. Backtracking (DFS)

### Intuition

Checking every integer from `1` to `n` is impossible when `n` reaches $10^9$. However, only five digits (`0`, `1`, `6`, `8`, `9`) can appear in a confusing number, so there are at most $5^9 + 1 \approx 1.95 \times 10^6$ valid candidates up to $10^9$.

Rather than constructing each candidate and reversing its digits afterward, we can maintain its 180-degree rotation incrementally during DFS. If the current number `num` has $k$ digits, `rotated` is its rotated value, and `place` equals $10^k$, appending a digit `d` with rotated image `mapped` produces:
- `nextNum = num * 10 + d`
- `nextRotated = mapped * place + rotated`
- `nextPlace = place * 10`

Any trailing zeros appended to `num` automatically become discarded leading zeros in `nextRotated`, and we can check whether `num` is confusing in $O(1)$ time via `num != rotated`.

### Algorithm

1. Define the five valid digit pairs `(digit, mapped)`: `(0, 0)`, `(1, 1)`, `(6, 9)`, `(8, 8)`, and `(9, 6)`.
2. Define a recursive function `dfs(num, rotated, place)` using 64-bit integers to prevent overflow:
    - Initialize `count = 1` if `num != rotated`, else `0`.
    - For each `(digit, mapped)` pair:
        - Compute `nextNum = num * 10 + digit`.
        - If `0 < nextNum <= n`, add `dfs(nextNum, mapped * place + rotated, place * 10)` to `count`.
    - Return `count`.
3. Return `dfs(0, 0, 1)`. Because `nextNum > 0` is enforced, `0` is never recursed into as a leading zero.

::tabs-start

```python
class Solution:
    def confusingNumberII(self, n: int) -> int:
        pairs = ((0, 0), (1, 1), (6, 9), (8, 8), (9, 6))

        def dfs(num: int, rotated: int, place: int) -> int:
            count = 1 if num != rotated else 0
            for digit, mapped in pairs:
                next_num = num * 10 + digit
                if 0 < next_num <= n:
                    count += dfs(next_num, mapped * place + rotated, place * 10)
            return count

        return dfs(0, 0, 1)
```

```java
public class Solution {
    private static final int[] DIGITS = {0, 1, 6, 8, 9};
    private static final int[] MAPPED = {0, 1, 9, 8, 6};

    public int confusingNumberII(int n) {
        return dfs(0, 0, 1, n);
    }

    private int dfs(long num, long rotated, long place, int n) {
        int count = num != rotated ? 1 : 0;
        for (int i = 0; i < 5; i++) {
            long nextNum = num * 10 + DIGITS[i];
            if (nextNum > 0 && nextNum <= n) {
                count += dfs(nextNum, MAPPED[i] * place + rotated, place * 10, n);
            }
        }
        return count;
    }
}
```

```cpp
class Solution {
public:
    int confusingNumberII(int n) {
        return dfs(0, 0, 1, n);
    }

private:
    int dfs(long long num, long long rotated, long long place, int n) {
        static constexpr int digits[5] = {0, 1, 6, 8, 9};
        static constexpr int mapped[5] = {0, 1, 9, 8, 6};

        int count = num != rotated ? 1 : 0;
        for (int i = 0; i < 5; i++) {
            long long nextNum = num * 10 + digits[i];
            if (nextNum > 0 && nextNum <= n) {
                count += dfs(nextNum, mapped[i] * place + rotated, place * 10, n);
            }
        }
        return count;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    confusingNumberII(n) {
        const digits = [0, 1, 6, 8, 9];
        const mapped = [0, 1, 9, 8, 6];

        const dfs = (num, rotated, place) => {
            let count = num !== rotated ? 1 : 0;
            for (let i = 0; i < 5; i++) {
                const nextNum = num * 10 + digits[i];
                if (nextNum > 0 && nextNum <= n) {
                    count += dfs(
                        nextNum,
                        mapped[i] * place + rotated,
                        place * 10,
                    );
                }
            }
            return count;
        };

        return dfs(0, 0, 1);
    }
}
```

```csharp
public class Solution {
    private static readonly int[] Digits = { 0, 1, 6, 8, 9 };
    private static readonly int[] Mapped = { 0, 1, 9, 8, 6 };

    public int ConfusingNumberII(int n) {
        return Dfs(0, 0, 1, n);
    }

    private int Dfs(long num, long rotated, long place, int n) {
        int count = num != rotated ? 1 : 0;
        for (int i = 0; i < 5; i++) {
            long nextNum = num * 10 + Digits[i];
            if (nextNum > 0 && nextNum <= n) {
                count += Dfs(nextNum, Mapped[i] * place + rotated, place * 10, n);
            }
        }
        return count;
    }
}
```

```go
func confusingNumberII(n int) int {
	digits := [5]int64{0, 1, 6, 8, 9}
	mapped := [5]int64{0, 1, 9, 8, 6}
	limit := int64(n)

	var dfs func(num, rotated, place int64) int
	dfs = func(num, rotated, place int64) int {
		count := 0
		if num != rotated {
			count = 1
		}
		for i := 0; i < 5; i++ {
			nextNum := num*10 + digits[i]
			if nextNum > 0 && nextNum <= limit {
				count += dfs(nextNum, mapped[i]*place+rotated, place*10)
			}
		}
		return count
	}

	return dfs(0, 0, 1)
}
```

```kotlin
class Solution {
    fun confusingNumberII(n: Int): Int {
        val digits = longArrayOf(0, 1, 6, 8, 9)
        val mapped = longArrayOf(0, 1, 9, 8, 6)
        val limit = n.toLong()

        fun dfs(num: Long, rotated: Long, place: Long): Int {
            var count = if (num != rotated) 1 else 0
            for (i in 0 until 5) {
                val nextNum = num * 10 + digits[i]
                if (nextNum > 0 && nextNum <= limit) {
                    count += dfs(nextNum, mapped[i] * place + rotated, place * 10)
                }
            }
            return count
        }

        return dfs(0, 0, 1)
    }
}
```

```swift
class Solution {
    func confusingNumberII(_ n: Int) -> Int {
        let digits = [0, 1, 6, 8, 9]
        let mapped = [0, 1, 9, 8, 6]

        func dfs(_ num: Int, _ rotated: Int, _ place: Int) -> Int {
            var count = num != rotated ? 1 : 0
            for i in 0..<5 {
                let nextNum = num * 10 + digits[i]
                if nextNum > 0 && nextNum <= n {
                    count += dfs(nextNum, mapped[i] * place + rotated, place * 10)
                }
            }
            return count
        }

        return dfs(0, 0, 1)
    }
}
```

```rust
impl Solution {
    pub fn confusing_number_ii(n: i32) -> i32 {
        fn dfs(num: i64, rotated: i64, place: i64, limit: i64) -> i32 {
            const PAIRS: [(i64, i64); 5] = [(0, 0), (1, 1), (6, 9), (8, 8), (9, 6)];
            let mut count = if num != rotated { 1 } else { 0 };
            for (digit, mapped) in PAIRS {
                let next_num = num * 10 + digit;
                if next_num > 0 && next_num <= limit {
                    count += dfs(next_num, mapped * place + rotated, place * 10, limit);
                }
            }
            count
        }

        dfs(0, 0, 1, n as i64)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    confusingNumberII(n: number): number {
        const digits = [0, 1, 6, 8, 9];
        const mapped = [0, 1, 9, 8, 6];

        const dfs = (num: number, rotated: number, place: number): number => {
            let count = num !== rotated ? 1 : 0;
            for (let i = 0; i < 5; i++) {
                const nextNum = num * 10 + digits[i];
                if (nextNum > 0 && nextNum <= n) {
                    count += dfs(
                        nextNum,
                        mapped[i] * place + rotated,
                        place * 10,
                    );
                }
            }
            return count;
        };

        return dfs(0, 0, 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(5^D)$
- Space complexity: $O(D)$

> Where $D = \lfloor \log_{10}(n) \rfloor + 1$ is the number of decimal digits in `n`. Each of the at most $5^D$ valid-digit numbers up to `n` is visited once with $O(1)$ work per node, and the recursion depth is at most $D$.

---

## 2. Combinatorics (Total Valid Minus Strobogrammatic)

### Intuition

Every integer in `[1, n]` composed solely of `{0, 1, 6, 8, 9}` is either **confusing** (changes under 180-degree rotation) or **strobogrammatic** (stays identical under 180-degree rotation). Therefore:
`confusing(n) = valid(n) - strobogrammatic(n)`.

Both quantities can be computed in $O(D)$ time directly from the decimal digits `s` of `n` (of length $D$):

1. **Counting `valid(n)`:** Treat numbers in `[0, n]` as $D$-digit zero-padded strings over `{0, 1, 6, 8, 9}`. Scanning left to right, each valid digit strictly smaller than `s[i]` allows all $5^{D - 1 - i}$ combinations for the remaining positions. Stop as soon as `s[i]` is not a valid digit; if all digits of `s` are valid, add `1` for `n` itself. Finally, subtract `1` to exclude `0`.
2. **Counting `strobogrammatic(n)`:**
   - For every shorter length `len` from `1` to `D - 1`, there are `2` strobogrammatic numbers when `len == 1` (`1` and `8`), and $4 \times \text{innerStrobo}(\text{len} - 2)$ when `len >= 2` (four nonzero outer pairs `(1,1), (6,9), (8,8), (9,6)` wrapping any inner strobogrammatic pattern, where $\text{innerStrobo}(k) = 5^{\lfloor k / 2 \rfloor} \times 3^{k \bmod 2}$).
   - For exact length `D`, walk two pointers `l` and `r` from the outside in while matching the prefix of `s`. Any valid outer digit `a < s[l]` immediately guarantees the entire number is strictly smaller than `n`, contributing `innerStrobo(r - l - 1)` numbers. To keep matching `s[l]`, `s[l]` must be rotatable to some digit `b` placed at position `r`; we maintain a single boolean `suffixGreater` tracking whether the already-placed suffix `r..D-1` exceeds `s[r..D-1]`. At the center (`l == r` or `l > r`), we count the final matched candidate(s) accordingly.

### Algorithm

1. Convert `n` into its array of decimal digits `s` of length `d`, and precompute powers of `5` in `pow5[0..d]`.
2. Compute `valid`:
    - Scan `i` from `0` to `d - 1`: add `(count of valid digits < s[i]) * pow5[d - 1 - i]`. If `s[i]` is not rotatable, break.
    - If all digits of `s` are rotatable, increment `valid`. Subtract `1` to exclude `0`.
3. Define `innerStrobo(length)`: return `pow5[length / 2] * (length % 2 == 1 ? 3 : 1)`.
4. Compute `strobo`:
    - For `len` from `1` to `d - 1`: add `2` if `len == 1`, else `4 * innerStrobo(len - 2)`.
    - Set `l = 0`, `r = d - 1`, `suffixGreater = false`, `matchedPrefix = true`.
    - While `l < r`:
        - For each valid digit `a` (excluding `0` when `l == 0`) with `a < s[l]`, add `innerStrobo(r - l - 1)`.
        - If `s[l]` is not rotatable (or `l == 0` and `s[l] == 0`), set `matchedPrefix = false` and break.
        - Let `b = rot[s[l]]`. If `b > s[r]`, set `suffixGreater = true`; else if `b < s[r]`, set `suffixGreater = false`.
        - Move `l++` and `r--`.
    - If `matchedPrefix`:
        - If `l == r`, count each valid middle digit `a` (`{1, 8}` if `d == 1`, else `{0, 1, 8}`) where `a < s[l]` or (`a == s[l]` and `!suffixGreater`).
        - Else if `!suffixGreater`, increment `strobo` by `1`.
5. Return `valid - strobo`.

::tabs-start

```python
class Solution:
    def confusingNumberII(self, n: int) -> int:
        s = [int(ch) for ch in str(n)]
        d = len(s)
        valid_digits = (0, 1, 6, 8, 9)
        rot = [0, 1, -1, -1, -1, -1, 9, -1, 8, 6]

        pow5 = [1] * (d + 1)
        for i in range(1, d + 1):
            pow5[i] = pow5[i - 1] * 5

        valid = 0
        all_valid = True
        for i, digit in enumerate(s):
            smaller = sum(1 for dg in valid_digits if dg < digit)
            valid += smaller * pow5[d - 1 - i]
            if rot[digit] == -1:
                all_valid = False
                break
        if all_valid:
            valid += 1
        valid -= 1

        def inner_strobo(length: int) -> int:
            return pow5[length // 2] * (3 if length % 2 == 1 else 1)

        strobo = 0
        for length in range(1, d):
            if length == 1:
                strobo += 2
            else:
                strobo += 4 * inner_strobo(length - 2)

        l, r = 0, d - 1
        suffix_greater = False
        matched_prefix = True
        while l < r:
            candidates = (1, 6, 8, 9) if l == 0 else valid_digits
            for a in candidates:
                if a < s[l]:
                    strobo += inner_strobo(r - l - 1)
            if rot[s[l]] == -1 or (l == 0 and s[l] == 0):
                matched_prefix = False
                break
            b = rot[s[l]]
            if b > s[r]:
                suffix_greater = True
            elif b < s[r]:
                suffix_greater = False
            l += 1
            r -= 1

        if matched_prefix:
            if l == r:
                mids = (1, 8) if d == 1 else (0, 1, 8)
                for a in mids:
                    if a < s[l] or (a == s[l] and not suffix_greater):
                        strobo += 1
            elif not suffix_greater:
                strobo += 1

        return valid - strobo
```

```java
public class Solution {
    public int confusingNumberII(int n) {
        String str = String.valueOf(n);
        int d = str.length();
        int[] s = new int[d];
        for (int i = 0; i < d; i++) {
            s[i] = str.charAt(i) - '0';
        }

        int[] validDigits = {0, 1, 6, 8, 9};
        int[] rot = {0, 1, -1, -1, -1, -1, 9, -1, 8, 6};

        int[] pow5 = new int[d + 1];
        pow5[0] = 1;
        for (int i = 1; i <= d; i++) {
            pow5[i] = pow5[i - 1] * 5;
        }

        int valid = 0;
        boolean allValid = true;
        for (int i = 0; i < d; i++) {
            int smaller = 0;
            for (int dg : validDigits) {
                if (dg < s[i]) {
                    smaller++;
                }
            }
            valid += smaller * pow5[d - 1 - i];
            if (rot[s[i]] == -1) {
                allValid = false;
                break;
            }
        }
        if (allValid) {
            valid++;
        }
        valid--;

        int strobo = 0;
        for (int len = 1; len < d; len++) {
            if (len == 1) {
                strobo += 2;
            } else {
                strobo += 4 * innerStrobo(len - 2, pow5);
            }
        }

        int l = 0, r = d - 1;
        boolean suffixGreater = false;
        boolean matchedPrefix = true;
        while (l < r) {
            for (int a : validDigits) {
                if (l == 0 && a == 0) {
                    continue;
                }
                if (a < s[l]) {
                    strobo += innerStrobo(r - l - 1, pow5);
                }
            }
            if (rot[s[l]] == -1 || (l == 0 && s[l] == 0)) {
                matchedPrefix = false;
                break;
            }
            int b = rot[s[l]];
            if (b > s[r]) {
                suffixGreater = true;
            } else if (b < s[r]) {
                suffixGreater = false;
            }
            l++;
            r--;
        }

        if (matchedPrefix) {
            if (l == r) {
                int[] mids = d == 1 ? new int[] {1, 8} : new int[] {0, 1, 8};
                for (int a : mids) {
                    if (a < s[l] || (a == s[l] && !suffixGreater)) {
                        strobo++;
                    }
                }
            } else if (!suffixGreater) {
                strobo++;
            }
        }

        return valid - strobo;
    }

    private int innerStrobo(int len, int[] pow5) {
        return pow5[len / 2] * (len % 2 == 1 ? 3 : 1);
    }
}
```

```cpp
class Solution {
public:
    int confusingNumberII(int n) {
        string str = to_string(n);
        int d = str.size();
        vector<int> s(d);
        for (int i = 0; i < d; i++) {
            s[i] = str[i] - '0';
        }

        const int validDigits[5] = {0, 1, 6, 8, 9};
        const int rot[10] = {0, 1, -1, -1, -1, -1, 9, -1, 8, 6};

        vector<int> pow5(d + 1, 1);
        for (int i = 1; i <= d; i++) {
            pow5[i] = pow5[i - 1] * 5;
        }

        int valid = 0;
        bool allValid = true;
        for (int i = 0; i < d; i++) {
            int smaller = 0;
            for (int dg : validDigits) {
                if (dg < s[i]) {
                    smaller++;
                }
            }
            valid += smaller * pow5[d - 1 - i];
            if (rot[s[i]] == -1) {
                allValid = false;
                break;
            }
        }
        if (allValid) {
            valid++;
        }
        valid--;

        auto innerStrobo = [&](int len) {
            return pow5[len / 2] * (len % 2 == 1 ? 3 : 1);
        };

        int strobo = 0;
        for (int len = 1; len < d; len++) {
            if (len == 1) {
                strobo += 2;
            } else {
                strobo += 4 * innerStrobo(len - 2);
            }
        }

        int l = 0, r = d - 1;
        bool suffixGreater = false;
        bool matchedPrefix = true;
        while (l < r) {
            for (int a : validDigits) {
                if (l == 0 && a == 0) {
                    continue;
                }
                if (a < s[l]) {
                    strobo += innerStrobo(r - l - 1);
                }
            }
            if (rot[s[l]] == -1 || (l == 0 && s[l] == 0)) {
                matchedPrefix = false;
                break;
            }
            int b = rot[s[l]];
            if (b > s[r]) {
                suffixGreater = true;
            } else if (b < s[r]) {
                suffixGreater = false;
            }
            l++;
            r--;
        }

        if (matchedPrefix) {
            if (l == r) {
                for (int a : {0, 1, 8}) {
                    if (d == 1 && a == 0) {
                        continue;
                    }
                    if (a < s[l] || (a == s[l] && !suffixGreater)) {
                        strobo++;
                    }
                }
            } else if (!suffixGreater) {
                strobo++;
            }
        }

        return valid - strobo;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    confusingNumberII(n) {
        const s = String(n)
            .split('')
            .map((ch) => Number(ch));
        const d = s.length;
        const validDigits = [0, 1, 6, 8, 9];
        const rot = [0, 1, -1, -1, -1, -1, 9, -1, 8, 6];

        const pow5 = new Array(d + 1).fill(1);
        for (let i = 1; i <= d; i++) {
            pow5[i] = pow5[i - 1] * 5;
        }

        let valid = 0;
        let allValid = true;
        for (let i = 0; i < d; i++) {
            let smaller = 0;
            for (const dg of validDigits) {
                if (dg < s[i]) {
                    smaller++;
                }
            }
            valid += smaller * pow5[d - 1 - i];
            if (rot[s[i]] === -1) {
                allValid = false;
                break;
            }
        }
        if (allValid) {
            valid++;
        }
        valid--;

        const innerStrobo = (len) =>
            pow5[Math.floor(len / 2)] * (len % 2 === 1 ? 3 : 1);

        let strobo = 0;
        for (let len = 1; len < d; len++) {
            if (len === 1) {
                strobo += 2;
            } else {
                strobo += 4 * innerStrobo(len - 2);
            }
        }

        let l = 0;
        let r = d - 1;
        let suffixGreater = false;
        let matchedPrefix = true;
        while (l < r) {
            for (const a of validDigits) {
                if (l === 0 && a === 0) {
                    continue;
                }
                if (a < s[l]) {
                    strobo += innerStrobo(r - l - 1);
                }
            }
            if (rot[s[l]] === -1 || (l === 0 && s[l] === 0)) {
                matchedPrefix = false;
                break;
            }
            const b = rot[s[l]];
            if (b > s[r]) {
                suffixGreater = true;
            } else if (b < s[r]) {
                suffixGreater = false;
            }
            l++;
            r--;
        }

        if (matchedPrefix) {
            if (l === r) {
                const mids = d === 1 ? [1, 8] : [0, 1, 8];
                for (const a of mids) {
                    if (a < s[l] || (a === s[l] && !suffixGreater)) {
                        strobo++;
                    }
                }
            } else if (!suffixGreater) {
                strobo++;
            }
        }

        return valid - strobo;
    }
}
```

```csharp
public class Solution {
    public int ConfusingNumberII(int n) {
        string str = n.ToString();
        int d = str.Length;
        int[] s = new int[d];
        for (int i = 0; i < d; i++) {
            s[i] = str[i] - '0';
        }

        int[] validDigits = { 0, 1, 6, 8, 9 };
        int[] rot = { 0, 1, -1, -1, -1, -1, 9, -1, 8, 6 };

        int[] pow5 = new int[d + 1];
        pow5[0] = 1;
        for (int i = 1; i <= d; i++) {
            pow5[i] = pow5[i - 1] * 5;
        }

        int valid = 0;
        bool allValid = true;
        for (int i = 0; i < d; i++) {
            int smaller = 0;
            foreach (int dg in validDigits) {
                if (dg < s[i]) {
                    smaller++;
                }
            }
            valid += smaller * pow5[d - 1 - i];
            if (rot[s[i]] == -1) {
                allValid = false;
                break;
            }
        }
        if (allValid) {
            valid++;
        }
        valid--;

        int InnerStrobo(int len) => pow5[len / 2] * (len % 2 == 1 ? 3 : 1);

        int strobo = 0;
        for (int len = 1; len < d; len++) {
            if (len == 1) {
                strobo += 2;
            } else {
                strobo += 4 * InnerStrobo(len - 2);
            }
        }

        int l = 0, r = d - 1;
        bool suffixGreater = false;
        bool matchedPrefix = true;
        while (l < r) {
            foreach (int a in validDigits) {
                if (l == 0 && a == 0) {
                    continue;
                }
                if (a < s[l]) {
                    strobo += InnerStrobo(r - l - 1);
                }
            }
            if (rot[s[l]] == -1 || (l == 0 && s[l] == 0)) {
                matchedPrefix = false;
                break;
            }
            int b = rot[s[l]];
            if (b > s[r]) {
                suffixGreater = true;
            } else if (b < s[r]) {
                suffixGreater = false;
            }
            l++;
            r--;
        }

        if (matchedPrefix) {
            if (l == r) {
                int[] mids = d == 1 ? new int[] { 1, 8 } : new int[] { 0, 1, 8 };
                foreach (int a in mids) {
                    if (a < s[l] || (a == s[l] && !suffixGreater)) {
                        strobo++;
                    }
                }
            } else if (!suffixGreater) {
                strobo++;
            }
        }

        return valid - strobo;
    }
}
```

```go
func confusingNumberII(n int) int {
	str := strconv.Itoa(n)
	d := len(str)
	s := make([]int, d)
	for i := 0; i < d; i++ {
		s[i] = int(str[i] - '0')
	}

	validDigits := [5]int{0, 1, 6, 8, 9}
	rot := [10]int{0, 1, -1, -1, -1, -1, 9, -1, 8, 6}

	pow5 := make([]int, d+1)
	pow5[0] = 1
	for i := 1; i <= d; i++ {
		pow5[i] = pow5[i-1] * 5
	}

	valid := 0
	allValid := true
	for i := 0; i < d; i++ {
		smaller := 0
		for _, dg := range validDigits {
			if dg < s[i] {
				smaller++
			}
		}
		valid += smaller * pow5[d-1-i]
		if rot[s[i]] == -1 {
			allValid = false
			break
		}
	}
	if allValid {
		valid++
	}
	valid--

	innerStrobo := func(length int) int {
		mult := 1
		if length%2 == 1 {
			mult = 3
		}
		return pow5[length/2] * mult
	}

	strobo := 0
	for length := 1; length < d; length++ {
		if length == 1 {
			strobo += 2
		} else {
			strobo += 4 * innerStrobo(length-2)
		}
	}

	l, r := 0, d-1
	suffixGreater := false
	matchedPrefix := true
	for l < r {
		for _, a := range validDigits {
			if l == 0 && a == 0 {
				continue
			}
			if a < s[l] {
				strobo += innerStrobo(r - l - 1)
			}
		}
		if rot[s[l]] == -1 || (l == 0 && s[l] == 0) {
			matchedPrefix = false
			break
		}
		b := rot[s[l]]
		if b > s[r] {
			suffixGreater = true
		} else if b < s[r] {
			suffixGreater = false
		}
		l++
		r--
	}

	if matchedPrefix {
		if l == r {
			mids := []int{0, 1, 8}
			if d == 1 {
				mids = []int{1, 8}
			}
			for _, a := range mids {
				if a < s[l] || (a == s[l] && !suffixGreater) {
					strobo++
				}
			}
		} else if !suffixGreater {
			strobo++
		}
	}

	return valid - strobo
}
```

```kotlin
class Solution {
    fun confusingNumberII(n: Int): Int {
        val str = n.toString()
        val d = str.length
        val s = IntArray(d) { str[it] - '0' }

        val validDigits = intArrayOf(0, 1, 6, 8, 9)
        val rot = intArrayOf(0, 1, -1, -1, -1, -1, 9, -1, 8, 6)

        val pow5 = IntArray(d + 1)
        pow5[0] = 1
        for (i in 1..d) {
            pow5[i] = pow5[i - 1] * 5
        }

        var valid = 0
        var allValid = true
        for (i in 0 until d) {
            var smaller = 0
            for (dg in validDigits) {
                if (dg < s[i]) {
                    smaller++
                }
            }
            valid += smaller * pow5[d - 1 - i]
            if (rot[s[i]] == -1) {
                allValid = false
                break
            }
        }
        if (allValid) {
            valid++
        }
        valid--

        fun innerStrobo(len: Int): Int {
            return pow5[len / 2] * if (len % 2 == 1) 3 else 1
        }

        var strobo = 0
        for (len in 1 until d) {
            strobo += if (len == 1) 2 else 4 * innerStrobo(len - 2)
        }

        var l = 0
        var r = d - 1
        var suffixGreater = false
        var matchedPrefix = true
        while (l < r) {
            for (a in validDigits) {
                if (l == 0 && a == 0) {
                    continue
                }
                if (a < s[l]) {
                    strobo += innerStrobo(r - l - 1)
                }
            }
            if (rot[s[l]] == -1 || (l == 0 && s[l] == 0)) {
                matchedPrefix = false
                break
            }
            val b = rot[s[l]]
            if (b > s[r]) {
                suffixGreater = true
            } else if (b < s[r]) {
                suffixGreater = false
            }
            l++
            r--
        }

        if (matchedPrefix) {
            if (l == r) {
                val mids = if (d == 1) intArrayOf(1, 8) else intArrayOf(0, 1, 8)
                for (a in mids) {
                    if (a < s[l] || (a == s[l] && !suffixGreater)) {
                        strobo++
                    }
                }
            } else if (!suffixGreater) {
                strobo++
            }
        }

        return valid - strobo
    }
}
```

```swift
class Solution {
    func confusingNumberII(_ n: Int) -> Int {
        let s = String(n).map { Int($0.asciiValue! - 48) }
        let d = s.count
        let validDigits = [0, 1, 6, 8, 9]
        let rot = [0, 1, -1, -1, -1, -1, 9, -1, 8, 6]

        var pow5 = Array(repeating: 1, count: d + 1)
        for i in 1...d {
            pow5[i] = pow5[i - 1] * 5
        }

        var valid = 0
        var allValid = true
        for i in 0..<d {
            var smaller = 0
            for dg in validDigits where dg < s[i] {
                smaller += 1
            }
            valid += smaller * pow5[d - 1 - i]
            if rot[s[i]] == -1 {
                allValid = false
                break
            }
        }
        if allValid {
            valid += 1
        }
        valid -= 1

        func innerStrobo(_ len: Int) -> Int {
            return pow5[len / 2] * (len % 2 == 1 ? 3 : 1)
        }

        var strobo = 0
        if d > 1 {
            for len in 1..<d {
                strobo += len == 1 ? 2 : 4 * innerStrobo(len - 2)
            }
        }

        var l = 0
        var r = d - 1
        var suffixGreater = false
        var matchedPrefix = true
        while l < r {
            for a in validDigits {
                if l == 0 && a == 0 {
                    continue
                }
                if a < s[l] {
                    strobo += innerStrobo(r - l - 1)
                }
            }
            if rot[s[l]] == -1 || (l == 0 && s[l] == 0) {
                matchedPrefix = false
                break
            }
            let b = rot[s[l]]
            if b > s[r] {
                suffixGreater = true
            } else if b < s[r] {
                suffixGreater = false
            }
            l += 1
            r -= 1
        }

        if matchedPrefix {
            if l == r {
                let mids = d == 1 ? [1, 8] : [0, 1, 8]
                for a in mids {
                    if a < s[l] || (a == s[l] && !suffixGreater) {
                        strobo += 1
                    }
                }
            } else if !suffixGreater {
                strobo += 1
            }
        }

        return valid - strobo
    }
}
```

```rust
impl Solution {
    pub fn confusing_number_ii(n: i32) -> i32 {
        let s: Vec<usize> = n.to_string().bytes().map(|b| (b - b'0') as usize).collect();
        let d = s.len();
        let valid_digits = [0usize, 1, 6, 8, 9];
        let rot = [0i32, 1, -1, -1, -1, -1, 9, -1, 8, 6];

        let mut pow5 = vec![1i32; d + 1];
        for i in 1..=d {
            pow5[i] = pow5[i - 1] * 5;
        }

        let mut valid = 0i32;
        let mut all_valid = true;
        for i in 0..d {
            let smaller = valid_digits.iter().filter(|&&dg| dg < s[i]).count() as i32;
            valid += smaller * pow5[d - 1 - i];
            if rot[s[i]] == -1 {
                all_valid = false;
                break;
            }
        }
        if all_valid {
            valid += 1;
        }
        valid -= 1;

        let inner_strobo = |len: usize| -> i32 {
            pow5[len / 2] * if len % 2 == 1 { 3 } else { 1 }
        };

        let mut strobo = 0i32;
        for len in 1..d {
            strobo += if len == 1 { 2 } else { 4 * inner_strobo(len - 2) };
        }

        let mut l = 0usize;
        let mut r = d - 1;
        let mut suffix_greater = false;
        let mut matched_prefix = true;
        while l < r {
            for &a in &valid_digits {
                if l == 0 && a == 0 {
                    continue;
                }
                if a < s[l] {
                    strobo += inner_strobo(r - l - 1);
                }
            }
            if rot[s[l]] == -1 || (l == 0 && s[l] == 0) {
                matched_prefix = false;
                break;
            }
            let b = rot[s[l]] as usize;
            if b > s[r] {
                suffix_greater = true;
            } else if b < s[r] {
                suffix_greater = false;
            }
            l += 1;
            r -= 1;
        }

        if matched_prefix {
            if l == r {
                let mids: &[usize] = if d == 1 { &[1, 8] } else { &[0, 1, 8] };
                for &a in mids {
                    if a < s[l] || (a == s[l] && !suffix_greater) {
                        strobo += 1;
                    }
                }
            } else if !suffix_greater {
                strobo += 1;
            }
        }

        valid - strobo
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    confusingNumberII(n: number): number {
        const s: number[] = String(n)
            .split('')
            .map((ch) => Number(ch));
        const d = s.length;
        const validDigits = [0, 1, 6, 8, 9];
        const rot = [0, 1, -1, -1, -1, -1, 9, -1, 8, 6];

        const pow5: number[] = new Array(d + 1).fill(1);
        for (let i = 1; i <= d; i++) {
            pow5[i] = pow5[i - 1] * 5;
        }

        let valid = 0;
        let allValid = true;
        for (let i = 0; i < d; i++) {
            let smaller = 0;
            for (const dg of validDigits) {
                if (dg < s[i]) {
                    smaller++;
                }
            }
            valid += smaller * pow5[d - 1 - i];
            if (rot[s[i]] === -1) {
                allValid = false;
                break;
            }
        }
        if (allValid) {
            valid++;
        }
        valid--;

        const innerStrobo = (len: number): number =>
            pow5[Math.floor(len / 2)] * (len % 2 === 1 ? 3 : 1);

        let strobo = 0;
        for (let len = 1; len < d; len++) {
            if (len === 1) {
                strobo += 2;
            } else {
                strobo += 4 * innerStrobo(len - 2);
            }
        }

        let l = 0;
        let r = d - 1;
        let suffixGreater = false;
        let matchedPrefix = true;
        while (l < r) {
            for (const a of validDigits) {
                if (l === 0 && a === 0) {
                    continue;
                }
                if (a < s[l]) {
                    strobo += innerStrobo(r - l - 1);
                }
            }
            if (rot[s[l]] === -1 || (l === 0 && s[l] === 0)) {
                matchedPrefix = false;
                break;
            }
            const b = rot[s[l]];
            if (b > s[r]) {
                suffixGreater = true;
            } else if (b < s[r]) {
                suffixGreater = false;
            }
            l++;
            r--;
        }

        if (matchedPrefix) {
            if (l === r) {
                const mids = d === 1 ? [1, 8] : [0, 1, 8];
                for (const a of mids) {
                    if (a < s[l] || (a === s[l] && !suffixGreater)) {
                        strobo++;
                    }
                }
            } else if (!suffixGreater) {
                strobo++;
            }
        }

        return valid - strobo;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(D)$
- Space complexity: $O(D)$

> Where $D = \lfloor \log_{10}(n) \rfloor + 1$ is the number of decimal digits in `n`. Both `valid(n)` and `strobogrammatic(n)` perform a single linear pass over the $D$ digits of `n` (at most 10 digits for $n \le 10^9$).

---

## Common Pitfalls

### 32-Bit Overflow During DFS Expansion

When `n` is up to $10^9$, computing `num * 10 + digit` or `place * 10` in a 32-bit signed integer overflows `INT_MAX` ($2,147,483,647$). Always use 64-bit integers (`long`, `long long`, `int64`, `i64`) for `num`, `rotated`, and `place` in the backtracking approach.

### Allowing Leading Zeros in Recursive Generation or Strobogrammatic Counts

Starting DFS with digit `0` loops infinitely on `0 -> 0 -> 0`, and allowing `0` as the outermost digit of a multi-digit strobogrammatic number overcounts numbers like `010`. Guard recursive calls with `nextNum > 0` and exclude `0` from the leading digit of multi-digit numbers (and exclude `0` itself since the range starts at `1`).

### Mishandling Suffix Comparison in Combinatorial Counting

When matching the left half of `n` in the combinatorial approach, `b = rot[s[l]]` is placed at `r` from the outside in (moving leftward). Because a newer position `r` is more significant than `r + 1`, `b > s[r]` overwrites `suffixGreater` to `true`, `b < s[r]` overwrites it to `false`, and only `b == s[r]` preserves the previous value.
