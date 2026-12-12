## 1. Brute Force

::tabs-start

```python
class Solution:
    def equalDigitFrequency(self, s: str) -> int:
        n = len(s)
        seen = set()
        for i in range(n):
            for j in range(i, n):
                count = [0] * 10
                for k in range(i, j + 1):
                    count[int(s[k])] += 1
                maxFreq = max(count)
                if all(c == 0 or c == maxFreq for c in count):
                    seen.add(s[i:j + 1])
        return len(seen)
```

```java
public class Solution {
    public int equalDigitFrequency(String s) {
        int n = s.length();
        Set<String> seen = new HashSet<>();
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                int[] count = new int[10];
                for (int k = i; k <= j; k++) {
                    count[s.charAt(k) - '0']++;
                }
                if (isValid(count)) {
                    seen.add(s.substring(i, j + 1));
                }
            }
        }
        return seen.size();
    }

    private boolean isValid(int[] count) {
        int maxFreq = 0;
        for (int c : count) {
            maxFreq = Math.max(maxFreq, c);
        }
        for (int c : count) {
            if (c != 0 && c != maxFreq) {
                return false;
            }
        }
        return true;
    }
}
```

```cpp
class Solution {
    bool isValid(vector<int>& count) {
        int maxFreq = *max_element(count.begin(), count.end());
        for (int c : count) {
            if (c != 0 && c != maxFreq) {
                return false;
            }
        }
        return true;
    }

public:
    int equalDigitFrequency(string s) {
        int n = s.size();
        unordered_set<string> seen;
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                vector<int> count(10, 0);
                for (int k = i; k <= j; k++) {
                    count[s[k] - '0']++;
                }
                if (isValid(count)) {
                    seen.insert(s.substr(i, j - i + 1));
                }
            }
        }
        return seen.size();
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    equalDigitFrequency(s) {
        const n = s.length;
        const seen = new Set();
        for (let i = 0; i < n; i++) {
            for (let j = i; j < n; j++) {
                const count = new Array(10).fill(0);
                for (let k = i; k <= j; k++) {
                    count[s.charCodeAt(k) - 48]++;
                }
                const maxFreq = Math.max(...count);
                if (count.every((c) => c === 0 || c === maxFreq)) {
                    seen.add(s.slice(i, j + 1));
                }
            }
        }
        return seen.size;
    }
}
```

```csharp
public class Solution {
    public int EqualDigitFrequency(string s) {
        int n = s.Length;
        var seen = new HashSet<string>();
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                int[] count = new int[10];
                for (int k = i; k <= j; k++) {
                    count[s[k] - '0']++;
                }
                if (IsValid(count)) {
                    seen.Add(s.Substring(i, j - i + 1));
                }
            }
        }
        return seen.Count;
    }

    private bool IsValid(int[] count) {
        int maxFreq = 0;
        foreach (int c in count) {
            maxFreq = Math.Max(maxFreq, c);
        }
        foreach (int c in count) {
            if (c != 0 && c != maxFreq) {
                return false;
            }
        }
        return true;
    }
}
```

```go
func equalDigitFrequency(s string) int {
    n := len(s)
    seen := map[string]bool{}
    for i := 0; i < n; i++ {
        for j := i; j < n; j++ {
            count := [10]int{}
            for k := i; k <= j; k++ {
                count[s[k]-'0']++
            }
            if isValid(count) {
                seen[s[i:j+1]] = true
            }
        }
    }
    return len(seen)
}

func isValid(count [10]int) bool {
    maxFreq := 0
    for _, c := range count {
        maxFreq = max(maxFreq, c)
    }
    for _, c := range count {
        if c != 0 && c != maxFreq {
            return false
        }
    }
    return true
}
```

```kotlin
class Solution {
    fun equalDigitFrequency(s: String): Int {
        val n = s.length
        val seen = HashSet<String>()
        for (i in 0 until n) {
            for (j in i until n) {
                val count = IntArray(10)
                for (k in i..j) {
                    count[s[k] - '0']++
                }
                val maxFreq = count.max()
                if (count.all { it == 0 || it == maxFreq }) {
                    seen.add(s.substring(i, j + 1))
                }
            }
        }
        return seen.size
    }
}
```

```swift
class Solution {
    func equalDigitFrequency(_ s: String) -> Int {
        let chars = Array(s.utf8)
        let n = chars.count
        var seen = Set<[UInt8]>()
        for i in 0..<n {
            for j in i..<n {
                var count = [Int](repeating: 0, count: 10)
                for k in i...j {
                    count[Int(chars[k] - 48)] += 1
                }
                let maxFreq = count.max()!
                if count.allSatisfy({ $0 == 0 || $0 == maxFreq }) {
                    seen.insert(Array(chars[i...j]))
                }
            }
        }
        return seen.count
    }
}
```

```rust
use std::collections::HashSet;

impl Solution {
    pub fn equal_digit_frequency(s: String) -> i32 {
        let b = s.as_bytes();
        let n = b.len();
        let mut seen = HashSet::new();
        for i in 0..n {
            for j in i..n {
                let mut count = [0; 10];
                for k in i..=j {
                    count[(b[k] - b'0') as usize] += 1;
                }
                let max_freq = *count.iter().max().unwrap();
                if count.iter().all(|&c| c == 0 || c == max_freq) {
                    seen.insert(&s[i..=j]);
                }
            }
        }
        seen.len() as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    equalDigitFrequency(s: string): number {
        const n = s.length;
        const seen = new Set<string>();
        for (let i = 0; i < n; i++) {
            for (let j = i; j < n; j++) {
                const count: number[] = new Array(10).fill(0);
                for (let k = i; k <= j; k++) {
                    count[s.charCodeAt(k) - 48]++;
                }
                const maxFreq = Math.max(...count);
                if (count.every((c) => c === 0 || c === maxFreq)) {
                    seen.add(s.slice(i, j + 1));
                }
            }
        }
        return seen.size;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 3)$
- Space complexity: $O(n ^ 3)$

---

## 2. Hash Set

::tabs-start

```python
class Solution:
    def equalDigitFrequency(self, s: str) -> int:
        n = len(s)
        seen = set()
        for i in range(n):
            count = [0] * 10
            unique = maxFreq = 0
            for j in range(i, n):
                d = int(s[j])
                if count[d] == 0:
                    unique += 1
                count[d] += 1
                maxFreq = max(maxFreq, count[d])
                if unique * maxFreq == j - i + 1:
                    seen.add(s[i:j + 1])
        return len(seen)
```

```java
public class Solution {
    public int equalDigitFrequency(String s) {
        int n = s.length();
        Set<String> seen = new HashSet<>();
        for (int i = 0; i < n; i++) {
            int[] count = new int[10];
            int unique = 0, maxFreq = 0;
            for (int j = i; j < n; j++) {
                int d = s.charAt(j) - '0';
                if (count[d] == 0) {
                    unique++;
                }
                count[d]++;
                maxFreq = Math.max(maxFreq, count[d]);
                if (unique * maxFreq == j - i + 1) {
                    seen.add(s.substring(i, j + 1));
                }
            }
        }
        return seen.size();
    }
}
```

```cpp
class Solution {
public:
    int equalDigitFrequency(string s) {
        int n = s.size();
        unordered_set<string> seen;
        for (int i = 0; i < n; i++) {
            int count[10] = {};
            int unique = 0, maxFreq = 0;
            for (int j = i; j < n; j++) {
                int d = s[j] - '0';
                if (count[d] == 0) {
                    unique++;
                }
                count[d]++;
                maxFreq = max(maxFreq, count[d]);
                if (unique * maxFreq == j - i + 1) {
                    seen.insert(s.substr(i, j - i + 1));
                }
            }
        }
        return seen.size();
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    equalDigitFrequency(s) {
        const n = s.length;
        const seen = new Set();
        for (let i = 0; i < n; i++) {
            const count = new Array(10).fill(0);
            let unique = 0, maxFreq = 0;
            for (let j = i; j < n; j++) {
                const d = s.charCodeAt(j) - 48;
                if (count[d] === 0) {
                    unique++;
                }
                count[d]++;
                maxFreq = Math.max(maxFreq, count[d]);
                if (unique * maxFreq === j - i + 1) {
                    seen.add(s.slice(i, j + 1));
                }
            }
        }
        return seen.size;
    }
}
```

```csharp
public class Solution {
    public int EqualDigitFrequency(string s) {
        int n = s.Length;
        var seen = new HashSet<string>();
        for (int i = 0; i < n; i++) {
            int[] count = new int[10];
            int unique = 0, maxFreq = 0;
            for (int j = i; j < n; j++) {
                int d = s[j] - '0';
                if (count[d] == 0) {
                    unique++;
                }
                count[d]++;
                maxFreq = Math.Max(maxFreq, count[d]);
                if (unique * maxFreq == j - i + 1) {
                    seen.Add(s.Substring(i, j - i + 1));
                }
            }
        }
        return seen.Count;
    }
}
```

```go
func equalDigitFrequency(s string) int {
    n := len(s)
    seen := map[string]bool{}
    for i := 0; i < n; i++ {
        count := [10]int{}
        unique, maxFreq := 0, 0
        for j := i; j < n; j++ {
            d := s[j] - '0'
            if count[d] == 0 {
                unique++
            }
            count[d]++
            maxFreq = max(maxFreq, count[d])
            if unique*maxFreq == j-i+1 {
                seen[s[i:j+1]] = true
            }
        }
    }
    return len(seen)
}
```

```kotlin
class Solution {
    fun equalDigitFrequency(s: String): Int {
        val n = s.length
        val seen = HashSet<String>()
        for (i in 0 until n) {
            val count = IntArray(10)
            var unique = 0
            var maxFreq = 0
            for (j in i until n) {
                val d = s[j] - '0'
                if (count[d] == 0) {
                    unique++
                }
                count[d]++
                maxFreq = maxOf(maxFreq, count[d])
                if (unique * maxFreq == j - i + 1) {
                    seen.add(s.substring(i, j + 1))
                }
            }
        }
        return seen.size
    }
}
```

```swift
class Solution {
    func equalDigitFrequency(_ s: String) -> Int {
        let chars = Array(s.utf8)
        let n = chars.count
        var seen = Set<[UInt8]>()
        for i in 0..<n {
            var count = [Int](repeating: 0, count: 10)
            var unique = 0, maxFreq = 0
            for j in i..<n {
                let d = Int(chars[j] - 48)
                if count[d] == 0 {
                    unique += 1
                }
                count[d] += 1
                maxFreq = max(maxFreq, count[d])
                if unique * maxFreq == j - i + 1 {
                    seen.insert(Array(chars[i...j]))
                }
            }
        }
        return seen.count
    }
}
```

```rust
use std::collections::HashSet;

impl Solution {
    pub fn equal_digit_frequency(s: String) -> i32 {
        let b = s.as_bytes();
        let n = b.len();
        let mut seen = HashSet::new();
        for i in 0..n {
            let mut count = [0usize; 10];
            let (mut unique, mut max_freq) = (0, 0);
            for j in i..n {
                let d = (b[j] - b'0') as usize;
                if count[d] == 0 {
                    unique += 1;
                }
                count[d] += 1;
                max_freq = max_freq.max(count[d]);
                if unique * max_freq == j - i + 1 {
                    seen.insert(&s[i..=j]);
                }
            }
        }
        seen.len() as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    equalDigitFrequency(s: string): number {
        const n = s.length;
        const seen = new Set<string>();
        for (let i = 0; i < n; i++) {
            const count: number[] = new Array(10).fill(0);
            let unique = 0,
                maxFreq = 0;
            for (let j = i; j < n; j++) {
                const d = s.charCodeAt(j) - 48;
                if (count[d] === 0) {
                    unique++;
                }
                count[d]++;
                maxFreq = Math.max(maxFreq, count[d]);
                if (unique * maxFreq === j - i + 1) {
                    seen.add(s.slice(i, j + 1));
                }
            }
        }
        return seen.size;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 3)$
- Space complexity: $O(n ^ 3)$

---

## 3. Rolling Hash

::tabs-start

```python
class Solution:
    def equalDigitFrequency(self, s: str) -> int:
        MOD = 100000000000031
        n = len(s)
        seen = set()
        for i in range(n):
            count = [0] * 10
            unique = maxFreq = 0
            h = 0
            for j in range(i, n):
                d = int(s[j])
                h = (h * 11 + d + 1) % MOD
                if count[d] == 0:
                    unique += 1
                count[d] += 1
                maxFreq = max(maxFreq, count[d])
                if unique * maxFreq == j - i + 1:
                    seen.add(h)
        return len(seen)
```

```java
public class Solution {
    public int equalDigitFrequency(String s) {
        final long MOD = 100000000000031L;
        int n = s.length();
        Set<Long> seen = new HashSet<>();
        for (int i = 0; i < n; i++) {
            int[] count = new int[10];
            int unique = 0, maxFreq = 0;
            long h = 0;
            for (int j = i; j < n; j++) {
                int d = s.charAt(j) - '0';
                h = (h * 11 + d + 1) % MOD;
                if (count[d] == 0) {
                    unique++;
                }
                count[d]++;
                maxFreq = Math.max(maxFreq, count[d]);
                if (unique * maxFreq == j - i + 1) {
                    seen.add(h);
                }
            }
        }
        return seen.size();
    }
}
```

```cpp
class Solution {
public:
    int equalDigitFrequency(string s) {
        const long long MOD = 100000000000031LL;
        int n = s.size();
        unordered_set<long long> seen;
        for (int i = 0; i < n; i++) {
            int count[10] = {};
            int unique = 0, maxFreq = 0;
            long long h = 0;
            for (int j = i; j < n; j++) {
                int d = s[j] - '0';
                h = (h * 11 + d + 1) % MOD;
                if (count[d] == 0) {
                    unique++;
                }
                count[d]++;
                maxFreq = max(maxFreq, count[d]);
                if (unique * maxFreq == j - i + 1) {
                    seen.insert(h);
                }
            }
        }
        return seen.size();
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    equalDigitFrequency(s) {
        const MOD = 100000000000031;
        const n = s.length;
        const seen = new Set();
        for (let i = 0; i < n; i++) {
            const count = new Array(10).fill(0);
            let unique = 0, maxFreq = 0;
            let h = 0;
            for (let j = i; j < n; j++) {
                const d = s.charCodeAt(j) - 48;
                h = (h * 11 + d + 1) % MOD;
                if (count[d] === 0) {
                    unique++;
                }
                count[d]++;
                maxFreq = Math.max(maxFreq, count[d]);
                if (unique * maxFreq === j - i + 1) {
                    seen.add(h);
                }
            }
        }
        return seen.size;
    }
}
```

```csharp
public class Solution {
    public int EqualDigitFrequency(string s) {
        const long MOD = 100000000000031L;
        int n = s.Length;
        var seen = new HashSet<long>();
        for (int i = 0; i < n; i++) {
            int[] count = new int[10];
            int unique = 0, maxFreq = 0;
            long h = 0;
            for (int j = i; j < n; j++) {
                int d = s[j] - '0';
                h = (h * 11 + d + 1) % MOD;
                if (count[d] == 0) {
                    unique++;
                }
                count[d]++;
                maxFreq = Math.Max(maxFreq, count[d]);
                if (unique * maxFreq == j - i + 1) {
                    seen.Add(h);
                }
            }
        }
        return seen.Count;
    }
}
```

```go
func equalDigitFrequency(s string) int {
    const MOD = 100000000000031
    n := len(s)
    seen := map[int]bool{}
    for i := 0; i < n; i++ {
        count := [10]int{}
        unique, maxFreq := 0, 0
        h := 0
        for j := i; j < n; j++ {
            d := int(s[j] - '0')
            h = (h*11 + d + 1) % MOD
            if count[d] == 0 {
                unique++
            }
            count[d]++
            maxFreq = max(maxFreq, count[d])
            if unique*maxFreq == j-i+1 {
                seen[h] = true
            }
        }
    }
    return len(seen)
}
```

```kotlin
class Solution {
    fun equalDigitFrequency(s: String): Int {
        val MOD = 100000000000031L
        val n = s.length
        val seen = HashSet<Long>()
        for (i in 0 until n) {
            val count = IntArray(10)
            var unique = 0
            var maxFreq = 0
            var h = 0L
            for (j in i until n) {
                val d = s[j] - '0'
                h = (h * 11 + d + 1) % MOD
                if (count[d] == 0) {
                    unique++
                }
                count[d]++
                maxFreq = maxOf(maxFreq, count[d])
                if (unique * maxFreq == j - i + 1) {
                    seen.add(h)
                }
            }
        }
        return seen.size
    }
}
```

```swift
class Solution {
    func equalDigitFrequency(_ s: String) -> Int {
        let MOD = 100000000000031
        let chars = Array(s.utf8)
        let n = chars.count
        var seen = Set<Int>()
        for i in 0..<n {
            var count = [Int](repeating: 0, count: 10)
            var unique = 0, maxFreq = 0
            var h = 0
            for j in i..<n {
                let d = Int(chars[j] - 48)
                h = (h * 11 + d + 1) % MOD
                if count[d] == 0 {
                    unique += 1
                }
                count[d] += 1
                maxFreq = max(maxFreq, count[d])
                if unique * maxFreq == j - i + 1 {
                    seen.insert(h)
                }
            }
        }
        return seen.count
    }
}
```

```rust
use std::collections::HashSet;

impl Solution {
    pub fn equal_digit_frequency(s: String) -> i32 {
        const MOD: u64 = 100000000000031;
        let b = s.as_bytes();
        let n = b.len();
        let mut seen = HashSet::new();
        for i in 0..n {
            let mut count = [0usize; 10];
            let (mut unique, mut max_freq) = (0, 0);
            let mut h: u64 = 0;
            for j in i..n {
                let d = (b[j] - b'0') as usize;
                h = (h * 11 + d as u64 + 1) % MOD;
                if count[d] == 0 {
                    unique += 1;
                }
                count[d] += 1;
                max_freq = max_freq.max(count[d]);
                if unique * max_freq == j - i + 1 {
                    seen.insert(h);
                }
            }
        }
        seen.len() as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    equalDigitFrequency(s: string): number {
        const MOD = 100000000000031;
        const n = s.length;
        const seen = new Set<number>();
        for (let i = 0; i < n; i++) {
            const count: number[] = new Array(10).fill(0);
            let unique = 0,
                maxFreq = 0;
            let h = 0;
            for (let j = i; j < n; j++) {
                const d = s.charCodeAt(j) - 48;
                h = (h * 11 + d + 1) % MOD;
                if (count[d] === 0) {
                    unique++;
                }
                count[d]++;
                maxFreq = Math.max(maxFreq, count[d]);
                if (unique * maxFreq === j - i + 1) {
                    seen.add(h);
                }
            }
        }
        return seen.size;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(n ^ 2)$

---

## 4. Trie

::tabs-start

```python
class TrieNode:
    def __init__(self):
        self.children = [None] * 10

class Solution:
    def equalDigitFrequency(self, s: str) -> int:
        n = len(s)
        root = TrieNode()
        res = 0
        for i in range(n):
            cur = root
            count = [0] * 10
            unique = maxFreq = 0
            for j in range(i, n):
                d = int(s[j])
                if count[d] == 0:
                    unique += 1
                count[d] += 1
                maxFreq = max(maxFreq, count[d])
                if cur.children[d] is None:
                    cur.children[d] = TrieNode()
                    if unique * maxFreq == j - i + 1:
                        res += 1
                cur = cur.children[d]
        return res
```

```java
class TrieNode {
    TrieNode[] children = new TrieNode[10];
}

public class Solution {
    public int equalDigitFrequency(String s) {
        int n = s.length();
        TrieNode root = new TrieNode();
        int res = 0;
        for (int i = 0; i < n; i++) {
            TrieNode cur = root;
            int[] count = new int[10];
            int unique = 0, maxFreq = 0;
            for (int j = i; j < n; j++) {
                int d = s.charAt(j) - '0';
                if (count[d] == 0) {
                    unique++;
                }
                count[d]++;
                maxFreq = Math.max(maxFreq, count[d]);
                if (cur.children[d] == null) {
                    cur.children[d] = new TrieNode();
                    if (unique * maxFreq == j - i + 1) {
                        res++;
                    }
                }
                cur = cur.children[d];
            }
        }
        return res;
    }
}
```

```cpp
class TrieNode {
public:
    TrieNode* children[10] = {};
};

class Solution {
public:
    int equalDigitFrequency(string s) {
        int n = s.size();
        TrieNode* root = new TrieNode();
        int res = 0;
        for (int i = 0; i < n; i++) {
            TrieNode* cur = root;
            int count[10] = {};
            int unique = 0, maxFreq = 0;
            for (int j = i; j < n; j++) {
                int d = s[j] - '0';
                if (count[d] == 0) {
                    unique++;
                }
                count[d]++;
                maxFreq = max(maxFreq, count[d]);
                if (!cur->children[d]) {
                    cur->children[d] = new TrieNode();
                    if (unique * maxFreq == j - i + 1) {
                        res++;
                    }
                }
                cur = cur->children[d];
            }
        }
        return res;
    }
};
```

```javascript
class TrieNode {
    constructor() {
        this.children = new Array(10).fill(null);
    }
}

class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    equalDigitFrequency(s) {
        const n = s.length;
        const root = new TrieNode();
        let res = 0;
        for (let i = 0; i < n; i++) {
            let cur = root;
            const count = new Array(10).fill(0);
            let unique = 0, maxFreq = 0;
            for (let j = i; j < n; j++) {
                const d = s.charCodeAt(j) - 48;
                if (count[d] === 0) {
                    unique++;
                }
                count[d]++;
                maxFreq = Math.max(maxFreq, count[d]);
                if (cur.children[d] === null) {
                    cur.children[d] = new TrieNode();
                    if (unique * maxFreq === j - i + 1) {
                        res++;
                    }
                }
                cur = cur.children[d];
            }
        }
        return res;
    }
}
```

```csharp
public class TrieNode {
    public TrieNode[] children = new TrieNode[10];
}

public class Solution {
    public int EqualDigitFrequency(string s) {
        int n = s.Length;
        TrieNode root = new TrieNode();
        int res = 0;
        for (int i = 0; i < n; i++) {
            TrieNode cur = root;
            int[] count = new int[10];
            int unique = 0, maxFreq = 0;
            for (int j = i; j < n; j++) {
                int d = s[j] - '0';
                if (count[d] == 0) {
                    unique++;
                }
                count[d]++;
                maxFreq = Math.Max(maxFreq, count[d]);
                if (cur.children[d] == null) {
                    cur.children[d] = new TrieNode();
                    if (unique * maxFreq == j - i + 1) {
                        res++;
                    }
                }
                cur = cur.children[d];
            }
        }
        return res;
    }
}
```

```go
type TrieNode struct {
    children [10]*TrieNode
}

func equalDigitFrequency(s string) int {
    n := len(s)
    root := &TrieNode{}
    res := 0
    for i := 0; i < n; i++ {
        cur := root
        count := [10]int{}
        unique, maxFreq := 0, 0
        for j := i; j < n; j++ {
            d := s[j] - '0'
            if count[d] == 0 {
                unique++
            }
            count[d]++
            maxFreq = max(maxFreq, count[d])
            if cur.children[d] == nil {
                cur.children[d] = &TrieNode{}
                if unique*maxFreq == j-i+1 {
                    res++
                }
            }
            cur = cur.children[d]
        }
    }
    return res
}
```

```kotlin
class TrieNode {
    val children = arrayOfNulls<TrieNode>(10)
}

class Solution {
    fun equalDigitFrequency(s: String): Int {
        val n = s.length
        val root = TrieNode()
        var res = 0
        for (i in 0 until n) {
            var cur = root
            val count = IntArray(10)
            var unique = 0
            var maxFreq = 0
            for (j in i until n) {
                val d = s[j] - '0'
                if (count[d] == 0) {
                    unique++
                }
                count[d]++
                maxFreq = maxOf(maxFreq, count[d])
                if (cur.children[d] == null) {
                    cur.children[d] = TrieNode()
                    if (unique * maxFreq == j - i + 1) {
                        res++
                    }
                }
                cur = cur.children[d]!!
            }
        }
        return res
    }
}
```

```swift
class TrieNode {
    var children = [TrieNode?](repeating: nil, count: 10)
}

class Solution {
    func equalDigitFrequency(_ s: String) -> Int {
        let chars = Array(s.utf8)
        let n = chars.count
        let root = TrieNode()
        var res = 0
        for i in 0..<n {
            var cur = root
            var count = [Int](repeating: 0, count: 10)
            var unique = 0, maxFreq = 0
            for j in i..<n {
                let d = Int(chars[j] - 48)
                if count[d] == 0 {
                    unique += 1
                }
                count[d] += 1
                maxFreq = max(maxFreq, count[d])
                if cur.children[d] == nil {
                    cur.children[d] = TrieNode()
                    if unique * maxFreq == j - i + 1 {
                        res += 1
                    }
                }
                cur = cur.children[d]!
            }
        }
        return res
    }
}
```

```rust
struct TrieNode {
    children: [Option<Box<TrieNode>>; 10],
}

impl TrieNode {
    fn new() -> Self {
        TrieNode {
            children: Default::default(),
        }
    }
}

impl Solution {
    pub fn equal_digit_frequency(s: String) -> i32 {
        let b = s.as_bytes();
        let n = b.len();
        let mut root = TrieNode::new();
        let mut res = 0;
        for i in 0..n {
            let mut cur = &mut root;
            let mut count = [0usize; 10];
            let (mut unique, mut max_freq) = (0, 0);
            for j in i..n {
                let d = (b[j] - b'0') as usize;
                if count[d] == 0 {
                    unique += 1;
                }
                count[d] += 1;
                max_freq = max_freq.max(count[d]);
                if cur.children[d].is_none() {
                    cur.children[d] = Some(Box::new(TrieNode::new()));
                    if unique * max_freq == j - i + 1 {
                        res += 1;
                    }
                }
                cur = cur.children[d].as_mut().unwrap();
            }
        }
        res
    }
}
```

```typescript
class TrieNode {
    children: (TrieNode | null)[];

    constructor() {
        this.children = new Array(10).fill(null);
    }
}

class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    equalDigitFrequency(s: string): number {
        const n = s.length;
        const root = new TrieNode();
        let res = 0;
        for (let i = 0; i < n; i++) {
            let cur = root;
            const count: number[] = new Array(10).fill(0);
            let unique = 0,
                maxFreq = 0;
            for (let j = i; j < n; j++) {
                const d = s.charCodeAt(j) - 48;
                if (count[d] === 0) {
                    unique++;
                }
                count[d]++;
                maxFreq = Math.max(maxFreq, count[d]);
                if (cur.children[d] === null) {
                    cur.children[d] = new TrieNode();
                    if (unique * maxFreq === j - i + 1) {
                        res++;
                    }
                }
                cur = cur.children[d]!;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(n ^ 2)$
