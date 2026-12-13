## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Directed Graphs & Cycles** - Modeling character mappings as a functional graph (each node has out-degree at most 1)
- **Hash Maps & Hash Sets** - Checking mapping consistency and counting distinct characters
- **Bit Manipulation** - Using a 26-bit integer mask to track lowercase English letters

---

## 1. Hash Map & Hash Set (Functional Graph)

### Intuition

Every operation replaces all occurrences of a character in `str1` at once, so two positions with the same character in `str1` must end up with the same character in `str2`. This means the transformation defines a directed graph on the 26 lowercase letters where each letter in `str1` has at most one outgoing edge `str1[i] -> str2[i]`. If any letter in `str1` must map to two different letters in `str2`, the conversion is impossible.

If `str1 == str2`, zero operations are needed and the answer is immediately `true`. Otherwise, consider how to execute a consistent mapping without unintended collisions:

- Any chain or tree of mappings (such as `a -> b -> c`) can be applied in reverse order (`b -> c`, then `a -> b`) without needing an extra letter.
- A cycle of length at least 2 (such as `a -> b -> a`) requires at least one temporary unused letter to break the cycle.
- If `str2` uses fewer than 26 distinct letters, we always have a spare letter available (or two letters in `str1` map to the same letter in `str2`, so merging them first frees up a letter).
- Conversely, if `str2` contains all 26 distinct letters and `str1 != str2`, the mapping must be a permutation of all 26 letters containing at least one cycle. Any first operation merges two distinct letters permanently, making it impossible to preserve all 26 letters.

Thus, when `str1 != str2`, conversion is possible if and only if the character mapping is consistent and `str2` has fewer than 26 distinct characters.

### Algorithm

1. If `str1 == str2`, return `true`.
2. Initialize an empty hash map `mapping` and an empty hash set `uniqueTargets`.
3. Iterate through each index `i` from `0` to `n - 1`:
   - Let `c1 = str1[i]` and `c2 = str2[i]`.
   - If `c1` is already in `mapping` and `mapping[c1] != c2`, return `false`.
   - Record `mapping[c1] = c2` and add `c2` to `uniqueTargets`.
4. Return `uniqueTargets.size < 26`.

::tabs-start

```python
class Solution:
    def canConvert(self, str1: str, str2: str) -> bool:
        if str1 == str2:
            return True

        mapping = {}
        unique_targets = set()
        for c1, c2 in zip(str1, str2):
            if c1 in mapping and mapping[c1] != c2:
                return False
            mapping[c1] = c2
            unique_targets.add(c2)

        return len(unique_targets) < 26
```

```java
class Solution {
    public boolean canConvert(String str1, String str2) {
        if (str1.equals(str2)) {
            return true;
        }

        Map<Character, Character> mapping = new HashMap<>();
        Set<Character> uniqueTargets = new HashSet<>();
        for (int i = 0; i < str1.length(); i++) {
            char c1 = str1.charAt(i);
            char c2 = str2.charAt(i);
            if (mapping.containsKey(c1) && mapping.get(c1) != c2) {
                return false;
            }
            mapping.put(c1, c2);
            uniqueTargets.add(c2);
        }

        return uniqueTargets.size() < 26;
    }
}
```

```cpp
class Solution {
public:
    bool canConvert(string str1, string str2) {
        if (str1 == str2) {
            return true;
        }

        unordered_map<char, char> mapping;
        unordered_set<char> uniqueTargets;
        for (int i = 0; i < (int)str1.size(); i++) {
            char c1 = str1[i];
            char c2 = str2[i];
            if (mapping.count(c1) && mapping[c1] != c2) {
                return false;
            }
            mapping[c1] = c2;
            uniqueTargets.insert(c2);
        }

        return uniqueTargets.size() < 26;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} str1
     * @param {string} str2
     * @return {boolean}
     */
    canConvert(str1, str2) {
        if (str1 === str2) {
            return true;
        }

        const mapping = new Map();
        const uniqueTargets = new Set();
        for (let i = 0; i < str1.length; i++) {
            const c1 = str1[i];
            const c2 = str2[i];
            if (mapping.has(c1) && mapping.get(c1) !== c2) {
                return false;
            }
            mapping.set(c1, c2);
            uniqueTargets.add(c2);
        }

        return uniqueTargets.size < 26;
    }
}
```

```csharp
public class Solution {
    public bool CanConvert(string str1, string str2) {
        if (str1 == str2) {
            return true;
        }

        var mapping = new Dictionary<char, char>();
        var uniqueTargets = new HashSet<char>();
        for (int i = 0; i < str1.Length; i++) {
            char c1 = str1[i];
            char c2 = str2[i];
            if (mapping.TryGetValue(c1, out char mapped) && mapped != c2) {
                return false;
            }
            mapping[c1] = c2;
            uniqueTargets.Add(c2);
        }

        return uniqueTargets.Count < 26;
    }
}
```

```go
func canConvert(str1 string, str2 string) bool {
    if str1 == str2 {
        return true
    }

    mapping := make(map[byte]byte)
    uniqueTargets := make(map[byte]bool)
    for i := 0; i < len(str1); i++ {
        c1, c2 := str1[i], str2[i]
        if prev, exists := mapping[c1]; exists && prev != c2 {
            return false
        }
        mapping[c1] = c2
        uniqueTargets[c2] = true
    }

    return len(uniqueTargets) < 26
}
```

```kotlin
class Solution {
    fun canConvert(str1: String, str2: String): Boolean {
        if (str1 == str2) {
            return true
        }

        val mapping = HashMap<Char, Char>()
        val uniqueTargets = HashSet<Char>()
        for (i in str1.indices) {
            val c1 = str1[i]
            val c2 = str2[i]
            val prev = mapping[c1]
            if (prev != null && prev != c2) {
                return false
            }
            mapping[c1] = c2
            uniqueTargets.add(c2)
        }

        return uniqueTargets.size < 26
    }
}
```

```swift
class Solution {
    func canConvert(_ str1: String, _ str2: String) -> Bool {
        if str1 == str2 {
            return true
        }

        var mapping = [Character: Character]()
        var uniqueTargets = Set<Character>()
        for (c1, c2) in zip(str1, str2) {
            if let prev = mapping[c1], prev != c2 {
                return false
            }
            mapping[c1] = c2
            uniqueTargets.insert(c2)
        }

        return uniqueTargets.count < 26
    }
}
```

```rust
impl Solution {
    pub fn can_convert(str1: String, str2: String) -> bool {
        if str1 == str2 {
            return true;
        }

        let mut mapping = HashMap::new();
        let mut unique_targets = HashSet::new();
        for (c1, c2) in str1.bytes().zip(str2.bytes()) {
            if let Some(&prev) = mapping.get(&c1) {
                if prev != c2 {
                    return false;
                }
            }
            mapping.insert(c1, c2);
            unique_targets.insert(c2);
        }

        unique_targets.len() < 26
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} str1
     * @param {string} str2
     * @return {boolean}
     */
    canConvert(str1: string, str2: string): boolean {
        if (str1 === str2) {
            return true;
        }

        const mapping = new Map<string, string>();
        const uniqueTargets = new Set<string>();
        for (let i = 0; i < str1.length; i++) {
            const c1 = str1[i];
            const c2 = str2[i];
            if (mapping.has(c1) && mapping.get(c1) !== c2) {
                return false;
            }
            mapping.set(c1, c2);
            uniqueTargets.add(c2);
        }

        return uniqueTargets.size < 26;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `str1` and `str2`. Both the hash map and hash set store at most 26 entries for lowercase English letters.

---

## 2. Fixed-Size Array & Bitmask

### Intuition

Since both strings contain only the 26 lowercase English letters `'a'` through `'z'`, we can eliminate hash map and hash set allocations entirely. A fixed array of length `26` stores each character's target mapping directly, and a single 32-bit integer bitmask tracks which letters appear in `str2`.

If every bit from `0` to `25` is set in the bitmask, then `targetMask == (1 << 26) - 1`, meaning all 26 letters are present in `str2` and no temporary character is available to break cycles.

### Algorithm

1. If `str1 == str2`, return `true`.
2. Initialize an array `mapping` of length `26` filled with `-1` and an integer `targetMask = 0`.
3. For each index `i` from `0` to `n - 1`:
   - Convert `str1[i]` and `str2[i]` to indices `a` and `b` in `[0, 25]`.
   - If `mapping[a] != -1` and `mapping[a] != b`, return `false`.
   - Set `mapping[a] = b` and `targetMask |= 1 << b`.
4. Return `targetMask != (1 << 26) - 1`.

::tabs-start

```python
class Solution:
    def canConvert(self, str1: str, str2: str) -> bool:
        if str1 == str2:
            return True

        mapping = [-1] * 26
        target_mask = 0
        for c1, c2 in zip(str1, str2):
            a = ord(c1) - 97
            b = ord(c2) - 97
            if mapping[a] != -1 and mapping[a] != b:
                return False
            mapping[a] = b
            target_mask |= 1 << b

        return target_mask != (1 << 26) - 1
```

```java
class Solution {
    public boolean canConvert(String str1, String str2) {
        if (str1.equals(str2)) {
            return true;
        }

        int[] mapping = new int[26];
        Arrays.fill(mapping, -1);
        int targetMask = 0;

        for (int i = 0; i < str1.length(); i++) {
            int a = str1.charAt(i) - 'a';
            int b = str2.charAt(i) - 'a';
            if (mapping[a] != -1 && mapping[a] != b) {
                return false;
            }
            mapping[a] = b;
            targetMask |= 1 << b;
        }

        return targetMask != (1 << 26) - 1;
    }
}
```

```cpp
class Solution {
public:
    bool canConvert(string str1, string str2) {
        if (str1 == str2) {
            return true;
        }

        int mapping[26];
        fill(begin(mapping), end(mapping), -1);
        int targetMask = 0;

        for (int i = 0; i < (int)str1.size(); i++) {
            int a = str1[i] - 'a';
            int b = str2[i] - 'a';
            if (mapping[a] != -1 && mapping[a] != b) {
                return false;
            }
            mapping[a] = b;
            targetMask |= 1 << b;
        }

        return targetMask != (1 << 26) - 1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} str1
     * @param {string} str2
     * @return {boolean}
     */
    canConvert(str1, str2) {
        if (str1 === str2) {
            return true;
        }

        const mapping = new Int8Array(26).fill(-1);
        let targetMask = 0;

        for (let i = 0; i < str1.length; i++) {
            const a = str1.charCodeAt(i) - 97;
            const b = str2.charCodeAt(i) - 97;
            if (mapping[a] !== -1 && mapping[a] !== b) {
                return false;
            }
            mapping[a] = b;
            targetMask |= 1 << b;
        }

        return targetMask !== (1 << 26) - 1;
    }
}
```

```csharp
public class Solution {
    public bool CanConvert(string str1, string str2) {
        if (str1 == str2) {
            return true;
        }

        int[] mapping = new int[26];
        Array.Fill(mapping, -1);
        int targetMask = 0;

        for (int i = 0; i < str1.Length; i++) {
            int a = str1[i] - 'a';
            int b = str2[i] - 'a';
            if (mapping[a] != -1 && mapping[a] != b) {
                return false;
            }
            mapping[a] = b;
            targetMask |= 1 << b;
        }

        return targetMask != (1 << 26) - 1;
    }
}
```

```go
func canConvert(str1 string, str2 string) bool {
    if str1 == str2 {
        return true
    }

    var mapping [26]int8
    for i := range mapping {
        mapping[i] = -1
    }
    targetMask := 0

    for i := 0; i < len(str1); i++ {
        a := int(str1[i] - 'a')
        b := int8(str2[i] - 'a')
        if mapping[a] != -1 && mapping[a] != b {
            return false
        }
        mapping[a] = b
        targetMask |= 1 << b
    }

    return targetMask != (1<<26)-1
}
```

```kotlin
class Solution {
    fun canConvert(str1: String, str2: String): Boolean {
        if (str1 == str2) {
            return true
        }

        val mapping = IntArray(26) { -1 }
        var targetMask = 0

        for (i in str1.indices) {
            val a = str1[i] - 'a'
            val b = str2[i] - 'a'
            if (mapping[a] != -1 && mapping[a] != b) {
                return false
            }
            mapping[a] = b
            targetMask = targetMask or (1 shl b)
        }

        return targetMask != (1 shl 26) - 1
    }
}
```

```swift
class Solution {
    func canConvert(_ str1: String, _ str2: String) -> Bool {
        if str1 == str2 {
            return true
        }

        var mapping = [Int](repeating: -1, count: 26)
        var targetMask = 0

        for (x, y) in zip(str1.utf8, str2.utf8) {
            let a = Int(x - 97)
            let b = Int(y - 97)
            if mapping[a] != -1 && mapping[a] != b {
                return false
            }
            mapping[a] = b
            targetMask |= 1 << b
        }

        return targetMask != (1 << 26) - 1
    }
}
```

```rust
impl Solution {
    pub fn can_convert(str1: String, str2: String) -> bool {
        if str1 == str2 {
            return true;
        }

        let mut mapping = [-1i8; 26];
        let mut target_mask: u32 = 0;

        for (x, y) in str1.bytes().zip(str2.bytes()) {
            let a = (x - b'a') as usize;
            let b = (y - b'a') as i8;
            if mapping[a] != -1 && mapping[a] != b {
                return false;
            }
            mapping[a] = b;
            target_mask |= 1u32 << b;
        }

        target_mask != (1u32 << 26) - 1
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} str1
     * @param {string} str2
     * @return {boolean}
     */
    canConvert(str1: string, str2: string): boolean {
        if (str1 === str2) {
            return true;
        }

        const mapping = new Int8Array(26).fill(-1);
        let targetMask = 0;

        for (let i = 0; i < str1.length; i++) {
            const a = str1.charCodeAt(i) - 97;
            const b = str2.charCodeAt(i) - 97;
            if (mapping[a] !== -1 && mapping[a] !== b) {
                return false;
            }
            mapping[a] = b;
            targetMask |= 1 << b;
        }

        return targetMask !== (1 << 26) - 1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `str1` and `str2`.

---

## Common Pitfalls

### Forgetting the Equal Strings Edge Case

If `str1` and `str2` are already identical and contain all 26 letters (for example, `"abcdefghijklmnopqrstuvwxyz"`), the transformation requires zero operations and must return `true`. Checking `uniqueTargets < 26` without first returning `true` when `str1 == str2` wrongly rejects this case.

### Counting Unique Characters in `str1` Instead of `str2`

Checking `len(set(str1)) < 26` fails when `str1` contains all 26 letters but two of them map to the same target letter in `str2`. In that case `str2` has at most 25 distinct letters, so merging those two characters in `str1` first frees up a temporary character to break any remaining cycles.

### Rejecting Cycles When a Spare Letter Exists

A cycle such as `"ab"` to `"ba"` is completely valid whenever fewer than 26 distinct letters appear in `str2`, because an unused letter (like `'c'`) can serve as a temporary placeholder (`a -> c`, `b -> a`, `c -> b`). You do not need to forbid cycles unless all 26 letters are occupied in `str2`.
