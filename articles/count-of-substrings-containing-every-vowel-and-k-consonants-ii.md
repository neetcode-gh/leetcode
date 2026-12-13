## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sliding Window** - Expanding and shrinking a window while maintaining character frequency counts
- **At-Least-K / Inclusion-Exclusion Counting** - Converting an "exactly `k`" substring count into `atLeast(k) - atLeast(k + 1)`
- **Three Pointers** - Tracking multiple left boundaries simultaneously for a single-pass linear solution

---

## 1. Sliding Window (Next Consonant Array)

### Intuition

Suppose the window `[l, r]` currently contains all five vowels and **exactly** `k` consonants.
If there are consecutive vowels immediately to the right of `r`, extending the right endpoint through any of those vowels keeps all five vowels present and does not add any consonants.
Therefore, if `nextConsonant[r]` is the index of the first consonant strictly after `r` (or `n` if none exists), every substring starting at `l` and ending anywhere in `[r, nextConsonant[r] - 1]` is valid, contributing `nextConsonant[r] - r` substrings at once.
After counting all valid substrings that begin at `l` for this `r`, we shrink `l` by one and repeat while the window remains valid.

### Algorithm

1. Precompute an array `nextConsonant` of length `n` by scanning right-to-left: `nextConsonant[i]` stores the index of the next consonant strictly after `i` (or `n` if there is none).
2. Initialize a vowel frequency array `vowels` of size `5`, `uniqueVowels = 0`, `consonants = 0`, `l = 0`, and 64-bit `res = 0`.
3. For each `r` from `0` to `n - 1`:
    - If `word[r]` is a vowel, increment its count in `vowels` (and increment `uniqueVowels` if its count was `0`); otherwise increment `consonants`.
    - While `consonants > k`, remove `word[l]` from the window and increment `l`.
    - While `uniqueVowels == 5` and `consonants == k`:
        - Add `nextConsonant[r] - r` to `res`.
        - Remove `word[l]` from the window and increment `l`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def countOfSubstrings(self, word: str, k: int) -> int:
        n = len(word)
        vowelMap = {'a': 0, 'e': 1, 'i': 2, 'o': 3, 'u': 4}

        nextConsonant = [n] * n
        nextIdx = n
        for i in range(n - 1, -1, -1):
            nextConsonant[i] = nextIdx
            if word[i] not in vowelMap:
                nextIdx = i

        vowels = [0] * 5
        uniqueVowels = 0
        consonants = 0
        l = 0
        res = 0

        for r in range(n):
            v = vowelMap.get(word[r], -1)
            if v != -1:
                if vowels[v] == 0:
                    uniqueVowels += 1
                vowels[v] += 1
            else:
                consonants += 1

            while consonants > k:
                lv = vowelMap.get(word[l], -1)
                if lv != -1:
                    vowels[lv] -= 1
                    if vowels[lv] == 0:
                        uniqueVowels -= 1
                else:
                    consonants -= 1
                l += 1

            while uniqueVowels == 5 and consonants == k:
                res += nextConsonant[r] - r
                lv = vowelMap.get(word[l], -1)
                if lv != -1:
                    vowels[lv] -= 1
                    if vowels[lv] == 0:
                        uniqueVowels -= 1
                else:
                    consonants -= 1
                l += 1

        return res
```

```java
public class Solution {
    public long countOfSubstrings(String word, int k) {
        int n = word.length();
        int[] nextConsonant = new int[n];
        int nextIdx = n;
        for (int i = n - 1; i >= 0; i--) {
            nextConsonant[i] = nextIdx;
            if (vowelIndex(word.charAt(i)) == -1) {
                nextIdx = i;
            }
        }

        int[] vowels = new int[5];
        int uniqueVowels = 0, consonants = 0, l = 0;
        long res = 0;

        for (int r = 0; r < n; r++) {
            int v = vowelIndex(word.charAt(r));
            if (v != -1) {
                if (vowels[v]++ == 0) {
                    uniqueVowels++;
                }
            } else {
                consonants++;
            }

            while (consonants > k) {
                int lv = vowelIndex(word.charAt(l));
                if (lv != -1) {
                    if (--vowels[lv] == 0) {
                        uniqueVowels--;
                    }
                } else {
                    consonants--;
                }
                l++;
            }

            while (uniqueVowels == 5 && consonants == k) {
                res += nextConsonant[r] - r;
                int lv = vowelIndex(word.charAt(l));
                if (lv != -1) {
                    if (--vowels[lv] == 0) {
                        uniqueVowels--;
                    }
                } else {
                    consonants--;
                }
                l++;
            }
        }

        return res;
    }

    private int vowelIndex(char c) {
        switch (c) {
            case 'a': return 0;
            case 'e': return 1;
            case 'i': return 2;
            case 'o': return 3;
            case 'u': return 4;
            default: return -1;
        }
    }
}
```

```cpp
class Solution {
public:
    long long countOfSubstrings(string word, int k) {
        auto vowelIndex = [](char c) -> int {
            switch (c) {
                case 'a': return 0;
                case 'e': return 1;
                case 'i': return 2;
                case 'o': return 3;
                case 'u': return 4;
                default: return -1;
            }
        };

        int n = word.size();
        vector<int> nextConsonant(n, n);
        int nextIdx = n;
        for (int i = n - 1; i >= 0; i--) {
            nextConsonant[i] = nextIdx;
            if (vowelIndex(word[i]) == -1) {
                nextIdx = i;
            }
        }

        int vowels[5] = {0, 0, 0, 0, 0};
        int uniqueVowels = 0, consonants = 0, l = 0;
        long long res = 0;

        for (int r = 0; r < n; r++) {
            int v = vowelIndex(word[r]);
            if (v != -1) {
                if (vowels[v]++ == 0) {
                    uniqueVowels++;
                }
            } else {
                consonants++;
            }

            while (consonants > k) {
                int lv = vowelIndex(word[l]);
                if (lv != -1) {
                    if (--vowels[lv] == 0) {
                        uniqueVowels--;
                    }
                } else {
                    consonants--;
                }
                l++;
            }

            while (uniqueVowels == 5 && consonants == k) {
                res += nextConsonant[r] - r;
                int lv = vowelIndex(word[l]);
                if (lv != -1) {
                    if (--vowels[lv] == 0) {
                        uniqueVowels--;
                    }
                } else {
                    consonants--;
                }
                l++;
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
     * @param {number} k
     * @return {number}
     */
    countOfSubstrings(word, k) {
        const vowelIndex = (c) => {
            if (c === 'a') return 0;
            if (c === 'e') return 1;
            if (c === 'i') return 2;
            if (c === 'o') return 3;
            if (c === 'u') return 4;
            return -1;
        };

        const n = word.length;
        const nextConsonant = new Int32Array(n);
        let nextIdx = n;
        for (let i = n - 1; i >= 0; i--) {
            nextConsonant[i] = nextIdx;
            if (vowelIndex(word[i]) === -1) {
                nextIdx = i;
            }
        }

        const vowels = [0, 0, 0, 0, 0];
        let uniqueVowels = 0;
        let consonants = 0;
        let l = 0;
        let res = 0;

        for (let r = 0; r < n; r++) {
            const v = vowelIndex(word[r]);
            if (v !== -1) {
                if (vowels[v]++ === 0) {
                    uniqueVowels++;
                }
            } else {
                consonants++;
            }

            while (consonants > k) {
                const lv = vowelIndex(word[l]);
                if (lv !== -1) {
                    if (--vowels[lv] === 0) {
                        uniqueVowels--;
                    }
                } else {
                    consonants--;
                }
                l++;
            }

            while (uniqueVowels === 5 && consonants === k) {
                res += nextConsonant[r] - r;
                const lv = vowelIndex(word[l]);
                if (lv !== -1) {
                    if (--vowels[lv] === 0) {
                        uniqueVowels--;
                    }
                } else {
                    consonants--;
                }
                l++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long CountOfSubstrings(string word, int k) {
        int n = word.Length;
        int[] nextConsonant = new int[n];
        int nextIdx = n;
        for (int i = n - 1; i >= 0; i--) {
            nextConsonant[i] = nextIdx;
            if (VowelIndex(word[i]) == -1) {
                nextIdx = i;
            }
        }

        int[] vowels = new int[5];
        int uniqueVowels = 0, consonants = 0, l = 0;
        long res = 0;

        for (int r = 0; r < n; r++) {
            int v = VowelIndex(word[r]);
            if (v != -1) {
                if (vowels[v]++ == 0) {
                    uniqueVowels++;
                }
            } else {
                consonants++;
            }

            while (consonants > k) {
                int lv = VowelIndex(word[l]);
                if (lv != -1) {
                    if (--vowels[lv] == 0) {
                        uniqueVowels--;
                    }
                } else {
                    consonants--;
                }
                l++;
            }

            while (uniqueVowels == 5 && consonants == k) {
                res += nextConsonant[r] - r;
                int lv = VowelIndex(word[l]);
                if (lv != -1) {
                    if (--vowels[lv] == 0) {
                        uniqueVowels--;
                    }
                } else {
                    consonants--;
                }
                l++;
            }
        }

        return res;
    }

    private int VowelIndex(char c) {
        switch (c) {
            case 'a': return 0;
            case 'e': return 1;
            case 'i': return 2;
            case 'o': return 3;
            case 'u': return 4;
            default: return -1;
        }
    }
}
```

```go
func countOfSubstrings(word string, k int) int64 {
    vowelIndex := func(c byte) int {
        switch c {
        case 'a':
            return 0
        case 'e':
            return 1
        case 'i':
            return 2
        case 'o':
            return 3
        case 'u':
            return 4
        default:
            return -1
        }
    }

    n := len(word)
    nextConsonant := make([]int, n)
    nextIdx := n
    for i := n - 1; i >= 0; i-- {
        nextConsonant[i] = nextIdx
        if vowelIndex(word[i]) == -1 {
            nextIdx = i
        }
    }

    vowels := [5]int{}
    uniqueVowels, consonants, l := 0, 0, 0
    var res int64

    for r := 0; r < n; r++ {
        v := vowelIndex(word[r])
        if v != -1 {
            if vowels[v] == 0 {
                uniqueVowels++
            }
            vowels[v]++
        } else {
            consonants++
        }

        for consonants > k {
            lv := vowelIndex(word[l])
            if lv != -1 {
                vowels[lv]--
                if vowels[lv] == 0 {
                    uniqueVowels--
                }
            } else {
                consonants--
            }
            l++
        }

        for uniqueVowels == 5 && consonants == k {
            res += int64(nextConsonant[r] - r)
            lv := vowelIndex(word[l])
            if lv != -1 {
                vowels[lv]--
                if vowels[lv] == 0 {
                    uniqueVowels--
                }
            } else {
                consonants--
            }
            l++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun countOfSubstrings(word: String, k: Int): Long {
        fun vowelIndex(c: Char): Int = when (c) {
            'a' -> 0
            'e' -> 1
            'i' -> 2
            'o' -> 3
            'u' -> 4
            else -> -1
        }

        val n = word.length
        val nextConsonant = IntArray(n)
        var nextIdx = n
        for (i in n - 1 downTo 0) {
            nextConsonant[i] = nextIdx
            if (vowelIndex(word[i]) == -1) {
                nextIdx = i
            }
        }

        val vowels = IntArray(5)
        var uniqueVowels = 0
        var consonants = 0
        var l = 0
        var res = 0L

        for (r in 0 until n) {
            val v = vowelIndex(word[r])
            if (v != -1) {
                if (vowels[v]++ == 0) {
                    uniqueVowels++
                }
            } else {
                consonants++
            }

            while (consonants > k) {
                val lv = vowelIndex(word[l])
                if (lv != -1) {
                    if (--vowels[lv] == 0) {
                        uniqueVowels--
                    }
                } else {
                    consonants--
                }
                l++
            }

            while (uniqueVowels == 5 && consonants == k) {
                res += (nextConsonant[r] - r).toLong()
                val lv = vowelIndex(word[l])
                if (lv != -1) {
                    if (--vowels[lv] == 0) {
                        uniqueVowels--
                    }
                } else {
                    consonants--
                }
                l++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func countOfSubstrings(_ word: String, _ k: Int) -> Int {
        func vowelIndex(_ b: UInt8) -> Int {
            switch b {
            case 97: return 0
            case 101: return 1
            case 105: return 2
            case 111: return 3
            case 117: return 4
            default: return -1
            }
        }

        let bytes = Array(word.utf8)
        let n = bytes.count
        var nextConsonant = Array(repeating: n, count: n)
        var nextIdx = n
        for i in stride(from: n - 1, through: 0, by: -1) {
            nextConsonant[i] = nextIdx
            if vowelIndex(bytes[i]) == -1 {
                nextIdx = i
            }
        }

        var vowels = [0, 0, 0, 0, 0]
        var uniqueVowels = 0
        var consonants = 0
        var l = 0
        var res = 0

        for r in 0..<n {
            let v = vowelIndex(bytes[r])
            if v != -1 {
                if vowels[v] == 0 {
                    uniqueVowels += 1
                }
                vowels[v] += 1
            } else {
                consonants += 1
            }

            while consonants > k {
                let lv = vowelIndex(bytes[l])
                if lv != -1 {
                    vowels[lv] -= 1
                    if vowels[lv] == 0 {
                        uniqueVowels -= 1
                    }
                } else {
                    consonants -= 1
                }
                l += 1
            }

            while uniqueVowels == 5 && consonants == k {
                res += nextConsonant[r] - r
                let lv = vowelIndex(bytes[l])
                if lv != -1 {
                    vowels[lv] -= 1
                    if vowels[lv] == 0 {
                        uniqueVowels -= 1
                    }
                } else {
                    consonants -= 1
                }
                l += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_of_substrings(word: String, k: i32) -> i64 {
        fn vowel_index(b: u8) -> Option<usize> {
            match b {
                b'a' => Some(0),
                b'e' => Some(1),
                b'i' => Some(2),
                b'o' => Some(3),
                b'u' => Some(4),
                _ => None,
            }
        }

        let bytes = word.as_bytes();
        let n = bytes.len();
        let mut next_consonant = vec![n; n];
        let mut next_idx = n;
        for i in (0..n).rev() {
            next_consonant[i] = next_idx;
            if vowel_index(bytes[i]).is_none() {
                next_idx = i;
            }
        }

        let mut vowels = [0usize; 5];
        let mut unique_vowels = 0usize;
        let mut consonants = 0i32;
        let mut l = 0usize;
        let mut res = 0i64;

        for r in 0..n {
            if let Some(v) = vowel_index(bytes[r]) {
                if vowels[v] == 0 {
                    unique_vowels += 1;
                }
                vowels[v] += 1;
            } else {
                consonants += 1;
            }

            while consonants > k {
                if let Some(lv) = vowel_index(bytes[l]) {
                    vowels[lv] -= 1;
                    if vowels[lv] == 0 {
                        unique_vowels -= 1;
                    }
                } else {
                    consonants -= 1;
                }
                l += 1;
            }

            while unique_vowels == 5 && consonants == k {
                res += (next_consonant[r] - r) as i64;
                if let Some(lv) = vowel_index(bytes[l]) {
                    vowels[lv] -= 1;
                    if vowels[lv] == 0 {
                        unique_vowels -= 1;
                    }
                } else {
                    consonants -= 1;
                }
                l += 1;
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
     * @param {number} k
     * @return {number}
     */
    countOfSubstrings(word: string, k: number): number {
        const vowelIndex = (c: string): number => {
            if (c === 'a') return 0;
            if (c === 'e') return 1;
            if (c === 'i') return 2;
            if (c === 'o') return 3;
            if (c === 'u') return 4;
            return -1;
        };

        const n = word.length;
        const nextConsonant = new Int32Array(n);
        let nextIdx = n;
        for (let i = n - 1; i >= 0; i--) {
            nextConsonant[i] = nextIdx;
            if (vowelIndex(word[i]) === -1) {
                nextIdx = i;
            }
        }

        const vowels = [0, 0, 0, 0, 0];
        let uniqueVowels = 0;
        let consonants = 0;
        let l = 0;
        let res = 0;

        for (let r = 0; r < n; r++) {
            const v = vowelIndex(word[r]);
            if (v !== -1) {
                if (vowels[v]++ === 0) {
                    uniqueVowels++;
                }
            } else {
                consonants++;
            }

            while (consonants > k) {
                const lv = vowelIndex(word[l]);
                if (lv !== -1) {
                    if (--vowels[lv] === 0) {
                        uniqueVowels--;
                    }
                } else {
                    consonants--;
                }
                l++;
            }

            while (uniqueVowels === 5 && consonants === k) {
                res += nextConsonant[r] - r;
                const lv = vowelIndex(word[l]);
                if (lv !== -1) {
                    if (--vowels[lv] === 0) {
                        uniqueVowels--;
                    }
                } else {
                    consonants--;
                }
                l++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `word`.

---

## 2. Sliding Window (At Least K)

### Intuition

Counting substrings with **at least** `m` consonants (and all five vowels) is simpler than counting **exactly** `k` consonants because the condition is monotonic: once `[l, r]` has all five vowels and at least `m` consonants, extending `r` to any position in `[r, n - 1]` stays valid and yields `n - r` substrings starting at `l`.
Using inclusion-exclusion, the number of substrings with **exactly** `k` consonants equals `atLeast(k) - atLeast(k + 1)`.
This eliminates the `nextConsonant` array completely and reduces extra space to $O(1)$.

### Algorithm

1. Define a helper `atLeast(m)` that counts substrings containing every vowel and at least `m` consonants:
    - Initialize `vowels[5]`, `uniqueVowels = 0`, `consonants = 0`, `l = 0`, and 64-bit `res = 0`.
    - For `r` from `0` to `n - 1`:
        - Add `word[r]` to the window, updating `vowels` and `uniqueVowels` (or `consonants`).
        - While `uniqueVowels == 5` and `consonants >= m`:
            - Add `n - r` to `res`.
            - Remove `word[l]` from the window and increment `l`.
    - Return `res`.
2. Return `atLeast(k) - atLeast(k + 1)`.

::tabs-start

```python
class Solution:
    def countOfSubstrings(self, word: str, k: int) -> int:
        vowelMap = {'a': 0, 'e': 1, 'i': 2, 'o': 3, 'u': 4}
        n = len(word)

        def atLeast(m: int) -> int:
            vowels = [0] * 5
            uniqueVowels = 0
            consonants = 0
            l = 0
            res = 0

            for r in range(n):
                v = vowelMap.get(word[r], -1)
                if v != -1:
                    if vowels[v] == 0:
                        uniqueVowels += 1
                    vowels[v] += 1
                else:
                    consonants += 1

                while uniqueVowels == 5 and consonants >= m:
                    res += n - r
                    lv = vowelMap.get(word[l], -1)
                    if lv != -1:
                        vowels[lv] -= 1
                        if vowels[lv] == 0:
                            uniqueVowels -= 1
                    else:
                        consonants -= 1
                    l += 1

            return res

        return atLeast(k) - atLeast(k + 1)
```

```java
public class Solution {
    public long countOfSubstrings(String word, int k) {
        return atLeast(word, k) - atLeast(word, k + 1);
    }

    private long atLeast(String word, int m) {
        int n = word.length();
        int[] vowels = new int[5];
        int uniqueVowels = 0, consonants = 0, l = 0;
        long res = 0;

        for (int r = 0; r < n; r++) {
            int v = vowelIndex(word.charAt(r));
            if (v != -1) {
                if (vowels[v]++ == 0) {
                    uniqueVowels++;
                }
            } else {
                consonants++;
            }

            while (uniqueVowels == 5 && consonants >= m) {
                res += n - r;
                int lv = vowelIndex(word.charAt(l));
                if (lv != -1) {
                    if (--vowels[lv] == 0) {
                        uniqueVowels--;
                    }
                } else {
                    consonants--;
                }
                l++;
            }
        }

        return res;
    }

    private int vowelIndex(char c) {
        switch (c) {
            case 'a': return 0;
            case 'e': return 1;
            case 'i': return 2;
            case 'o': return 3;
            case 'u': return 4;
            default: return -1;
        }
    }
}
```

```cpp
class Solution {
public:
    long long countOfSubstrings(string word, int k) {
        auto vowelIndex = [](char c) -> int {
            switch (c) {
                case 'a': return 0;
                case 'e': return 1;
                case 'i': return 2;
                case 'o': return 3;
                case 'u': return 4;
                default: return -1;
            }
        };

        int n = word.size();
        auto atLeast = [&](int m) -> long long {
            int vowels[5] = {0, 0, 0, 0, 0};
            int uniqueVowels = 0, consonants = 0, l = 0;
            long long res = 0;

            for (int r = 0; r < n; r++) {
                int v = vowelIndex(word[r]);
                if (v != -1) {
                    if (vowels[v]++ == 0) {
                        uniqueVowels++;
                    }
                } else {
                    consonants++;
                }

                while (uniqueVowels == 5 && consonants >= m) {
                    res += n - r;
                    int lv = vowelIndex(word[l]);
                    if (lv != -1) {
                        if (--vowels[lv] == 0) {
                            uniqueVowels--;
                        }
                    } else {
                        consonants--;
                    }
                    l++;
                }
            }

            return res;
        };

        return atLeast(k) - atLeast(k + 1);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} word
     * @param {number} k
     * @return {number}
     */
    countOfSubstrings(word, k) {
        const vowelIndex = (c) => {
            if (c === 'a') return 0;
            if (c === 'e') return 1;
            if (c === 'i') return 2;
            if (c === 'o') return 3;
            if (c === 'u') return 4;
            return -1;
        };

        const n = word.length;
        const atLeast = (m) => {
            const vowels = [0, 0, 0, 0, 0];
            let uniqueVowels = 0;
            let consonants = 0;
            let l = 0;
            let res = 0;

            for (let r = 0; r < n; r++) {
                const v = vowelIndex(word[r]);
                if (v !== -1) {
                    if (vowels[v]++ === 0) {
                        uniqueVowels++;
                    }
                } else {
                    consonants++;
                }

                while (uniqueVowels === 5 && consonants >= m) {
                    res += n - r;
                    const lv = vowelIndex(word[l]);
                    if (lv !== -1) {
                        if (--vowels[lv] === 0) {
                            uniqueVowels--;
                        }
                    } else {
                        consonants--;
                    }
                    l++;
                }
            }

            return res;
        };

        return atLeast(k) - atLeast(k + 1);
    }
}
```

```csharp
public class Solution {
    public long CountOfSubstrings(string word, int k) {
        return AtLeast(word, k) - AtLeast(word, k + 1);
    }

    private long AtLeast(string word, int m) {
        int n = word.Length;
        int[] vowels = new int[5];
        int uniqueVowels = 0, consonants = 0, l = 0;
        long res = 0;

        for (int r = 0; r < n; r++) {
            int v = VowelIndex(word[r]);
            if (v != -1) {
                if (vowels[v]++ == 0) {
                    uniqueVowels++;
                }
            } else {
                consonants++;
            }

            while (uniqueVowels == 5 && consonants >= m) {
                res += n - r;
                int lv = VowelIndex(word[l]);
                if (lv != -1) {
                    if (--vowels[lv] == 0) {
                        uniqueVowels--;
                    }
                } else {
                    consonants--;
                }
                l++;
            }
        }

        return res;
    }

    private int VowelIndex(char c) {
        switch (c) {
            case 'a': return 0;
            case 'e': return 1;
            case 'i': return 2;
            case 'o': return 3;
            case 'u': return 4;
            default: return -1;
        }
    }
}
```

```go
func countOfSubstrings(word string, k int) int64 {
    vowelIndex := func(c byte) int {
        switch c {
        case 'a':
            return 0
        case 'e':
            return 1
        case 'i':
            return 2
        case 'o':
            return 3
        case 'u':
            return 4
        default:
            return -1
        }
    }

    n := len(word)
    atLeast := func(m int) int64 {
        vowels := [5]int{}
        uniqueVowels, consonants, l := 0, 0, 0
        var res int64

        for r := 0; r < n; r++ {
            v := vowelIndex(word[r])
            if v != -1 {
                if vowels[v] == 0 {
                    uniqueVowels++
                }
                vowels[v]++
            } else {
                consonants++
            }

            for uniqueVowels == 5 && consonants >= m {
                res += int64(n - r)
                lv := vowelIndex(word[l])
                if lv != -1 {
                    vowels[lv]--
                    if vowels[lv] == 0 {
                        uniqueVowels--
                    }
                } else {
                    consonants--
                }
                l++
            }
        }

        return res
    }

    return atLeast(k) - atLeast(k+1)
}
```

```kotlin
class Solution {
    fun countOfSubstrings(word: String, k: Int): Long {
        fun vowelIndex(c: Char): Int = when (c) {
            'a' -> 0
            'e' -> 1
            'i' -> 2
            'o' -> 3
            'u' -> 4
            else -> -1
        }

        val n = word.length
        fun atLeast(m: Int): Long {
            val vowels = IntArray(5)
            var uniqueVowels = 0
            var consonants = 0
            var l = 0
            var res = 0L

            for (r in 0 until n) {
                val v = vowelIndex(word[r])
                if (v != -1) {
                    if (vowels[v]++ == 0) {
                        uniqueVowels++
                    }
                } else {
                    consonants++
                }

                while (uniqueVowels == 5 && consonants >= m) {
                    res += (n - r).toLong()
                    val lv = vowelIndex(word[l])
                    if (lv != -1) {
                        if (--vowels[lv] == 0) {
                            uniqueVowels--
                        }
                    } else {
                        consonants--
                    }
                    l++
                }
            }

            return res
        }

        return atLeast(k) - atLeast(k + 1)
    }
}
```

```swift
class Solution {
    func countOfSubstrings(_ word: String, _ k: Int) -> Int {
        func vowelIndex(_ b: UInt8) -> Int {
            switch b {
            case 97: return 0
            case 101: return 1
            case 105: return 2
            case 111: return 3
            case 117: return 4
            default: return -1
            }
        }

        let bytes = Array(word.utf8)
        let n = bytes.count

        func atLeast(_ m: Int) -> Int {
            var vowels = [0, 0, 0, 0, 0]
            var uniqueVowels = 0
            var consonants = 0
            var l = 0
            var res = 0

            for r in 0..<n {
                let v = vowelIndex(bytes[r])
                if v != -1 {
                    if vowels[v] == 0 {
                        uniqueVowels += 1
                    }
                    vowels[v] += 1
                } else {
                    consonants += 1
                }

                while uniqueVowels == 5 && consonants >= m {
                    res += n - r
                    let lv = vowelIndex(bytes[l])
                    if lv != -1 {
                        vowels[lv] -= 1
                        if vowels[lv] == 0 {
                            uniqueVowels -= 1
                        }
                    } else {
                        consonants -= 1
                    }
                    l += 1
                }
            }

            return res
        }

        return atLeast(k) - atLeast(k + 1)
    }
}
```

```rust
impl Solution {
    pub fn count_of_substrings(word: String, k: i32) -> i64 {
        fn vowel_index(b: u8) -> Option<usize> {
            match b {
                b'a' => Some(0),
                b'e' => Some(1),
                b'i' => Some(2),
                b'o' => Some(3),
                b'u' => Some(4),
                _ => None,
            }
        }

        let bytes = word.as_bytes();
        let n = bytes.len();

        let at_least = |m: i32| -> i64 {
            let mut vowels = [0usize; 5];
            let mut unique_vowels = 0usize;
            let mut consonants = 0i32;
            let mut l = 0usize;
            let mut res = 0i64;

            for r in 0..n {
                if let Some(v) = vowel_index(bytes[r]) {
                    if vowels[v] == 0 {
                        unique_vowels += 1;
                    }
                    vowels[v] += 1;
                } else {
                    consonants += 1;
                }

                while unique_vowels == 5 && consonants >= m {
                    res += (n - r) as i64;
                    if let Some(lv) = vowel_index(bytes[l]) {
                        vowels[lv] -= 1;
                        if vowels[lv] == 0 {
                            unique_vowels -= 1;
                        }
                    } else {
                        consonants -= 1;
                    }
                    l += 1;
                }
            }

            res
        };

        at_least(k) - at_least(k + 1)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} word
     * @param {number} k
     * @return {number}
     */
    countOfSubstrings(word: string, k: number): number {
        const vowelIndex = (c: string): number => {
            if (c === 'a') return 0;
            if (c === 'e') return 1;
            if (c === 'i') return 2;
            if (c === 'o') return 3;
            if (c === 'u') return 4;
            return -1;
        };

        const n = word.length;
        const atLeast = (m: number): number => {
            const vowels = [0, 0, 0, 0, 0];
            let uniqueVowels = 0;
            let consonants = 0;
            let l = 0;
            let res = 0;

            for (let r = 0; r < n; r++) {
                const v = vowelIndex(word[r]);
                if (v !== -1) {
                    if (vowels[v]++ === 0) {
                        uniqueVowels++;
                    }
                } else {
                    consonants++;
                }

                while (uniqueVowels === 5 && consonants >= m) {
                    res += n - r;
                    const lv = vowelIndex(word[l]);
                    if (lv !== -1) {
                        if (--vowels[lv] === 0) {
                            uniqueVowels--;
                        }
                    } else {
                        consonants--;
                    }
                    l++;
                }
            }

            return res;
        };

        return atLeast(k) - atLeast(k + 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `word`.

---

## 3. Sliding Window (Three Pointers)

### Intuition

We can combine both passes into a single pass by tracking the exact range of valid starting indices `s` for every right endpoint `r`.
Let `last[0..4]` store the most recent index of each vowel; a substring `word[s..r]` contains all five vowels if and only if `s <= min(last)`.
Meanwhile, maintain two left pointers: `l1` is the smallest index where `word[l1..r]` has at most `k` consonants, and `l2` is the smallest index where `word[l2..r]` has fewer than `k` consonants (when `k == 0`, no starting index has fewer than `0` consonants, so the upper bound is `r`).
A starting index `s` yields exactly `k` consonants if and only if `l1 <= s <= upper` (where `upper = r` if `k == 0`, else `l2 - 1`).
Intersecting both conditions gives the valid start range `[l1, min(upper, min(last))]`, contributing `max(0, min(upper, min(last)) - l1 + 1)` substrings ending at `r`.

### Algorithm

1. Initialize `last = [-1, -1, -1, -1, -1]`, left pointers `l1 = 0, l2 = 0`, consonant counts `c1 = 0, c2 = 0`, and 64-bit `res = 0`.
2. For each `r` from `0` to `n - 1`:
    - If `word[r]` is vowel `v`, set `last[v] = r`; otherwise increment both `c1` and `c2`.
    - While `c1 > k`, decrement `c1` if `word[l1]` is a consonant, and increment `l1`.
    - If `k > 0`, while `c2 >= k`, decrement `c2` if `word[l2]` is a consonant, and increment `l2`.
    - Compute `minLast = min(last)` and `upper = r` if `k == 0` else `l2 - 1`.
    - Let `rightBound = min(upper, minLast)`. If `rightBound >= l1`, add `rightBound - l1 + 1` to `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def countOfSubstrings(self, word: str, k: int) -> int:
        vowelMap = {'a': 0, 'e': 1, 'i': 2, 'o': 3, 'u': 4}
        last = [-1] * 5
        l1 = l2 = 0
        c1 = c2 = 0
        res = 0

        for r, ch in enumerate(word):
            v = vowelMap.get(ch, -1)
            if v != -1:
                last[v] = r
            else:
                c1 += 1
                c2 += 1

            while c1 > k:
                if word[l1] not in vowelMap:
                    c1 -= 1
                l1 += 1

            if k > 0:
                while c2 >= k:
                    if word[l2] not in vowelMap:
                        c2 -= 1
                    l2 += 1

            upper = r if k == 0 else l2 - 1
            rightBound = min(upper, min(last))
            if rightBound >= l1:
                res += rightBound - l1 + 1

        return res
```

```java
public class Solution {
    public long countOfSubstrings(String word, int k) {
        int[] last = { -1, -1, -1, -1, -1 };
        int l1 = 0, l2 = 0, c1 = 0, c2 = 0;
        long res = 0;

        for (int r = 0; r < word.length(); r++) {
            int v = vowelIndex(word.charAt(r));
            if (v != -1) {
                last[v] = r;
            } else {
                c1++;
                c2++;
            }

            while (c1 > k) {
                if (vowelIndex(word.charAt(l1)) == -1) {
                    c1--;
                }
                l1++;
            }

            if (k > 0) {
                while (c2 >= k) {
                    if (vowelIndex(word.charAt(l2)) == -1) {
                        c2--;
                    }
                    l2++;
                }
            }

            int minLast = last[0];
            for (int i = 1; i < 5; i++) {
                minLast = Math.min(minLast, last[i]);
            }

            int upper = (k == 0) ? r : l2 - 1;
            int rightBound = Math.min(upper, minLast);
            if (rightBound >= l1) {
                res += rightBound - l1 + 1;
            }
        }

        return res;
    }

    private int vowelIndex(char c) {
        switch (c) {
            case 'a': return 0;
            case 'e': return 1;
            case 'i': return 2;
            case 'o': return 3;
            case 'u': return 4;
            default: return -1;
        }
    }
}
```

```cpp
class Solution {
public:
    long long countOfSubstrings(string word, int k) {
        auto vowelIndex = [](char c) -> int {
            switch (c) {
                case 'a': return 0;
                case 'e': return 1;
                case 'i': return 2;
                case 'o': return 3;
                case 'u': return 4;
                default: return -1;
            }
        };

        int last[5] = {-1, -1, -1, -1, -1};
        int l1 = 0, l2 = 0, c1 = 0, c2 = 0;
        long long res = 0;

        for (int r = 0; r < (int)word.size(); r++) {
            int v = vowelIndex(word[r]);
            if (v != -1) {
                last[v] = r;
            } else {
                c1++;
                c2++;
            }

            while (c1 > k) {
                if (vowelIndex(word[l1]) == -1) {
                    c1--;
                }
                l1++;
            }

            if (k > 0) {
                while (c2 >= k) {
                    if (vowelIndex(word[l2]) == -1) {
                        c2--;
                    }
                    l2++;
                }
            }

            int minLast = min({last[0], last[1], last[2], last[3], last[4]});
            int upper = (k == 0) ? r : l2 - 1;
            int rightBound = min(upper, minLast);
            if (rightBound >= l1) {
                res += rightBound - l1 + 1;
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
     * @param {number} k
     * @return {number}
     */
    countOfSubstrings(word, k) {
        const vowelIndex = (c) => {
            if (c === 'a') return 0;
            if (c === 'e') return 1;
            if (c === 'i') return 2;
            if (c === 'o') return 3;
            if (c === 'u') return 4;
            return -1;
        };

        const last = [-1, -1, -1, -1, -1];
        let l1 = 0;
        let l2 = 0;
        let c1 = 0;
        let c2 = 0;
        let res = 0;

        for (let r = 0; r < word.length; r++) {
            const v = vowelIndex(word[r]);
            if (v !== -1) {
                last[v] = r;
            } else {
                c1++;
                c2++;
            }

            while (c1 > k) {
                if (vowelIndex(word[l1]) === -1) {
                    c1--;
                }
                l1++;
            }

            if (k > 0) {
                while (c2 >= k) {
                    if (vowelIndex(word[l2]) === -1) {
                        c2--;
                    }
                    l2++;
                }
            }

            const minLast = Math.min(last[0], last[1], last[2], last[3], last[4]);
            const upper = k === 0 ? r : l2 - 1;
            const rightBound = Math.min(upper, minLast);
            if (rightBound >= l1) {
                res += rightBound - l1 + 1;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long CountOfSubstrings(string word, int k) {
        int[] last = { -1, -1, -1, -1, -1 };
        int l1 = 0, l2 = 0, c1 = 0, c2 = 0;
        long res = 0;

        for (int r = 0; r < word.Length; r++) {
            int v = VowelIndex(word[r]);
            if (v != -1) {
                last[v] = r;
            } else {
                c1++;
                c2++;
            }

            while (c1 > k) {
                if (VowelIndex(word[l1]) == -1) {
                    c1--;
                }
                l1++;
            }

            if (k > 0) {
                while (c2 >= k) {
                    if (VowelIndex(word[l2]) == -1) {
                        c2--;
                    }
                    l2++;
                }
            }

            int minLast = last[0];
            for (int i = 1; i < 5; i++) {
                if (last[i] < minLast) {
                    minLast = last[i];
                }
            }

            int upper = (k == 0) ? r : l2 - 1;
            int rightBound = Math.Min(upper, minLast);
            if (rightBound >= l1) {
                res += rightBound - l1 + 1;
            }
        }

        return res;
    }

    private int VowelIndex(char c) {
        switch (c) {
            case 'a': return 0;
            case 'e': return 1;
            case 'i': return 2;
            case 'o': return 3;
            case 'u': return 4;
            default: return -1;
        }
    }
}
```

```go
func countOfSubstrings(word string, k int) int64 {
    vowelIndex := func(c byte) int {
        switch c {
        case 'a':
            return 0
        case 'e':
            return 1
        case 'i':
            return 2
        case 'o':
            return 3
        case 'u':
            return 4
        default:
            return -1
        }
    }

    last := [5]int{-1, -1, -1, -1, -1}
    l1, l2, c1, c2 := 0, 0, 0, 0
    var res int64

    for r := 0; r < len(word); r++ {
        v := vowelIndex(word[r])
        if v != -1 {
            last[v] = r
        } else {
            c1++
            c2++
        }

        for c1 > k {
            if vowelIndex(word[l1]) == -1 {
                c1--
            }
            l1++
        }

        if k > 0 {
            for c2 >= k {
                if vowelIndex(word[l2]) == -1 {
                    c2--
                }
                l2++
            }
        }

        minLast := last[0]
        for i := 1; i < 5; i++ {
            if last[i] < minLast {
                minLast = last[i]
            }
        }

        upper := l2 - 1
        if k == 0 {
            upper = r
        }
        rightBound := upper
        if minLast < rightBound {
            rightBound = minLast
        }
        if rightBound >= l1 {
            res += int64(rightBound - l1 + 1)
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun countOfSubstrings(word: String, k: Int): Long {
        fun vowelIndex(c: Char): Int = when (c) {
            'a' -> 0
            'e' -> 1
            'i' -> 2
            'o' -> 3
            'u' -> 4
            else -> -1
        }

        val last = IntArray(5) { -1 }
        var l1 = 0
        var l2 = 0
        var c1 = 0
        var c2 = 0
        var res = 0L

        for (r in word.indices) {
            val v = vowelIndex(word[r])
            if (v != -1) {
                last[v] = r
            } else {
                c1++
                c2++
            }

            while (c1 > k) {
                if (vowelIndex(word[l1]) == -1) {
                    c1--
                }
                l1++
            }

            if (k > 0) {
                while (c2 >= k) {
                    if (vowelIndex(word[l2]) == -1) {
                        c2--
                    }
                    l2++
                }
            }

            var minLast = last[0]
            for (i in 1 until 5) {
                minLast = minOf(minLast, last[i])
            }

            val upper = if (k == 0) r else l2 - 1
            val rightBound = minOf(upper, minLast)
            if (rightBound >= l1) {
                res += (rightBound - l1 + 1).toLong()
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func countOfSubstrings(_ word: String, _ k: Int) -> Int {
        func vowelIndex(_ b: UInt8) -> Int {
            switch b {
            case 97: return 0
            case 101: return 1
            case 105: return 2
            case 111: return 3
            case 117: return 4
            default: return -1
            }
        }

        let bytes = Array(word.utf8)
        var last = [-1, -1, -1, -1, -1]
        var l1 = 0
        var l2 = 0
        var c1 = 0
        var c2 = 0
        var res = 0

        for r in 0..<bytes.count {
            let v = vowelIndex(bytes[r])
            if v != -1 {
                last[v] = r
            } else {
                c1 += 1
                c2 += 1
            }

            while c1 > k {
                if vowelIndex(bytes[l1]) == -1 {
                    c1 -= 1
                }
                l1 += 1
            }

            if k > 0 {
                while c2 >= k {
                    if vowelIndex(bytes[l2]) == -1 {
                        c2 -= 1
                    }
                    l2 += 1
                }
            }

            var minLast = last[0]
            for i in 1..<5 {
                minLast = min(minLast, last[i])
            }

            let upper = k == 0 ? r : l2 - 1
            let rightBound = min(upper, minLast)
            if rightBound >= l1 {
                res += rightBound - l1 + 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_of_substrings(word: String, k: i32) -> i64 {
        fn vowel_index(b: u8) -> Option<usize> {
            match b {
                b'a' => Some(0),
                b'e' => Some(1),
                b'i' => Some(2),
                b'o' => Some(3),
                b'u' => Some(4),
                _ => None,
            }
        }

        let bytes = word.as_bytes();
        let mut last = [-1i32; 5];
        let mut l1 = 0usize;
        let mut l2 = 0usize;
        let mut c1 = 0i32;
        let mut c2 = 0i32;
        let mut res = 0i64;

        for r in 0..bytes.len() {
            if let Some(v) = vowel_index(bytes[r]) {
                last[v] = r as i32;
            } else {
                c1 += 1;
                c2 += 1;
            }

            while c1 > k {
                if vowel_index(bytes[l1]).is_none() {
                    c1 -= 1;
                }
                l1 += 1;
            }

            if k > 0 {
                while c2 >= k {
                    if vowel_index(bytes[l2]).is_none() {
                        c2 -= 1;
                    }
                    l2 += 1;
                }
            }

            let min_last = *last.iter().min().unwrap();
            let upper = if k == 0 { r as i32 } else { l2 as i32 - 1 };
            let right_bound = upper.min(min_last);
            if right_bound >= l1 as i32 {
                res += (right_bound - l1 as i32 + 1) as i64;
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
     * @param {number} k
     * @return {number}
     */
    countOfSubstrings(word: string, k: number): number {
        const vowelIndex = (c: string): number => {
            if (c === 'a') return 0;
            if (c === 'e') return 1;
            if (c === 'i') return 2;
            if (c === 'o') return 3;
            if (c === 'u') return 4;
            return -1;
        };

        const last = [-1, -1, -1, -1, -1];
        let l1 = 0;
        let l2 = 0;
        let c1 = 0;
        let c2 = 0;
        let res = 0;

        for (let r = 0; r < word.length; r++) {
            const v = vowelIndex(word[r]);
            if (v !== -1) {
                last[v] = r;
            } else {
                c1++;
                c2++;
            }

            while (c1 > k) {
                if (vowelIndex(word[l1]) === -1) {
                    c1--;
                }
                l1++;
            }

            if (k > 0) {
                while (c2 >= k) {
                    if (vowelIndex(word[l2]) === -1) {
                        c2--;
                    }
                    l2++;
                }
            }

            const minLast = Math.min(last[0], last[1], last[2], last[3], last[4]);
            const upper = k === 0 ? r : l2 - 1;
            const rightBound = Math.min(upper, minLast);
            if (rightBound >= l1) {
                res += rightBound - l1 + 1;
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

> Where $n$ is the length of `word`.

---

## Common Pitfalls

### Integer Overflow When Counting Substrings

For `word` of length $2 \times 10^5$ consisting purely of vowels with `k = 0`, the answer can reach roughly $2 \times 10^{10}$, which overflows a 32-bit signed integer. Always use a 64-bit integer (`long`, `long long`, `int64`, `i64`, or `Long`) for the result counter.

### Counting Only One Substring Per Valid Window Instead of Extending Through Trailing Vowels

In a direct sliding window, stopping after adding `1` when `[l, r]` has all five vowels and `k` consonants misses every longer valid substring formed by trailing vowels after `r`. Either multiply/add by `nextConsonant[r] - r`, use `atLeast(k) - atLeast(k + 1)`, or compute the full range of valid left endpoints for each `r`.
