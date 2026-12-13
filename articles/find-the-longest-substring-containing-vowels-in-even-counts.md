## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Prefix Sums / Prefix XOR** - Relating a subarray property to the difference (or XOR) of two prefix states
- **Bitmasking** - Packing five binary parity flags (`even`/`odd`) into a single 5-bit integer (`0` to `31`)
- **Hash Maps & Direct-Address Arrays** - Storing the earliest occurrence of each prefix state to maximize substring length

---

## 1. Prefix Bitmask + Hash Map

### Intuition

We do not need the exact counts of each vowel—only whether each of the five vowels (`a`, `e`, `i`, `o`, `u`) has appeared an even (`0`) or odd (`1`) number of times. We can encode the parity of all five vowels in the prefix `s[0..i]` as a 5-bit integer `mask`, flipping the corresponding bit with XOR whenever a vowel is encountered.

A substring `s[l + 1..r]` has even counts for every vowel if and only if the prefixes ending at `l` and `r` have the exact same parity bitmask (`mask[r] == mask[l]`). To maximize `r - l`, we record only the earliest index where each `mask` appears in a hash map, seeded with `{0: -1}` to represent the empty prefix before index `0`.

### Algorithm

1. Initialize a hash map `firstSeen` containing `0 -> -1`, along with `mask = 0` and `res = 0`.
2. Iterate through each character `c` at index `i` in `s`:
   - If `c` is one of `a`, `e`, `i`, `o`, `u`, toggle its dedicated bit (`1 << 0` through `1 << 4`) in `mask`.
   - If `mask` is already in `firstSeen`, update `res = max(res, i - firstSeen[mask])`.
   - Otherwise, store `firstSeen[mask] = i`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def findTheLongestSubstring(self, s: str) -> int:
        vowelBit = {'a': 1, 'e': 2, 'i': 4, 'o': 8, 'u': 16}
        firstSeen = {0: -1}
        mask = 0
        res = 0

        for i, c in enumerate(s):
            if c in vowelBit:
                mask ^= vowelBit[c]
            if mask in firstSeen:
                res = max(res, i - firstSeen[mask])
            else:
                firstSeen[mask] = i

        return res
```

```java
public class Solution {
    public int findTheLongestSubstring(String s) {
        Map<Integer, Integer> firstSeen = new HashMap<>();
        firstSeen.put(0, -1);
        int mask = 0;
        int res = 0;

        for (int i = 0; i < s.length(); i++) {
            int bit = "aeiou".indexOf(s.charAt(i));
            if (bit >= 0) {
                mask ^= (1 << bit);
            }
            if (firstSeen.containsKey(mask)) {
                res = Math.max(res, i - firstSeen.get(mask));
            } else {
                firstSeen.put(mask, i);
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int findTheLongestSubstring(string s) {
        unordered_map<int, int> firstSeen;
        firstSeen[0] = -1;
        int mask = 0;
        int res = 0;

        for (int i = 0; i < s.size(); i++) {
            switch (s[i]) {
                case 'a': mask ^= 1; break;
                case 'e': mask ^= 2; break;
                case 'i': mask ^= 4; break;
                case 'o': mask ^= 8; break;
                case 'u': mask ^= 16; break;
            }
            if (firstSeen.count(mask)) {
                res = max(res, i - firstSeen[mask]);
            } else {
                firstSeen[mask] = i;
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
     * @return {number}
     */
    findTheLongestSubstring(s) {
        const vowelBit = { a: 1, e: 2, i: 4, o: 8, u: 16 };
        const firstSeen = new Map();
        firstSeen.set(0, -1);
        let mask = 0;
        let res = 0;

        for (let i = 0; i < s.length; i++) {
            const bit = vowelBit[s[i]];
            if (bit !== undefined) {
                mask ^= bit;
            }
            if (firstSeen.has(mask)) {
                res = Math.max(res, i - firstSeen.get(mask));
            } else {
                firstSeen.set(mask, i);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int FindTheLongestSubstring(string s) {
        var firstSeen = new Dictionary<int, int>();
        firstSeen[0] = -1;
        int mask = 0;
        int res = 0;

        for (int i = 0; i < s.Length; i++) {
            switch (s[i]) {
                case 'a': mask ^= 1; break;
                case 'e': mask ^= 2; break;
                case 'i': mask ^= 4; break;
                case 'o': mask ^= 8; break;
                case 'u': mask ^= 16; break;
            }
            if (firstSeen.ContainsKey(mask)) {
                res = Math.Max(res, i - firstSeen[mask]);
            } else {
                firstSeen[mask] = i;
            }
        }
        return res;
    }
}
```

```go
func findTheLongestSubstring(s string) int {
    firstSeen := map[int]int{0: -1}
    mask, res := 0, 0

    for i := 0; i < len(s); i++ {
        switch s[i] {
        case 'a':
            mask ^= 1
        case 'e':
            mask ^= 2
        case 'i':
            mask ^= 4
        case 'o':
            mask ^= 8
        case 'u':
            mask ^= 16
        }
        if prev, ok := firstSeen[mask]; ok {
            if i-prev > res {
                res = i - prev
            }
        } else {
            firstSeen[mask] = i
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun findTheLongestSubstring(s: String): Int {
        val firstSeen = HashMap<Int, Int>()
        firstSeen[0] = -1
        var mask = 0
        var res = 0

        for (i in s.indices) {
            when (s[i]) {
                'a' -> mask = mask xor 1
                'e' -> mask = mask xor 2
                'i' -> mask = mask xor 4
                'o' -> mask = mask xor 8
                'u' -> mask = mask xor 16
            }
            if (firstSeen.containsKey(mask)) {
                res = maxOf(res, i - firstSeen[mask]!!)
            } else {
                firstSeen[mask] = i
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func findTheLongestSubstring(_ s: String) -> Int {
        var firstSeen: [Int: Int] = [0: -1]
        var mask = 0
        var res = 0

        for (i, c) in s.utf8.enumerated() {
            switch c {
            case UInt8(ascii: "a"): mask ^= 1
            case UInt8(ascii: "e"): mask ^= 2
            case UInt8(ascii: "i"): mask ^= 4
            case UInt8(ascii: "o"): mask ^= 8
            case UInt8(ascii: "u"): mask ^= 16
            default: break
            }
            if let prev = firstSeen[mask] {
                res = max(res, i - prev)
            } else {
                firstSeen[mask] = i
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn find_the_longest_substring(s: String) -> i32 {
        let mut first_seen: HashMap<usize, i32> = HashMap::new();
        first_seen.insert(0, -1);
        let mut mask = 0usize;
        let mut res = 0;

        for (i, b) in s.bytes().enumerate() {
            match b {
                b'a' => mask ^= 1,
                b'e' => mask ^= 2,
                b'i' => mask ^= 4,
                b'o' => mask ^= 8,
                b'u' => mask ^= 16,
                _ => {}
            }
            let idx = i as i32;
            if let Some(&prev) = first_seen.get(&mask) {
                res = res.max(idx - prev);
            } else {
                first_seen.insert(mask, idx);
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    findTheLongestSubstring(s: string): number {
        const vowelBit: Record<string, number> = {
            a: 1,
            e: 2,
            i: 4,
            o: 8,
            u: 16,
        };
        const firstSeen = new Map<number, number>();
        firstSeen.set(0, -1);
        let mask = 0;
        let res = 0;

        for (let i = 0; i < s.length; i++) {
            const bit = vowelBit[s[i]];
            if (bit !== undefined) {
                mask ^= bit;
            }
            const prev = firstSeen.get(mask);
            if (prev !== undefined) {
                res = Math.max(res, i - prev);
            } else {
                firstSeen.set(mask, i);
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

> Where $n$ is the length of `s`. At most $2^5 = 32$ distinct bitmasks can ever be stored in `firstSeen`.

---

## 2. Prefix Bitmask + Fixed-Size Array

### Intuition

Since there are only $2^5 = 32$ possible 5-bit masks (`0` through `31`), we can replace the hash map with a fixed-size integer array `firstSeen` of length `32`. Using `-2` as a sentinel for unseen masks (leaving `-1` free to represent the empty prefix at `firstSeen[0]`) eliminates hashing overhead and cuts constant factors dramatically on strings up to length $500{,}000$.

### Algorithm

1. Allocate an integer array `firstSeen` of size `32` initialized to `-2`, and set `firstSeen[0] = -1`.
2. Build a 26-element lookup array `charMask` initialized to `0`, setting the five vowel entries to `1`, `2`, `4`, `8`, and `16`.
3. Initialize `mask = 0` and `res = 0`.
4. For each index `i` and character `c` in `s`:
   - Update `mask ^= charMask[c - 'a']`.
   - If `firstSeen[mask] == -2`, set `firstSeen[mask] = i`.
   - Otherwise, update `res = max(res, i - firstSeen[mask])`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def findTheLongestSubstring(self, s: str) -> int:
        charMask = [0] * 26
        charMask[ord('a') - ord('a')] = 1
        charMask[ord('e') - ord('a')] = 2
        charMask[ord('i') - ord('a')] = 4
        charMask[ord('o') - ord('a')] = 8
        charMask[ord('u') - ord('a')] = 16

        firstSeen = [-2] * 32
        firstSeen[0] = -1
        mask = 0
        res = 0

        for i, c in enumerate(s):
            mask ^= charMask[ord(c) - ord('a')]
            if firstSeen[mask] == -2:
                firstSeen[mask] = i
            else:
                res = max(res, i - firstSeen[mask])

        return res
```

```java
public class Solution {
    public int findTheLongestSubstring(String s) {
        int[] charMask = new int[26];
        charMask['a' - 'a'] = 1;
        charMask['e' - 'a'] = 2;
        charMask['i' - 'a'] = 4;
        charMask['o' - 'a'] = 8;
        charMask['u' - 'a'] = 16;

        int[] firstSeen = new int[32];
        Arrays.fill(firstSeen, -2);
        firstSeen[0] = -1;

        int mask = 0;
        int res = 0;
        for (int i = 0; i < s.length(); i++) {
            mask ^= charMask[s.charAt(i) - 'a'];
            if (firstSeen[mask] == -2) {
                firstSeen[mask] = i;
            } else {
                res = Math.max(res, i - firstSeen[mask]);
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int findTheLongestSubstring(string s) {
        int charMask[26] = {0};
        charMask['a' - 'a'] = 1;
        charMask['e' - 'a'] = 2;
        charMask['i' - 'a'] = 4;
        charMask['o' - 'a'] = 8;
        charMask['u' - 'a'] = 16;

        vector<int> firstSeen(32, -2);
        firstSeen[0] = -1;

        int mask = 0;
        int res = 0;
        for (int i = 0; i < s.size(); i++) {
            mask ^= charMask[s[i] - 'a'];
            if (firstSeen[mask] == -2) {
                firstSeen[mask] = i;
            } else {
                res = max(res, i - firstSeen[mask]);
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
     * @return {number}
     */
    findTheLongestSubstring(s) {
        const charMask = new Int32Array(26);
        charMask[0] = 1; // 'a'
        charMask[4] = 2; // 'e'
        charMask[8] = 4; // 'i'
        charMask[14] = 8; // 'o'
        charMask[20] = 16; // 'u'

        const firstSeen = new Int32Array(32).fill(-2);
        firstSeen[0] = -1;

        let mask = 0;
        let res = 0;
        for (let i = 0; i < s.length; i++) {
            mask ^= charMask[s.charCodeAt(i) - 97];
            if (firstSeen[mask] === -2) {
                firstSeen[mask] = i;
            } else {
                res = Math.max(res, i - firstSeen[mask]);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int FindTheLongestSubstring(string s) {
        int[] charMask = new int[26];
        charMask['a' - 'a'] = 1;
        charMask['e' - 'a'] = 2;
        charMask['i' - 'a'] = 4;
        charMask['o' - 'a'] = 8;
        charMask['u' - 'a'] = 16;

        int[] firstSeen = new int[32];
        Array.Fill(firstSeen, -2);
        firstSeen[0] = -1;

        int mask = 0;
        int res = 0;
        for (int i = 0; i < s.Length; i++) {
            mask ^= charMask[s[i] - 'a'];
            if (firstSeen[mask] == -2) {
                firstSeen[mask] = i;
            } else {
                res = Math.Max(res, i - firstSeen[mask]);
            }
        }
        return res;
    }
}
```

```go
func findTheLongestSubstring(s string) int {
    var charMask [26]int
    charMask['a'-'a'] = 1
    charMask['e'-'a'] = 2
    charMask['i'-'a'] = 4
    charMask['o'-'a'] = 8
    charMask['u'-'a'] = 16

    var firstSeen [32]int
    for i := range firstSeen {
        firstSeen[i] = -2
    }
    firstSeen[0] = -1

    mask, res := 0, 0
    for i := 0; i < len(s); i++ {
        mask ^= charMask[s[i]-'a']
        if firstSeen[mask] == -2 {
            firstSeen[mask] = i
        } else if i-firstSeen[mask] > res {
            res = i - firstSeen[mask]
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun findTheLongestSubstring(s: String): Int {
        val charMask = IntArray(26)
        charMask['a' - 'a'] = 1
        charMask['e' - 'a'] = 2
        charMask['i' - 'a'] = 4
        charMask['o' - 'a'] = 8
        charMask['u' - 'a'] = 16

        val firstSeen = IntArray(32) { -2 }
        firstSeen[0] = -1

        var mask = 0
        var res = 0
        for (i in s.indices) {
            mask = mask xor charMask[s[i] - 'a']
            if (firstSeen[mask] == -2) {
                firstSeen[mask] = i
            } else {
                res = maxOf(res, i - firstSeen[mask])
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func findTheLongestSubstring(_ s: String) -> Int {
        var charMask = Array(repeating: 0, count: 26)
        charMask[0] = 1   // 'a'
        charMask[4] = 2   // 'e'
        charMask[8] = 4   // 'i'
        charMask[14] = 8  // 'o'
        charMask[20] = 16 // 'u'

        var firstSeen = Array(repeating: -2, count: 32)
        firstSeen[0] = -1

        var mask = 0
        var res = 0
        for (i, b) in s.utf8.enumerated() {
            mask ^= charMask[Int(b - 97)]
            if firstSeen[mask] == -2 {
                firstSeen[mask] = i
            } else {
                res = max(res, i - firstSeen[mask])
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn find_the_longest_substring(s: String) -> i32 {
        let mut char_mask = [0usize; 26];
        char_mask[(b'a' - b'a') as usize] = 1;
        char_mask[(b'e' - b'a') as usize] = 2;
        char_mask[(b'i' - b'a') as usize] = 4;
        char_mask[(b'o' - b'a') as usize] = 8;
        char_mask[(b'u' - b'a') as usize] = 16;

        let mut first_seen = [-2i32; 32];
        first_seen[0] = -1;

        let mut mask = 0usize;
        let mut res = 0;
        for (i, b) in s.bytes().enumerate() {
            mask ^= char_mask[(b - b'a') as usize];
            let idx = i as i32;
            if first_seen[mask] == -2 {
                first_seen[mask] = idx;
            } else {
                res = res.max(idx - first_seen[mask]);
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    findTheLongestSubstring(s: string): number {
        const charMask = new Int32Array(26);
        charMask[0] = 1; // 'a'
        charMask[4] = 2; // 'e'
        charMask[8] = 4; // 'i'
        charMask[14] = 8; // 'o'
        charMask[20] = 16; // 'u'

        const firstSeen = new Int32Array(32).fill(-2);
        firstSeen[0] = -1;

        let mask = 0;
        let res = 0;
        for (let i = 0; i < s.length; i++) {
            mask ^= charMask[s.charCodeAt(i) - 97];
            if (firstSeen[mask] === -2) {
                firstSeen[mask] = i;
            } else {
                res = Math.max(res, i - firstSeen[mask]);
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

> Where $n$ is the length of `s`. Both lookup tables have fixed sizes (`26` and `32`).

---

## Common Pitfalls

### Using `-1` as Both the Unseen Sentinel and the Empty-Prefix Index

If you initialize `firstSeen` with `-1` to mark unseen masks and also set `firstSeen[0] = -1`, then whenever `mask == 0` appears later, an `if (firstSeen[mask] == -1)` check will mistakenly treat `mask == 0` as unseen and overwrite `firstSeen[0]` instead of computing length `i - (-1)`. Always use a distinct sentinel such as `-2` (or check `mask != 0` explicitly) so `firstSeen[0] = -1` is preserved.

### Overwriting the Stored Index When a Mask Repeats

To find the *longest* valid substring, `firstSeen[mask]` must keep the *earliest* index where `mask` occurred. Updating `firstSeen[mask] = i` on every occurrence shrinks future candidate substrings instead of maximizing them.
