## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sliding Window** - Finding the longest valid contiguous subarray in linear time
- **Problem Inversion** - Reframing taking a prefix and suffix as leaving a contiguous middle window
- **Binary Search on Answer** - Searching over a monotonic range of feasible minute counts

---

## 1. Binary Search + Sliding Window

### Intuition

Taking characters only from the left and right ends of `s` means we keep some prefix and some suffix, leaving behind a contiguous untouched middle subarray.
If we spend `m` minutes in total, the untouched middle subarray has length `n - m`.
Collecting at least `k` copies of `'a'`, `'b'`, and `'c'` from the outside is possible in `m` minutes if and only if there exists a contiguous window of length `n - m` whose counts of `'a'`, `'b'`, and `'c'` are each at most `total[c] - k`.
Because feasibility is monotonic (if `m` minutes work, `m + 1` minutes also work), we can binary search for the minimum `m` and check each candidate with a fixed-size sliding window.

### Algorithm

1. Count the total occurrences of `'a'`, `'b'`, and `'c'` in `s`. If any count is less than `k`, return `-1`.
2. If `k == 0`, return `0`.
3. Define `limit[c] = total[c] - k` for each character `c`.
4. Binary search `m` in `[0, n]`:
    - Let `winLen = n - m`. If `winLen == 0`, `m` is feasible.
    - Otherwise, slide a window of size `winLen` across `s`, tracking character frequencies inside the window. If any window satisfies `win[c] <= limit[c]` for all three characters, `m` is feasible.
    - If `m` is feasible, record it as the best answer and search the left half (`hi = m - 1`); otherwise search the right half (`lo = m + 1`).
5. Return the smallest feasible `m`.

::tabs-start

```python
class Solution:
    def takeCharacters(self, s: str, k: int) -> int:
        n = len(s)
        total = [0, 0, 0]
        for c in s:
            total[ord(c) - ord('a')] += 1

        if min(total) < k:
            return -1
        if k == 0:
            return 0

        limit = [total[i] - k for i in range(3)]

        def canTake(minutes: int) -> bool:
            winLen = n - minutes
            if winLen == 0:
                return True
            win = [0, 0, 0]
            for i, c in enumerate(s):
                win[ord(c) - ord('a')] += 1
                if i >= winLen:
                    win[ord(s[i - winLen]) - ord('a')] -= 1
                if i >= winLen - 1 and win[0] <= limit[0] and win[1] <= limit[1] and win[2] <= limit[2]:
                    return True
            return False

        lo, hi = 0, n
        res = n
        while lo <= hi:
            mid = lo + (hi - lo) // 2
            if canTake(mid):
                res = mid
                hi = mid - 1
            else:
                lo = mid + 1

        return res
```

```java
public class Solution {
    public int takeCharacters(String s, int k) {
        int n = s.length();
        int[] total = new int[3];
        for (int i = 0; i < n; i++) {
            total[s.charAt(i) - 'a']++;
        }

        if (total[0] < k || total[1] < k || total[2] < k) {
            return -1;
        }
        if (k == 0) {
            return 0;
        }

        int[] limit = { total[0] - k, total[1] - k, total[2] - k };
        int lo = 0, hi = n, res = n;

        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (canTake(s, limit, n - mid)) {
                res = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }

        return res;
    }

    private boolean canTake(String s, int[] limit, int winLen) {
        if (winLen == 0) {
            return true;
        }
        int[] win = new int[3];
        for (int i = 0; i < s.length(); i++) {
            win[s.charAt(i) - 'a']++;
            if (i >= winLen) {
                win[s.charAt(i - winLen) - 'a']--;
            }
            if (i >= winLen - 1 && win[0] <= limit[0] && win[1] <= limit[1] && win[2] <= limit[2]) {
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
    int takeCharacters(string s, int k) {
        int n = s.size();
        int total[3] = {0, 0, 0};
        for (char c : s) {
            total[c - 'a']++;
        }

        if (total[0] < k || total[1] < k || total[2] < k) {
            return -1;
        }
        if (k == 0) {
            return 0;
        }

        int limit[3] = {total[0] - k, total[1] - k, total[2] - k};

        auto canTake = [&](int winLen) -> bool {
            if (winLen == 0) return true;
            int win[3] = {0, 0, 0};
            for (int i = 0; i < n; i++) {
                win[s[i] - 'a']++;
                if (i >= winLen) {
                    win[s[i - winLen] - 'a']--;
                }
                if (i >= winLen - 1 && win[0] <= limit[0] && win[1] <= limit[1] && win[2] <= limit[2]) {
                    return true;
                }
            }
            return false;
        };

        int lo = 0, hi = n, res = n;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (canTake(n - mid)) {
                res = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {number} k
     * @return {number}
     */
    takeCharacters(s, k) {
        const n = s.length;
        const total = [0, 0, 0];
        for (let i = 0; i < n; i++) {
            total[s.charCodeAt(i) - 97]++;
        }

        if (total[0] < k || total[1] < k || total[2] < k) {
            return -1;
        }
        if (k === 0) {
            return 0;
        }

        const limit = [total[0] - k, total[1] - k, total[2] - k];

        const canTake = (winLen) => {
            if (winLen === 0) return true;
            const win = [0, 0, 0];
            for (let i = 0; i < n; i++) {
                win[s.charCodeAt(i) - 97]++;
                if (i >= winLen) {
                    win[s.charCodeAt(i - winLen) - 97]--;
                }
                if (
                    i >= winLen - 1 &&
                    win[0] <= limit[0] &&
                    win[1] <= limit[1] &&
                    win[2] <= limit[2]
                ) {
                    return true;
                }
            }
            return false;
        };

        let lo = 0;
        let hi = n;
        let res = n;
        while (lo <= hi) {
            const mid = lo + Math.floor((hi - lo) / 2);
            if (canTake(n - mid)) {
                res = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int TakeCharacters(string s, int k) {
        int n = s.Length;
        int[] total = new int[3];
        foreach (char c in s) {
            total[c - 'a']++;
        }

        if (total[0] < k || total[1] < k || total[2] < k) {
            return -1;
        }
        if (k == 0) {
            return 0;
        }

        int[] limit = { total[0] - k, total[1] - k, total[2] - k };
        int lo = 0, hi = n, res = n;

        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (CanTake(s, limit, n - mid)) {
                res = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }

        return res;
    }

    private bool CanTake(string s, int[] limit, int winLen) {
        if (winLen == 0) {
            return true;
        }
        int[] win = new int[3];
        for (int i = 0; i < s.Length; i++) {
            win[s[i] - 'a']++;
            if (i >= winLen) {
                win[s[i - winLen] - 'a']--;
            }
            if (i >= winLen - 1 && win[0] <= limit[0] && win[1] <= limit[1] && win[2] <= limit[2]) {
                return true;
            }
        }
        return false;
    }
}
```

```go
func takeCharacters(s string, k int) int {
    n := len(s)
    total := [3]int{}
    for i := 0; i < n; i++ {
        total[s[i]-'a']++
    }

    if total[0] < k || total[1] < k || total[2] < k {
        return -1
    }
    if k == 0 {
        return 0
    }

    limit := [3]int{total[0] - k, total[1] - k, total[2] - k}

    canTake := func(winLen int) bool {
        if winLen == 0 {
            return true
        }
        win := [3]int{}
        for i := 0; i < n; i++ {
            win[s[i]-'a']++
            if i >= winLen {
                win[s[i-winLen]-'a']--
            }
            if i >= winLen-1 && win[0] <= limit[0] && win[1] <= limit[1] && win[2] <= limit[2] {
                return true
            }
        }
        return false
    }

    lo, hi, res := 0, n, n
    for lo <= hi {
        mid := lo + (hi-lo)/2
        if canTake(n - mid) {
            res = mid
            hi = mid - 1
        } else {
            lo = mid + 1
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun takeCharacters(s: String, k: Int): Int {
        val n = s.length
        val total = IntArray(3)
        for (c in s) {
            total[c - 'a']++
        }

        if (total[0] < k || total[1] < k || total[2] < k) {
            return -1
        }
        if (k == 0) {
            return 0
        }

        val limit = intArrayOf(total[0] - k, total[1] - k, total[2] - k)

        fun canTake(winLen: Int): Boolean {
            if (winLen == 0) return true
            val win = IntArray(3)
            for (i in 0 until n) {
                win[s[i] - 'a']++
                if (i >= winLen) {
                    win[s[i - winLen] - 'a']--
                }
                if (i >= winLen - 1 && win[0] <= limit[0] && win[1] <= limit[1] && win[2] <= limit[2]) {
                    return true
                }
            }
            return false
        }

        var lo = 0
        var hi = n
        var res = n
        while (lo <= hi) {
            val mid = lo + (hi - lo) / 2
            if (canTake(n - mid)) {
                res = mid
                hi = mid - 1
            } else {
                lo = mid + 1
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func takeCharacters(_ s: String, _ k: Int) -> Int {
        let bytes = Array(s.utf8)
        let n = bytes.count
        var total = [0, 0, 0]
        for b in bytes {
            total[Int(b) - 97] += 1
        }

        if total[0] < k || total[1] < k || total[2] < k {
            return -1
        }
        if k == 0 {
            return 0
        }

        let limit = [total[0] - k, total[1] - k, total[2] - k]

        func canTake(_ winLen: Int) -> Bool {
            if winLen == 0 { return true }
            var win = [0, 0, 0]
            for i in 0..<n {
                win[Int(bytes[i]) - 97] += 1
                if i >= winLen {
                    win[Int(bytes[i - winLen]) - 97] -= 1
                }
                if i >= winLen - 1 && win[0] <= limit[0] && win[1] <= limit[1] && win[2] <= limit[2] {
                    return true
                }
            }
            return false
        }

        var lo = 0
        var hi = n
        var res = n
        while lo <= hi {
            let mid = lo + (hi - lo) / 2
            if canTake(n - mid) {
                res = mid
                hi = mid - 1
            } else {
                lo = mid + 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn take_characters(s: String, k: i32) -> i32 {
        let bytes = s.as_bytes();
        let n = bytes.len();
        let mut total = [0i32; 3];
        for &b in bytes {
            total[(b - b'a') as usize] += 1;
        }

        if total[0] < k || total[1] < k || total[2] < k {
            return -1;
        }
        if k == 0 {
            return 0;
        }

        let limit = [total[0] - k, total[1] - k, total[2] - k];

        let can_take = |win_len: usize| -> bool {
            if win_len == 0 {
                return true;
            }
            let mut win = [0i32; 3];
            for i in 0..n {
                win[(bytes[i] - b'a') as usize] += 1;
                if i >= win_len {
                    win[(bytes[i - win_len] - b'a') as usize] -= 1;
                }
                if i + 1 >= win_len && win[0] <= limit[0] && win[1] <= limit[1] && win[2] <= limit[2] {
                    return true;
                }
            }
            false
        };

        let (mut lo, mut hi, mut res) = (0usize, n, n);
        while lo <= hi {
            let mid = lo + (hi - lo) / 2;
            if can_take(n - mid) {
                res = mid;
                if mid == 0 {
                    break;
                }
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }

        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {number} k
     * @return {number}
     */
    takeCharacters(s: string, k: number): number {
        const n = s.length;
        const total = [0, 0, 0];
        for (let i = 0; i < n; i++) {
            total[s.charCodeAt(i) - 97]++;
        }

        if (total[0] < k || total[1] < k || total[2] < k) {
            return -1;
        }
        if (k === 0) {
            return 0;
        }

        const limit = [total[0] - k, total[1] - k, total[2] - k];

        const canTake = (winLen: number): boolean => {
            if (winLen === 0) return true;
            const win = [0, 0, 0];
            for (let i = 0; i < n; i++) {
                win[s.charCodeAt(i) - 97]++;
                if (i >= winLen) {
                    win[s.charCodeAt(i - winLen) - 97]--;
                }
                if (
                    i >= winLen - 1 &&
                    win[0] <= limit[0] &&
                    win[1] <= limit[1] &&
                    win[2] <= limit[2]
                ) {
                    return true;
                }
            }
            return false;
        };

        let lo = 0;
        let hi = n;
        let res = n;
        while (lo <= hi) {
            const mid = lo + Math.floor((hi - lo) / 2);
            if (canTake(n - mid)) {
                res = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `s`.

---

## 2. Sliding Window

### Intuition

Minimizing the number of characters taken from the ends is equivalent to maximizing the length of the untouched contiguous middle subarray `[l, r]` such that the characters remaining outside `[l, r]` still contain at least `k` copies of `'a'`, `'b'`, and `'c'`.
We start by storing the total frequencies of `'a'`, `'b'`, and `'c'` in `outside`.
As we expand the middle window with `r`, `s[r]` moves into the untouched window, so we decrement its count in `outside`.
If that count drops below `k`, the outside no longer has enough copies of that character, so we advance `l` and return `s[l]` back to `outside` until the constraint is restored.
Tracking the longest valid window `maxWindow` gives the optimal answer `n - maxWindow` in a single linear pass.

### Algorithm

1. Count the frequencies of `'a'`, `'b'`, and `'c'` across `s` in an array `outside` of size `3`.
2. If any entry in `outside` is less than `k`, return `-1`.
3. Initialize `l = 0` and `maxWindow = 0`.
4. Iterate `r` from `0` to `n - 1`:
    - Let `idx = s[r] - 'a'`, and decrement `outside[idx]`.
    - While `outside[idx] < k`, increment `outside[s[l] - 'a']` and increment `l`.
    - Update `maxWindow = max(maxWindow, r - l + 1)`.
5. Return `n - maxWindow`.

::tabs-start

```python
class Solution:
    def takeCharacters(self, s: str, k: int) -> int:
        outside = [0, 0, 0]
        for c in s:
            outside[ord(c) - ord('a')] += 1

        if min(outside) < k:
            return -1

        l = 0
        maxWindow = 0
        for r, c in enumerate(s):
            idx = ord(c) - ord('a')
            outside[idx] -= 1

            while outside[idx] < k:
                outside[ord(s[l]) - ord('a')] += 1
                l += 1

            maxWindow = max(maxWindow, r - l + 1)

        return len(s) - maxWindow
```

```java
public class Solution {
    public int takeCharacters(String s, int k) {
        int[] outside = new int[3];
        for (int i = 0; i < s.length(); i++) {
            outside[s.charAt(i) - 'a']++;
        }

        if (outside[0] < k || outside[1] < k || outside[2] < k) {
            return -1;
        }

        int l = 0, maxWindow = 0;
        for (int r = 0; r < s.length(); r++) {
            int idx = s.charAt(r) - 'a';
            outside[idx]--;

            while (outside[idx] < k) {
                outside[s.charAt(l) - 'a']++;
                l++;
            }

            maxWindow = Math.max(maxWindow, r - l + 1);
        }

        return s.length() - maxWindow;
    }
}
```

```cpp
class Solution {
public:
    int takeCharacters(string s, int k) {
        int outside[3] = {0, 0, 0};
        for (char c : s) {
            outside[c - 'a']++;
        }

        if (outside[0] < k || outside[1] < k || outside[2] < k) {
            return -1;
        }

        int n = s.size();
        int l = 0, maxWindow = 0;
        for (int r = 0; r < n; r++) {
            int idx = s[r] - 'a';
            outside[idx]--;

            while (outside[idx] < k) {
                outside[s[l] - 'a']++;
                l++;
            }

            maxWindow = max(maxWindow, r - l + 1);
        }

        return n - maxWindow;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {number} k
     * @return {number}
     */
    takeCharacters(s, k) {
        const outside = [0, 0, 0];
        for (let i = 0; i < s.length; i++) {
            outside[s.charCodeAt(i) - 97]++;
        }

        if (outside[0] < k || outside[1] < k || outside[2] < k) {
            return -1;
        }

        let l = 0;
        let maxWindow = 0;
        for (let r = 0; r < s.length; r++) {
            const idx = s.charCodeAt(r) - 97;
            outside[idx]--;

            while (outside[idx] < k) {
                outside[s.charCodeAt(l) - 97]++;
                l++;
            }

            maxWindow = Math.max(maxWindow, r - l + 1);
        }

        return s.length - maxWindow;
    }
}
```

```csharp
public class Solution {
    public int TakeCharacters(string s, int k) {
        int[] outside = new int[3];
        foreach (char c in s) {
            outside[c - 'a']++;
        }

        if (outside[0] < k || outside[1] < k || outside[2] < k) {
            return -1;
        }

        int l = 0, maxWindow = 0;
        for (int r = 0; r < s.Length; r++) {
            int idx = s[r] - 'a';
            outside[idx]--;

            while (outside[idx] < k) {
                outside[s[l] - 'a']++;
                l++;
            }

            maxWindow = Math.Max(maxWindow, r - l + 1);
        }

        return s.Length - maxWindow;
    }
}
```

```go
func takeCharacters(s string, k int) int {
    outside := [3]int{}
    for i := 0; i < len(s); i++ {
        outside[s[i]-'a']++
    }

    if outside[0] < k || outside[1] < k || outside[2] < k {
        return -1
    }

    l, maxWindow := 0, 0
    for r := 0; r < len(s); r++ {
        idx := s[r] - 'a'
        outside[idx]--

        for outside[idx] < k {
            outside[s[l]-'a']++
            l++
        }

        if r-l+1 > maxWindow {
            maxWindow = r - l + 1
        }
    }

    return len(s) - maxWindow
}
```

```kotlin
class Solution {
    fun takeCharacters(s: String, k: Int): Int {
        val outside = IntArray(3)
        for (c in s) {
            outside[c - 'a']++
        }

        if (outside[0] < k || outside[1] < k || outside[2] < k) {
            return -1
        }

        var l = 0
        var maxWindow = 0
        for (r in s.indices) {
            val idx = s[r] - 'a'
            outside[idx]--

            while (outside[idx] < k) {
                outside[s[l] - 'a']++
                l++
            }

            maxWindow = maxOf(maxWindow, r - l + 1)
        }

        return s.length - maxWindow
    }
}
```

```swift
class Solution {
    func takeCharacters(_ s: String, _ k: Int) -> Int {
        let bytes = Array(s.utf8)
        var outside = [0, 0, 0]
        for b in bytes {
            outside[Int(b) - 97] += 1
        }

        if outside[0] < k || outside[1] < k || outside[2] < k {
            return -1
        }

        var l = 0
        var maxWindow = 0
        for r in 0..<bytes.count {
            let idx = Int(bytes[r]) - 97
            outside[idx] -= 1

            while outside[idx] < k {
                outside[Int(bytes[l]) - 97] += 1
                l += 1
            }

            maxWindow = max(maxWindow, r - l + 1)
        }

        return bytes.count - maxWindow
    }
}
```

```rust
impl Solution {
    pub fn take_characters(s: String, k: i32) -> i32 {
        let bytes = s.as_bytes();
        let mut outside = [0i32; 3];
        for &b in bytes {
            outside[(b - b'a') as usize] += 1;
        }

        if outside[0] < k || outside[1] < k || outside[2] < k {
            return -1;
        }

        let mut l = 0usize;
        let mut max_window = 0usize;
        for r in 0..bytes.len() {
            let idx = (bytes[r] - b'a') as usize;
            outside[idx] -= 1;

            while outside[idx] < k {
                outside[(bytes[l] - b'a') as usize] += 1;
                l += 1;
            }

            max_window = max_window.max(r + 1 - l);
        }

        (bytes.len() - max_window) as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {number} k
     * @return {number}
     */
    takeCharacters(s: string, k: number): number {
        const outside = [0, 0, 0];
        for (let i = 0; i < s.length; i++) {
            outside[s.charCodeAt(i) - 97]++;
        }

        if (outside[0] < k || outside[1] < k || outside[2] < k) {
            return -1;
        }

        let l = 0;
        let maxWindow = 0;
        for (let r = 0; r < s.length; r++) {
            const idx = s.charCodeAt(r) - 97;
            outside[idx]--;

            while (outside[idx] < k) {
                outside[s.charCodeAt(l) - 97]++;
                l++;
            }

            maxWindow = Math.max(maxWindow, r - l + 1);
        }

        return s.length - maxWindow;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `s`.

---

## Common Pitfalls

### Forgetting the Early Impossibility Check

If the entire string contains fewer than `k` copies of any of `'a'`, `'b'`, or `'c'`, no combination of removals can succeed. Without checking `min(outside) < k` up front, the inner `while` loop can advance `l` past `r` and go out of bounds.

### Unsigned Integer Underflow When the Window Becomes Empty

When a character's total count equals `k`, removing `s[r]` forces `l` to advance to `r + 1` so the untouched window has length `0`. In languages with unsigned indices like Rust, writing `r - l + 1` underflows when `l = r + 1`; write `r + 1 - l` instead.
