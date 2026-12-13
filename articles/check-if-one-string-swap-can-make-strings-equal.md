## Prerequisites

Before attempting this problem, you should be comfortable with:

- **String Manipulation** - Comparing characters across equal-length strings and swapping elements in a mutable character array
- **Character Frequency Counting** - Tracking character count differences with a fixed-size array for lowercase English letters
- **Single-Pass Index Tracking** - Recording mismatch positions in constant space without modifying the input strings

---

## 1. Brute Force

### Intuition

If `s1` and `s2` are already identical, zero swaps are needed and we can return `true` immediately. Otherwise, since the strings have length at most $100$, we can test every possible pair of indices `(i, j)` in `s1`, swap those two characters, and check whether the resulting string matches `s2`. Swapping them back after each failed check restores `s1` for the next candidate pair.

### Algorithm

1. If `s1 == s2`, return `true`.
2. Convert `s1` into a mutable character array `chars` of length $n$.
3. For each pair of indices `i` from `0` to `n - 1` and `j` from `i + 1` to `n - 1`:
   - Swap `chars[i]` and `chars[j]`.
   - If the string formed by `chars` equals `s2`, return `true`.
   - Swap `chars[i]` and `chars[j]` back to restore the original order.
4. If no single swap produces `s2`, return `false`.

::tabs-start

```python
class Solution:
    def areAlmostEqual(self, s1: str, s2: str) -> bool:
        if s1 == s2:
            return True

        n = len(s1)
        chars = list(s1)
        for i in range(n):
            for j in range(i + 1, n):
                chars[i], chars[j] = chars[j], chars[i]
                if "".join(chars) == s2:
                    return True
                chars[i], chars[j] = chars[j], chars[i]
        return False
```

```java
public class Solution {
    public boolean areAlmostEqual(String s1, String s2) {
        if (s1.equals(s2)) {
            return true;
        }

        int n = s1.length();
        char[] chars = s1.toCharArray();
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                swap(chars, i, j);
                if (new String(chars).equals(s2)) {
                    return true;
                }
                swap(chars, i, j);
            }
        }
        return false;
    }

    private void swap(char[] chars, int i, int j) {
        char tmp = chars[i];
        chars[i] = chars[j];
        chars[j] = tmp;
    }
}
```

```cpp
class Solution {
public:
    bool areAlmostEqual(string s1, string s2) {
        if (s1 == s2) {
            return true;
        }

        int n = s1.size();
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                swap(s1[i], s1[j]);
                if (s1 == s2) {
                    return true;
                }
                swap(s1[i], s1[j]);
            }
        }
        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s1
     * @param {string} s2
     * @return {boolean}
     */
    areAlmostEqual(s1, s2) {
        if (s1 === s2) {
            return true;
        }

        const n = s1.length;
        const chars = s1.split('');
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                [chars[i], chars[j]] = [chars[j], chars[i]];
                if (chars.join('') === s2) {
                    return true;
                }
                [chars[i], chars[j]] = [chars[j], chars[i]];
            }
        }
        return false;
    }
}
```

```csharp
public class Solution {
    public bool AreAlmostEqual(string s1, string s2) {
        if (s1 == s2) {
            return true;
        }

        int n = s1.Length;
        char[] chars = s1.ToCharArray();
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                (chars[i], chars[j]) = (chars[j], chars[i]);
                if (new string(chars) == s2) {
                    return true;
                }
                (chars[i], chars[j]) = (chars[j], chars[i]);
            }
        }
        return false;
    }
}
```

```go
func areAlmostEqual(s1 string, s2 string) bool {
    if s1 == s2 {
        return true
    }

    n := len(s1)
    chars := []byte(s1)
    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            chars[i], chars[j] = chars[j], chars[i]
            if string(chars) == s2 {
                return true
            }
            chars[i], chars[j] = chars[j], chars[i]
        }
    }
    return false
}
```

```kotlin
class Solution {
    fun areAlmostEqual(s1: String, s2: String): Boolean {
        if (s1 == s2) {
            return true
        }

        val n = s1.length
        val chars = s1.toCharArray()
        for (i in 0 until n) {
            for (j in i + 1 until n) {
                chars[i] = chars[j].also { chars[j] = chars[i] }
                if (String(chars) == s2) {
                    return true
                }
                chars[i] = chars[j].also { chars[j] = chars[i] }
            }
        }
        return false
    }
}
```

```swift
class Solution {
    func areAlmostEqual(_ s1: String, _ s2: String) -> Bool {
        if s1 == s2 {
            return true
        }

        var chars = Array(s1)
        let target = Array(s2)
        let n = chars.count
        for i in 0..<n {
            for j in (i + 1)..<n {
                chars.swapAt(i, j)
                if chars == target {
                    return true
                }
                chars.swapAt(i, j)
            }
        }
        return false
    }
}
```

```rust
impl Solution {
    pub fn are_almost_equal(s1: String, s2: String) -> bool {
        if s1 == s2 {
            return true;
        }

        let mut chars = s1.into_bytes();
        let target = s2.as_bytes();
        let n = chars.len();
        for i in 0..n {
            for j in i + 1..n {
                chars.swap(i, j);
                if chars == target {
                    return true;
                }
                chars.swap(i, j);
            }
        }
        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s1
     * @param {string} s2
     * @return {boolean}
     */
    areAlmostEqual(s1: string, s2: string): boolean {
        if (s1 === s2) {
            return true;
        }

        const n = s1.length;
        const chars = s1.split('');
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                [chars[i], chars[j]] = [chars[j], chars[i]];
                if (chars.join('') === s2) {
                    return true;
                }
                [chars[i], chars[j]] = [chars[j], chars[i]];
            }
        }
        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 3)$
- Space complexity: $O(n)$

---

## 2. Frequency Count

### Intuition

A single swap changes the characters at either `0` positions (no swap) or `2` positions, and it never alters the multiset of characters in the string. Therefore, `s1` can be turned into `s2` with at most one swap if and only if the two strings differ at `0` or `2` indices and have identical frequencies for every letter `'a'` through `'z'`.

### Algorithm

1. Initialize an integer array `count` of size $26$ filled with zeros and a mismatch counter `diff = 0`.
2. Iterate through both strings simultaneously:
   - Increment `count[s1[i] - 'a']` and decrement `count[s2[i] - 'a']`.
   - If `s1[i] != s2[i]`, increment `diff`.
3. If `diff` is neither `0` nor `2`, return `false`.
4. Check every entry in `count`; if any value is non-zero, return `false`.
5. Return `true`.

::tabs-start

```python
class Solution:
    def areAlmostEqual(self, s1: str, s2: str) -> bool:
        count = [0] * 26
        diff = 0
        for a, b in zip(s1, s2):
            count[ord(a) - ord("a")] += 1
            count[ord(b) - ord("a")] -= 1
            if a != b:
                diff += 1

        if diff != 0 and diff != 2:
            return False
        for c in count:
            if c != 0:
                return False
        return True
```

```java
public class Solution {
    public boolean areAlmostEqual(String s1, String s2) {
        int[] count = new int[26];
        int diff = 0;
        for (int i = 0; i < s1.length(); i++) {
            count[s1.charAt(i) - 'a']++;
            count[s2.charAt(i) - 'a']--;
            if (s1.charAt(i) != s2.charAt(i)) {
                diff++;
            }
        }

        if (diff != 0 && diff != 2) {
            return false;
        }
        for (int c : count) {
            if (c != 0) {
                return false;
            }
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    bool areAlmostEqual(string s1, string s2) {
        int count[26] = {0};
        int diff = 0;
        for (int i = 0; i < s1.size(); i++) {
            count[s1[i] - 'a']++;
            count[s2[i] - 'a']--;
            if (s1[i] != s2[i]) {
                diff++;
            }
        }

        if (diff != 0 && diff != 2) {
            return false;
        }
        for (int c : count) {
            if (c != 0) {
                return false;
            }
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s1
     * @param {string} s2
     * @return {boolean}
     */
    areAlmostEqual(s1, s2) {
        const count = new Array(26).fill(0);
        let diff = 0;
        for (let i = 0; i < s1.length; i++) {
            count[s1.charCodeAt(i) - 97]++;
            count[s2.charCodeAt(i) - 97]--;
            if (s1[i] !== s2[i]) {
                diff++;
            }
        }

        if (diff !== 0 && diff !== 2) {
            return false;
        }
        for (const c of count) {
            if (c !== 0) {
                return false;
            }
        }
        return true;
    }
}
```

```csharp
public class Solution {
    public bool AreAlmostEqual(string s1, string s2) {
        int[] count = new int[26];
        int diff = 0;
        for (int i = 0; i < s1.Length; i++) {
            count[s1[i] - 'a']++;
            count[s2[i] - 'a']--;
            if (s1[i] != s2[i]) {
                diff++;
            }
        }

        if (diff != 0 && diff != 2) {
            return false;
        }
        foreach (int c in count) {
            if (c != 0) {
                return false;
            }
        }
        return true;
    }
}
```

```go
func areAlmostEqual(s1 string, s2 string) bool {
    count := [26]int{}
    diff := 0
    for i := 0; i < len(s1); i++ {
        count[s1[i]-'a']++
        count[s2[i]-'a']--
        if s1[i] != s2[i] {
            diff++
        }
    }

    if diff != 0 && diff != 2 {
        return false
    }
    for _, c := range count {
        if c != 0 {
            return false
        }
    }
    return true
}
```

```kotlin
class Solution {
    fun areAlmostEqual(s1: String, s2: String): Boolean {
        val count = IntArray(26)
        var diff = 0
        for (i in s1.indices) {
            count[s1[i] - 'a']++
            count[s2[i] - 'a']--
            if (s1[i] != s2[i]) {
                diff++
            }
        }

        if (diff != 0 && diff != 2) {
            return false
        }
        for (c in count) {
            if (c != 0) {
                return false
            }
        }
        return true
    }
}
```

```swift
class Solution {
    func areAlmostEqual(_ s1: String, _ s2: String) -> Bool {
        let a = Array(s1.utf8)
        let b = Array(s2.utf8)
        var count = [Int](repeating: 0, count: 26)
        var diff = 0
        for i in 0..<a.count {
            count[Int(a[i]) - 97] += 1
            count[Int(b[i]) - 97] -= 1
            if a[i] != b[i] {
                diff += 1
            }
        }

        if diff != 0 && diff != 2 {
            return false
        }
        for c in count {
            if c != 0 {
                return false
            }
        }
        return true
    }
}
```

```rust
impl Solution {
    pub fn are_almost_equal(s1: String, s2: String) -> bool {
        let a = s1.as_bytes();
        let b = s2.as_bytes();
        let mut count = [0i32; 26];
        let mut diff = 0;
        for i in 0..a.len() {
            count[(a[i] - b'a') as usize] += 1;
            count[(b[i] - b'a') as usize] -= 1;
            if a[i] != b[i] {
                diff += 1;
            }
        }

        if diff != 0 && diff != 2 {
            return false;
        }
        for c in count {
            if c != 0 {
                return false;
            }
        }
        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s1
     * @param {string} s2
     * @return {boolean}
     */
    areAlmostEqual(s1: string, s2: string): boolean {
        const count: number[] = new Array(26).fill(0);
        let diff = 0;
        for (let i = 0; i < s1.length; i++) {
            count[s1.charCodeAt(i) - 97]++;
            count[s2.charCodeAt(i) - 97]--;
            if (s1[i] !== s2[i]) {
                diff++;
            }
        }

        if (diff !== 0 && diff !== 2) {
            return false;
        }
        for (const c of count) {
            if (c !== 0) {
                return false;
            }
        }
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$ since we have at most $26$ different characters.

---

## 3. Iteration

### Intuition

Instead of tracking full character frequencies, we only need to remember the indices where `s1` and `s2` disagree. If we ever encounter a third mismatch, one swap cannot fix the strings and we can return `false` immediately. After scanning the strings, zero mismatches means they are already equal, one mismatch is impossible to fix with a swap, and two mismatches (`first` and `second`) can be fixed if and only if swapping those two characters in `s1` makes both positions match `s2`.

### Algorithm

1. Initialize `first = -1` and `second = -1` to track mismatch indices.
2. Iterate `i` from `0` to `len(s1) - 1`:
   - When `s1[i] != s2[i]`:
     - If `first == -1`, set `first = i`.
     - Else if `second == -1`, set `second = i`.
     - Else return `false` (more than two mismatches).
3. If `first == -1`, return `true` (strings are already equal).
4. If `second == -1`, return `false` (only one mismatch).
5. Return `s1[first] == s2[second] && s1[second] == s2[first]`.

::tabs-start

```python
class Solution:
    def areAlmostEqual(self, s1: str, s2: str) -> bool:
        first = second = -1
        for i in range(len(s1)):
            if s1[i] != s2[i]:
                if first == -1:
                    first = i
                elif second == -1:
                    second = i
                else:
                    return False

        if first == -1:
            return True
        if second == -1:
            return False
        return s1[first] == s2[second] and s1[second] == s2[first]
```

```java
public class Solution {
    public boolean areAlmostEqual(String s1, String s2) {
        int first = -1, second = -1;
        for (int i = 0; i < s1.length(); i++) {
            if (s1.charAt(i) != s2.charAt(i)) {
                if (first == -1) {
                    first = i;
                } else if (second == -1) {
                    second = i;
                } else {
                    return false;
                }
            }
        }

        if (first == -1) {
            return true;
        }
        if (second == -1) {
            return false;
        }
        return s1.charAt(first) == s2.charAt(second) &&
               s1.charAt(second) == s2.charAt(first);
    }
}
```

```cpp
class Solution {
public:
    bool areAlmostEqual(string s1, string s2) {
        int first = -1, second = -1;
        for (int i = 0; i < s1.size(); i++) {
            if (s1[i] != s2[i]) {
                if (first == -1) {
                    first = i;
                } else if (second == -1) {
                    second = i;
                } else {
                    return false;
                }
            }
        }

        if (first == -1) {
            return true;
        }
        if (second == -1) {
            return false;
        }
        return s1[first] == s2[second] && s1[second] == s2[first];
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s1
     * @param {string} s2
     * @return {boolean}
     */
    areAlmostEqual(s1, s2) {
        let first = -1,
            second = -1;
        for (let i = 0; i < s1.length; i++) {
            if (s1[i] !== s2[i]) {
                if (first === -1) {
                    first = i;
                } else if (second === -1) {
                    second = i;
                } else {
                    return false;
                }
            }
        }

        if (first === -1) {
            return true;
        }
        if (second === -1) {
            return false;
        }
        return s1[first] === s2[second] && s1[second] === s2[first];
    }
}
```

```csharp
public class Solution {
    public bool AreAlmostEqual(string s1, string s2) {
        int first = -1, second = -1;
        for (int i = 0; i < s1.Length; i++) {
            if (s1[i] != s2[i]) {
                if (first == -1) {
                    first = i;
                } else if (second == -1) {
                    second = i;
                } else {
                    return false;
                }
            }
        }

        if (first == -1) {
            return true;
        }
        if (second == -1) {
            return false;
        }
        return s1[first] == s2[second] && s1[second] == s2[first];
    }
}
```

```go
func areAlmostEqual(s1 string, s2 string) bool {
    first, second := -1, -1
    for i := 0; i < len(s1); i++ {
        if s1[i] != s2[i] {
            if first == -1 {
                first = i
            } else if second == -1 {
                second = i
            } else {
                return false
            }
        }
    }

    if first == -1 {
        return true
    }
    if second == -1 {
        return false
    }
    return s1[first] == s2[second] && s1[second] == s2[first]
}
```

```kotlin
class Solution {
    fun areAlmostEqual(s1: String, s2: String): Boolean {
        var first = -1
        var second = -1
        for (i in s1.indices) {
            if (s1[i] != s2[i]) {
                if (first == -1) {
                    first = i
                } else if (second == -1) {
                    second = i
                } else {
                    return false
                }
            }
        }

        if (first == -1) {
            return true
        }
        if (second == -1) {
            return false
        }
        return s1[first] == s2[second] && s1[second] == s2[first]
    }
}
```

```swift
class Solution {
    func areAlmostEqual(_ s1: String, _ s2: String) -> Bool {
        let a = Array(s1)
        let b = Array(s2)
        var first = -1, second = -1
        for i in 0..<a.count {
            if a[i] != b[i] {
                if first == -1 {
                    first = i
                } else if second == -1 {
                    second = i
                } else {
                    return false
                }
            }
        }

        if first == -1 {
            return true
        }
        if second == -1 {
            return false
        }
        return a[first] == b[second] && a[second] == b[first]
    }
}
```

```rust
impl Solution {
    pub fn are_almost_equal(s1: String, s2: String) -> bool {
        let a = s1.as_bytes();
        let b = s2.as_bytes();
        let mut first: Option<usize> = None;
        let mut second: Option<usize> = None;
        for i in 0..a.len() {
            if a[i] != b[i] {
                if first.is_none() {
                    first = Some(i);
                } else if second.is_none() {
                    second = Some(i);
                } else {
                    return false;
                }
            }
        }

        match (first, second) {
            (None, _) => true,
            (Some(_), None) => false,
            (Some(i), Some(j)) => a[i] == b[j] && a[j] == b[i],
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s1
     * @param {string} s2
     * @return {boolean}
     */
    areAlmostEqual(s1: string, s2: string): boolean {
        let first = -1,
            second = -1;
        for (let i = 0; i < s1.length; i++) {
            if (s1[i] !== s2[i]) {
                if (first === -1) {
                    first = i;
                } else if (second === -1) {
                    second = i;
                } else {
                    return false;
                }
            }
        }

        if (first === -1) {
            return true;
        }
        if (second === -1) {
            return false;
        }
        return s1[first] === s2[second] && s1[second] === s2[first];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

---

## Common Pitfalls

### Only Checking the Number of Mismatches

Having exactly `2` differing positions is necessary, not sufficient: `"ab"` and `"cd"` differ at two indices, yet no swap makes them equal. Always confirm that the characters at those two positions are swapped counterparts (`s1[first] == s2[second]` and `s1[second] == s2[first]`), or that both strings have identical character frequencies.

### Mishandling Zero or One Mismatch

The problem allows performing no swap, so `0` mismatches must return `true`. Conversely, `1` mismatch (such as `"aa"` and `"ab"`) can never be resolved by a swap, so forgetting to return `false` when `second == -1` leads to wrong answers or out-of-bounds lookups.

### Forgetting to Restore the Array in Brute Force

When testing swaps in place, failing to swap `chars[i]` and `chars[j]` back after a failed comparison carries that mutation into later iterations, unintentionally allowing multiple swaps instead of at most one.
