## 1. Brute Force

::tabs-start

```python
class Solution:
    def numberOfSubstrings(self, s: str) -> int:
        n = len(s)
        res = 0
        for i in range(n):
            for j in range(i, n):
                if s[i] == s[j]:
                    res += 1
        return res
```

```java
public class Solution {
    public long numberOfSubstrings(String s) {
        int n = s.length();
        long res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                if (s.charAt(i) == s.charAt(j)) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    long long numberOfSubstrings(string s) {
        int n = s.size();
        long long res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                if (s[i] == s[j]) {
                    res++;
                }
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
    numberOfSubstrings(s) {
        const n = s.length;
        let res = 0;
        for (let i = 0; i < n; i++) {
            for (let j = i; j < n; j++) {
                if (s[i] === s[j]) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public long NumberOfSubstrings(string s) {
        int n = s.Length;
        long res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                if (s[i] == s[j]) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

```go
func numberOfSubstrings(s string) int64 {
    n := len(s)
    var res int64
    for i := 0; i < n; i++ {
        for j := i; j < n; j++ {
            if s[i] == s[j] {
                res++
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun numberOfSubstrings(s: String): Long {
        val n = s.length
        var res = 0L
        for (i in 0 until n) {
            for (j in i until n) {
                if (s[i] == s[j]) {
                    res++
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func numberOfSubstrings(_ s: String) -> Int {
        let chars = Array(s.utf8)
        let n = chars.count
        var res = 0
        for i in 0..<n {
            for j in i..<n {
                if chars[i] == chars[j] {
                    res += 1
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_substrings(s: String) -> i64 {
        let b = s.as_bytes();
        let n = b.len();
        let mut res: i64 = 0;
        for i in 0..n {
            for j in i..n {
                if b[i] == b[j] {
                    res += 1;
                }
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
    numberOfSubstrings(s: string): number {
        const n = s.length;
        let res = 0;
        for (let i = 0; i < n; i++) {
            for (let j = i; j < n; j++) {
                if (s[i] === s[j]) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(1)$

---

## 2. Prefix Count

::tabs-start

```python
class Solution:
    def numberOfSubstrings(self, s: str) -> int:
        count = [0] * 26
        res = 0
        for c in s:
            count[ord(c) - ord("a")] += 1
            res += count[ord(c) - ord("a")]
        return res
```

```java
public class Solution {
    public long numberOfSubstrings(String s) {
        long[] count = new long[26];
        long res = 0;
        for (char c : s.toCharArray()) {
            count[c - 'a']++;
            res += count[c - 'a'];
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    long long numberOfSubstrings(string s) {
        long long count[26] = {};
        long long res = 0;
        for (char c : s) {
            count[c - 'a']++;
            res += count[c - 'a'];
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
    numberOfSubstrings(s) {
        const count = new Array(26).fill(0);
        let res = 0;
        for (let i = 0; i < s.length; i++) {
            const c = s.charCodeAt(i) - 97;
            count[c]++;
            res += count[c];
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public long NumberOfSubstrings(string s) {
        long[] count = new long[26];
        long res = 0;
        foreach (char c in s) {
            count[c - 'a']++;
            res += count[c - 'a'];
        }
        return res;
    }
}
```

```go
func numberOfSubstrings(s string) int64 {
    count := [26]int64{}
    var res int64
    for i := 0; i < len(s); i++ {
        c := s[i] - 'a'
        count[c]++
        res += count[c]
    }
    return res
}
```

```kotlin
class Solution {
    fun numberOfSubstrings(s: String): Long {
        val count = LongArray(26)
        var res = 0L
        for (c in s) {
            count[c - 'a']++
            res += count[c - 'a']
        }
        return res
    }
}
```

```swift
class Solution {
    func numberOfSubstrings(_ s: String) -> Int {
        var count = [Int](repeating: 0, count: 26)
        var res = 0
        for c in s.utf8 {
            let idx = Int(c - 97)
            count[idx] += 1
            res += count[idx]
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_substrings(s: String) -> i64 {
        let mut count = [0i64; 26];
        let mut res: i64 = 0;
        for &b in s.as_bytes() {
            let c = (b - b'a') as usize;
            count[c] += 1;
            res += count[c];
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
    numberOfSubstrings(s: string): number {
        const count: number[] = new Array(26).fill(0);
        let res = 0;
        for (let i = 0; i < s.length; i++) {
            const c = s.charCodeAt(i) - 97;
            count[c]++;
            res += count[c];
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$ since we have at most $26$ different characters.

---

## 3. Math

::tabs-start

```python
class Solution:
    def numberOfSubstrings(self, s: str) -> int:
        count = [0] * 26
        for c in s:
            count[ord(c) - ord("a")] += 1

        res = 0
        for f in count:
            res += f * (f + 1) // 2
        return res
```

```java
public class Solution {
    public long numberOfSubstrings(String s) {
        long[] count = new long[26];
        for (char c : s.toCharArray()) {
            count[c - 'a']++;
        }

        long res = 0;
        for (long f : count) {
            res += f * (f + 1) / 2;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    long long numberOfSubstrings(string s) {
        long long count[26] = {};
        for (char c : s) {
            count[c - 'a']++;
        }

        long long res = 0;
        for (long long f : count) {
            res += f * (f + 1) / 2;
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
    numberOfSubstrings(s) {
        const count = new Array(26).fill(0);
        for (let i = 0; i < s.length; i++) {
            count[s.charCodeAt(i) - 97]++;
        }

        let res = 0;
        for (const f of count) {
            res += (f * (f + 1)) / 2;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public long NumberOfSubstrings(string s) {
        long[] count = new long[26];
        foreach (char c in s) {
            count[c - 'a']++;
        }

        long res = 0;
        foreach (long f in count) {
            res += f * (f + 1) / 2;
        }
        return res;
    }
}
```

```go
func numberOfSubstrings(s string) int64 {
    count := [26]int64{}
    for i := 0; i < len(s); i++ {
        count[s[i]-'a']++
    }

    var res int64
    for _, f := range count {
        res += f * (f + 1) / 2
    }
    return res
}
```

```kotlin
class Solution {
    fun numberOfSubstrings(s: String): Long {
        val count = LongArray(26)
        for (c in s) {
            count[c - 'a']++
        }

        var res = 0L
        for (f in count) {
            res += f * (f + 1) / 2
        }
        return res
    }
}
```

```swift
class Solution {
    func numberOfSubstrings(_ s: String) -> Int {
        var count = [Int](repeating: 0, count: 26)
        for c in s.utf8 {
            count[Int(c - 97)] += 1
        }

        var res = 0
        for f in count {
            res += f * (f + 1) / 2
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_substrings(s: String) -> i64 {
        let mut count = [0i64; 26];
        for &b in s.as_bytes() {
            count[(b - b'a') as usize] += 1;
        }

        let mut res: i64 = 0;
        for &f in &count {
            res += f * (f + 1) / 2;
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
    numberOfSubstrings(s: string): number {
        const count: number[] = new Array(26).fill(0);
        for (let i = 0; i < s.length; i++) {
            count[s.charCodeAt(i) - 97]++;
        }

        let res = 0;
        for (const f of count) {
            res += (f * (f + 1)) / 2;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$ since we have at most $26$ different characters.
