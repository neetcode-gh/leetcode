## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Observation** - Proving why optimal matching substrings must have length `1`
- **Hash Maps** - Recording first and last occurrence indices of characters in $O(n + m)$ time
- **Fixed-Size Character Arrays** - Mapping lowercase English letters `'a'`–`'z'` to indices `0`–`25`

---

## 1. Hash Map

### Intuition

Suppose `(i, j, a, b)` represents a valid pair of equal substrings with length at least `2` (so `j > i`). Then their first characters also match, giving the length-1 quadruple `(i, i, a, a)` with difference `i - a < j - a`. Because shortening any multi-character match strictly decreases `j - a`, every quadruple achieving the minimum difference must have length `1`, meaning `i == j` and `a == b`.

For any single character `c` appearing in both strings, `i - a` is minimized uniquely when `i` is the **first** occurrence of `c` in `firstString` and `a` is the **last** occurrence of `c` in `secondString`. Therefore, each shared character contributes at most one optimal quadruple, and we simply count how many shared characters tie for the smallest `firstPos[c] - lastPos[c]`.

### Algorithm

1. Build a hash map `firstPos` storing the earliest index of each character in `firstString`.
2. Build a hash map `lastPos` storing the latest index of each character in `secondString`.
3. Initialize `minDiff = INF` and `count = 0`.
4. For each character `c` and index `i` in `firstPos`:
   - If `c` is also in `lastPos`, compute `diff = i - lastPos[c]`.
   - If `diff < minDiff`, set `minDiff = diff` and reset `count = 1`.
   - Else if `diff == minDiff`, increment `count`.
5. Return `count`.

::tabs-start

```python
class Solution:
    def countQuadruples(self, firstString: str, secondString: str) -> int:
        first_pos = {}
        for i, c in enumerate(firstString):
            if c not in first_pos:
                first_pos[c] = i

        last_pos = {}
        for a, c in enumerate(secondString):
            last_pos[c] = a

        min_diff = float("inf")
        count = 0

        for c, i in first_pos.items():
            if c not in last_pos:
                continue
            diff = i - last_pos[c]
            if diff < min_diff:
                min_diff = diff
                count = 1
            elif diff == min_diff:
                count += 1

        return count
```

```java
public class Solution {
    public int countQuadruples(String firstString, String secondString) {
        Map<Character, Integer> firstPos = new HashMap<>();
        for (int i = 0; i < firstString.length(); i++) {
            firstPos.putIfAbsent(firstString.charAt(i), i);
        }

        Map<Character, Integer> lastPos = new HashMap<>();
        for (int a = 0; a < secondString.length(); a++) {
            lastPos.put(secondString.charAt(a), a);
        }

        int minDiff = Integer.MAX_VALUE;
        int count = 0;

        for (Map.Entry<Character, Integer> entry : firstPos.entrySet()) {
            char c = entry.getKey();
            if (!lastPos.containsKey(c)) {
                continue;
            }
            int diff = entry.getValue() - lastPos.get(c);
            if (diff < minDiff) {
                minDiff = diff;
                count = 1;
            } else if (diff == minDiff) {
                count++;
            }
        }

        return count;
    }
}
```

```cpp
class Solution {
public:
    int countQuadruples(string firstString, string secondString) {
        unordered_map<char, int> firstPos;
        for (int i = 0; i < (int)firstString.size(); i++) {
            if (!firstPos.count(firstString[i])) {
                firstPos[firstString[i]] = i;
            }
        }

        unordered_map<char, int> lastPos;
        for (int a = 0; a < (int)secondString.size(); a++) {
            lastPos[secondString[a]] = a;
        }

        int minDiff = INT_MAX;
        int count = 0;

        for (auto& [c, i] : firstPos) {
            if (!lastPos.count(c)) {
                continue;
            }
            int diff = i - lastPos[c];
            if (diff < minDiff) {
                minDiff = diff;
                count = 1;
            } else if (diff == minDiff) {
                count++;
            }
        }

        return count;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} firstString
     * @param {string} secondString
     * @return {number}
     */
    countQuadruples(firstString, secondString) {
        const firstPos = new Map();
        for (let i = 0; i < firstString.length; i++) {
            if (!firstPos.has(firstString[i])) {
                firstPos.set(firstString[i], i);
            }
        }

        const lastPos = new Map();
        for (let a = 0; a < secondString.length; a++) {
            lastPos.set(secondString[a], a);
        }

        let minDiff = Infinity;
        let count = 0;

        for (const [c, i] of firstPos) {
            if (!lastPos.has(c)) {
                continue;
            }
            const diff = i - lastPos.get(c);
            if (diff < minDiff) {
                minDiff = diff;
                count = 1;
            } else if (diff === minDiff) {
                count++;
            }
        }

        return count;
    }
}
```

```csharp
public class Solution {
    public int CountQuadruples(string firstString, string secondString) {
        var firstPos = new Dictionary<char, int>();
        for (int i = 0; i < firstString.Length; i++) {
            if (!firstPos.ContainsKey(firstString[i])) {
                firstPos[firstString[i]] = i;
            }
        }

        var lastPos = new Dictionary<char, int>();
        for (int a = 0; a < secondString.Length; a++) {
            lastPos[secondString[a]] = a;
        }

        int minDiff = int.MaxValue;
        int count = 0;

        foreach (var kv in firstPos) {
            if (!lastPos.TryGetValue(kv.Key, out int a)) {
                continue;
            }
            int diff = kv.Value - a;
            if (diff < minDiff) {
                minDiff = diff;
                count = 1;
            } else if (diff == minDiff) {
                count++;
            }
        }

        return count;
    }
}
```

```go
func countQuadruples(firstString string, secondString string) int {
    firstPos := make(map[byte]int)
    for i := 0; i < len(firstString); i++ {
        if _, ok := firstPos[firstString[i]]; !ok {
            firstPos[firstString[i]] = i
        }
    }

    lastPos := make(map[byte]int)
    for a := 0; a < len(secondString); a++ {
        lastPos[secondString[a]] = a
    }

    minDiff := math.MaxInt32
    count := 0

    for c, i := range firstPos {
        if a, ok := lastPos[c]; ok {
            diff := i - a
            if diff < minDiff {
                minDiff = diff
                count = 1
            } else if diff == minDiff {
                count++
            }
        }
    }

    return count
}
```

```kotlin
class Solution {
    fun countQuadruples(firstString: String, secondString: String): Int {
        val firstPos = HashMap<Char, Int>()
        for (i in firstString.indices) {
            firstPos.putIfAbsent(firstString[i], i)
        }

        val lastPos = HashMap<Char, Int>()
        for (a in secondString.indices) {
            lastPos[secondString[a]] = a
        }

        var minDiff = Int.MAX_VALUE
        var count = 0

        for ((c, i) in firstPos) {
            val a = lastPos[c] ?: continue
            val diff = i - a
            if (diff < minDiff) {
                minDiff = diff
                count = 1
            } else if (diff == minDiff) {
                count++
            }
        }

        return count
    }
}
```

```swift
class Solution {
    func countQuadruples(_ firstString: String, _ secondString: String) -> Int {
        var firstPos = [UInt8: Int]()
        for (i, b) in firstString.utf8.enumerated() {
            if firstPos[b] == nil {
                firstPos[b] = i
            }
        }

        var lastPos = [UInt8: Int]()
        for (a, b) in secondString.utf8.enumerated() {
            lastPos[b] = a
        }

        var minDiff = Int.max
        var count = 0

        for (c, i) in firstPos {
            guard let a = lastPos[c] else { continue }
            let diff = i - a
            if diff < minDiff {
                minDiff = diff
                count = 1
            } else if diff == minDiff {
                count += 1
            }
        }

        return count
    }
}
```

```rust
impl Solution {
    pub fn count_quadruples(first_string: String, second_string: String) -> i32 {
        let mut first_pos = HashMap::new();
        for (i, b) in first_string.bytes().enumerate() {
            first_pos.entry(b).or_insert(i as i32);
        }

        let mut last_pos = HashMap::new();
        for (a, b) in second_string.bytes().enumerate() {
            last_pos.insert(b, a as i32);
        }

        let mut min_diff = i32::MAX;
        let mut count = 0;

        for (c, i) in first_pos {
            if let Some(&a) = last_pos.get(&c) {
                let diff = i - a;
                if diff < min_diff {
                    min_diff = diff;
                    count = 1;
                } else if diff == min_diff {
                    count += 1;
                }
            }
        }

        count
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} firstString
     * @param {string} secondString
     * @return {number}
     */
    countQuadruples(firstString: string, secondString: string): number {
        const firstPos = new Map<string, number>();
        for (let i = 0; i < firstString.length; i++) {
            if (!firstPos.has(firstString[i])) {
                firstPos.set(firstString[i], i);
            }
        }

        const lastPos = new Map<string, number>();
        for (let a = 0; a < secondString.length; a++) {
            lastPos.set(secondString[a], a);
        }

        let minDiff = Infinity;
        let count = 0;

        for (const [c, i] of firstPos) {
            const a = lastPos.get(c);
            if (a === undefined) {
                continue;
            }
            const diff = i - a;
            if (diff < minDiff) {
                minDiff = diff;
                count = 1;
            } else if (diff === minDiff) {
                count++;
            }
        }

        return count;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(1)$ (at most 26 entries in each map)

> Where $n$ is the length of `firstString` and $m$ is the length of `secondString`.

---

## 2. Fixed-Size Array (Reverse Scan)

### Intuition

Since both strings contain only lowercase English letters `'a'`–`'z'`, we can replace the hash maps with a single fixed-size array `firstPos` of length `26`.

Even better, we do not need a second array for `lastPos` at all: if we scan `secondString` from right to left, the first time we encounter a letter `c` is guaranteed to be its **last** occurrence in `secondString`. If `firstPos[c]` is set, we immediately evaluate `firstPos[c] - a`, update our minimum difference and count, and clear `firstPos[c] = -1` so earlier occurrences of `c` in `secondString` are skipped.

### Algorithm

1. Initialize an array `firstPos` of size `26` filled with `-1`.
2. Scan `firstString` from left to right; for each character `c`, if `firstPos[c] == -1`, record `firstPos[c] = i`.
3. Initialize `minDiff = INF` and `count = 0`.
4. Scan `secondString` from right to left (`a` from `m - 1` down to `0`):
   - Let `c` be the alphabet index of `secondString[a]`.
   - If `firstPos[c] != -1`:
     - Compute `diff = firstPos[c] - a`.
     - If `diff < minDiff`, set `minDiff = diff` and `count = 1`.
     - Else if `diff == minDiff`, increment `count`.
     - Set `firstPos[c] = -1` so this letter is not counted again.
5. Return `count`.

::tabs-start

```python
class Solution:
    def countQuadruples(self, firstString: str, secondString: str) -> int:
        first_pos = [-1] * 26
        for i, ch in enumerate(firstString):
            c = ord(ch) - ord("a")
            if first_pos[c] == -1:
                first_pos[c] = i

        min_diff = float("inf")
        count = 0

        for a in range(len(secondString) - 1, -1, -1):
            c = ord(secondString[a]) - ord("a")
            if first_pos[c] != -1:
                diff = first_pos[c] - a
                if diff < min_diff:
                    min_diff = diff
                    count = 1
                elif diff == min_diff:
                    count += 1
                first_pos[c] = -1

        return count
```

```java
public class Solution {
    public int countQuadruples(String firstString, String secondString) {
        int[] firstPos = new int[26];
        Arrays.fill(firstPos, -1);

        for (int i = 0; i < firstString.length(); i++) {
            int c = firstString.charAt(i) - 'a';
            if (firstPos[c] == -1) {
                firstPos[c] = i;
            }
        }

        int minDiff = Integer.MAX_VALUE;
        int count = 0;

        for (int a = secondString.length() - 1; a >= 0; a--) {
            int c = secondString.charAt(a) - 'a';
            if (firstPos[c] != -1) {
                int diff = firstPos[c] - a;
                if (diff < minDiff) {
                    minDiff = diff;
                    count = 1;
                } else if (diff == minDiff) {
                    count++;
                }
                firstPos[c] = -1;
            }
        }

        return count;
    }
}
```

```cpp
class Solution {
public:
    int countQuadruples(string firstString, string secondString) {
        int firstPos[26];
        fill(firstPos, firstPos + 26, -1);

        for (int i = 0; i < (int)firstString.size(); i++) {
            int c = firstString[i] - 'a';
            if (firstPos[c] == -1) {
                firstPos[c] = i;
            }
        }

        int minDiff = INT_MAX;
        int count = 0;

        for (int a = (int)secondString.size() - 1; a >= 0; a--) {
            int c = secondString[a] - 'a';
            if (firstPos[c] != -1) {
                int diff = firstPos[c] - a;
                if (diff < minDiff) {
                    minDiff = diff;
                    count = 1;
                } else if (diff == minDiff) {
                    count++;
                }
                firstPos[c] = -1;
            }
        }

        return count;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} firstString
     * @param {string} secondString
     * @return {number}
     */
    countQuadruples(firstString, secondString) {
        const firstPos = new Array(26).fill(-1);
        for (let i = 0; i < firstString.length; i++) {
            const c = firstString.charCodeAt(i) - 97;
            if (firstPos[c] === -1) {
                firstPos[c] = i;
            }
        }

        let minDiff = Infinity;
        let count = 0;

        for (let a = secondString.length - 1; a >= 0; a--) {
            const c = secondString.charCodeAt(a) - 97;
            if (firstPos[c] !== -1) {
                const diff = firstPos[c] - a;
                if (diff < minDiff) {
                    minDiff = diff;
                    count = 1;
                } else if (diff === minDiff) {
                    count++;
                }
                firstPos[c] = -1;
            }
        }

        return count;
    }
}
```

```csharp
public class Solution {
    public int CountQuadruples(string firstString, string secondString) {
        int[] firstPos = new int[26];
        Array.Fill(firstPos, -1);

        for (int i = 0; i < firstString.Length; i++) {
            int c = firstString[i] - 'a';
            if (firstPos[c] == -1) {
                firstPos[c] = i;
            }
        }

        int minDiff = int.MaxValue;
        int count = 0;

        for (int a = secondString.Length - 1; a >= 0; a--) {
            int c = secondString[a] - 'a';
            if (firstPos[c] != -1) {
                int diff = firstPos[c] - a;
                if (diff < minDiff) {
                    minDiff = diff;
                    count = 1;
                } else if (diff == minDiff) {
                    count++;
                }
                firstPos[c] = -1;
            }
        }

        return count;
    }
}
```

```go
func countQuadruples(firstString string, secondString string) int {
    var firstPos [26]int
    for i := range firstPos {
        firstPos[i] = -1
    }

    for i := 0; i < len(firstString); i++ {
        c := firstString[i] - 'a'
        if firstPos[c] == -1 {
            firstPos[c] = i
        }
    }

    minDiff := math.MaxInt32
    count := 0

    for a := len(secondString) - 1; a >= 0; a-- {
        c := secondString[a] - 'a'
        if firstPos[c] != -1 {
            diff := firstPos[c] - a
            if diff < minDiff {
                minDiff = diff
                count = 1
            } else if diff == minDiff {
                count++
            }
            firstPos[c] = -1
        }
    }

    return count
}
```

```kotlin
class Solution {
    fun countQuadruples(firstString: String, secondString: String): Int {
        val firstPos = IntArray(26) { -1 }
        for (i in firstString.indices) {
            val c = firstString[i] - 'a'
            if (firstPos[c] == -1) {
                firstPos[c] = i
            }
        }

        var minDiff = Int.MAX_VALUE
        var count = 0

        for (a in secondString.length - 1 downTo 0) {
            val c = secondString[a] - 'a'
            if (firstPos[c] != -1) {
                val diff = firstPos[c] - a
                if (diff < minDiff) {
                    minDiff = diff
                    count = 1
                } else if (diff == minDiff) {
                    count++
                }
                firstPos[c] = -1
            }
        }

        return count
    }
}
```

```swift
class Solution {
    func countQuadruples(_ firstString: String, _ secondString: String) -> Int {
        var firstPos = Array(repeating: -1, count: 26)
        for (i, b) in firstString.utf8.enumerated() {
            let c = Int(b) - 97
            if firstPos[c] == -1 {
                firstPos[c] = i
            }
        }

        var minDiff = Int.max
        var count = 0
        let secondBytes = Array(secondString.utf8)

        for a in stride(from: secondBytes.count - 1, through: 0, by: -1) {
            let c = Int(secondBytes[a]) - 97
            if firstPos[c] != -1 {
                let diff = firstPos[c] - a
                if diff < minDiff {
                    minDiff = diff
                    count = 1
                } else if diff == minDiff {
                    count += 1
                }
                firstPos[c] = -1
            }
        }

        return count
    }
}
```

```rust
impl Solution {
    pub fn count_quadruples(first_string: String, second_string: String) -> i32 {
        let mut first_pos = [-1i32; 26];
        for (i, b) in first_string.bytes().enumerate() {
            let c = (b - b'a') as usize;
            if first_pos[c] == -1 {
                first_pos[c] = i as i32;
            }
        }

        let mut min_diff = i32::MAX;
        let mut count = 0;

        for (a, b) in second_string.bytes().enumerate().rev() {
            let c = (b - b'a') as usize;
            if first_pos[c] != -1 {
                let diff = first_pos[c] - a as i32;
                if diff < min_diff {
                    min_diff = diff;
                    count = 1;
                } else if diff == min_diff {
                    count += 1;
                }
                first_pos[c] = -1;
            }
        }

        count
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} firstString
     * @param {string} secondString
     * @return {number}
     */
    countQuadruples(firstString: string, secondString: string): number {
        const firstPos = new Array(26).fill(-1);
        for (let i = 0; i < firstString.length; i++) {
            const c = firstString.charCodeAt(i) - 97;
            if (firstPos[c] === -1) {
                firstPos[c] = i;
            }
        }

        let minDiff = Infinity;
        let count = 0;

        for (let a = secondString.length - 1; a >= 0; a--) {
            const c = secondString.charCodeAt(a) - 97;
            if (firstPos[c] !== -1) {
                const diff = firstPos[c] - a;
                if (diff < minDiff) {
                    minDiff = diff;
                    count = 1;
                } else if (diff === minDiff) {
                    count++;
                }
                firstPos[c] = -1;
            }
        }

        return count;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(1)$

> Where $n$ is the length of `firstString` and $m$ is the length of `secondString`.

---

## Common Pitfalls

### Treating `j - a` as an Absolute Difference

The difference `j - a` is signed, so negative values are smaller than zero (for example, `-2 < 0`). Taking `abs(j - a)` or initializing `minDiff = 0` produces wrong answers whenever the optimal character appears earlier in `firstString` than in `secondString`.

### Searching Over Longer Substrings

Attempting to enumerate or hash substrings of length `2` or more wastes time and causes TLE on strings of length $2 \times 10^5$. Any equal substring pair of length $\ge 2$ has a strictly larger `j - a` than its first matching character alone, so only single-character matches can ever be optimal.

### Overwriting the First Occurrence in `firstString`

To minimize `i - a`, we need the **smallest** index `i` in `firstString` and the **largest** index `a` in `secondString`. Updating `firstPos[c]` unconditionally instead of only when it is unset picks the last occurrence in `firstString` instead of the first.
