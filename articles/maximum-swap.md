## Prerequisites

Before attempting this problem, you should be comfortable with:

- **String and Digit Manipulation** - Converting an integer to an array of digits and back
- **Greedy Algorithms** - Maximizing a number by prioritizing higher place values first
- **Suffix Maximum Tracking** - Scanning from right to left to track the largest element seen so far

---

## 1. Brute Force

### Intuition

Because `num` is at most $10^8$, it has at most $d = 9$ decimal digits. With so few digits, the number of distinct index pairs `(i, j)` is at most $\binom{9}{2} = 36$.

We can simply convert `num` to a character array of digits, try swapping every pair `(i, j)`, evaluate the resulting integer, keep track of the largest value seen, and restore the digits before testing the next pair.

### Algorithm

1. Convert `num` to a mutable array `digits` of length `n`, and initialize `res = num`.
2. For every pair of indices `(i, j)` with `0 <= i < j < n`:
    - Swap `digits[i]` and `digits[j]`.
    - Convert `digits` back to an integer and update `res = max(res, candidate)`.
    - Swap `digits[i]` and `digits[j]` back to restore the original order.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maximumSwap(self, num: int) -> int:
        digits = list(str(num))
        n = len(digits)
        res = num

        for i in range(n):
            for j in range(i + 1, n):
                digits[i], digits[j] = digits[j], digits[i]
                res = max(res, int("".join(digits)))
                digits[i], digits[j] = digits[j], digits[i]
        return res
```

```java
class Solution {
    public int maximumSwap(int num) {
        char[] digits = Integer.toString(num).toCharArray();
        int n = digits.length;
        int res = num;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                char tmp = digits[i];
                digits[i] = digits[j];
                digits[j] = tmp;

                res = Math.max(res, Integer.parseInt(new String(digits)));

                tmp = digits[i];
                digits[i] = digits[j];
                digits[j] = tmp;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int maximumSwap(int num) {
        string digits = to_string(num);
        int n = digits.size();
        int res = num;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                swap(digits[i], digits[j]);
                res = max(res, stoi(digits));
                swap(digits[i], digits[j]);
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} num
     * @return {number}
     */
    maximumSwap(num) {
        const digits = String(num).split('');
        const n = digits.length;
        let res = num;

        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                [digits[i], digits[j]] = [digits[j], digits[i]];
                res = Math.max(res, Number(digits.join('')));
                [digits[i], digits[j]] = [digits[j], digits[i]];
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MaximumSwap(int num) {
        char[] digits = num.ToString().ToCharArray();
        int n = digits.Length;
        int res = num;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                char tmp = digits[i];
                digits[i] = digits[j];
                digits[j] = tmp;

                res = Math.Max(res, int.Parse(new string(digits)));

                tmp = digits[i];
                digits[i] = digits[j];
                digits[j] = tmp;
            }
        }
        return res;
    }
}
```

```go
func maximumSwap(num int) int {
    digits := []byte(strconv.Itoa(num))
    n := len(digits)
    res := num

    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            digits[i], digits[j] = digits[j], digits[i]
            val, _ := strconv.Atoi(string(digits))
            if val > res {
                res = val
            }
            digits[i], digits[j] = digits[j], digits[i]
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun maximumSwap(num: Int): Int {
        val digits = num.toString().toCharArray()
        val n = digits.size
        var res = num

        for (i in 0 until n) {
            for (j in i + 1 until n) {
                val tmp = digits[i]
                digits[i] = digits[j]
                digits[j] = tmp

                res = maxOf(res, String(digits).toInt())

                digits[j] = digits[i]
                digits[i] = tmp
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func maximumSwap(_ num: Int) -> Int {
        var digits = Array(String(num).utf8)
        let n = digits.count
        var res = num

        for i in 0..<n {
            for j in (i + 1)..<n {
                digits.swapAt(i, j)
                let val = Int(String(bytes: digits, encoding: .utf8)!)!
                res = max(res, val)
                digits.swapAt(i, j)
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_swap(num: i32) -> i32 {
        let mut digits = num.to_string().into_bytes();
        let n = digits.len();
        let mut res = num;

        for i in 0..n {
            for j in i + 1..n {
                digits.swap(i, j);
                let val: i32 = std::str::from_utf8(&digits).unwrap().parse().unwrap();
                res = res.max(val);
                digits.swap(i, j);
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} num
     * @return {number}
     */
    maximumSwap(num: number): number {
        const digits = String(num).split('');
        const n = digits.length;
        let res = num;

        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                [digits[i], digits[j]] = [digits[j], digits[i]];
                res = Math.max(res, Number(digits.join('')));
                [digits[i], digits[j]] = [digits[j], digits[i]];
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(d^3)$
- Space complexity: $O(d)$

> Where $d$ is the number of decimal digits in `num` ($d = O(\log \text{num})$).

---

## 2. Greedy (Last Occurrence Array)

### Intuition

To maximize the resulting integer, we want to increase the leftmost possible digit `digits[i]` by swapping it with the largest available digit `d > digits[i]` located to its right. If `d` appears multiple times to the right of `i`, choosing its rightmost occurrence minimizes the value lost at the lower place value.

Since there are only `10` possible digits (`0` through `9`), we can record the last (rightmost) index of each digit in an array `last` of size `10`. Scanning `digits` from left to right, the first index `i` where some digit `d` (checking from `9` down to `digits[i] + 1`) satisfies `last[d] > i` immediately gives the optimal swap.

### Algorithm

1. Convert `num` to a mutable array `digits`.
2. Build an array `last` of size `10` initialized to `-1`, setting `last[digits[i]] = i` for every index `i`.
3. Scan `i` from `0` to `n - 1`:
    - For `d` from `9` down to `digits[i] + 1`:
        - If `last[d] > i`, swap `digits[i]` with `digits[last[d]]`, convert `digits` back to an integer, and return it.
4. If no beneficial swap exists, return `num`.

::tabs-start

```python
class Solution:
    def maximumSwap(self, num: int) -> int:
        digits = list(str(num))
        last = [-1] * 10
        for i, ch in enumerate(digits):
            last[int(ch)] = i

        for i, ch in enumerate(digits):
            cur = int(ch)
            for d in range(9, cur, -1):
                if last[d] > i:
                    digits[i], digits[last[d]] = digits[last[d]], digits[i]
                    return int("".join(digits))
        return num
```

```java
class Solution {
    public int maximumSwap(int num) {
        char[] digits = Integer.toString(num).toCharArray();
        int[] last = new int[10];
        Arrays.fill(last, -1);
        for (int i = 0; i < digits.length; i++) {
            last[digits[i] - '0'] = i;
        }

        for (int i = 0; i < digits.length; i++) {
            for (int d = 9; d > digits[i] - '0'; d--) {
                if (last[d] > i) {
                    char tmp = digits[i];
                    digits[i] = digits[last[d]];
                    digits[last[d]] = tmp;
                    return Integer.parseInt(new String(digits));
                }
            }
        }
        return num;
    }
}
```

```cpp
class Solution {
public:
    int maximumSwap(int num) {
        string digits = to_string(num);
        vector<int> last(10, -1);
        for (int i = 0; i < digits.size(); i++) {
            last[digits[i] - '0'] = i;
        }

        for (int i = 0; i < digits.size(); i++) {
            for (int d = 9; d > digits[i] - '0'; d--) {
                if (last[d] > i) {
                    swap(digits[i], digits[last[d]]);
                    return stoi(digits);
                }
            }
        }
        return num;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} num
     * @return {number}
     */
    maximumSwap(num) {
        const digits = String(num).split('');
        const last = new Array(10).fill(-1);
        for (let i = 0; i < digits.length; i++) {
            last[Number(digits[i])] = i;
        }

        for (let i = 0; i < digits.length; i++) {
            for (let d = 9; d > Number(digits[i]); d--) {
                if (last[d] > i) {
                    [digits[i], digits[last[d]]] = [digits[last[d]], digits[i]];
                    return Number(digits.join(''));
                }
            }
        }
        return num;
    }
}
```

```csharp
public class Solution {
    public int MaximumSwap(int num) {
        char[] digits = num.ToString().ToCharArray();
        int[] last = new int[10];
        Array.Fill(last, -1);
        for (int i = 0; i < digits.Length; i++) {
            last[digits[i] - '0'] = i;
        }

        for (int i = 0; i < digits.Length; i++) {
            for (int d = 9; d > digits[i] - '0'; d--) {
                if (last[d] > i) {
                    char tmp = digits[i];
                    digits[i] = digits[last[d]];
                    digits[last[d]] = tmp;
                    return int.Parse(new string(digits));
                }
            }
        }
        return num;
    }
}
```

```go
func maximumSwap(num int) int {
    digits := []byte(strconv.Itoa(num))
    last := [10]int{}
    for d := range last {
        last[d] = -1
    }
    for i, ch := range digits {
        last[ch-'0'] = i
    }

    for i := range digits {
        for d := 9; d > int(digits[i]-'0'); d-- {
            if last[d] > i {
                digits[i], digits[last[d]] = digits[last[d]], digits[i]
                res, _ := strconv.Atoi(string(digits))
                return res
            }
        }
    }
    return num
}
```

```kotlin
class Solution {
    fun maximumSwap(num: Int): Int {
        val digits = num.toString().toCharArray()
        val last = IntArray(10) { -1 }
        for (i in digits.indices) {
            last[digits[i] - '0'] = i
        }

        for (i in digits.indices) {
            for (d in 9 downTo (digits[i] - '0' + 1)) {
                if (last[d] > i) {
                    val tmp = digits[i]
                    digits[i] = digits[last[d]]
                    digits[last[d]] = tmp
                    return String(digits).toInt()
                }
            }
        }
        return num
    }
}
```

```swift
class Solution {
    func maximumSwap(_ num: Int) -> Int {
        var digits = Array(String(num).utf8)
        var last = Array(repeating: -1, count: 10)
        for (i, ch) in digits.enumerated() {
            last[Int(ch - 48)] = i
        }

        for i in digits.indices {
            for d in stride(from: 9, to: Int(digits[i] - 48), by: -1) {
                if last[d] > i {
                    digits.swapAt(i, last[d])
                    return Int(String(bytes: digits, encoding: .utf8)!)!
                }
            }
        }
        return num
    }
}
```

```rust
impl Solution {
    pub fn maximum_swap(num: i32) -> i32 {
        let mut digits = num.to_string().into_bytes();
        let mut last = [-1i32; 10];
        for (i, &ch) in digits.iter().enumerate() {
            last[(ch - b'0') as usize] = i as i32;
        }

        for i in 0..digits.len() {
            for d in ((digits[i] - b'0' + 1) as usize..10).rev() {
                if last[d] > i as i32 {
                    digits.swap(i, last[d] as usize);
                    return String::from_utf8(digits).unwrap().parse().unwrap();
                }
            }
        }
        num
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} num
     * @return {number}
     */
    maximumSwap(num: number): number {
        const digits = String(num).split('');
        const last = new Array(10).fill(-1);
        for (let i = 0; i < digits.length; i++) {
            last[Number(digits[i])] = i;
        }

        for (let i = 0; i < digits.length; i++) {
            for (let d = 9; d > Number(digits[i]); d--) {
                if (last[d] > i) {
                    [digits[i], digits[last[d]]] = [digits[last[d]], digits[i]];
                    return Number(digits.join(''));
                }
            }
        }
        return num;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(d)$
- Space complexity: $O(d)$

> Where $d$ is the number of decimal digits in `num` ($d = O(\log \text{num})$). The inner loop runs at most `9` iterations per digit.

---

## 3. Greedy (Single Right-to-Left Pass)

### Intuition

Instead of building a `last` array and checking all larger digits, we can find the exact optimal swap in a single right-to-left scan. As we iterate backward from the last digit, we track `maxIdx`—the index of the largest digit seen so far to the right.

We only update `maxIdx` when we find a strictly greater digit (`digits[i] > digits[maxIdx]`), which automatically preserves the rightmost occurrence on ties. Whenever `digits[i] < digits[maxIdx]`, swapping `i` with `maxIdx` improves the number, so we record `(swapLeft = i, swapRight = maxIdx)`. Because we scan right to left, the final recorded pair is guaranteed to optimize the leftmost possible position with the largest rightmost digit after it.

### Algorithm

1. Convert `num` to a mutable array `digits` of length `n`.
2. Initialize `maxIdx = n - 1`, `swapLeft = -1`, and `swapRight = -1`.
3. Iterate `i` from `n - 2` down to `0`:
    - If `digits[i] > digits[maxIdx]`, update `maxIdx = i`.
    - Else if `digits[i] < digits[maxIdx]`, set `swapLeft = i` and `swapRight = maxIdx`.
4. If `swapLeft != -1`, swap `digits[swapLeft]` and `digits[swapRight]` and return the parsed integer; otherwise, return `num`.

::tabs-start

```python
class Solution:
    def maximumSwap(self, num: int) -> int:
        digits = list(str(num))
        n = len(digits)
        max_idx = n - 1
        swap_left = -1
        swap_right = -1

        for i in range(n - 2, -1, -1):
            if digits[i] > digits[max_idx]:
                max_idx = i
            elif digits[i] < digits[max_idx]:
                swap_left = i
                swap_right = max_idx

        if swap_left != -1:
            digits[swap_left], digits[swap_right] = digits[swap_right], digits[swap_left]
            return int("".join(digits))
        return num
```

```java
class Solution {
    public int maximumSwap(int num) {
        char[] digits = Integer.toString(num).toCharArray();
        int n = digits.length;
        int maxIdx = n - 1;
        int swapLeft = -1;
        int swapRight = -1;

        for (int i = n - 2; i >= 0; i--) {
            if (digits[i] > digits[maxIdx]) {
                maxIdx = i;
            } else if (digits[i] < digits[maxIdx]) {
                swapLeft = i;
                swapRight = maxIdx;
            }
        }

        if (swapLeft != -1) {
            char tmp = digits[swapLeft];
            digits[swapLeft] = digits[swapRight];
            digits[swapRight] = tmp;
            return Integer.parseInt(new String(digits));
        }
        return num;
    }
}
```

```cpp
class Solution {
public:
    int maximumSwap(int num) {
        string digits = to_string(num);
        int n = digits.size();
        int maxIdx = n - 1;
        int swapLeft = -1;
        int swapRight = -1;

        for (int i = n - 2; i >= 0; i--) {
            if (digits[i] > digits[maxIdx]) {
                maxIdx = i;
            } else if (digits[i] < digits[maxIdx]) {
                swapLeft = i;
                swapRight = maxIdx;
            }
        }

        if (swapLeft != -1) {
            swap(digits[swapLeft], digits[swapRight]);
            return stoi(digits);
        }
        return num;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} num
     * @return {number}
     */
    maximumSwap(num) {
        const digits = String(num).split('');
        const n = digits.length;
        let maxIdx = n - 1;
        let swapLeft = -1;
        let swapRight = -1;

        for (let i = n - 2; i >= 0; i--) {
            if (digits[i] > digits[maxIdx]) {
                maxIdx = i;
            } else if (digits[i] < digits[maxIdx]) {
                swapLeft = i;
                swapRight = maxIdx;
            }
        }

        if (swapLeft !== -1) {
            [digits[swapLeft], digits[swapRight]] = [
                digits[swapRight],
                digits[swapLeft],
            ];
            return Number(digits.join(''));
        }
        return num;
    }
}
```

```csharp
public class Solution {
    public int MaximumSwap(int num) {
        char[] digits = num.ToString().ToCharArray();
        int n = digits.Length;
        int maxIdx = n - 1;
        int swapLeft = -1;
        int swapRight = -1;

        for (int i = n - 2; i >= 0; i--) {
            if (digits[i] > digits[maxIdx]) {
                maxIdx = i;
            } else if (digits[i] < digits[maxIdx]) {
                swapLeft = i;
                swapRight = maxIdx;
            }
        }

        if (swapLeft != -1) {
            char tmp = digits[swapLeft];
            digits[swapLeft] = digits[swapRight];
            digits[swapRight] = tmp;
            return int.Parse(new string(digits));
        }
        return num;
    }
}
```

```go
func maximumSwap(num int) int {
    digits := []byte(strconv.Itoa(num))
    n := len(digits)
    maxIdx := n - 1
    swapLeft, swapRight := -1, -1

    for i := n - 2; i >= 0; i-- {
        if digits[i] > digits[maxIdx] {
            maxIdx = i
        } else if digits[i] < digits[maxIdx] {
            swapLeft = i
            swapRight = maxIdx
        }
    }

    if swapLeft != -1 {
        digits[swapLeft], digits[swapRight] = digits[swapRight], digits[swapLeft]
        res, _ := strconv.Atoi(string(digits))
        return res
    }
    return num
}
```

```kotlin
class Solution {
    fun maximumSwap(num: Int): Int {
        val digits = num.toString().toCharArray()
        val n = digits.size
        var maxIdx = n - 1
        var swapLeft = -1
        var swapRight = -1

        for (i in n - 2 downTo 0) {
            if (digits[i] > digits[maxIdx]) {
                maxIdx = i
            } else if (digits[i] < digits[maxIdx]) {
                swapLeft = i
                swapRight = maxIdx
            }
        }

        if (swapLeft != -1) {
            val tmp = digits[swapLeft]
            digits[swapLeft] = digits[swapRight]
            digits[swapRight] = tmp
            return String(digits).toInt()
        }
        return num
    }
}
```

```swift
class Solution {
    func maximumSwap(_ num: Int) -> Int {
        var digits = Array(String(num).utf8)
        let n = digits.count
        var maxIdx = n - 1
        var swapLeft = -1
        var swapRight = -1

        for i in stride(from: n - 2, through: 0, by: -1) {
            if digits[i] > digits[maxIdx] {
                maxIdx = i
            } else if digits[i] < digits[maxIdx] {
                swapLeft = i
                swapRight = maxIdx
            }
        }

        if swapLeft != -1 {
            digits.swapAt(swapLeft, swapRight)
            return Int(String(bytes: digits, encoding: .utf8)!)!
        }
        return num
    }
}
```

```rust
impl Solution {
    pub fn maximum_swap(num: i32) -> i32 {
        let mut digits = num.to_string().into_bytes();
        let n = digits.len();
        let mut max_idx = n - 1;
        let mut swap_left: Option<usize> = None;
        let mut swap_right: usize = 0;

        for i in (0..n - 1).rev() {
            if digits[i] > digits[max_idx] {
                max_idx = i;
            } else if digits[i] < digits[max_idx] {
                swap_left = Some(i);
                swap_right = max_idx;
            }
        }

        if let Some(left) = swap_left {
            digits.swap(left, swap_right);
            return String::from_utf8(digits).unwrap().parse().unwrap();
        }
        num
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} num
     * @return {number}
     */
    maximumSwap(num: number): number {
        const digits = String(num).split('');
        const n = digits.length;
        let maxIdx = n - 1;
        let swapLeft = -1;
        let swapRight = -1;

        for (let i = n - 2; i >= 0; i--) {
            if (digits[i] > digits[maxIdx]) {
                maxIdx = i;
            } else if (digits[i] < digits[maxIdx]) {
                swapLeft = i;
                swapRight = maxIdx;
            }
        }

        if (swapLeft !== -1) {
            [digits[swapLeft], digits[swapRight]] = [
                digits[swapRight],
                digits[swapLeft],
            ];
            return Number(digits.join(''));
        }
        return num;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(d)$
- Space complexity: $O(d)$

> Where $d$ is the number of decimal digits in `num` ($d = O(\log \text{num})$).

---

## Common Pitfalls

### Picking the Leftmost Occurrence of the Maximum Digit Instead of the Rightmost

When the largest digit appears multiple times, swapping with its earliest occurrence yields a smaller result than swapping with its rightmost occurrence. For example, given `1993`, swapping `1` with the first `9` produces `9193`, whereas swapping with the last `9` produces `9913`. In the right-to-left pass, use strict `>` (not `>=`) when updating `maxIdx` so ties always keep the rightmost index.

### Always Swapping Even When the Digits Are Already Non-Increasing

A swap is optional ("at most once"). If `num` is already in non-increasing order (such as `9973` or `0`), any swap either leaves the number unchanged or makes it strictly smaller. Only perform a swap when a strictly larger digit exists to the right of a smaller digit.
