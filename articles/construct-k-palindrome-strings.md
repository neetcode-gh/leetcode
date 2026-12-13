## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Palindrome Properties** - Understanding that a palindrome can contain at most one character with an odd frequency
- **Character Frequency Counting** - Counting occurrences of lowercase letters using hash maps or fixed-size arrays
- **Bit Manipulation** - Using XOR bitmasks to track character frequency parity

---

## 1. Hash Map (Frequency Count)

### Intuition

To split all characters of `s` into `k` nonempty palindromes, two conditions must hold. First, `s` must have at least `k` characters (`len(s) >= k`), because every palindrome must be nonempty.

Second, every palindrome can have at most one unpaired character (sitting in its center), so each character with an odd frequency in `s` requires its own palindrome. If `oddCount` characters have odd frequencies, we must have `oddCount <= k`. Whenever `oddCount <= k <= len(s)`, we can always construct `k` palindromes: place each odd-frequency character in its own palindrome, and distribute the remaining pairs—either wrapping them around existing palindromes or splitting pairs into single-character palindromes—until there are exactly `k` nonempty palindromes.

### Algorithm

1. If the length of `s` is less than `k`, return `false`.
2. Count the frequency of every character in `s` using a hash map.
3. Count how many characters have an odd frequency (`oddCount`).
4. Return `oddCount <= k`.

::tabs-start

```python
class Solution:
    def canConstruct(self, s: str, k: int) -> bool:
        if len(s) < k:
            return False

        freq = Counter(s)
        odd_count = 0
        for count in freq.values():
            if count % 2 == 1:
                odd_count += 1

        return odd_count <= k
```

```java
public class Solution {
    public boolean canConstruct(String s, int k) {
        if (s.length() < k) {
            return false;
        }

        Map<Character, Integer> freq = new HashMap<>();
        for (char c : s.toCharArray()) {
            freq.put(c, freq.getOrDefault(c, 0) + 1);
        }

        int oddCount = 0;
        for (int count : freq.values()) {
            if (count % 2 == 1) {
                oddCount++;
            }
        }

        return oddCount <= k;
    }
}
```

```cpp
class Solution {
public:
    bool canConstruct(string s, int k) {
        if (s.size() < k) {
            return false;
        }

        unordered_map<char, int> freq;
        for (char c : s) {
            freq[c]++;
        }

        int oddCount = 0;
        for (auto& [ch, count] : freq) {
            if (count % 2 == 1) {
                oddCount++;
            }
        }

        return oddCount <= k;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {number} k
     * @return {boolean}
     */
    canConstruct(s, k) {
        if (s.length < k) {
            return false;
        }

        const freq = new Map();
        for (const c of s) {
            freq.set(c, (freq.get(c) || 0) + 1);
        }

        let oddCount = 0;
        for (const count of freq.values()) {
            if (count % 2 === 1) {
                oddCount++;
            }
        }

        return oddCount <= k;
    }
}
```

```csharp
public class Solution {
    public bool CanConstruct(string s, int k) {
        if (s.Length < k) {
            return false;
        }

        var freq = new Dictionary<char, int>();
        foreach (char c in s) {
            if (!freq.ContainsKey(c)) {
                freq[c] = 0;
            }
            freq[c]++;
        }

        int oddCount = 0;
        foreach (int count in freq.Values) {
            if (count % 2 == 1) {
                oddCount++;
            }
        }

        return oddCount <= k;
    }
}
```

```go
func canConstruct(s string, k int) bool {
    if len(s) < k {
        return false
    }

    freq := make(map[rune]int)
    for _, c := range s {
        freq[c]++
    }

    oddCount := 0
    for _, count := range freq {
        if count%2 == 1 {
            oddCount++
        }
    }

    return oddCount <= k
}
```

```kotlin
class Solution {
    fun canConstruct(s: String, k: Int): Boolean {
        if (s.length < k) {
            return false
        }

        val freq = HashMap<Char, Int>()
        for (c in s) {
            freq[c] = (freq[c] ?: 0) + 1
        }

        var oddCount = 0
        for (count in freq.values) {
            if (count % 2 == 1) {
                oddCount++
            }
        }

        return oddCount <= k
    }
}
```

```swift
class Solution {
    func canConstruct(_ s: String, _ k: Int) -> Bool {
        if s.count < k {
            return false
        }

        var freq = [Character: Int]()
        for c in s {
            freq[c, default: 0] += 1
        }

        var oddCount = 0
        for count in freq.values {
            if count % 2 == 1 {
                oddCount += 1
            }
        }

        return oddCount <= k
    }
}
```

```rust
impl Solution {
    pub fn can_construct(s: String, k: i32) -> bool {
        if (s.len() as i32) < k {
            return false;
        }

        let mut freq: HashMap<u8, i32> = HashMap::new();
        for b in s.bytes() {
            *freq.entry(b).or_insert(0) += 1;
        }

        let mut odd_count = 0;
        for &count in freq.values() {
            if count % 2 == 1 {
                odd_count += 1;
            }
        }

        odd_count <= k
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {number} k
     * @return {boolean}
     */
    canConstruct(s: string, k: number): boolean {
        if (s.length < k) {
            return false;
        }

        const freq = new Map<string, number>();
        for (const c of s) {
            freq.set(c, (freq.get(c) || 0) + 1);
        }

        let oddCount = 0;
        for (const count of freq.values()) {
            if (count % 2 === 1) {
                oddCount++;
            }
        }

        return oddCount <= k;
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

Because `s` consists strictly of lowercase English letters `'a'` through `'z'`, we can replace the hash map with a fixed-size integer array of length `26`. This eliminates hashing overhead and makes both counting and checking odd frequencies faster in practice.

We can also return `true` immediately when `len(s) == k` (every character becomes its own 1-character palindrome) or when `k >= 26` and `len(s) >= k` (there can be at most `26` odd-frequency letters).

### Algorithm

1. If `len(s) < k`, return `false`. If `len(s) == k`, return `true`.
2. Allocate an integer array `counts` of size `26` initialized to `0`.
3. For each character `c` in `s`, increment `counts[c - 'a']`.
4. Sum `count % 2` across all `26` entries to get `oddCount`.
5. Return `oddCount <= k`.

::tabs-start

```python
class Solution:
    def canConstruct(self, s: str, k: int) -> bool:
        if len(s) < k:
            return False
        if len(s) == k:
            return True

        counts = [0] * 26
        for c in s:
            counts[ord(c) - ord('a')] += 1

        odd_count = sum(count % 2 for count in counts)
        return odd_count <= k
```

```java
public class Solution {
    public boolean canConstruct(String s, int k) {
        if (s.length() < k) {
            return false;
        }
        if (s.length() == k) {
            return true;
        }

        int[] counts = new int[26];
        for (char c : s.toCharArray()) {
            counts[c - 'a']++;
        }

        int oddCount = 0;
        for (int count : counts) {
            oddCount += count % 2;
        }

        return oddCount <= k;
    }
}
```

```cpp
class Solution {
public:
    bool canConstruct(string s, int k) {
        if (s.size() < k) {
            return false;
        }
        if (s.size() == k) {
            return true;
        }

        int counts[26] = {0};
        for (char c : s) {
            counts[c - 'a']++;
        }

        int oddCount = 0;
        for (int count : counts) {
            oddCount += count % 2;
        }

        return oddCount <= k;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {number} k
     * @return {boolean}
     */
    canConstruct(s, k) {
        if (s.length < k) {
            return false;
        }
        if (s.length === k) {
            return true;
        }

        const counts = new Array(26).fill(0);
        for (let i = 0; i < s.length; i++) {
            counts[s.charCodeAt(i) - 97]++;
        }

        let oddCount = 0;
        for (const count of counts) {
            oddCount += count % 2;
        }

        return oddCount <= k;
    }
}
```

```csharp
public class Solution {
    public bool CanConstruct(string s, int k) {
        if (s.Length < k) {
            return false;
        }
        if (s.Length == k) {
            return true;
        }

        int[] counts = new int[26];
        foreach (char c in s) {
            counts[c - 'a']++;
        }

        int oddCount = 0;
        foreach (int count in counts) {
            oddCount += count % 2;
        }

        return oddCount <= k;
    }
}
```

```go
func canConstruct(s string, k int) bool {
    if len(s) < k {
        return false
    }
    if len(s) == k {
        return true
    }

    var counts [26]int
    for i := 0; i < len(s); i++ {
        counts[s[i]-'a']++
    }

    oddCount := 0
    for _, count := range counts {
        oddCount += count % 2
    }

    return oddCount <= k
}
```

```kotlin
class Solution {
    fun canConstruct(s: String, k: Int): Boolean {
        if (s.length < k) {
            return false
        }
        if (s.length == k) {
            return true
        }

        val counts = IntArray(26)
        for (c in s) {
            counts[c - 'a']++
        }

        var oddCount = 0
        for (count in counts) {
            oddCount += count % 2
        }

        return oddCount <= k
    }
}
```

```swift
class Solution {
    func canConstruct(_ s: String, _ k: Int) -> Bool {
        if s.count < k {
            return false
        }
        if s.count == k {
            return true
        }

        var counts = [Int](repeating: 0, count: 26)
        for b in s.utf8 {
            counts[Int(b) - 97] += 1
        }

        var oddCount = 0
        for count in counts {
            oddCount += count % 2
        }

        return oddCount <= k
    }
}
```

```rust
impl Solution {
    pub fn can_construct(s: String, k: i32) -> bool {
        let n = s.len() as i32;
        if n < k {
            return false;
        }
        if n == k {
            return true;
        }

        let mut counts = [0i32; 26];
        for b in s.bytes() {
            counts[(b - b'a') as usize] += 1;
        }

        let mut odd_count = 0;
        for count in counts {
            odd_count += count % 2;
        }

        odd_count <= k
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {number} k
     * @return {boolean}
     */
    canConstruct(s: string, k: number): boolean {
        if (s.length < k) {
            return false;
        }
        if (s.length === k) {
            return true;
        }

        const counts: number[] = new Array(26).fill(0);
        for (let i = 0; i < s.length; i++) {
            counts[s.charCodeAt(i) - 97]++;
        }

        let oddCount = 0;
        for (const count of counts) {
            oddCount += count % 2;
        }

        return oddCount <= k;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the string `s`.

---

## 3. Bit Manipulation (Parity Bitmask)

### Intuition

We only care about whether each letter occurs an odd or even number of times, not its exact count. A single 32-bit integer `oddMask` can store the parity of all `26` letters—each time we see a letter `c`, we toggle its bit with XOR (`^=`).

After one pass over `s`, the bits that remain `1` in `oddMask` correspond precisely to the characters with odd frequencies. Counting the set bits in `oddMask` gives `oddCount` directly.

### Algorithm

1. If `len(s) < k`, return `false`. If `len(s) == k`, return `true`.
2. Initialize `oddMask = 0`.
3. For each character `c` in `s`, toggle its bit: `oddMask ^= 1 << (c - 'a')`.
4. Count the number of set bits in `oddMask` and return whether it is less than or equal to `k`.

::tabs-start

```python
class Solution:
    def canConstruct(self, s: str, k: int) -> bool:
        if len(s) < k:
            return False
        if len(s) == k:
            return True

        odd_mask = 0
        for c in s:
            odd_mask ^= 1 << (ord(c) - ord('a'))

        return bin(odd_mask).count('1') <= k
```

```java
public class Solution {
    public boolean canConstruct(String s, int k) {
        if (s.length() < k) {
            return false;
        }
        if (s.length() == k) {
            return true;
        }

        int oddMask = 0;
        for (int i = 0; i < s.length(); i++) {
            oddMask ^= 1 << (s.charAt(i) - 'a');
        }

        return Integer.bitCount(oddMask) <= k;
    }
}
```

```cpp
class Solution {
public:
    bool canConstruct(string s, int k) {
        if (s.size() < k) {
            return false;
        }
        if (s.size() == k) {
            return true;
        }

        int oddMask = 0;
        for (char c : s) {
            oddMask ^= 1 << (c - 'a');
        }

        return __builtin_popcount(oddMask) <= k;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {number} k
     * @return {boolean}
     */
    canConstruct(s, k) {
        if (s.length < k) {
            return false;
        }
        if (s.length === k) {
            return true;
        }

        let oddMask = 0;
        for (let i = 0; i < s.length; i++) {
            oddMask ^= 1 << (s.charCodeAt(i) - 97);
        }

        let oddCount = 0;
        while (oddMask !== 0) {
            oddMask &= oddMask - 1;
            oddCount++;
        }

        return oddCount <= k;
    }
}
```

```csharp
public class Solution {
    public bool CanConstruct(string s, int k) {
        if (s.Length < k) {
            return false;
        }
        if (s.Length == k) {
            return true;
        }

        int oddMask = 0;
        foreach (char c in s) {
            oddMask ^= 1 << (c - 'a');
        }

        int oddCount = 0;
        while (oddMask != 0) {
            oddMask &= oddMask - 1;
            oddCount++;
        }

        return oddCount <= k;
    }
}
```

```go
func canConstruct(s string, k int) bool {
    if len(s) < k {
        return false
    }
    if len(s) == k {
        return true
    }

    var oddMask uint
    for i := 0; i < len(s); i++ {
        oddMask ^= 1 << (s[i] - 'a')
    }

    return bits.OnesCount(oddMask) <= k
}
```

```kotlin
class Solution {
    fun canConstruct(s: String, k: Int): Boolean {
        if (s.length < k) {
            return false
        }
        if (s.length == k) {
            return true
        }

        var oddMask = 0
        for (c in s) {
            oddMask = oddMask xor (1 shl (c - 'a'))
        }

        return oddMask.countOneBits() <= k
    }
}
```

```swift
class Solution {
    func canConstruct(_ s: String, _ k: Int) -> Bool {
        if s.count < k {
            return false
        }
        if s.count == k {
            return true
        }

        var oddMask = 0
        for b in s.utf8 {
            oddMask ^= 1 << (Int(b) - 97)
        }

        return oddMask.nonzeroBitCount <= k
    }
}
```

```rust
impl Solution {
    pub fn can_construct(s: String, k: i32) -> bool {
        let n = s.len() as i32;
        if n < k {
            return false;
        }
        if n == k {
            return true;
        }

        let mut odd_mask: u32 = 0;
        for b in s.bytes() {
            odd_mask ^= 1u32 << (b - b'a');
        }

        (odd_mask.count_ones() as i32) <= k
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {number} k
     * @return {boolean}
     */
    canConstruct(s: string, k: number): boolean {
        if (s.length < k) {
            return false;
        }
        if (s.length === k) {
            return true;
        }

        let oddMask = 0;
        for (let i = 0; i < s.length; i++) {
            oddMask ^= 1 << (s.charCodeAt(i) - 97);
        }

        let oddCount = 0;
        while (oddMask !== 0) {
            oddMask &= oddMask - 1;
            oddCount++;
        }

        return oddCount <= k;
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

### Forgetting the Upper Bound on `k`

Checking only `oddCount <= k` fails when `k > len(s)`. For example, for `s = "aa"` and `k = 3`, `oddCount` is `0` (`<= 3`), yet two characters cannot form three nonempty strings. Always check `len(s) < k` first and return `false`.

### Checking `oddCount == k` Instead of `oddCount <= k`

We do not need every palindrome to have an odd-frequency center, and we can also split even-frequency pairs into separate single-character palindromes. For example, `"aabb"` has `oddCount = 0`, yet we can form `k = 1` (`"abba"`), `k = 2` (`"aa"`, `"bb"`), `k = 3` (`"aa"`, `"b"`, `"b"`), or `k = 4` (`"a"`, `"a"`, `"b"`, `"b"`). Requiring `oddCount == k` falsely rejects valid constructions.
