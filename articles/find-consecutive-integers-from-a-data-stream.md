## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Design Classes** - Keeping state between method calls and initializing it in a constructor
- **Arrays / Lists** - Appending values and reading the most recent elements
- **Counters** - Maintaining a running count that resets when a condition breaks

---

## 1. Store the Stream and Check the Last K

### Intuition

The question asks whether the last `k` numbers all equal `value`. The most direct way to answer is to remember every number received. On each call we add `num` to the list, and if at least `k` numbers have arrived, we look at the last `k` entries and check that each one equals `value`.

This is easy to get right, but every call may scan up to `k` entries, which is slow when `k` and the number of calls are both large.

### Algorithm

1. In the constructor, save `value` and `k`, and create an empty list `stream`.
2. In `consec(num)`:
    - Append `num` to `stream`.
    - If `stream` has fewer than `k` elements, return `false`.
    - Check the last `k` elements. If any differs from `value`, return `false`.
    - Otherwise return `true`.

::tabs-start

```python
class DataStream:

    def __init__(self, value: int, k: int):
        self.value = value
        self.k = k
        self.stream = []

    def consec(self, num: int) -> bool:
        self.stream.append(num)
        if len(self.stream) < self.k:
            return False

        for i in range(len(self.stream) - self.k, len(self.stream)):
            if self.stream[i] != self.value:
                return False

        return True
```

```java
public class DataStream {
    private int value;
    private int k;
    private List<Integer> stream;

    public DataStream(int value, int k) {
        this.value = value;
        this.k = k;
        this.stream = new ArrayList<>();
    }

    public boolean consec(int num) {
        stream.add(num);
        if (stream.size() < k) {
            return false;
        }

        for (int i = stream.size() - k; i < stream.size(); i++) {
            if (stream.get(i) != value) {
                return false;
            }
        }

        return true;
    }
}
```

```cpp
class DataStream {
private:
    int value;
    int k;
    vector<int> stream;

public:
    DataStream(int value, int k) {
        this->value = value;
        this->k = k;
    }

    bool consec(int num) {
        stream.push_back(num);
        if ((int)stream.size() < k) {
            return false;
        }

        for (int i = (int)stream.size() - k; i < (int)stream.size(); i++) {
            if (stream[i] != value) {
                return false;
            }
        }

        return true;
    }
};
```

```javascript
class DataStream {
    /**
     * @param {number} value
     * @param {number} k
     */
    constructor(value, k) {
        this.value = value;
        this.k = k;
        this.stream = [];
    }

    /**
     * @param {number} num
     * @return {boolean}
     */
    consec(num) {
        this.stream.push(num);
        if (this.stream.length < this.k) {
            return false;
        }

        for (let i = this.stream.length - this.k; i < this.stream.length; i++) {
            if (this.stream[i] !== this.value) {
                return false;
            }
        }

        return true;
    }
}
```

```csharp
public class DataStream {
    private int value;
    private int k;
    private List<int> stream;

    public DataStream(int value, int k) {
        this.value = value;
        this.k = k;
        this.stream = new List<int>();
    }

    public bool Consec(int num) {
        stream.Add(num);
        if (stream.Count < k) {
            return false;
        }

        for (int i = stream.Count - k; i < stream.Count; i++) {
            if (stream[i] != value) {
                return false;
            }
        }

        return true;
    }
}
```

```go
type DataStream struct {
    value  int
    k      int
    stream []int
}

func Constructor(value int, k int) DataStream {
    return DataStream{value: value, k: k, stream: []int{}}
}

func (this *DataStream) Consec(num int) bool {
    this.stream = append(this.stream, num)
    if len(this.stream) < this.k {
        return false
    }

    for i := len(this.stream) - this.k; i < len(this.stream); i++ {
        if this.stream[i] != this.value {
            return false
        }
    }

    return true
}
```

```kotlin
class DataStream(private val value: Int, private val k: Int) {
    private val stream = mutableListOf<Int>()

    fun consec(num: Int): Boolean {
        stream.add(num)
        if (stream.size < k) {
            return false
        }

        for (i in stream.size - k until stream.size) {
            if (stream[i] != value) {
                return false
            }
        }

        return true
    }
}
```

```swift
class DataStream {
    private var value: Int
    private var k: Int
    private var stream: [Int]

    init(_ value: Int, _ k: Int) {
        self.value = value
        self.k = k
        self.stream = []
    }

    func consec(_ num: Int) -> Bool {
        stream.append(num)
        if stream.count < k {
            return false
        }

        for i in (stream.count - k)..<stream.count {
            if stream[i] != value {
                return false
            }
        }

        return true
    }
}
```

```rust
struct DataStream {
    value: i32,
    k: usize,
    stream: Vec<i32>,
}

impl DataStream {
    fn new(value: i32, k: i32) -> Self {
        Self {
            value,
            k: k as usize,
            stream: Vec::new(),
        }
    }

    fn consec(&mut self, num: i32) -> bool {
        self.stream.push(num);
        if self.stream.len() < self.k {
            return false;
        }

        self.stream[self.stream.len() - self.k..]
            .iter()
            .all(|&x| x == self.value)
    }
}
```

```typescript
class DataStream {
    private value: number;
    private k: number;
    private stream: number[];

    constructor(value: number, k: number) {
        this.value = value;
        this.k = k;
        this.stream = [];
    }

    consec(num: number): boolean {
        this.stream.push(num);
        if (this.stream.length < this.k) {
            return false;
        }

        for (let i = this.stream.length - this.k; i < this.stream.length; i++) {
            if (this.stream[i] !== this.value) {
                return false;
            }
        }

        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(k)$ for each `consec` call
- Space complexity: $O(m)$

> Where $k$ is the window size and $m$ is the number of calls to `consec`.

---

## 2. Running Count of Consecutive Matches

### Intuition

We never need the numbers themselves, only how many matching values have arrived in a row at the end of the stream. Keep a counter `count` of the current streak of `value`.

When `num == value`, the streak grows by one. When `num` is anything else, the streak is broken, so the counter goes back to zero. The last `k` numbers all equal `value` exactly when the streak is at least `k`, so each call is a constant-time update and comparison, and nothing else is stored.

### Algorithm

1. In the constructor, save `value` and `k`, and set `count = 0`.
2. In `consec(num)`:
    - If `num == value`, increment `count`. Otherwise set `count = 0`.
    - Return `count >= k`.

::tabs-start

```python
class DataStream:

    def __init__(self, value: int, k: int):
        self.value = value
        self.k = k
        self.count = 0

    def consec(self, num: int) -> bool:
        if num == self.value:
            self.count += 1
        else:
            self.count = 0

        return self.count >= self.k
```

```java
public class DataStream {
    private int value;
    private int k;
    private int count;

    public DataStream(int value, int k) {
        this.value = value;
        this.k = k;
        this.count = 0;
    }

    public boolean consec(int num) {
        if (num == value) {
            count++;
        } else {
            count = 0;
        }

        return count >= k;
    }
}
```

```cpp
class DataStream {
private:
    int value;
    int k;
    int count;

public:
    DataStream(int value, int k) {
        this->value = value;
        this->k = k;
        this->count = 0;
    }

    bool consec(int num) {
        if (num == value) {
            count++;
        } else {
            count = 0;
        }

        return count >= k;
    }
};
```

```javascript
class DataStream {
    /**
     * @param {number} value
     * @param {number} k
     */
    constructor(value, k) {
        this.value = value;
        this.k = k;
        this.count = 0;
    }

    /**
     * @param {number} num
     * @return {boolean}
     */
    consec(num) {
        if (num === this.value) {
            this.count++;
        } else {
            this.count = 0;
        }

        return this.count >= this.k;
    }
}
```

```csharp
public class DataStream {
    private int value;
    private int k;
    private int count;

    public DataStream(int value, int k) {
        this.value = value;
        this.k = k;
        this.count = 0;
    }

    public bool Consec(int num) {
        if (num == value) {
            count++;
        } else {
            count = 0;
        }

        return count >= k;
    }
}
```

```go
type DataStream struct {
    value int
    k     int
    count int
}

func Constructor(value int, k int) DataStream {
    return DataStream{value: value, k: k}
}

func (this *DataStream) Consec(num int) bool {
    if num == this.value {
        this.count++
    } else {
        this.count = 0
    }

    return this.count >= this.k
}
```

```kotlin
class DataStream(private val value: Int, private val k: Int) {
    private var count = 0

    fun consec(num: Int): Boolean {
        if (num == value) {
            count++
        } else {
            count = 0
        }

        return count >= k
    }
}
```

```swift
class DataStream {
    private var value: Int
    private var k: Int
    private var count: Int

    init(_ value: Int, _ k: Int) {
        self.value = value
        self.k = k
        self.count = 0
    }

    func consec(_ num: Int) -> Bool {
        if num == value {
            count += 1
        } else {
            count = 0
        }

        return count >= k
    }
}
```

```rust
struct DataStream {
    value: i32,
    k: i32,
    count: i32,
}

impl DataStream {
    fn new(value: i32, k: i32) -> Self {
        Self { value, k, count: 0 }
    }

    fn consec(&mut self, num: i32) -> bool {
        if num == self.value {
            self.count += 1;
        } else {
            self.count = 0;
        }

        self.count >= self.k
    }
}
```

```typescript
class DataStream {
    private value: number;
    private k: number;
    private count: number;

    constructor(value: number, k: number) {
        this.value = value;
        this.k = k;
        this.count = 0;
    }

    consec(num: number): boolean {
        if (num === this.value) {
            this.count++;
        } else {
            this.count = 0;
        }

        return this.count >= this.k;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$ for each `consec` call
- Space complexity: $O(1)$

---

## Common Pitfalls

### Not Resetting the Count on a Different Number

The streak must restart whenever a number other than `value` arrives. If you only ever increment the counter when `num == value`, a gap in the stream is ignored and the method returns `true` when the matching numbers are not actually consecutive.

### Returning `true` Before `k` Numbers Have Arrived

While fewer than `k` integers have been added, the answer must be `false`. In the storing approach, checking the last `k` entries without first confirming that the list has at least `k` elements reads out of range.

### Using `==` Instead of `>=` on the Count

After the streak reaches `k`, further matching numbers keep the last `k` integers equal to `value`, so the result stays `true`. Comparing with `count == k` makes the method return `false` as soon as the streak grows past `k`.
