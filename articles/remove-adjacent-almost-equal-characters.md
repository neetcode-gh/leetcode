## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Strings and Character Codes** - Treating letters as numbers so that "next to each other in the alphabet" becomes a difference of at most `1`
- **Dynamic Programming** - Tracking the best result for a prefix under a small number of states
- **Greedy Algorithms** - Fixing a conflict in the way that helps the most future positions

---

## 1. Dynamic Programming

### Intuition

When we replace a letter, we can pick any of the 26 letters. A letter is almost-equal to at most 3 letters (itself and its two alphabet neighbors), so for a replaced position we can always pick a letter that is not almost-equal to either neighbor, even if that neighbor was replaced too. A replaced position therefore never clashes with anything.

That leaves a simple choice at every index: keep the original letter or replace it. Let `keep` be the fewest operations for the prefix ending at `i` when `word[i]` is kept, and `change` the fewest when `word[i]` is replaced.

- Replacing `word[i]` costs `1` on top of the best of the previous two states.
- Keeping `word[i]` is allowed after a replaced letter, and after a kept letter only if the two letters are not almost-equal.

### Algorithm

1. Initialize `keep = 0` (index `0` is kept) and `change = 1` (index `0` is replaced).
2. For each index `i` from `1` to `n - 1`:
    - Let `clash` be true when `word[i]` and `word[i - 1]` are almost-equal.
    - Set `newKeep = change` if `clash`, otherwise `min(keep, change)`.
    - Set `newChange = 1 + min(keep, change)`.
    - Move to the new values.
3. Return `min(keep, change)`.

::tabs-start

```python
class Solution:
    def removeAlmostEqualCharacters(self, word: str) -> int:
        keep, change = 0, 1

        for i in range(1, len(word)):
            clash = abs(ord(word[i]) - ord(word[i - 1])) <= 1
            new_keep = min(change, keep if not clash else float("inf"))
            new_change = 1 + min(keep, change)
            keep, change = new_keep, new_change

        return min(keep, change)
```

```java
public class Solution {
    public int removeAlmostEqualCharacters(String word) {
        int inf = Integer.MAX_VALUE / 2;
        int keep = 0, change = 1;

        for (int i = 1; i < word.length(); i++) {
            boolean clash = Math.abs(word.charAt(i) - word.charAt(i - 1)) <= 1;
            int newKeep = Math.min(change, clash ? inf : keep);
            int newChange = 1 + Math.min(keep, change);
            keep = newKeep;
            change = newChange;
        }

        return Math.min(keep, change);
    }
}
```

```cpp
class Solution {
public:
    int removeAlmostEqualCharacters(string word) {
        int inf = INT_MAX / 2;
        int keep = 0, change = 1;

        for (int i = 1; i < (int)word.size(); i++) {
            bool clash = abs(word[i] - word[i - 1]) <= 1;
            int newKeep = min(change, clash ? inf : keep);
            int newChange = 1 + min(keep, change);
            keep = newKeep;
            change = newChange;
        }

        return min(keep, change);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} word
     * @return {number}
     */
    removeAlmostEqualCharacters(word) {
        let keep = 0;
        let change = 1;

        for (let i = 1; i < word.length; i++) {
            const clash = Math.abs(word.charCodeAt(i) - word.charCodeAt(i - 1)) <= 1;
            const newKeep = Math.min(change, clash ? Infinity : keep);
            const newChange = 1 + Math.min(keep, change);
            keep = newKeep;
            change = newChange;
        }

        return Math.min(keep, change);
    }
}
```

```csharp
public class Solution {
    public int RemoveAlmostEqualCharacters(string word) {
        int inf = int.MaxValue / 2;
        int keep = 0, change = 1;

        for (int i = 1; i < word.Length; i++) {
            bool clash = Math.Abs(word[i] - word[i - 1]) <= 1;
            int newKeep = Math.Min(change, clash ? inf : keep);
            int newChange = 1 + Math.Min(keep, change);
            keep = newKeep;
            change = newChange;
        }

        return Math.Min(keep, change);
    }
}
```

```go
func removeAlmostEqualCharacters(word string) int {
    inf := 1 << 30
    keep, change := 0, 1

    for i := 1; i < len(word); i++ {
        diff := int(word[i]) - int(word[i-1])
        clash := diff >= -1 && diff <= 1

        stay := keep
        if clash {
            stay = inf
        }
        newKeep := min(change, stay)
        newChange := 1 + min(keep, change)
        keep, change = newKeep, newChange
    }

    return min(keep, change)
}
```

```kotlin
class Solution {
    fun removeAlmostEqualCharacters(word: String): Int {
        val inf = Int.MAX_VALUE / 2
        var keep = 0
        var change = 1

        for (i in 1 until word.length) {
            val clash = abs(word[i] - word[i - 1]) <= 1
            val newKeep = minOf(change, if (clash) inf else keep)
            val newChange = 1 + minOf(keep, change)
            keep = newKeep
            change = newChange
        }

        return minOf(keep, change)
    }
}
```

```swift
class Solution {
    func removeAlmostEqualCharacters(_ word: String) -> Int {
        let w = Array(word.utf8)
        let inf = Int.max / 2
        var keep = 0
        var change = 1

        for i in stride(from: 1, to: w.count, by: 1) {
            let clash = abs(Int(w[i]) - Int(w[i - 1])) <= 1
            let newKeep = min(change, clash ? inf : keep)
            let newChange = 1 + min(keep, change)
            keep = newKeep
            change = newChange
        }

        return min(keep, change)
    }
}
```

```rust
impl Solution {
    pub fn remove_almost_equal_characters(word: String) -> i32 {
        let w = word.as_bytes();
        let inf = i32::MAX / 2;
        let mut keep = 0;
        let mut change = 1;

        for i in 1..w.len() {
            let clash = (w[i] as i32 - w[i - 1] as i32).abs() <= 1;
            let new_keep = change.min(if clash { inf } else { keep });
            let new_change = 1 + keep.min(change);
            keep = new_keep;
            change = new_change;
        }

        keep.min(change)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} word
     * @return {number}
     */
    removeAlmostEqualCharacters(word: string): number {
        let keep = 0;
        let change = 1;

        for (let i = 1; i < word.length; i++) {
            const clash = Math.abs(word.charCodeAt(i) - word.charCodeAt(i - 1)) <= 1;
            const newKeep = Math.min(change, clash ? Infinity : keep);
            const newChange = 1 + Math.min(keep, change);
            keep = newKeep;
            change = newChange;
        }

        return Math.min(keep, change);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the string `word`.

---

## 2. Greedy

### Intuition

Whenever two neighbors `word[i - 1]` and `word[i]` are almost-equal, one replacement is unavoidable. The best letter to replace is `word[i]`, the right one, because we can choose its new letter so that it clashes with neither `word[i - 1]` nor `word[i + 1]`. That fixes the pair `(i - 1, i)` and also the pair `(i, i + 1)`, so we do not need to look at the next pair at all.

So we scan left to right. On a clash at `i`, we count one operation and jump to `i + 2`, since the pair that includes `i` is already fine. Otherwise we move to `i + 1`.

For `"abcd"`, the pair `(a, b)` clashes, so we replace `b` and skip to index `3`. The pair `(c, d)` also clashes, which is a second operation, giving `2`.

### Algorithm

1. Initialize `res = 0` and `i = 1`.
2. While `i < n`:
    - If `word[i]` and `word[i - 1]` differ by at most `1`, increment `res` and add `2` to `i`.
    - Otherwise add `1` to `i`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def removeAlmostEqualCharacters(self, word: str) -> int:
        res = 0
        i = 1
        while i < len(word):
            if abs(ord(word[i]) - ord(word[i - 1])) <= 1:
                res += 1
                i += 2
            else:
                i += 1
        return res
```

```java
class Solution {
    public int removeAlmostEqualCharacters(String word) {
        int res = 0;
        int i = 1;
        while (i < word.length()) {
            if (Math.abs(word.charAt(i) - word.charAt(i - 1)) <= 1) {
                res++;
                i += 2;
            } else {
                i++;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int removeAlmostEqualCharacters(string word) {
        int res = 0;
        int i = 1;
        while (i < (int)word.size()) {
            if (abs(word[i] - word[i - 1]) <= 1) {
                res++;
                i += 2;
            } else {
                i++;
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} word
     * @return {number}
     */
    removeAlmostEqualCharacters(word) {
        let res = 0;
        let i = 1;
        while (i < word.length) {
            if (Math.abs(word.charCodeAt(i) - word.charCodeAt(i - 1)) <= 1) {
                res++;
                i += 2;
            } else {
                i++;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int RemoveAlmostEqualCharacters(string word) {
        int res = 0;
        int i = 1;
        while (i < word.Length) {
            if (Math.Abs(word[i] - word[i - 1]) <= 1) {
                res++;
                i += 2;
            } else {
                i++;
            }
        }
        return res;
    }
}
```

```go
func removeAlmostEqualCharacters(word string) int {
    res := 0
    i := 1
    for i < len(word) {
        diff := int(word[i]) - int(word[i-1])
        if diff >= -1 && diff <= 1 {
            res++
            i += 2
        } else {
            i++
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun removeAlmostEqualCharacters(word: String): Int {
        var res = 0
        var i = 1
        while (i < word.length) {
            if (abs(word[i] - word[i - 1]) <= 1) {
                res++
                i += 2
            } else {
                i++
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func removeAlmostEqualCharacters(_ word: String) -> Int {
        let w = Array(word.utf8)
        var res = 0
        var i = 1
        while i < w.count {
            if abs(Int(w[i]) - Int(w[i - 1])) <= 1 {
                res += 1
                i += 2
            } else {
                i += 1
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn remove_almost_equal_characters(word: String) -> i32 {
        let w = word.as_bytes();
        let mut res = 0;
        let mut i = 1;
        while i < w.len() {
            if (w[i] as i32 - w[i - 1] as i32).abs() <= 1 {
                res += 1;
                i += 2;
            } else {
                i += 1;
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} word
     * @return {number}
     */
    removeAlmostEqualCharacters(word: string): number {
        let res = 0;
        let i = 1;
        while (i < word.length) {
            if (Math.abs(word.charCodeAt(i) - word.charCodeAt(i - 1)) <= 1) {
                res++;
                i += 2;
            } else {
                i++;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the string `word`.

---

## Common Pitfalls

### Forgetting That Equal Letters Are Almost-Equal

Two identical letters count as almost-equal, not only letters that are next to each other in the alphabet. The check is a difference of at most `1`, so `'l'` and `'l'` in `"hello"` need a replacement.

### Not Skipping After a Replacement

After replacing `word[i]`, the pair `(i, i + 1)` is already safe, because the new letter can be chosen to avoid `word[i + 1]`. Moving only to `i + 1` double counts and overstates the answer for runs like `"abcd"`.

### Wrapping Around the Alphabet

`'a'` and `'z'` are not almost-equal. Only letters whose character codes differ by at most `1` clash, so there is no wrap-around to handle.
