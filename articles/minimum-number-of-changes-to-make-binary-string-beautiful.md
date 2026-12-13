## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Making locally optimal single-pass decisions without backtracking
- **Parity Reasoning** - Using even/odd lengths to decompose valid partitions into minimal building blocks
- **String Iteration** - Scanning characters by index or in fixed-size chunks in $O(n)$ time

---

## 1. Greedy Run-Length Tracking

### Intuition

Scan the string from left to right while maintaining the character `curChar` and length `runLen` of the current uniform block. Whenever the next character matches `curChar`, we simply extend the block (`runLen += 1`).

When we encounter a different character `s[i] != curChar`:
- If `runLen` is **even**, the current block is already valid on its own, so we close it and start a brand-new block with `curChar = s[i]` and `runLen = 1`.
- If `runLen` is **odd**, we cannot close the block without violating the even-length requirement. Greedily flipping `s[i]` to match `curChar` costs `1` change and makes `runLen` even, ensuring the block can be closed cleanly at the next mismatch.

### Algorithm

1. Initialize `curChar = s[0]`, `runLen = 1`, and `changes = 0`.
2. Iterate `i` from `1` to `s.length - 1`:
    - If `s[i] == curChar`, increment `runLen`.
    - Else if `runLen % 2 == 0`, set `curChar = s[i]` and `runLen = 1`.
    - Else (`runLen` is odd), increment `changes` and increment `runLen`.
3. Return `changes`.

::tabs-start

```python
class Solution:
    def minChanges(self, s: str) -> int:
        cur_char = s[0]
        run_len = 1
        changes = 0

        for i in range(1, len(s)):
            if s[i] == cur_char:
                run_len += 1
            elif run_len % 2 == 0:
                cur_char = s[i]
                run_len = 1
            else:
                changes += 1
                run_len += 1

        return changes
```

```java
public class Solution {
    public int minChanges(String s) {
        char curChar = s.charAt(0);
        int runLen = 1;
        int changes = 0;

        for (int i = 1; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c == curChar) {
                runLen++;
            } else if (runLen % 2 == 0) {
                curChar = c;
                runLen = 1;
            } else {
                changes++;
                runLen++;
            }
        }

        return changes;
    }
}
```

```cpp
class Solution {
public:
    int minChanges(string s) {
        char curChar = s[0];
        int runLen = 1;
        int changes = 0;

        for (int i = 1; i < (int)s.size(); i++) {
            if (s[i] == curChar) {
                runLen++;
            } else if (runLen % 2 == 0) {
                curChar = s[i];
                runLen = 1;
            } else {
                changes++;
                runLen++;
            }
        }

        return changes;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minChanges(s) {
        let curChar = s[0];
        let runLen = 1;
        let changes = 0;

        for (let i = 1; i < s.length; i++) {
            if (s[i] === curChar) {
                runLen++;
            } else if (runLen % 2 === 0) {
                curChar = s[i];
                runLen = 1;
            } else {
                changes++;
                runLen++;
            }
        }

        return changes;
    }
}
```

```csharp
public class Solution {
    public int MinChanges(string s) {
        char curChar = s[0];
        int runLen = 1;
        int changes = 0;

        for (int i = 1; i < s.Length; i++) {
            if (s[i] == curChar) {
                runLen++;
            } else if (runLen % 2 == 0) {
                curChar = s[i];
                runLen = 1;
            } else {
                changes++;
                runLen++;
            }
        }

        return changes;
    }
}
```

```go
func minChanges(s string) int {
	curChar := s[0]
	runLen := 1
	changes := 0

	for i := 1; i < len(s); i++ {
		if s[i] == curChar {
			runLen++
		} else if runLen%2 == 0 {
			curChar = s[i]
			runLen = 1
		} else {
			changes++
			runLen++
		}
	}

	return changes
}
```

```kotlin
class Solution {
    fun minChanges(s: String): Int {
        var curChar = s[0]
        var runLen = 1
        var changes = 0

        for (i in 1 until s.length) {
            if (s[i] == curChar) {
                runLen++
            } else if (runLen % 2 == 0) {
                curChar = s[i]
                runLen = 1
            } else {
                changes++
                runLen++
            }
        }

        return changes
    }
}
```

```swift
class Solution {
    func minChanges(_ s: String) -> Int {
        let utf8 = s.utf8
        var idx = utf8.startIndex
        var curChar = utf8[idx]
        var runLen = 1
        var changes = 0

        idx = utf8.index(after: idx)
        while idx < utf8.endIndex {
            let c = utf8[idx]
            if c == curChar {
                runLen += 1
            } else if runLen % 2 == 0 {
                curChar = c
                runLen = 1
            } else {
                changes += 1
                runLen += 1
            }
            idx = utf8.index(after: idx)
        }

        return changes
    }
}
```

```rust
impl Solution {
    pub fn min_changes(s: String) -> i32 {
        let bytes = s.as_bytes();
        let mut cur_char = bytes[0];
        let mut run_len = 1;
        let mut changes = 0;

        for &b in &bytes[1..] {
            if b == cur_char {
                run_len += 1;
            } else if run_len % 2 == 0 {
                cur_char = b;
                run_len = 1;
            } else {
                changes += 1;
                run_len += 1;
            }
        }

        changes
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minChanges(s: string): number {
        let curChar = s[0];
        let runLen = 1;
        let changes = 0;

        for (let i = 1; i < s.length; i++) {
            if (s[i] === curChar) {
                runLen++;
            } else if (runLen % 2 === 0) {
                curChar = s[i];
                runLen = 1;
            } else {
                changes++;
                runLen++;
            }
        }

        return changes;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `s`.

---

## 2. Greedy Pairwise Comparison

### Intuition

Every uniform block of even length $2m$ can be split into $m$ consecutive pairs of length $2$ (`"00"` or `"11"`), and conversely any string composed solely of `"00"` and `"11"` pairs already satisfies the problem's condition.

This means `s` is beautiful if and only if `s[2k] == s[2k + 1]` for every non-overlapping pair `(2k, 2k + 1)`. Because adjacent pairs do not need to share the same bit, each pair can be resolved independently: a matching pair (`"00"` or `"11"`) needs `0` changes, and a mismatched pair (`"01"` or `"10"`) needs exactly `1` change.

### Algorithm

1. Initialize `changes = 0`.
2. Iterate `i` from `0` to `s.length - 2` in steps of `2`:
    - If `s[i] != s[i + 1]`, increment `changes`.
3. Return `changes`.

::tabs-start

```python
class Solution:
    def minChanges(self, s: str) -> int:
        changes = 0
        for i in range(0, len(s), 2):
            if s[i] != s[i + 1]:
                changes += 1
        return changes
```

```java
public class Solution {
    public int minChanges(String s) {
        int changes = 0;
        for (int i = 0; i < s.length(); i += 2) {
            if (s.charAt(i) != s.charAt(i + 1)) {
                changes++;
            }
        }
        return changes;
    }
}
```

```cpp
class Solution {
public:
    int minChanges(string s) {
        int changes = 0;
        for (int i = 0; i < (int)s.size(); i += 2) {
            if (s[i] != s[i + 1]) {
                changes++;
            }
        }
        return changes;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minChanges(s) {
        let changes = 0;
        for (let i = 0; i < s.length; i += 2) {
            if (s[i] !== s[i + 1]) {
                changes++;
            }
        }
        return changes;
    }
}
```

```csharp
public class Solution {
    public int MinChanges(string s) {
        int changes = 0;
        for (int i = 0; i < s.Length; i += 2) {
            if (s[i] != s[i + 1]) {
                changes++;
            }
        }
        return changes;
    }
}
```

```go
func minChanges(s string) int {
	changes := 0
	for i := 0; i < len(s); i += 2 {
		if s[i] != s[i+1] {
			changes++
		}
	}
	return changes
}
```

```kotlin
class Solution {
    fun minChanges(s: String): Int {
        var changes = 0
        for (i in s.indices step 2) {
            if (s[i] != s[i + 1]) {
                changes++
            }
        }
        return changes
    }
}
```

```swift
class Solution {
    func minChanges(_ s: String) -> Int {
        let utf8 = s.utf8
        var changes = 0
        var i = utf8.startIndex

        while i < utf8.endIndex {
            let next = utf8.index(after: i)
            if utf8[i] != utf8[next] {
                changes += 1
            }
            i = utf8.index(after: next)
        }

        return changes
    }
}
```

```rust
impl Solution {
    pub fn min_changes(s: String) -> i32 {
        let mut changes = 0;
        for pair in s.as_bytes().chunks_exact(2) {
            if pair[0] != pair[1] {
                changes += 1;
            }
        }
        changes
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minChanges(s: string): number {
        let changes = 0;
        for (let i = 0; i < s.length; i += 2) {
            if (s[i] !== s[i + 1]) {
                changes++;
            }
        }
        return changes;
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

### Stepping by 1 Instead of 2

Comparing every adjacent pair `(s[i], s[i + 1])` with `i += 1` enforces that the entire string consists of a single bit, which is far stricter than required. For `"0011"`, stepping by `1` wrongly penalizes the boundary between `"00"` and `"11"`, even though both blocks are already valid even-length substrings.

### Overcomplicating with Dynamic Programming or Longer Block Merging

Trying to decide whether to merge consecutive blocks into length 4, 6, or larger blocks is unnecessary because any even-length uniform block decomposes into independent length-2 pairs without reducing the minimum number of bit flips. Checking each disjoint pair `(s[2k], s[2k + 1])` is always optimal.
