## Prerequisites

- **Palindromes** - Recognize a palindrome by matching its endpoints and checking its interior.
- **Dynamic Programming** - Store which prefixes admit a given number of pieces.

---

## 1. Dynamic Programming With a Rolling Palindrome Table

### Intuition

Suppose the last piece starts at index `l`. It must be a palindrome, and the first `l` characters must split into two nonempty palindromes. That gives us a smaller version of the same question. To recognize a prefix with two pieces, look for a palindromic ending preceded by one palindromic piece.

We keep two arrays indexed by **prefix length**. The entry `one[t]` says the first `t` characters form a single palindrome. The entry `two[t]` says they can split into two palindromes. Both entries for length zero start false because every piece must be nonempty.

In `"noonxaba"`, the palindrome `"noon"` sets `one[4]`. Appending `"x"` sets `two[5]`. When we reach the final character, `"aba"` starts at index `5`. Since `two[5]` is true, the split `"noon" | "x" | "aba"` works.

We can also recognize palindrome endings using just one array. Before processing a right endpoint `r`, `pal[l + 1]` describes the substring from `l + 1` through `r - 1`. That is precisely the interior we need when testing `s[l]` through `s[r]`. Updating start indices from left to right preserves this old entry until we have read it.

### Algorithm

1. Initialize `pal`, `one`, and `two` with false entries. Give the prefix arrays room for lengths `0` through `n`.
2. For each right endpoint `r`, scan `l` from `0` to `r`. Set `pal[l]` to true exactly when the endpoints match and either the length is at most two or the old `pal[l + 1]` is true.
3. For each palindrome found, set `one[r + 1]` if `l == 0`. Set `two[r + 1]` if `one[l]` is true.
4. If the palindrome ends at the last character and `two[l]` is true, return `true`.
5. Return `false` if no such ending is found.

::tabs-start

```python
class Solution:
    def checkPartitioning(self, s: str) -> bool:
        n = len(s)
        pal = [False] * n
        one = [False] * (n + 1)
        two = [False] * (n + 1)
        for r in range(n):
            for l in range(r + 1):
                pal[l] = s[l] == s[r] and (r - l < 2 or pal[l + 1])
                if not pal[l]:
                    continue
                if l == 0:
                    one[r + 1] = True
                if one[l]:
                    two[r + 1] = True
                if r == n - 1 and two[l]:
                    return True
        return False
```

```java
class Solution {
    public boolean checkPartitioning(String s) {
        int n = s.length();
        boolean[] pal = new boolean[n];
        boolean[] one = new boolean[n + 1], two = new boolean[n + 1];
        for (int r = 0; r < n; r++) {
            for (int l = 0; l <= r; l++) {
                pal[l] = s.charAt(l) == s.charAt(r) && (r - l < 2 || pal[l + 1]);
                if (!pal[l]) continue;
                if (l == 0) one[r + 1] = true;
                if (one[l]) two[r + 1] = true;
                if (r == n - 1 && two[l]) return true;
            }
        }
        return false;
    }
}
```

```cpp
class Solution {
public:
    bool checkPartitioning(string s) {
        int n = s.size();
        vector<bool> pal(n), one(n + 1), two(n + 1);
        for (int r = 0; r < n; r++) {
            for (int l = 0; l <= r; l++) {
                pal[l] = s[l] == s[r] && (r - l < 2 || pal[l + 1]);
                if (!pal[l]) continue;
                if (l == 0) one[r + 1] = true;
                if (one[l]) two[r + 1] = true;
                if (r == n - 1 && two[l]) return true;
            }
        }
        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {boolean}
     */
    checkPartitioning(s) {
        const n = s.length;
        const pal = new Uint8Array(n);
        const one = new Uint8Array(n + 1);
        const two = new Uint8Array(n + 1);
        for (let r = 0; r < n; r++) {
            for (let l = 0; l <= r; l++) {
                pal[l] = s[l] === s[r] && (r - l < 2 || pal[l + 1]) ? 1 : 0;
                if (!pal[l]) continue;
                if (l === 0) one[r + 1] = 1;
                if (one[l]) two[r + 1] = 1;
                if (r === n - 1 && two[l]) return true;
            }
        }
        return false;
    }
}
```

```csharp
public class Solution {
    public bool CheckPartitioning(string s) {
        int n = s.Length;
        bool[] pal = new bool[n];
        bool[] one = new bool[n + 1], two = new bool[n + 1];
        for (int r = 0; r < n; r++) {
            for (int l = 0; l <= r; l++) {
                pal[l] = s[l] == s[r] && (r - l < 2 || pal[l + 1]);
                if (!pal[l]) continue;
                if (l == 0) one[r + 1] = true;
                if (one[l]) two[r + 1] = true;
                if (r == n - 1 && two[l]) return true;
            }
        }
        return false;
    }
}
```

```go
func checkPartitioning(s string) bool {
    n := len(s)
    pal := make([]bool, n)
    one := make([]bool, n+1)
    two := make([]bool, n+1)
    for r := 0; r < n; r++ {
        for l := 0; l <= r; l++ {
            pal[l] = s[l] == s[r] && (r-l < 2 || pal[l+1])
            if !pal[l] {
                continue
            }
            if l == 0 {
                one[r+1] = true
            }
            if one[l] {
                two[r+1] = true
            }
            if r == n-1 && two[l] {
                return true
            }
        }
    }
    return false
}
```

```kotlin
class Solution {
    fun checkPartitioning(s: String): Boolean {
        val n = s.length
        val pal = BooleanArray(n)
        val one = BooleanArray(n + 1)
        val two = BooleanArray(n + 1)
        for (r in s.indices) {
            for (l in 0..r) {
                pal[l] = s[l] == s[r] && (r - l < 2 || pal[l + 1])
                if (!pal[l]) continue
                if (l == 0) one[r + 1] = true
                if (one[l]) two[r + 1] = true
                if (r == n - 1 && two[l]) return true
            }
        }
        return false
    }
}
```

```swift
class Solution {
    func checkPartitioning(_ s: String) -> Bool {
        let chars = Array(s.utf8)
        let n = chars.count
        var pal = Array(repeating: false, count: n)
        var one = Array(repeating: false, count: n + 1)
        var two = Array(repeating: false, count: n + 1)
        for r in chars.indices {
            for l in 0...r {
                pal[l] = chars[l] == chars[r] && (r - l < 2 || pal[l + 1])
                if !pal[l] { continue }
                if l == 0 { one[r + 1] = true }
                if one[l] { two[r + 1] = true }
                if r == n - 1 && two[l] { return true }
            }
        }
        return false
    }
}
```

```rust
impl Solution {
    pub fn check_partitioning(s: String) -> bool {
        let s = s.as_bytes();
        let n = s.len();
        let mut pal = vec![false; n];
        let mut one = vec![false; n + 1];
        let mut two = vec![false; n + 1];
        for r in 0..n {
            for l in 0..=r {
                pal[l] = s[l] == s[r] && (r - l < 2 || pal[l + 1]);
                if !pal[l] { continue; }
                if l == 0 { one[r + 1] = true; }
                if one[l] { two[r + 1] = true; }
                if r == n - 1 && two[l] { return true; }
            }
        }
        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {boolean}
     */
    checkPartitioning(s: string): boolean {
        const n = s.length;
        const pal = new Uint8Array(n);
        const one = new Uint8Array(n + 1);
        const two = new Uint8Array(n + 1);
        for (let r = 0; r < n; r++) {
            for (let l = 0; l <= r; l++) {
                pal[l] = s[l] === s[r] && (r - l < 2 || pal[l + 1]) ? 1 : 0;
                if (!pal[l]) continue;
                if (l === 0) one[r + 1] = 1;
                if (one[l]) two[r + 1] = 1;
                if (r === n - 1 && two[l]) return true;
            }
        }
        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity is $O(n^2)$ because each pair of endpoints is checked once in constant time.
- Space complexity is $O(n)$ for three boolean arrays.

> Here $n$ is the length of `s`.

---

## Common Pitfalls

### Updating Start Indices Backward

With a descending loop, `pal[l + 1]` already describes a substring ending at `r`. Testing the interior needs the previous right endpoint, `r - 1`.

### Counting an Empty Piece

The string `"abab"` can split into `"a"` and `"bab"`. A three-piece split would leave a two-letter piece, either `"ab"` or `"ba"`, which fails the palindrome test. If `one[0]` were true, the algorithm could incorrectly accept the two-piece split by counting an empty first piece. Keep both `one[0]` and `two[0]` false.
