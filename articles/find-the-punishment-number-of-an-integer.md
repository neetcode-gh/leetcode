## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Recursion & Backtracking** - Exploring all valid ways to partition a sequence of digits into contiguous substrings
- **String-to-Integer Parsing** - Building integer values digit by digit without repeated substring allocations
- **Modular Arithmetic** - Using congruence modulo 9 to filter out numbers that can never satisfy the partition sum

---

## 1. Backtracking (String Partitioning)

### Intuition

For each integer `i` from `1` to `n`, we need to check whether the decimal representation of `i * i` can be split into one or more contiguous substrings whose integer values sum to `i`.

Since `n <= 1000`, `i * i` has at most `7` digits, meaning there are at most $2^6 = 64$ ways to split it. We can convert `i * i` into a string and use backtracking from left to right: at each index `idx`, try every possible next piece `s[idx..j]`, accumulate its integer value incrementally, and recurse on `j + 1`. Because every digit is non-negative, once `curSum + val > target`, extending the current piece further can only make the sum larger or equal, so we can immediately stop that loop.

### Algorithm

1. Initialize `res = 0`.
2. Define a recursive helper `canPartition(s, idx, curSum, target)`:
   - If `idx == len(s)`, return `curSum == target`.
   - Set `val = 0` and iterate `j` from `idx` to `len(s) - 1`:
     - Update `val = val * 10 + (s[j] - '0')`.
     - If `curSum + val > target`, break early.
     - If `canPartition(s, j + 1, curSum + val, target)` is true, return true.
   - Return false.
3. For each `i` from `1` to `n`:
   - Compute `sq = i * i` and convert it to string `s`.
   - If `canPartition(s, 0, 0, i)` is true, add `sq` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def punishmentNumber(self, n: int) -> int:
        def canPartition(s: str, idx: int, curSum: int, target: int) -> bool:
            if idx == len(s):
                return curSum == target

            val = 0
            for j in range(idx, len(s)):
                val = val * 10 + (ord(s[j]) - ord("0"))
                if curSum + val > target:
                    break
                if canPartition(s, j + 1, curSum + val, target):
                    return True

            return False

        res = 0
        for i in range(1, n + 1):
            sq = i * i
            if canPartition(str(sq), 0, 0, i):
                res += sq
        return res
```

```java
public class Solution {
    public int punishmentNumber(int n) {
        int res = 0;
        for (int i = 1; i <= n; i++) {
            int sq = i * i;
            if (canPartition(String.valueOf(sq), 0, 0, i)) {
                res += sq;
            }
        }
        return res;
    }

    private boolean canPartition(String s, int idx, int curSum, int target) {
        if (idx == s.length()) {
            return curSum == target;
        }

        int val = 0;
        for (int j = idx; j < s.length(); j++) {
            val = val * 10 + (s.charAt(j) - '0');
            if (curSum + val > target) {
                break;
            }
            if (canPartition(s, j + 1, curSum + val, target)) {
                return true;
            }
        }

        return false;
    }
}
```

```cpp
class Solution {
public:
    int punishmentNumber(int n) {
        int res = 0;
        for (int i = 1; i <= n; i++) {
            int sq = i * i;
            string s = to_string(sq);
            if (canPartition(s, 0, 0, i)) {
                res += sq;
            }
        }
        return res;
    }

private:
    bool canPartition(const string& s, int idx, int curSum, int target) {
        if (idx == (int)s.size()) {
            return curSum == target;
        }

        int val = 0;
        for (int j = idx; j < (int)s.size(); j++) {
            val = val * 10 + (s[j] - '0');
            if (curSum + val > target) {
                break;
            }
            if (canPartition(s, j + 1, curSum + val, target)) {
                return true;
            }
        }

        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    punishmentNumber(n) {
        const canPartition = (s, idx, curSum, target) => {
            if (idx === s.length) {
                return curSum === target;
            }

            let val = 0;
            for (let j = idx; j < s.length; j++) {
                val = val * 10 + (s.charCodeAt(j) - 48);
                if (curSum + val > target) {
                    break;
                }
                if (canPartition(s, j + 1, curSum + val, target)) {
                    return true;
                }
            }

            return false;
        };

        let res = 0;
        for (let i = 1; i <= n; i++) {
            const sq = i * i;
            if (canPartition(String(sq), 0, 0, i)) {
                res += sq;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int PunishmentNumber(int n) {
        int res = 0;
        for (int i = 1; i <= n; i++) {
            int sq = i * i;
            if (CanPartition(sq.ToString(), 0, 0, i)) {
                res += sq;
            }
        }
        return res;
    }

    private bool CanPartition(string s, int idx, int curSum, int target) {
        if (idx == s.Length) {
            return curSum == target;
        }

        int val = 0;
        for (int j = idx; j < s.Length; j++) {
            val = val * 10 + (s[j] - '0');
            if (curSum + val > target) {
                break;
            }
            if (CanPartition(s, j + 1, curSum + val, target)) {
                return true;
            }
        }

        return false;
    }
}
```

```go
func punishmentNumber(n int) int {
    var canPartition func(s string, idx, curSum, target int) bool
    canPartition = func(s string, idx, curSum, target int) bool {
        if idx == len(s) {
            return curSum == target
        }

        val := 0
        for j := idx; j < len(s); j++ {
            val = val*10 + int(s[j]-'0')
            if curSum+val > target {
                break
            }
            if canPartition(s, j+1, curSum+val, target) {
                return true
            }
        }

        return false
    }

    res := 0
    for i := 1; i <= n; i++ {
        sq := i * i
        if canPartition(strconv.Itoa(sq), 0, 0, i) {
            res += sq
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun punishmentNumber(n: Int): Int {
        fun canPartition(s: String, idx: Int, curSum: Int, target: Int): Boolean {
            if (idx == s.length) {
                return curSum == target
            }

            var value = 0
            for (j in idx until s.length) {
                value = value * 10 + (s[j] - '0')
                if (curSum + value > target) {
                    break
                }
                if (canPartition(s, j + 1, curSum + value, target)) {
                    return true
                }
            }

            return false
        }

        var res = 0
        for (i in 1..n) {
            val sq = i * i
            if (canPartition(sq.toString(), 0, 0, i)) {
                res += sq
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func punishmentNumber(_ n: Int) -> Int {
        func canPartition(_ bytes: [UInt8], _ idx: Int, _ curSum: Int, _ target: Int) -> Bool {
            if idx == bytes.count {
                return curSum == target
            }

            var val = 0
            for j in idx..<bytes.count {
                val = val * 10 + Int(bytes[j] - 48)
                if curSum + val > target {
                    break
                }
                if canPartition(bytes, j + 1, curSum + val, target) {
                    return true
                }
            }

            return false
        }

        var res = 0
        for i in 1...n {
            let sq = i * i
            let bytes = Array(String(sq).utf8)
            if canPartition(bytes, 0, 0, i) {
                res += sq
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn punishment_number(n: i32) -> i32 {
        fn can_partition(bytes: &[u8], idx: usize, cur_sum: i32, target: i32) -> bool {
            if idx == bytes.len() {
                return cur_sum == target;
            }

            let mut val = 0;
            for j in idx..bytes.len() {
                val = val * 10 + (bytes[j] - b'0') as i32;
                if cur_sum + val > target {
                    break;
                }
                if can_partition(bytes, j + 1, cur_sum + val, target) {
                    return true;
                }
            }

            false
        }

        let mut res = 0;
        for i in 1..=n {
            let sq = i * i;
            let s = sq.to_string();
            if can_partition(s.as_bytes(), 0, 0, i) {
                res += sq;
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    punishmentNumber(n: number): number {
        const canPartition = (
            s: string,
            idx: number,
            curSum: number,
            target: number,
        ): boolean => {
            if (idx === s.length) {
                return curSum === target;
            }

            let val = 0;
            for (let j = idx; j < s.length; j++) {
                val = val * 10 + (s.charCodeAt(j) - 48);
                if (curSum + val > target) {
                    break;
                }
                if (canPartition(s, j + 1, curSum + val, target)) {
                    return true;
                }
            }

            return false;
        };

        let res = 0;
        for (let i = 1; i <= n; i++) {
            const sq = i * i;
            if (canPartition(String(sq), 0, 0, i)) {
                res += sq;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot 2^{2 \log_{10} n})$
- Space complexity: $O(\log n)$

> Each $i^2$ has at most $d = \lfloor \log_{10}(n^2) \rfloor + 1$ digits, giving at most $2^{d-1}$ partitions per integer. The string representation and recursion stack each use $O(\log n)$ space.

---

## 2. Integer Partitioning with Modulo 9 Pruning

### Intuition

We can eliminate string conversions altogether by splitting `num = i * i` directly with integer arithmetic: dividing by `power = 10, 100, 1000, ...` peels off the trailing piece `part = num % power` and leaves the prefix `num // power`. Notice also that splitting a non-negative integer into decimal pieces can never yield a sum larger than the integer itself, so whenever `num < target` or `target < 0` we can immediately return false.

Even better, splitting a decimal integer into pieces preserves its remainder modulo `9` (since $10^k \equiv 1 \pmod 9$). Therefore, if `i * i` can be partitioned to sum to `i`, we must have $i^2 \equiv i \pmod 9$, or $i(i - 1) \equiv 0 \pmod 9$. Because `i` and `i - 1` are coprime, this holds only when `i % 9 == 0` or `i % 9 == 1`, letting us skip 7 out of every 9 integers in $O(1)$ time.

### Algorithm

1. Initialize `res = 0`.
2. Define a recursive helper `canPartition(num, target)`:
   - If `target < 0` or `num < target`, return false.
   - If `num == target`, return true.
   - For `power = 10, 100, ...` while `power <= num`:
     - Let `part = num % power`.
     - If `part > target`, break early.
     - If `canPartition(num // power, target - part)` is true, return true.
   - Return false.
3. For each `i` from `1` to `n`:
   - If `i % 9 != 0` and `i % 9 != 1`, skip `i`.
   - Compute `sq = i * i`. If `canPartition(sq, i)` is true, add `sq` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def punishmentNumber(self, n: int) -> int:
        def canPartition(num: int, target: int) -> bool:
            if target < 0 or num < target:
                return False
            if num == target:
                return True

            power = 10
            while power <= num:
                part = num % power
                if part > target:
                    break
                if canPartition(num // power, target - part):
                    return True
                power *= 10

            return False

        res = 0
        for i in range(1, n + 1):
            if i % 9 != 0 and i % 9 != 1:
                continue
            sq = i * i
            if canPartition(sq, i):
                res += sq
        return res
```

```java
public class Solution {
    public int punishmentNumber(int n) {
        int res = 0;
        for (int i = 1; i <= n; i++) {
            if (i % 9 != 0 && i % 9 != 1) {
                continue;
            }
            int sq = i * i;
            if (canPartition(sq, i)) {
                res += sq;
            }
        }
        return res;
    }

    private boolean canPartition(int num, int target) {
        if (target < 0 || num < target) {
            return false;
        }
        if (num == target) {
            return true;
        }

        for (int power = 10; power <= num; power *= 10) {
            int part = num % power;
            if (part > target) {
                break;
            }
            if (canPartition(num / power, target - part)) {
                return true;
            }
        }

        return false;
    }
}
```

```cpp
class Solution {
public:
    int punishmentNumber(int n) {
        int res = 0;
        for (int i = 1; i <= n; i++) {
            if (i % 9 != 0 && i % 9 != 1) {
                continue;
            }
            int sq = i * i;
            if (canPartition(sq, i)) {
                res += sq;
            }
        }
        return res;
    }

private:
    bool canPartition(int num, int target) {
        if (target < 0 || num < target) {
            return false;
        }
        if (num == target) {
            return true;
        }

        for (int power = 10; power <= num; power *= 10) {
            int part = num % power;
            if (part > target) {
                break;
            }
            if (canPartition(num / power, target - part)) {
                return true;
            }
        }

        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    punishmentNumber(n) {
        const canPartition = (num, target) => {
            if (target < 0 || num < target) {
                return false;
            }
            if (num === target) {
                return true;
            }

            for (let power = 10; power <= num; power *= 10) {
                const part = num % power;
                if (part > target) {
                    break;
                }
                if (canPartition(Math.floor(num / power), target - part)) {
                    return true;
                }
            }

            return false;
        };

        let res = 0;
        for (let i = 1; i <= n; i++) {
            if (i % 9 !== 0 && i % 9 !== 1) {
                continue;
            }
            const sq = i * i;
            if (canPartition(sq, i)) {
                res += sq;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int PunishmentNumber(int n) {
        int res = 0;
        for (int i = 1; i <= n; i++) {
            if (i % 9 != 0 && i % 9 != 1) {
                continue;
            }
            int sq = i * i;
            if (CanPartition(sq, i)) {
                res += sq;
            }
        }
        return res;
    }

    private bool CanPartition(int num, int target) {
        if (target < 0 || num < target) {
            return false;
        }
        if (num == target) {
            return true;
        }

        for (int power = 10; power <= num; power *= 10) {
            int part = num % power;
            if (part > target) {
                break;
            }
            if (CanPartition(num / power, target - part)) {
                return true;
            }
        }

        return false;
    }
}
```

```go
func punishmentNumber(n int) int {
    var canPartition func(num, target int) bool
    canPartition = func(num, target int) bool {
        if target < 0 || num < target {
            return false
        }
        if num == target {
            return true
        }

        for power := 10; power <= num; power *= 10 {
            part := num % power
            if part > target {
                break
            }
            if canPartition(num/power, target-part) {
                return true
            }
        }

        return false
    }

    res := 0
    for i := 1; i <= n; i++ {
        if i%9 != 0 && i%9 != 1 {
            continue
        }
        sq := i * i
        if canPartition(sq, i) {
            res += sq
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun punishmentNumber(n: Int): Int {
        fun canPartition(num: Int, target: Int): Boolean {
            if (target < 0 || num < target) {
                return false
            }
            if (num == target) {
                return true
            }

            var power = 10
            while (power <= num) {
                val part = num % power
                if (part > target) {
                    break
                }
                if (canPartition(num / power, target - part)) {
                    return true
                }
                power *= 10
            }

            return false
        }

        var res = 0
        for (i in 1..n) {
            if (i % 9 != 0 && i % 9 != 1) {
                continue
            }
            val sq = i * i
            if (canPartition(sq, i)) {
                res += sq
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func punishmentNumber(_ n: Int) -> Int {
        func canPartition(_ num: Int, _ target: Int) -> Bool {
            if target < 0 || num < target {
                return false
            }
            if num == target {
                return true
            }

            var power = 10
            while power <= num {
                let part = num % power
                if part > target {
                    break
                }
                if canPartition(num / power, target - part) {
                    return true
                }
                power *= 10
            }

            return false
        }

        var res = 0
        for i in 1...n {
            if i % 9 != 0 && i % 9 != 1 {
                continue
            }
            let sq = i * i
            if canPartition(sq, i) {
                res += sq
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn punishment_number(n: i32) -> i32 {
        fn can_partition(num: i32, target: i32) -> bool {
            if target < 0 || num < target {
                return false;
            }
            if num == target {
                return true;
            }

            let mut power = 10;
            while power <= num {
                let part = num % power;
                if part > target {
                    break;
                }
                if can_partition(num / power, target - part) {
                    return true;
                }
                power *= 10;
            }

            false
        }

        let mut res = 0;
        for i in 1..=n {
            if i % 9 != 0 && i % 9 != 1 {
                continue;
            }
            let sq = i * i;
            if can_partition(sq, i) {
                res += sq;
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    punishmentNumber(n: number): number {
        const canPartition = (num: number, target: number): boolean => {
            if (target < 0 || num < target) {
                return false;
            }
            if (num === target) {
                return true;
            }

            for (let power = 10; power <= num; power *= 10) {
                const part = num % power;
                if (part > target) {
                    break;
                }
                if (canPartition(Math.floor(num / power), target - part)) {
                    return true;
                }
            }

            return false;
        };

        let res = 0;
        for (let i = 1; i <= n; i++) {
            if (i % 9 !== 0 && i % 9 !== 1) {
                continue;
            }
            const sq = i * i;
            if (canPartition(sq, i)) {
                res += sq;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot 2^{2 \log_{10} n})$
- Space complexity: $O(\log n)$

> Asymptotically the worst-case bound remains $O(n \cdot 2^{2 \log_{10} n})$, while modulo-9 filtering skips roughly 78% of candidates and integer division avoids all string allocations. The recursion stack depth is at most the number of digits in $n^2$, which is $O(\log n)$.

---

## Common Pitfalls

### Adding `i` Instead of `i * i` to the Total

The condition checks whether the digits of `i * i` can be partitioned to sum to `i`, but the punishment number itself is the sum of the qualifying squares `i * i`, not the sum of `i`.

### Rejecting Pieces with Leading Zeros

The problem allows pieces with leading zeros (for example, `100` for `i = 10` can be split into `10 + 0 = 10`, or `10000` for `i = 100` into `100 + 00 = 100`). Adding a check that forbids substrings starting with `'0'` will wrongly reject valid numbers like `10`, `100`, and `1000`.

### Counting a Qualifying Square Multiple Times

Some squares have more than one valid partition (for instance, `100` can be split as `10 + 0` or `10 + 0 + 0` for `1000`). Return `true` as soon as the first valid partition is found so each qualifying `i * i` is added to the total only once.
