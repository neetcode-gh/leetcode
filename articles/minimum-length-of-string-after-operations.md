## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Character Frequency Counting** - Counting occurrences of each character with a hash map or fixed-size array
- **Parity Reasoning** - Recognizing invariants that preserve whether a count is even or odd
- **Bit Manipulation** - Representing presence and parity of lowercase letters with 26-bit integer masks

---

## 1. Hash Map (Frequency Count)

### Intuition

An operation chooses a character that has at least one matching character on its left and at least one on its right, and deletes those two matching occurrences while leaving every other letter unaffected. Because operations on one letter never change the count or availability of any other letter, each distinct character can be reduced completely independently.

Every valid operation removes exactly `2` occurrences of the same character, so we can keep applying operations as long as a character's frequency is at least `3`, and the parity of its frequency never changes. Consequently, any character with an odd frequency eventually reduces down to `1` remaining occurrence, while any character with a positive even frequency reduces down to `2`.

### Algorithm

1. Count the frequency of each character in `s` using a hash map.
2. Initialize `res = 0`.
3. For each frequency `count` in the hash map:
    - If `count` is odd, add `1` to `res`.
    - Otherwise (`count` is even), add `2` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def minimumLength(self, s: str) -> int:
        freq = Counter(s)
        res = 0
        for count in freq.values():
            if count % 2 == 1:
                res += 1
            else:
                res += 2
        return res
```

```java
public class Solution {
    public int minimumLength(String s) {
        Map<Character, Integer> freq = new HashMap<>();
        for (char c : s.toCharArray()) {
            freq.put(c, freq.getOrDefault(c, 0) + 1);
        }

        int res = 0;
        for (int count : freq.values()) {
            res += (count % 2 == 1) ? 1 : 2;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int minimumLength(string s) {
        unordered_map<char, int> freq;
        for (char c : s) {
            freq[c]++;
        }

        int res = 0;
        for (auto& [ch, count] : freq) {
            res += (count % 2 == 1) ? 1 : 2;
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
    minimumLength(s) {
        const freq = new Map();
        for (const c of s) {
            freq.set(c, (freq.get(c) || 0) + 1);
        }

        let res = 0;
        for (const count of freq.values()) {
            res += count % 2 === 1 ? 1 : 2;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MinimumLength(string s) {
        var freq = new Dictionary<char, int>();
        foreach (char c in s) {
            if (!freq.ContainsKey(c)) {
                freq[c] = 0;
            }
            freq[c]++;
        }

        int res = 0;
        foreach (int count in freq.Values) {
            res += (count % 2 == 1) ? 1 : 2;
        }
        return res;
    }
}
```

```go
func minimumLength(s string) int {
    freq := make(map[rune]int)
    for _, c := range s {
        freq[c]++
    }

    res := 0
    for _, count := range freq {
        if count%2 == 1 {
            res += 1
        } else {
            res += 2
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun minimumLength(s: String): Int {
        val freq = HashMap<Char, Int>()
        for (c in s) {
            freq[c] = (freq[c] ?: 0) + 1
        }

        var res = 0
        for (count in freq.values) {
            res += if (count % 2 == 1) 1 else 2
        }
        return res
    }
}
```

```swift
class Solution {
    func minimumLength(_ s: String) -> Int {
        var freq = [Character: Int]()
        for c in s {
            freq[c, default: 0] += 1
        }

        var res = 0
        for count in freq.values {
            res += (count % 2 == 1) ? 1 : 2
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn minimum_length(s: String) -> i32 {
        let mut freq: HashMap<u8, i32> = HashMap::new();
        for b in s.bytes() {
            *freq.entry(b).or_insert(0) += 1;
        }

        let mut res = 0;
        for &count in freq.values() {
            res += if count % 2 == 1 { 1 } else { 2 };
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
    minimumLength(s: string): number {
        const freq = new Map<string, number>();
        for (const c of s) {
            freq.set(c, (freq.get(c) || 0) + 1);
        }

        let res = 0;
        for (const count of freq.values()) {
            res += count % 2 === 1 ? 1 : 2;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$ since the alphabet has at most $26$ lowercase English letters

> Where $n$ is the length of the string `s`.

---

## 2. Frequency Array

### Intuition

Since `s` contains only lowercase English letters `'a'` through `'z'`, we can replace the hash map with a fixed-size integer array of length `26`. This removes hashing overhead while applying the exact same reduction rule: skip characters with frequency `0`, add `1` for odd frequencies, and add `2` for positive even frequencies.

### Algorithm

1. Allocate an integer array `counts` of length `26` initialized to `0`.
2. For each character `c` in `s`, increment `counts[c - 'a']`.
3. Initialize `res = 0`. For each `count` in `counts`:
    - If `count == 0`, skip it.
    - Otherwise, add `1` if `count % 2 == 1`, or `2` if `count % 2 == 0`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def minimumLength(self, s: str) -> int:
        counts = [0] * 26
        for c in s:
            counts[ord(c) - ord('a')] += 1

        res = 0
        for count in counts:
            if count == 0:
                continue
            res += 1 if count % 2 == 1 else 2
        return res
```

```java
public class Solution {
    public int minimumLength(String s) {
        int[] counts = new int[26];
        for (char c : s.toCharArray()) {
            counts[c - 'a']++;
        }

        int res = 0;
        for (int count : counts) {
            if (count == 0) {
                continue;
            }
            res += (count % 2 == 1) ? 1 : 2;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int minimumLength(string s) {
        int counts[26] = {0};
        for (char c : s) {
            counts[c - 'a']++;
        }

        int res = 0;
        for (int count : counts) {
            if (count == 0) {
                continue;
            }
            res += (count % 2 == 1) ? 1 : 2;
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
    minimumLength(s) {
        const counts = new Array(26).fill(0);
        for (let i = 0; i < s.length; i++) {
            counts[s.charCodeAt(i) - 97]++;
        }

        let res = 0;
        for (const count of counts) {
            if (count === 0) {
                continue;
            }
            res += count % 2 === 1 ? 1 : 2;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MinimumLength(string s) {
        int[] counts = new int[26];
        foreach (char c in s) {
            counts[c - 'a']++;
        }

        int res = 0;
        foreach (int count in counts) {
            if (count == 0) {
                continue;
            }
            res += (count % 2 == 1) ? 1 : 2;
        }
        return res;
    }
}
```

```go
func minimumLength(s string) int {
    var counts [26]int
    for i := 0; i < len(s); i++ {
        counts[s[i]-'a']++
    }

    res := 0
    for _, count := range counts {
        if count == 0 {
            continue
        }
        if count%2 == 1 {
            res += 1
        } else {
            res += 2
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun minimumLength(s: String): Int {
        val counts = IntArray(26)
        for (c in s) {
            counts[c - 'a']++
        }

        var res = 0
        for (count in counts) {
            if (count == 0) {
                continue
            }
            res += if (count % 2 == 1) 1 else 2
        }
        return res
    }
}
```

```swift
class Solution {
    func minimumLength(_ s: String) -> Int {
        var counts = [Int](repeating: 0, count: 26)
        for b in s.utf8 {
            counts[Int(b) - 97] += 1
        }

        var res = 0
        for count in counts {
            if count == 0 {
                continue
            }
            res += (count % 2 == 1) ? 1 : 2
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn minimum_length(s: String) -> i32 {
        let mut counts = [0i32; 26];
        for b in s.bytes() {
            counts[(b - b'a') as usize] += 1;
        }

        let mut res = 0;
        for count in counts {
            if count == 0 {
                continue;
            }
            res += if count % 2 == 1 { 1 } else { 2 };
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
    minimumLength(s: string): number {
        const counts: number[] = new Array(26).fill(0);
        for (let i = 0; i < s.length; i++) {
            counts[s.charCodeAt(i) - 97]++;
        }

        let res = 0;
        for (const count of counts) {
            if (count === 0) {
                continue;
            }
            res += count % 2 === 1 ? 1 : 2;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the string `s`.

---

## 3. Bitmask (Parity Tracking)

### Intuition

We never actually need the exact count of any letter—only two bits of information per letter: whether it appeared at least once (`seen`), and whether its count is odd (`odd`). Because there are only `26` lowercase English letters, both states fit into two 32-bit integers.

Every character in `seen` contributes `2` if its count is even and `1` if its count is odd. Counting `2` for every bit in `seen` and subtracting `1` for every bit in `odd` gives the exact answer `2 * bitCount(seen) - bitCount(odd)` without allocating any array or hash map.

### Algorithm

1. Initialize two 32-bit bitmasks `seen = 0` and `odd = 0`.
2. For each character `c` in `s`:
    - Compute `bit = 1 << (c - 'a')`.
    - Mark the letter as present: `seen |= bit`.
    - Flip its parity: `odd ^= bit`.
3. Return `2 * bitCount(seen) - bitCount(odd)`.

::tabs-start

```python
class Solution:
    def minimumLength(self, s: str) -> int:
        seen = 0
        odd = 0
        for c in s:
            bit = 1 << (ord(c) - ord('a'))
            seen |= bit
            odd ^= bit
        return 2 * bin(seen).count('1') - bin(odd).count('1')
```

```java
public class Solution {
    public int minimumLength(String s) {
        int seen = 0;
        int odd = 0;
        for (int i = 0; i < s.length(); i++) {
            int bit = 1 << (s.charAt(i) - 'a');
            seen |= bit;
            odd ^= bit;
        }
        return 2 * Integer.bitCount(seen) - Integer.bitCount(odd);
    }
}
```

```cpp
class Solution {
public:
    int minimumLength(string s) {
        int seen = 0;
        int odd = 0;
        for (char c : s) {
            int bit = 1 << (c - 'a');
            seen |= bit;
            odd ^= bit;
        }
        return 2 * __builtin_popcount(seen) - __builtin_popcount(odd);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minimumLength(s) {
        let seen = 0;
        let odd = 0;
        for (let i = 0; i < s.length; i++) {
            const bit = 1 << (s.charCodeAt(i) - 97);
            seen |= bit;
            odd ^= bit;
        }

        const countBits = (mask) => {
            let count = 0;
            while (mask !== 0) {
                mask &= mask - 1;
                count++;
            }
            return count;
        };

        return 2 * countBits(seen) - countBits(odd);
    }
}
```

```csharp
public class Solution {
    public int MinimumLength(string s) {
        int seen = 0;
        int odd = 0;
        foreach (char c in s) {
            int bit = 1 << (c - 'a');
            seen |= bit;
            odd ^= bit;
        }

        int res = 0;
        for (int i = 0; i < 26; i++) {
            if ((seen & (1 << i)) != 0) {
                res += (odd & (1 << i)) != 0 ? 1 : 2;
            }
        }
        return res;
    }
}
```

```go
func minimumLength(s string) int {
    var seen, odd uint
    for i := 0; i < len(s); i++ {
        bit := uint(1) << (s[i] - 'a')
        seen |= bit
        odd ^= bit
    }
    return 2*bits.OnesCount(seen) - bits.OnesCount(odd)
}
```

```kotlin
class Solution {
    fun minimumLength(s: String): Int {
        var seen = 0
        var odd = 0
        for (c in s) {
            val bit = 1 shl (c - 'a')
            seen = seen or bit
            odd = odd xor bit
        }
        return 2 * seen.countOneBits() - odd.countOneBits()
    }
}
```

```swift
class Solution {
    func minimumLength(_ s: String) -> Int {
        var seen = 0
        var odd = 0
        for b in s.utf8 {
            let bit = 1 << (Int(b) - 97)
            seen |= bit
            odd ^= bit
        }
        return 2 * seen.nonzeroBitCount - odd.nonzeroBitCount
    }
}
```

```rust
impl Solution {
    pub fn minimum_length(s: String) -> i32 {
        let mut seen: u32 = 0;
        let mut odd: u32 = 0;
        for b in s.bytes() {
            let bit = 1u32 << (b - b'a');
            seen |= bit;
            odd ^= bit;
        }
        (2 * seen.count_ones() - odd.count_ones()) as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minimumLength(s: string): number {
        let seen = 0;
        let odd = 0;
        for (let i = 0; i < s.length; i++) {
            const bit = 1 << (s.charCodeAt(i) - 97);
            seen |= bit;
            odd ^= bit;
        }

        const countBits = (mask: number): number => {
            let count = 0;
            while (mask !== 0) {
                mask &= mask - 1;
                count++;
            }
            return count;
        };

        return 2 * countBits(seen) - countBits(odd);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the string `s`.

---

## Common Pitfalls

### Adding `2` for Letters With Frequency `0`

When iterating over a fixed-size frequency array of length `26`, `0 % 2 == 0` is true, so checking only `count % 2 == 1 ? 1 : 2` without first skipping `count == 0` will mistakenly add `2` for every letter that never appeared in `s`. Always guard with `if (count == 0) continue`.

### Simulating Deletions Explicitly on the String

Repeatedly searching for matching characters on both sides and splicing characters out of the string takes $O(n^2)$ time and times out when $n$ reaches $200{,}000$. Because character positions do not restrict how many times a letter can be reduced—only its total count does—counting frequencies directly solves the problem in $O(n)$ time.
