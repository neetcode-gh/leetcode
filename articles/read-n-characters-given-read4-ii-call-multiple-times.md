## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Stateful Object Design** - Preserving unread state across repeated method invocations on the same instance
- **Queues (FIFO)** - Buffering leftover characters so they are consumed in the exact order they were read
- **Fixed-Size Ring/Linear Buffers** - Tracking read position and valid length with two pointers inside a constant-size array

---

## 1. Persistent Queue Buffer

### Intuition

Unlike the single-call version of this problem, `read(buf, n)` can be invoked multiple times on the same file. Because `read4` always fetches up to 4 characters at once and permanently advances the hidden file pointer, calling `read(buf, 1)` on `"abcdef"` fetches `"abcd"` and leaves `"bcd"` unread.

A straightforward way to preserve those leftover characters is to store them in an instance-level FIFO queue. Whenever `read(buf, n)` needs another character and the queue is empty, we call `read4` into a temporary 4-character array and enqueue whatever characters were returned. Because we only refill when the queue is empty, the queue never holds more than 4 characters at a time.

### Algorithm

1. Store an instance-level FIFO `queue` initialized to empty.
2. In `read(buf, n)`:
   - Initialize `written = 0` and a temporary 4-character buffer `buf4`.
   - While `written < n`:
     - If `queue` is empty:
       - Call `count = read4(buf4)`.
       - If `count == 0`, we have reached the end of the file; break out of the loop.
       - Push `buf4[0 .. count - 1]` into `queue`.
     - Pop the front character from `queue` and assign it to `buf[written]`.
     - Increment `written`.
   - Return `written`.

::tabs-start

```python
from collections import deque

class Solution:
    def __init__(self):
        self.queue = deque()

    def read(self, buf: List[str], n: int) -> int:
        written = 0
        buf4 = [''] * 4
        while written < n:
            if not self.queue:
                count = read4(buf4)
                if count == 0:
                    break
                for i in range(count):
                    self.queue.append(buf4[i])
            buf[written] = self.queue.popleft()
            written += 1
        return written
```

```java
class Solution extends Reader4 {
    private final Deque<Character> queue = new ArrayDeque<>();

    public Solution() {}

    public int read(char[] buf, int n) {
        int written = 0;
        char[] buf4 = new char[4];
        while (written < n) {
            if (queue.isEmpty()) {
                int count = read4(buf4);
                if (count == 0) break;
                for (int i = 0; i < count; i++) {
                    queue.addLast(buf4[i]);
                }
            }
            buf[written++] = queue.pollFirst();
        }
        return written;
    }
}
```

```cpp
class Solution {
    queue<char> q;

public:
    Solution() {}

    int read(char* buf, int n) {
        int written = 0;
        char buf4[4];
        while (written < n) {
            if (q.empty()) {
                int count = read4(buf4);
                if (count == 0) break;
                for (int i = 0; i < count; i++) {
                    q.push(buf4[i]);
                }
            }
            buf[written++] = q.front();
            q.pop();
        }
        return written;
    }
};
```

```javascript
class Solution {
    constructor() {
        this.queue = [];
        this.head = 0;
    }

    /**
     * @param {string[]} buf
     * @param {number} n
     * @return {number}
     */
    read(buf, n) {
        let written = 0;
        const buf4 = new Array(4).fill('');
        while (written < n) {
            if (this.head === this.queue.length) {
                this.queue = [];
                this.head = 0;
                const count = read4(buf4);
                if (count === 0) break;
                for (let i = 0; i < count; i++) {
                    this.queue.push(buf4[i]);
                }
            }
            buf[written++] = this.queue[this.head++];
        }
        return written;
    }
}
```

```csharp
public class Solution : Reader4 {
    private readonly Queue<char> queue = new Queue<char>();

    public Solution() {}

    public int Read(char[] buf, int n) {
        int written = 0;
        char[] buf4 = new char[4];
        while (written < n) {
            if (queue.Count == 0) {
                int count = Read4(buf4);
                if (count == 0) break;
                for (int i = 0; i < count; i++) {
                    queue.Enqueue(buf4[i]);
                }
            }
            buf[written++] = queue.Dequeue();
        }
        return written;
    }
}
```

```go
type Solution struct {
    queue []byte
}

func NewSolution() *Solution {
    return &Solution{queue: make([]byte, 0, 4)}
}

func (s *Solution) Read(buf []byte, n int) int {
    written := 0
    var buf4 [4]byte
    for written < n {
        if len(s.queue) == 0 {
            s.queue = s.queue[:0]
            count := read4(buf4[:])
            if count == 0 {
                break
            }
            s.queue = append(s.queue, buf4[:count]...)
        }
        buf[written] = s.queue[0]
        s.queue = s.queue[1:]
        written++
    }
    return written
}
```

```kotlin
class Solution {
    private val queue = ArrayDeque<Char>()

    fun read(buf: CharArray, n: Int): Int {
        var written = 0
        val buf4 = CharArray(4)
        while (written < n) {
            if (queue.isEmpty()) {
                val count = read4(buf4)
                if (count == 0) break
                for (i in 0 until count) {
                    queue.addLast(buf4[i])
                }
            }
            buf[written++] = queue.removeFirst()
        }
        return written
    }
}
```

```swift
class Solution {
    private var queue: [Character] = []
    private var head = 0

    func read(_ buf: inout [Character], _ n: Int) -> Int {
        var written = 0
        var buf4 = [Character](repeating: "\0", count: 4)
        while written < n {
            if head == queue.count {
                queue.removeAll(keepingCapacity: true)
                head = 0
                let count = read4(&buf4)
                if count == 0 { break }
                for i in 0..<count {
                    queue.append(buf4[i])
                }
            }
            buf[written] = queue[head]
            head += 1
            written += 1
        }
        return written
    }
}
```

```rust
use std::collections::VecDeque;

struct Solution {
    queue: VecDeque<char>,
}

impl Solution {
    fn new() -> Self {
        Self {
            queue: VecDeque::with_capacity(4),
        }
    }

    fn read(&mut self, buf: &mut Vec<char>, n: i32) -> i32 {
        let mut written = 0;
        let mut buf4 = ['\0'; 4];
        while written < n as usize {
            if self.queue.is_empty() {
                let count = read4(&mut buf4) as usize;
                if count == 0 {
                    break;
                }
                for i in 0..count {
                    self.queue.push_back(buf4[i]);
                }
            }
            buf[written] = self.queue.pop_front().unwrap();
            written += 1;
        }
        written as i32
    }
}
```

```typescript
class Solution {
    private queue: string[];
    private head: number;

    constructor() {
        this.queue = [];
        this.head = 0;
    }

    /**
     * @param {string[]} buf
     * @param {number} n
     * @return {number}
     */
    read(buf: string[], n: number): number {
        let written = 0;
        const buf4: string[] = new Array(4).fill('');
        while (written < n) {
            if (this.head === this.queue.length) {
                this.queue = [];
                this.head = 0;
                const count = read4(buf4);
                if (count === 0) break;
                for (let i = 0; i < count; i++) {
                    this.queue.push(buf4[i]);
                }
            }
            buf[written++] = this.queue[this.head++];
        }
        return written;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$ per `read` call
- Space complexity: $O(1)$

> Where $n$ is the number of characters requested. At most 4 characters are ever stored in the queue at once.

---

## 2. Fixed 4-Character Internal Buffer (Two Pointers)

### Intuition

Because we only call `read4` once all previously fetched characters have been consumed, we never need a dynamic queue or a separate temporary array. We can keep a single fixed-size 4-character buffer `buf4` directly inside `Solution` along with two integer indices: `ptr` (the next unread index in `buf4`) and `cnt` (the number of valid characters returned by the last `read4` call).

Whenever `ptr == cnt`, the internal buffer is exhausted, so we refill `buf4` directly via `cnt = read4(buf4)` and reset `ptr = 0`. If `cnt == 0`, the file has ended and we stop. Otherwise, we copy directly from `buf4[ptr++]` into `buf[written++]`, eliminating both the intermediate copy and all per-call allocations.

### Algorithm

1. Maintain three instance fields:
   - `buf4`: fixed-size array of 4 characters.
   - `ptr = 0`: index of the next unread character in `buf4`.
   - `cnt = 0`: total valid characters currently held in `buf4`.
2. In `read(buf, n)`:
   - Initialize `written = 0`.
   - While `written < n`:
     - If `ptr == cnt`:
       - Call `cnt = read4(buf4)` and reset `ptr = 0`.
       - If `cnt == 0`, break out of the loop (EOF reached).
     - Copy `buf[written++] = buf4[ptr++]`.
   - Return `written`.

::tabs-start

```python
class Solution:
    def __init__(self):
        self.buf4 = [''] * 4
        self.ptr = 0
        self.cnt = 0

    def read(self, buf: List[str], n: int) -> int:
        written = 0
        while written < n:
            if self.ptr == self.cnt:
                self.cnt = read4(self.buf4)
                self.ptr = 0
                if self.cnt == 0:
                    break
            buf[written] = self.buf4[self.ptr]
            written += 1
            self.ptr += 1
        return written
```

```java
class Solution extends Reader4 {
    private final char[] buf4 = new char[4];
    private int ptr = 0;
    private int cnt = 0;

    public Solution() {}

    public int read(char[] buf, int n) {
        int written = 0;
        while (written < n) {
            if (ptr == cnt) {
                cnt = read4(buf4);
                ptr = 0;
                if (cnt == 0) break;
            }
            buf[written++] = buf4[ptr++];
        }
        return written;
    }
}
```

```cpp
class Solution {
    char buf4[4];
    int ptr = 0;
    int cnt = 0;

public:
    Solution() {}

    int read(char* buf, int n) {
        int written = 0;
        while (written < n) {
            if (ptr == cnt) {
                cnt = read4(buf4);
                ptr = 0;
                if (cnt == 0) break;
            }
            buf[written++] = buf4[ptr++];
        }
        return written;
    }
};
```

```javascript
class Solution {
    constructor() {
        this.buf4 = new Array(4).fill('');
        this.ptr = 0;
        this.cnt = 0;
    }

    /**
     * @param {string[]} buf
     * @param {number} n
     * @return {number}
     */
    read(buf, n) {
        let written = 0;
        while (written < n) {
            if (this.ptr === this.cnt) {
                this.cnt = read4(this.buf4);
                this.ptr = 0;
                if (this.cnt === 0) break;
            }
            buf[written++] = this.buf4[this.ptr++];
        }
        return written;
    }
}
```

```csharp
public class Solution : Reader4 {
    private readonly char[] buf4 = new char[4];
    private int ptr = 0;
    private int cnt = 0;

    public Solution() {}

    public int Read(char[] buf, int n) {
        int written = 0;
        while (written < n) {
            if (ptr == cnt) {
                cnt = Read4(buf4);
                ptr = 0;
                if (cnt == 0) break;
            }
            buf[written++] = buf4[ptr++];
        }
        return written;
    }
}
```

```go
type Solution struct {
    buf4 [4]byte
    ptr  int
    cnt  int
}

func NewSolution() *Solution {
    return &Solution{}
}

func (s *Solution) Read(buf []byte, n int) int {
    written := 0
    for written < n {
        if s.ptr == s.cnt {
            s.cnt = read4(s.buf4[:])
            s.ptr = 0
            if s.cnt == 0 {
                break
            }
        }
        buf[written] = s.buf4[s.ptr]
        written++
        s.ptr++
    }
    return written
}
```

```kotlin
class Solution {
    private val buf4 = CharArray(4)
    private var ptr = 0
    private var cnt = 0

    fun read(buf: CharArray, n: Int): Int {
        var written = 0
        while (written < n) {
            if (ptr == cnt) {
                cnt = read4(buf4)
                ptr = 0
                if (cnt == 0) break
            }
            buf[written++] = buf4[ptr++]
        }
        return written
    }
}
```

```swift
class Solution {
    private var buf4 = [Character](repeating: "\0", count: 4)
    private var ptr = 0
    private var cnt = 0

    func read(_ buf: inout [Character], _ n: Int) -> Int {
        var written = 0
        while written < n {
            if ptr == cnt {
                cnt = read4(&buf4)
                ptr = 0
                if cnt == 0 { break }
            }
            buf[written] = buf4[ptr]
            written += 1
            ptr += 1
        }
        return written
    }
}
```

```rust
struct Solution {
    buf4: [char; 4],
    ptr: usize,
    cnt: usize,
}

impl Solution {
    fn new() -> Self {
        Self {
            buf4: ['\0'; 4],
            ptr: 0,
            cnt: 0,
        }
    }

    fn read(&mut self, buf: &mut Vec<char>, n: i32) -> i32 {
        let mut written = 0;
        while written < n as usize {
            if self.ptr == self.cnt {
                self.cnt = read4(&mut self.buf4) as usize;
                self.ptr = 0;
                if self.cnt == 0 {
                    break;
                }
            }
            buf[written] = self.buf4[self.ptr];
            written += 1;
            self.ptr += 1;
        }
        written as i32
    }
}
```

```typescript
class Solution {
    private buf4: string[];
    private ptr: number;
    private cnt: number;

    constructor() {
        this.buf4 = new Array(4).fill('');
        this.ptr = 0;
        this.cnt = 0;
    }

    /**
     * @param {string[]} buf
     * @param {number} n
     * @return {number}
     */
    read(buf: string[], n: number): number {
        let written = 0;
        while (written < n) {
            if (this.ptr === this.cnt) {
                this.cnt = read4(this.buf4);
                this.ptr = 0;
                if (this.cnt === 0) break;
            }
            buf[written++] = this.buf4[this.ptr++];
        }
        return written;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$ per `read` call
- Space complexity: $O(1)$

> Where $n$ is the number of characters requested. Only a fixed 4-character array and two integer pointers are stored across calls.

---

## Common Pitfalls

### Storing the Buffer as Local Variables Inside `read`

Declaring `buf4`, `ptr`, and `cnt` inside `read` discards any unconsumed characters when `read` returns. On the next call, those characters are lost forever because `read4` has already advanced the underlying file position.

### Calling `read4` Before Draining Leftover Characters

Calling `read4(buf4)` unconditionally at the start of `read` overwrites unread characters left over from the previous call. Always check `ptr == cnt` (or whether the queue is empty) before refilling the internal buffer.

### Writing Past `n` Characters Into `buf`

Copying all `cnt` characters returned by `read4` into `buf` without stopping at `written < n` writes more characters than requested and can exceed `buf`'s capacity or corrupt the returned count. Always stop copying as soon as `written == n`, leaving the remaining characters in `buf4` for the next call.
