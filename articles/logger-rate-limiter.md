## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps & Hash Sets** - Performing $O(1)$ average-time lookups and updates by string key
- **Queues (FIFO)** - Maintaining elements in chronological arrival order for sliding-window eviction
- **Sliding Window** - Discarding expired entries that fall outside a fixed time window

---

## 1. Queue + Hash Set

### Intuition

Because timestamps arrive in non-decreasing chronological order, any message printed 10 or more seconds before the current `timestamp` has expired and can never block future messages. Storing only the messages printed within the active 10-second window keeps memory bounded instead of growing with every unique message ever seen.

We pair a FIFO queue of `(timestamp, message)` entries with a hash set of the messages currently in the queue. On each call, we evict all expired entries from the front of the queue and remove them from the set, then check membership in the set in $O(1)$ time.

### Algorithm

1. Initialize an empty queue `msgQueue` to store `(timestamp, message)` pairs in arrival order, and an empty hash set `msgSet` for fast membership checks.
2. On `shouldPrintMessage(timestamp, message)`:
    - While `msgQueue` is non-empty and `timestamp - msgQueue.front().timestamp >= 10`:
        - Remove the front entry from `msgQueue` and delete its message from `msgSet`.
    - If `message` is present in `msgSet`, return `false`.
    - Otherwise, enqueue `(timestamp, message)` into `msgQueue`, insert `message` into `msgSet`, and return `true`.

::tabs-start

```python
class Logger:
    def __init__(self):
        self.msg_queue = deque()
        self.msg_set = set()

    def shouldPrintMessage(self, timestamp: int, message: str) -> bool:
        while self.msg_queue and timestamp - self.msg_queue[0][0] >= 10:
            _, old_msg = self.msg_queue.popleft()
            self.msg_set.remove(old_msg)

        if message in self.msg_set:
            return False

        self.msg_queue.append((timestamp, message))
        self.msg_set.add(message)
        return True
```

```java
class Logger {
    private class Entry {
        int timestamp;
        String message;

        Entry(int timestamp, String message) {
            this.timestamp = timestamp;
            this.message = message;
        }
    }

    private Queue<Entry> msgQueue;
    private Set<String> msgSet;

    public Logger() {
        msgQueue = new ArrayDeque<>();
        msgSet = new HashSet<>();
    }

    public boolean shouldPrintMessage(int timestamp, String message) {
        while (!msgQueue.isEmpty() && timestamp - msgQueue.peek().timestamp >= 10) {
            Entry old = msgQueue.poll();
            msgSet.remove(old.message);
        }

        if (msgSet.contains(message)) {
            return false;
        }

        msgQueue.offer(new Entry(timestamp, message));
        msgSet.add(message);
        return true;
    }
}
```

```cpp
class Logger {
private:
    queue<pair<int, string>> msgQueue;
    unordered_set<string> msgSet;

public:
    Logger() {}

    bool shouldPrintMessage(int timestamp, string message) {
        while (!msgQueue.empty() && timestamp - msgQueue.front().first >= 10) {
            msgSet.erase(msgQueue.front().second);
            msgQueue.pop();
        }

        if (msgSet.count(message)) {
            return false;
        }

        msgQueue.push({timestamp, message});
        msgSet.insert(message);
        return true;
    }
};
```

```javascript
class Logger {
    constructor() {
        this.msgQueue = new Queue();
        this.msgSet = new Set();
    }

    /**
     * @param {number} timestamp
     * @param {string} message
     * @return {boolean}
     */
    shouldPrintMessage(timestamp, message) {
        while (!this.msgQueue.isEmpty() && timestamp - this.msgQueue.front()[0] >= 10) {
            const [, oldMsg] = this.msgQueue.dequeue();
            this.msgSet.delete(oldMsg);
        }

        if (this.msgSet.has(message)) {
            return false;
        }

        this.msgQueue.enqueue([timestamp, message]);
        this.msgSet.add(message);
        return true;
    }
}
```

```csharp
public class Logger {
    private Queue<KeyValuePair<int, string>> msgQueue;
    private HashSet<string> msgSet;

    public Logger() {
        msgQueue = new Queue<KeyValuePair<int, string>>();
        msgSet = new HashSet<string>();
    }

    public bool ShouldPrintMessage(int timestamp, string message) {
        while (msgQueue.Count > 0 && timestamp - msgQueue.Peek().Key >= 10) {
            var old = msgQueue.Dequeue();
            msgSet.Remove(old.Value);
        }

        if (msgSet.Contains(message)) {
            return false;
        }

        msgQueue.Enqueue(new KeyValuePair<int, string>(timestamp, message));
        msgSet.Add(message);
        return true;
    }
}
```

```go
type logEntry struct {
    timestamp int
    message   string
}

type Logger struct {
    msgQueue []logEntry
    msgSet   map[string]bool
}

func Constructor() Logger {
    return Logger{
        msgQueue: []logEntry{},
        msgSet:   make(map[string]bool),
    }
}

func (this *Logger) ShouldPrintMessage(timestamp int, message string) bool {
    for len(this.msgQueue) > 0 && timestamp-this.msgQueue[0].timestamp >= 10 {
        delete(this.msgSet, this.msgQueue[0].message)
        this.msgQueue = this.msgQueue[1:]
    }

    if this.msgSet[message] {
        return false
    }

    this.msgQueue = append(this.msgQueue, logEntry{timestamp: timestamp, message: message})
    this.msgSet[message] = true
    return true
}
```

```kotlin
class Logger() {
    private val msgQueue = ArrayDeque<Pair<Int, String>>()
    private val msgSet = HashSet<String>()

    fun shouldPrintMessage(timestamp: Int, message: String): Boolean {
        while (msgQueue.isNotEmpty() && timestamp - msgQueue.first().first >= 10) {
            val (_, oldMsg) = msgQueue.removeFirst()
            msgSet.remove(oldMsg)
        }

        if (msgSet.contains(message)) {
            return false
        }

        msgQueue.addLast(Pair(timestamp, message))
        msgSet.add(message)
        return true
    }
}
```

```swift
class Logger {
    private var msgQueue: [(Int, String)]
    private var head: Int
    private var msgSet: Set<String>

    init() {
        msgQueue = []
        head = 0
        msgSet = Set<String>()
    }

    func shouldPrintMessage(_ timestamp: Int, _ message: String) -> Bool {
        while head < msgQueue.count && timestamp - msgQueue[head].0 >= 10 {
            msgSet.remove(msgQueue[head].1)
            head += 1
        }
        if head > 0 && head * 2 >= msgQueue.count {
            msgQueue.removeFirst(head)
            head = 0
        }

        if msgSet.contains(message) {
            return false
        }

        msgQueue.append((timestamp, message))
        msgSet.insert(message)
        return true
    }
}
```

```rust
use std::collections::{HashSet, VecDeque};

struct Logger {
    msg_queue: VecDeque<(i32, String)>,
    msg_set: HashSet<String>,
}

impl Logger {
    pub fn new() -> Self {
        Self {
            msg_queue: VecDeque::new(),
            msg_set: HashSet::new(),
        }
    }

    pub fn should_print_message(&mut self, timestamp: i32, message: String) -> bool {
        while let Some(&(old_ts, _)) = self.msg_queue.front() {
            if timestamp - old_ts >= 10 {
                let (_, old_msg) = self.msg_queue.pop_front().unwrap();
                self.msg_set.remove(&old_msg);
            } else {
                break;
            }
        }

        if self.msg_set.contains(&message) {
            return false;
        }

        self.msg_set.insert(message.clone());
        self.msg_queue.push_back((timestamp, message));
        true
    }
}
```

```typescript
class Logger {
    private msgQueue: any;
    private msgSet: Set<string>;

    constructor() {
        this.msgQueue = new Queue();
        this.msgSet = new Set();
    }

    /**
     * @param {number} timestamp
     * @param {string} message
     * @return {boolean}
     */
    shouldPrintMessage(timestamp: number, message: string): boolean {
        while (!this.msgQueue.isEmpty() && timestamp - this.msgQueue.front()[0] >= 10) {
            const [, oldMsg] = this.msgQueue.dequeue();
            this.msgSet.delete(oldMsg);
        }

        if (this.msgSet.has(message)) {
            return false;
        }

        this.msgQueue.enqueue([timestamp, message]);
        this.msgSet.add(message);
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$ amortized per `shouldPrintMessage()` call, and $O(w)$ in the worst case for a single call when all expired entries are evicted at once.
- Space complexity: $O(w)$

> Where $w$ is the number of unique messages printed within the last 10 seconds.

---

## 2. Hash Map

### Intuition

To guarantee strict worst-case $O(1)$ time per call with minimal logic, we can store a hash map from each unique message to the timestamp at which it was last printed. When `shouldPrintMessage(timestamp, message)` is called, we simply check whether the message has never been printed before or whether `timestamp - lastPrinted[message] >= 10`.

The trade-off is that expired messages remain in the map, so space grows with the total number of distinct messages seen over the lifetime of the logger. Under the problem constraint of at most $10^4$ calls, this is both fast and memory-efficient.

### Algorithm

1. Initialize an empty hash map `msgDict` mapping each message to its last printed timestamp.
2. On `shouldPrintMessage(timestamp, message)`:
    - If `message` is not in `msgDict` or `timestamp - msgDict[message] >= 10`:
        - Update `msgDict[message] = timestamp`.
        - Return `true`.
    - Otherwise, return `false`.

::tabs-start

```python
class Logger:
    def __init__(self):
        self.msg_dict = {}

    def shouldPrintMessage(self, timestamp: int, message: str) -> bool:
        if message not in self.msg_dict or timestamp - self.msg_dict[message] >= 10:
            self.msg_dict[message] = timestamp
            return True
        return False
```

```java
class Logger {
    private Map<String, Integer> msgDict;

    public Logger() {
        msgDict = new HashMap<>();
    }

    public boolean shouldPrintMessage(int timestamp, String message) {
        if (!msgDict.containsKey(message) || timestamp - msgDict.get(message) >= 10) {
            msgDict.put(message, timestamp);
            return true;
        }
        return false;
    }
}
```

```cpp
class Logger {
private:
    unordered_map<string, int> msgDict;

public:
    Logger() {}

    bool shouldPrintMessage(int timestamp, string message) {
        if (msgDict.find(message) == msgDict.end() || timestamp - msgDict[message] >= 10) {
            msgDict[message] = timestamp;
            return true;
        }
        return false;
    }
};
```

```javascript
class Logger {
    constructor() {
        this.msgDict = new Map();
    }

    /**
     * @param {number} timestamp
     * @param {string} message
     * @return {boolean}
     */
    shouldPrintMessage(timestamp, message) {
        if (!this.msgDict.has(message) || timestamp - this.msgDict.get(message) >= 10) {
            this.msgDict.set(message, timestamp);
            return true;
        }
        return false;
    }
}
```

```csharp
public class Logger {
    private Dictionary<string, int> msgDict;

    public Logger() {
        msgDict = new Dictionary<string, int>();
    }

    public bool ShouldPrintMessage(int timestamp, string message) {
        if (!msgDict.ContainsKey(message) || timestamp - msgDict[message] >= 10) {
            msgDict[message] = timestamp;
            return true;
        }
        return false;
    }
}
```

```go
type Logger struct {
    msgDict map[string]int
}

func Constructor() Logger {
    return Logger{
        msgDict: make(map[string]int),
    }
}

func (this *Logger) ShouldPrintMessage(timestamp int, message string) bool {
    if oldTimestamp, exists := this.msgDict[message]; !exists || timestamp-oldTimestamp >= 10 {
        this.msgDict[message] = timestamp
        return true
    }
    return false
}
```

```kotlin
class Logger() {
    private val msgDict = HashMap<String, Int>()

    fun shouldPrintMessage(timestamp: Int, message: String): Boolean {
        val oldTimestamp = msgDict[message]
        if (oldTimestamp == null || timestamp - oldTimestamp >= 10) {
            msgDict[message] = timestamp
            return true
        }
        return false
    }
}
```

```swift
class Logger {
    private var msgDict: [String: Int]

    init() {
        msgDict = [:]
    }

    func shouldPrintMessage(_ timestamp: Int, _ message: String) -> Bool {
        if let oldTimestamp = msgDict[message], timestamp - oldTimestamp < 10 {
            return false
        }
        msgDict[message] = timestamp
        return true
    }
}
```

```rust
use std::collections::HashMap;

struct Logger {
    msg_dict: HashMap<String, i32>,
}

impl Logger {
    pub fn new() -> Self {
        Self {
            msg_dict: HashMap::new(),
        }
    }

    pub fn should_print_message(&mut self, timestamp: i32, message: String) -> bool {
        if let Some(&old_timestamp) = self.msg_dict.get(&message) {
            if timestamp - old_timestamp < 10 {
                return false;
            }
        }
        self.msg_dict.insert(message, timestamp);
        true
    }
}
```

```typescript
class Logger {
    private msgDict: Map<string, number>;

    constructor() {
        this.msgDict = new Map();
    }

    /**
     * @param {number} timestamp
     * @param {string} message
     * @return {boolean}
     */
    shouldPrintMessage(timestamp: number, message: string): boolean {
        const oldTimestamp = this.msgDict.get(message);
        if (oldTimestamp === undefined || timestamp - oldTimestamp >= 10) {
            this.msgDict.set(message, timestamp);
            return true;
        }
        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$ per `shouldPrintMessage()` call.
- Space complexity: $O(M)$

> Where $M$ is the total number of unique messages encountered so far.

---

## Common Pitfalls

### Updating the Timestamp When a Message Is Rejected

When `shouldPrintMessage` returns `false`, the message was **not** printed, so its stored timestamp must remain unchanged. Updating `msgDict[message] = timestamp` on rejected calls incorrectly pushes back the next allowed print window indefinitely.

### Off-by-One Error on the 10-Second Boundary

A message printed at timestamp `t` is allowed again starting at `t + 10`, not `t + 11`. Using `timestamp - oldTimestamp > 10` instead of `timestamp - oldTimestamp >= 10` rejects valid messages arriving exactly 10 seconds later.

### Misinterpreting Timestamp `0` as Missing

In languages like JavaScript, TypeScript, or Go, checking truthiness (`if (!this.msgDict.get(message))`) treats a stored timestamp of `0` as absent. Always check key existence explicitly (e.g., `has()`, `!== undefined`, or Go's comma-ok idiom).
