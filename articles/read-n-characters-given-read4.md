## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Arrays & Buffers** - Copying fixed-size chunks of characters into a destination buffer by index
- **Loops & Boundary Conditions** - Stopping early when either the requested length `n` or end-of-file (EOF) is reached
- **API Abstraction** - Building a higher-level read operation on top of a fixed-chunk `read4` stream API

---

## 1. Temporary 4-Character Buffer

### Intuition

Because `read4(buf4)` always reads up to 4 characters into a 4-element buffer, we cannot assume `n` is a multiple of 4 or that the file has at least `n` characters. Calling `read4` directly into a temporary 4-character buffer lets us control exactly how many characters get copied into `buf`.

On each iteration, we read the next chunk into `buf4` and copy at most `min(count, n - total)` characters into `buf`. As soon as `total` reaches `n` or `read4` returns fewer than 4 characters (meaning the end of the file has been reached), we stop and return `total`.

### Algorithm

1. Allocate a temporary 4-character buffer `buf4` and initialize `total = 0`.
2. While `total < n`:
    - Call `count = read4(buf4)`.
    - If `count == 0`, break out of the loop (end of file).
    - Compute `toCopy = min(count, n - total)`.
    - Copy `buf4[0 .. toCopy - 1]` into `buf[total .. total + toCopy - 1]` and advance `total` by `toCopy`.
    - If `count < 4`, break out of the loop since the file has no remaining characters.
3. Return `total`.

::tabs-start

```python
class Solution:
    def __init__(self):
        pass

    def read(self, buf: List[str], n: int) -> int:
        buf4 = [''] * 4
        total = 0
        while total < n:
            count = read4(buf4)
            if count == 0:
                break
            to_copy = min(count, n - total)
            for i in range(to_copy):
                buf[total] = buf4[i]
                total += 1
            if count < 4:
                break
        return total
```

```java
class Solution extends Reader4 {
    public Solution() {}

    public int read(char[] buf, int n) {
        char[] buf4 = new char[4];
        int total = 0;
        while (total < n) {
            int count = read4(buf4);
            if (count == 0) {
                break;
            }
            int toCopy = Math.min(count, n - total);
            for (int i = 0; i < toCopy; i++) {
                buf[total++] = buf4[i];
            }
            if (count < 4) {
                break;
            }
        }
        return total;
    }
}
```

```cpp
class Solution {
public:
    Solution() {}

    int read(char* buf, int n) {
        char buf4[4];
        int total = 0;
        while (total < n) {
            int count = read4(buf4);
            if (count == 0) {
                break;
            }
            int toCopy = min(count, n - total);
            for (int i = 0; i < toCopy; i++) {
                buf[total++] = buf4[i];
            }
            if (count < 4) {
                break;
            }
        }
        return total;
    }
};
```

```javascript
class Solution {
    constructor() {}

    /**
     * @param {string[]} buf
     * @param {number} n
     * @return {number}
     */
    read(buf, n) {
        const buf4 = new Array(4).fill('');
        let total = 0;
        while (total < n) {
            const count = read4(buf4);
            if (count === 0) {
                break;
            }
            const toCopy = Math.min(count, n - total);
            for (let i = 0; i < toCopy; i++) {
                buf[total++] = buf4[i];
            }
            if (count < 4) {
                break;
            }
        }
        return total;
    }
}
```

```csharp
public class Solution : Reader4 {
    public Solution() {}

    public int Read(char[] buf, int n) {
        char[] buf4 = new char[4];
        int total = 0;
        while (total < n) {
            int count = Read4(buf4);
            if (count == 0) {
                break;
            }
            int toCopy = Math.Min(count, n - total);
            for (int i = 0; i < toCopy; i++) {
                buf[total++] = buf4[i];
            }
            if (count < 4) {
                break;
            }
        }
        return total;
    }
}
```

```go
type Solution struct{}

func NewSolution() *Solution {
    return &Solution{}
}

func (s *Solution) Read(buf []byte, n int) int {
    var buf4 [4]byte
    total := 0
    for total < n {
        count := read4(buf4[:])
        if count == 0 {
            break
        }
        toCopy := count
        if n-total < toCopy {
            toCopy = n - total
        }
        for i := 0; i < toCopy; i++ {
            buf[total] = buf4[i]
            total++
        }
        if count < 4 {
            break
        }
    }
    return total
}
```

```kotlin
class Solution {
    fun read(buf: CharArray, n: Int): Int {
        val buf4 = CharArray(4)
        var total = 0
        while (total < n) {
            val count = read4(buf4)
            if (count == 0) {
                break
            }
            val toCopy = minOf(count, n - total)
            for (i in 0 until toCopy) {
                buf[total++] = buf4[i]
            }
            if (count < 4) {
                break
            }
        }
        return total
    }
}
```

```swift
class Solution {
    func read(_ buf: inout [Character], _ n: Int) -> Int {
        var buf4 = [Character](repeating: "\0", count: 4)
        var total = 0
        while total < n {
            let count = read4(&buf4)
            if count == 0 {
                break
            }
            let toCopy = min(count, n - total)
            for i in 0..<toCopy {
                buf[total] = buf4[i]
                total += 1
            }
            if count < 4 {
                break
            }
        }
        return total
    }
}
```

```rust
struct Solution {}

impl Solution {
    fn new() -> Self {
        Self {}
    }

    fn read(&mut self, buf: &mut Vec<char>, n: i32) -> i32 {
        let mut buf4 = ['\0'; 4];
        let mut total = 0usize;
        let limit = n as usize;
        while total < limit {
            let count = read4(&mut buf4) as usize;
            if count == 0 {
                break;
            }
            let to_copy = count.min(limit - total);
            for i in 0..to_copy {
                buf[total] = buf4[i];
                total += 1;
            }
            if count < 4 {
                break;
            }
        }
        total as i32
    }
}
```

```typescript
class Solution {
    constructor() {}

    /**
     * @param {string[]} buf
     * @param {number} n
     * @return {number}
     */
    read(buf: string[], n: number): number {
        const buf4: string[] = new Array(4).fill('');
        let total = 0;
        while (total < n) {
            const count = read4(buf4);
            if (count === 0) {
                break;
            }
            const toCopy = Math.min(count, n - total);
            for (let i = 0; i < toCopy; i++) {
                buf[total++] = buf4[i];
            }
            if (count < 4) {
                break;
            }
        }
        return total;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the maximum number of characters requested. At most $\lceil n / 4 \rceil$ calls to `read4` are made, and the temporary buffer has fixed size `4`.

---

## 2. Internal Buffer With Read Pointer

### Intuition

Instead of discarding unread characters in `buf4` when `n` is not a multiple of 4, we can store `buf4` along with a read pointer `bufPtr` and a valid length `bufCnt` on the `Solution` object. Whenever `bufPtr == bufCnt`, the internal buffer is empty and we refill it with a single `read4` call.

While this problem only calls `read` once per test case, structuring the reader with a persistent 4-character internal buffer simplifies the loop to a single character-copying step and directly generalizes to the multi-call follow-up (*Read N Characters Given Read4 II*).

### Algorithm

1. Initialize fields `buf4` (size 4), `bufPtr = 0`, and `bufCnt = 0`.
2. In `read(buf, n)`, set `total = 0`.
3. While `total < n`:
    - If `bufPtr == bufCnt`:
        - Refill by setting `bufCnt = read4(buf4)` and resetting `bufPtr = 0`.
        - If `bufCnt == 0`, break (end of file).
    - Copy `buf[total] = buf4[bufPtr]` and increment both `total` and `bufPtr`.
4. Return `total`.

::tabs-start

```python
class Solution:
    def __init__(self):
        self.buf4 = [''] * 4
        self.buf_ptr = 0
        self.buf_cnt = 0

    def read(self, buf: List[str], n: int) -> int:
        total = 0
        while total < n:
            if self.buf_ptr == self.buf_cnt:
                self.buf_cnt = read4(self.buf4)
                self.buf_ptr = 0
                if self.buf_cnt == 0:
                    break
            buf[total] = self.buf4[self.buf_ptr]
            total += 1
            self.buf_ptr += 1
        return total
```

```java
class Solution extends Reader4 {
    private final char[] buf4 = new char[4];
    private int bufPtr = 0;
    private int bufCnt = 0;

    public Solution() {}

    public int read(char[] buf, int n) {
        int total = 0;
        while (total < n) {
            if (bufPtr == bufCnt) {
                bufCnt = read4(buf4);
                bufPtr = 0;
                if (bufCnt == 0) {
                    break;
                }
            }
            buf[total++] = buf4[bufPtr++];
        }
        return total;
    }
}
```

```cpp
class Solution {
private:
    char buf4[4];
    int bufPtr = 0;
    int bufCnt = 0;

public:
    Solution() {}

    int read(char* buf, int n) {
        int total = 0;
        while (total < n) {
            if (bufPtr == bufCnt) {
                bufCnt = read4(buf4);
                bufPtr = 0;
                if (bufCnt == 0) {
                    break;
                }
            }
            buf[total++] = buf4[bufPtr++];
        }
        return total;
    }
};
```

```javascript
class Solution {
    constructor() {
        this.buf4 = new Array(4).fill('');
        this.bufPtr = 0;
        this.bufCnt = 0;
    }

    /**
     * @param {string[]} buf
     * @param {number} n
     * @return {number}
     */
    read(buf, n) {
        let total = 0;
        while (total < n) {
            if (this.bufPtr === this.bufCnt) {
                this.bufCnt = read4(this.buf4);
                this.bufPtr = 0;
                if (this.bufCnt === 0) {
                    break;
                }
            }
            buf[total++] = this.buf4[this.bufPtr++];
        }
        return total;
    }
}
```

```csharp
public class Solution : Reader4 {
    private char[] buf4 = new char[4];
    private int bufPtr = 0;
    private int bufCnt = 0;

    public Solution() {}

    public int Read(char[] buf, int n) {
        int total = 0;
        while (total < n) {
            if (bufPtr == bufCnt) {
                bufCnt = Read4(buf4);
                bufPtr = 0;
                if (bufCnt == 0) {
                    break;
                }
            }
            buf[total++] = buf4[bufPtr++];
        }
        return total;
    }
}
```

```go
type Solution struct {
    buf4   [4]byte
    bufPtr int
    bufCnt int
}

func NewSolution() *Solution {
    return &Solution{}
}

func (s *Solution) Read(buf []byte, n int) int {
    total := 0
    for total < n {
        if s.bufPtr == s.bufCnt {
            s.bufCnt = read4(s.buf4[:])
            s.bufPtr = 0
            if s.bufCnt == 0 {
                break
            }
        }
        buf[total] = s.buf4[s.bufPtr]
        total++
        s.bufPtr++
    }
    return total
}
```

```kotlin
class Solution {
    private val buf4 = CharArray(4)
    private var bufPtr = 0
    private var bufCnt = 0

    fun read(buf: CharArray, n: Int): Int {
        var total = 0
        while (total < n) {
            if (bufPtr == bufCnt) {
                bufCnt = read4(buf4)
                bufPtr = 0
                if (bufCnt == 0) {
                    break
                }
            }
            buf[total++] = buf4[bufPtr++]
        }
        return total
    }
}
```

```swift
class Solution {
    private var buf4 = [Character](repeating: "\0", count: 4)
    private var bufPtr = 0
    private var bufCnt = 0

    func read(_ buf: inout [Character], _ n: Int) -> Int {
        var total = 0
        while total < n {
            if bufPtr == bufCnt {
                bufCnt = read4(&buf4)
                bufPtr = 0
                if bufCnt == 0 {
                    break
                }
            }
            buf[total] = buf4[bufPtr]
            total += 1
            bufPtr += 1
        }
        return total
    }
}
```

```rust
struct Solution {
    buf4: [char; 4],
    buf_ptr: usize,
    buf_cnt: usize,
}

impl Solution {
    fn new() -> Self {
        Self {
            buf4: ['\0'; 4],
            buf_ptr: 0,
            buf_cnt: 0,
        }
    }

    fn read(&mut self, buf: &mut Vec<char>, n: i32) -> i32 {
        let mut total = 0usize;
        let limit = n as usize;
        while total < limit {
            if self.buf_ptr == self.buf_cnt {
                self.buf_cnt = read4(&mut self.buf4) as usize;
                self.buf_ptr = 0;
                if self.buf_cnt == 0 {
                    break;
                }
            }
            buf[total] = self.buf4[self.buf_ptr];
            total += 1;
            self.buf_ptr += 1;
        }
        total as i32
    }
}
```

```typescript
class Solution {
    private buf4: string[];
    private bufPtr: number;
    private bufCnt: number;

    constructor() {
        this.buf4 = new Array(4).fill('');
        this.bufPtr = 0;
        this.bufCnt = 0;
    }

    /**
     * @param {string[]} buf
     * @param {number} n
     * @return {number}
     */
    read(buf: string[], n: number): number {
        let total = 0;
        while (total < n) {
            if (this.bufPtr === this.bufCnt) {
                this.bufCnt = read4(this.buf4);
                this.bufPtr = 0;
                if (this.bufCnt === 0) {
                    break;
                }
            }
            buf[total++] = this.buf4[this.bufPtr++];
        }
        return total;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the maximum number of characters requested. Each character is written at most once, and the internal buffer always uses constant space of size `4`.

---

## Common Pitfalls

### Copying More Than `n` Characters Into `buf`

When `n` is not a multiple of 4 (for example, `file = "abcdef"` and `n = 3`), `read4` returns `4`, but copying all `4` characters overwrites past index `n - 1` and returns the wrong count. Always cap each copy to `min(count, n - total)` (or stop the loop as soon as `total == n`).

### Forgetting to Stop at End-of-File

If the file is shorter than `n` (for example, `file = "abc"` and `n = 1000`), `read4` returns `0` once the file is exhausted. Failing to break when `read4` returns `0` causes an infinite loop.

### Reassigning `buf` Instead of Writing In-Place

In languages like Python, JavaScript, and TypeScript, reassigning the local parameter (`buf = result`) does not modify the caller's destination array. Always write characters directly into `buf[total]` so the caller observes the updated buffer contents.
