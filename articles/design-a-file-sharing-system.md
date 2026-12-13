## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Heaps / Priority Queues** - Maintaining and extracting the smallest available user ID in logarithmic time
- **Hash Maps & Hash Sets** - Mapping users to chunks and chunks to their current owners in $O(1)$ average time
- **Lazy Deletion** - Deferring cleanup of stale ownership records using session versioning to speed up `leave`

---

## 1. Min-Heap + Bidirectional Hash Maps

### Intuition

We need to support three operations efficiently: assigning the smallest free positive user ID on `join`, removing all ownership records for a departing user on `leave`, and listing all current owners of a chunk in sorted order on `request`.

A min-heap combined with a monotonically increasing counter (`nextID`) handles reusable user IDs cleanly: if the heap is non-empty we pop the smallest recycled ID, otherwise we allocate `nextID` and increment it. To avoid iterating over all $m$ chunks during `leave` (since $m$ can be up to $10^5$), we maintain two hash maps: `users` mapping each active user to the set of chunks they own, and `owners` mapping each chunk to the set of users who currently own it.

### Algorithm

1. Initialize:
   - `users`: map from `userID` to the set of chunks that user owns.
   - `owners`: map from `chunkID` to the set of users currently owning that chunk.
   - `freeIDs`: min-heap storing user IDs returned by `leave`.
   - `nextID = 1`: next fresh user ID to assign when `freeIDs` is empty.
2. **`join(ownedChunks)`**:
   - Pop the smallest ID from `freeIDs` if non-empty; otherwise use `nextID` and increment `nextID`.
   - Store `ownedChunks` as the set `users[uid]` and add `uid` to `owners[c]` for every chunk `c` in `ownedChunks`.
   - Return `uid`.
3. **`leave(userID)`**:
   - For each chunk `c` in `users[userID]`, remove `userID` from `owners[c]`.
   - Delete `userID` from `users` and push `userID` onto `freeIDs`.
4. **`request(userID, chunkID)`**:
   - Collect all IDs in `owners[chunkID]` and sort them in ascending order.
   - If the result is non-empty, add `userID` to `owners[chunkID]` and `chunkID` to `users[userID]`.
   - Return the sorted list of owners captured before the acquisition.

::tabs-start

```python
class FileSharing:
    def __init__(self, m: int):
        self.users = {}
        self.owners = defaultdict(set)
        self.free_ids = []
        self.next_id = 1

    def join(self, ownedChunks: List[int]) -> int:
        if self.free_ids:
            uid = heapq.heappop(self.free_ids)
        else:
            uid = self.next_id
            self.next_id += 1

        self.users[uid] = set(ownedChunks)
        for chunk in ownedChunks:
            self.owners[chunk].add(uid)
        return uid

    def leave(self, userID: int) -> None:
        for chunk in self.users.pop(userID):
            self.owners[chunk].remove(userID)
        heapq.heappush(self.free_ids, userID)

    def request(self, userID: int, chunkID: int) -> List[int]:
        res = sorted(self.owners[chunkID])
        if res:
            self.owners[chunkID].add(userID)
            self.users[userID].add(chunkID)
        return res
```

```java
class FileSharing {
    private Map<Integer, Set<Integer>> users;
    private Map<Integer, Set<Integer>> owners;
    private PriorityQueue<Integer> freeIDs;
    private int nextID;

    public FileSharing(int m) {
        this.users = new HashMap<>();
        this.owners = new HashMap<>();
        this.freeIDs = new PriorityQueue<>();
        this.nextID = 1;
    }

    public int join(List<Integer> ownedChunks) {
        int uid = freeIDs.isEmpty() ? nextID++ : freeIDs.poll();
        users.put(uid, new HashSet<>(ownedChunks));
        for (int chunk : ownedChunks) {
            owners.computeIfAbsent(chunk, k -> new HashSet<>()).add(uid);
        }
        return uid;
    }

    public void leave(int userID) {
        for (int chunk : users.remove(userID)) {
            owners.get(chunk).remove(userID);
        }
        freeIDs.offer(userID);
    }

    public List<Integer> request(int userID, int chunkID) {
        List<Integer> res = new ArrayList<>(
            owners.getOrDefault(chunkID, Collections.emptySet())
        );
        Collections.sort(res);
        if (!res.isEmpty()) {
            owners.get(chunkID).add(userID);
            users.get(userID).add(chunkID);
        }
        return res;
    }
}
```

```cpp
class FileSharing {
private:
    unordered_map<int, unordered_set<int>> users;
    unordered_map<int, unordered_set<int>> owners;
    priority_queue<int, vector<int>, greater<int>> freeIDs;
    int nextID = 1;

public:
    FileSharing(int m) {}

    int join(vector<int> ownedChunks) {
        int uid;
        if (!freeIDs.empty()) {
            uid = freeIDs.top();
            freeIDs.pop();
        } else {
            uid = nextID++;
        }

        users[uid] = unordered_set<int>(ownedChunks.begin(), ownedChunks.end());
        for (int chunk : ownedChunks) {
            owners[chunk].insert(uid);
        }
        return uid;
    }

    void leave(int userID) {
        for (int chunk : users[userID]) {
            owners[chunk].erase(userID);
        }
        users.erase(userID);
        freeIDs.push(userID);
    }

    vector<int> request(int userID, int chunkID) {
        vector<int> res(owners[chunkID].begin(), owners[chunkID].end());
        sort(res.begin(), res.end());
        if (!res.empty()) {
            owners[chunkID].insert(userID);
            users[userID].insert(chunkID);
        }
        return res;
    }
};
```

```javascript
class FileSharing {
    /**
     * @param {number} m
     */
    constructor(m) {
        this.users = new Map();
        this.owners = new Map();
        this.freeIDs = [];
        this.nextID = 1;
    }

    /**
     * @param {number} val
     * @return {void}
     */
    _pushFree(val) {
        const heap = this.freeIDs;
        heap.push(val);
        let i = heap.length - 1;
        while (i > 0) {
            const p = (i - 1) >> 1;
            if (heap[p] <= heap[i]) break;
            [heap[p], heap[i]] = [heap[i], heap[p]];
            i = p;
        }
    }

    /**
     * @return {number}
     */
    _popFree() {
        const heap = this.freeIDs;
        const top = heap[0];
        const last = heap.pop();
        if (heap.length > 0) {
            heap[0] = last;
            let i = 0;
            while (2 * i + 1 < heap.length) {
                let j = 2 * i + 1;
                if (j + 1 < heap.length && heap[j + 1] < heap[j]) j++;
                if (heap[i] <= heap[j]) break;
                [heap[i], heap[j]] = [heap[j], heap[i]];
                i = j;
            }
        }
        return top;
    }

    /**
     * @param {number[]} ownedChunks
     * @return {number}
     */
    join(ownedChunks) {
        const uid = this.freeIDs.length > 0 ? this._popFree() : this.nextID++;
        this.users.set(uid, new Set(ownedChunks));
        for (const chunk of ownedChunks) {
            if (!this.owners.has(chunk)) {
                this.owners.set(chunk, new Set());
            }
            this.owners.get(chunk).add(uid);
        }
        return uid;
    }

    /**
     * @param {number} userID
     * @return {void}
     */
    leave(userID) {
        for (const chunk of this.users.get(userID)) {
            this.owners.get(chunk).delete(userID);
        }
        this.users.delete(userID);
        this._pushFree(userID);
    }

    /**
     * @param {number} userID
     * @param {number} chunkID
     * @return {number[]}
     */
    request(userID, chunkID) {
        const res = Array.from(this.owners.get(chunkID) || []).sort(
            (a, b) => a - b,
        );
        if (res.length > 0) {
            this.owners.get(chunkID).add(userID);
            this.users.get(userID).add(chunkID);
        }
        return res;
    }
}
```

```csharp
public class FileSharing {
    private Dictionary<int, HashSet<int>> users;
    private Dictionary<int, HashSet<int>> owners;
    private PriorityQueue<int, int> freeIDs;
    private int nextID;

    public FileSharing(int m) {
        users = new Dictionary<int, HashSet<int>>();
        owners = new Dictionary<int, HashSet<int>>();
        freeIDs = new PriorityQueue<int, int>();
        nextID = 1;
    }

    public int Join(int[] ownedChunks) {
        int uid = freeIDs.Count > 0 ? freeIDs.Dequeue() : nextID++;
        users[uid] = new HashSet<int>(ownedChunks);
        foreach (int chunk in ownedChunks) {
            if (!owners.ContainsKey(chunk)) {
                owners[chunk] = new HashSet<int>();
            }
            owners[chunk].Add(uid);
        }
        return uid;
    }

    public void Leave(int userID) {
        foreach (int chunk in users[userID]) {
            owners[chunk].Remove(userID);
        }
        users.Remove(userID);
        freeIDs.Enqueue(userID, userID);
    }

    public IList<int> Request(int userID, int chunkID) {
        var res = owners.ContainsKey(chunkID)
            ? owners[chunkID].ToList()
            : new List<int>();
        res.Sort();
        if (res.Count > 0) {
            owners[chunkID].Add(userID);
            users[userID].Add(chunkID);
        }
        return res;
    }
}
```

```go
type FileSharing struct {
    users   map[int]map[int]bool
    owners  map[int]map[int]bool
    freeIDs []int
    nextID  int
}

func Constructor(m int) FileSharing {
    return FileSharing{
        users:   make(map[int]map[int]bool),
        owners:  make(map[int]map[int]bool),
        freeIDs: []int{},
        nextID:  1,
    }
}

func (f *FileSharing) pushFree(val int) {
    f.freeIDs = append(f.freeIDs, val)
    i := len(f.freeIDs) - 1
    for i > 0 {
        p := (i - 1) / 2
        if f.freeIDs[p] <= f.freeIDs[i] {
            break
        }
        f.freeIDs[p], f.freeIDs[i] = f.freeIDs[i], f.freeIDs[p]
        i = p
    }
}

func (f *FileSharing) popFree() int {
    top := f.freeIDs[0]
    last := f.freeIDs[len(f.freeIDs)-1]
    f.freeIDs = f.freeIDs[:len(f.freeIDs)-1]
    if len(f.freeIDs) > 0 {
        f.freeIDs[0] = last
        i := 0
        for 2*i+1 < len(f.freeIDs) {
            j := 2*i + 1
            if j+1 < len(f.freeIDs) && f.freeIDs[j+1] < f.freeIDs[j] {
                j++
            }
            if f.freeIDs[i] <= f.freeIDs[j] {
                break
            }
            f.freeIDs[i], f.freeIDs[j] = f.freeIDs[j], f.freeIDs[i]
            i = j
        }
    }
    return top
}

func (f *FileSharing) Join(ownedChunks []int) int {
    uid := f.nextID
    if len(f.freeIDs) > 0 {
        uid = f.popFree()
    } else {
        f.nextID++
    }

    f.users[uid] = make(map[int]bool)
    for _, chunk := range ownedChunks {
        f.users[uid][chunk] = true
        if f.owners[chunk] == nil {
            f.owners[chunk] = make(map[int]bool)
        }
        f.owners[chunk][uid] = true
    }
    return uid
}

func (f *FileSharing) Leave(userID int) {
    for chunk := range f.users[userID] {
        delete(f.owners[chunk], userID)
    }
    delete(f.users, userID)
    f.pushFree(userID)
}

func (f *FileSharing) Request(userID int, chunkID int) []int {
    res := []int{}
    for uid := range f.owners[chunkID] {
        res = append(res, uid)
    }
    sort.Ints(res)
    if len(res) > 0 {
        f.owners[chunkID][userID] = true
        f.users[userID][chunkID] = true
    }
    return res
}
```

```kotlin
class FileSharing(m: Int) {
    private val users = mutableMapOf<Int, MutableSet<Int>>()
    private val owners = mutableMapOf<Int, MutableSet<Int>>()
    private val freeIDs = java.util.PriorityQueue<Int>()
    private var nextID = 1

    fun join(ownedChunks: List<Int>): Int {
        val uid = if (freeIDs.isEmpty()) nextID++ else freeIDs.poll()
        users[uid] = ownedChunks.toMutableSet()
        for (chunk in ownedChunks) {
            owners.getOrPut(chunk) { mutableSetOf() }.add(uid)
        }
        return uid
    }

    fun leave(userID: Int) {
        for (chunk in users.remove(userID)!!) {
            owners[chunk]!!.remove(userID)
        }
        freeIDs.offer(userID)
    }

    fun request(userID: Int, chunkID: Int): List<Int> {
        val res = owners[chunkID]?.sorted() ?: emptyList()
        if (res.isNotEmpty()) {
            owners[chunkID]!!.add(userID)
            users[userID]!!.add(chunkID)
        }
        return res
    }
}
```

```swift
class FileSharing {
    private var users = [Int: Set<Int>]()
    private var owners = [Int: Set<Int>]()
    private var freeIDs = [Int]()
    private var nextID = 1

    init(_ m: Int) {}

    private func pushFree(_ val: Int) {
        freeIDs.append(val)
        var i = freeIDs.count - 1
        while i > 0 {
            let p = (i - 1) / 2
            if freeIDs[p] <= freeIDs[i] { break }
            freeIDs.swapAt(p, i)
            i = p
        }
    }

    private func popFree() -> Int {
        let top = freeIDs[0]
        let last = freeIDs.removeLast()
        if !freeIDs.isEmpty {
            freeIDs[0] = last
            var i = 0
            while 2 * i + 1 < freeIDs.count {
                var j = 2 * i + 1
                if j + 1 < freeIDs.count && freeIDs[j + 1] < freeIDs[j] {
                    j += 1
                }
                if freeIDs[i] <= freeIDs[j] { break }
                freeIDs.swapAt(i, j)
                i = j
            }
        }
        return top
    }

    func join(_ ownedChunks: [Int]) -> Int {
        let uid: Int
        if !freeIDs.isEmpty {
            uid = popFree()
        } else {
            uid = nextID
            nextID += 1
        }
        users[uid] = Set(ownedChunks)
        for chunk in ownedChunks {
            owners[chunk, default: []].insert(uid)
        }
        return uid
    }

    func leave(_ userID: Int) {
        for chunk in users.removeValue(forKey: userID)! {
            owners[chunk]!.remove(userID)
        }
        pushFree(userID)
    }

    func request(_ userID: Int, _ chunkID: Int) -> [Int] {
        let res = (owners[chunkID] ?? []).sorted()
        if !res.isEmpty {
            owners[chunkID]!.insert(userID)
            users[userID]!.insert(chunkID)
        }
        return res
    }
}
```

```rust
use std::cmp::Reverse;
use std::collections::{BinaryHeap, HashMap, HashSet};

struct FileSharing {
    users: HashMap<i32, HashSet<i32>>,
    owners: HashMap<i32, HashSet<i32>>,
    free_ids: BinaryHeap<Reverse<i32>>,
    next_id: i32,
}

impl FileSharing {
    fn new(_m: i32) -> Self {
        Self {
            users: HashMap::new(),
            owners: HashMap::new(),
            free_ids: BinaryHeap::new(),
            next_id: 1,
        }
    }

    fn join(&mut self, owned_chunks: Vec<i32>) -> i32 {
        let uid = if let Some(Reverse(id)) = self.free_ids.pop() {
            id
        } else {
            let id = self.next_id;
            self.next_id += 1;
            id
        };

        self.users
            .insert(uid, owned_chunks.iter().copied().collect());
        for chunk in owned_chunks {
            self.owners.entry(chunk).or_default().insert(uid);
        }
        uid
    }

    fn leave(&mut self, user_id: i32) {
        if let Some(chunks) = self.users.remove(&user_id) {
            for chunk in chunks {
                if let Some(chunk_owners) = self.owners.get_mut(&chunk) {
                    chunk_owners.remove(&user_id);
                }
            }
        }
        self.free_ids.push(Reverse(user_id));
    }

    fn request(&mut self, user_id: i32, chunk_id: i32) -> Vec<i32> {
        let mut res: Vec<i32> = self
            .owners
            .get(&chunk_id)
            .map(|s| s.iter().copied().collect())
            .unwrap_or_default();
        res.sort_unstable();
        if !res.is_empty() {
            self.owners.get_mut(&chunk_id).unwrap().insert(user_id);
            self.users.get_mut(&user_id).unwrap().insert(chunk_id);
        }
        res
    }
}
```

```typescript
class FileSharing {
    private users: Map<number, Set<number>>;
    private owners: Map<number, Set<number>>;
    private freeIDs: number[];
    private nextID: number;

    /**
     * @param {number} m
     */
    constructor(m: number) {
        this.users = new Map();
        this.owners = new Map();
        this.freeIDs = [];
        this.nextID = 1;
    }

    /**
     * @param {number} val
     * @return {void}
     */
    private _pushFree(val: number): void {
        const heap = this.freeIDs;
        heap.push(val);
        let i = heap.length - 1;
        while (i > 0) {
            const p = (i - 1) >> 1;
            if (heap[p] <= heap[i]) break;
            [heap[p], heap[i]] = [heap[i], heap[p]];
            i = p;
        }
    }

    /**
     * @return {number}
     */
    private _popFree(): number {
        const heap = this.freeIDs;
        const top = heap[0];
        const last = heap.pop()!;
        if (heap.length > 0) {
            heap[0] = last;
            let i = 0;
            while (2 * i + 1 < heap.length) {
                let j = 2 * i + 1;
                if (j + 1 < heap.length && heap[j + 1] < heap[j]) j++;
                if (heap[i] <= heap[j]) break;
                [heap[i], heap[j]] = [heap[j], heap[i]];
                i = j;
            }
        }
        return top;
    }

    /**
     * @param {number[]} ownedChunks
     * @return {number}
     */
    join(ownedChunks: number[]): number {
        const uid = this.freeIDs.length > 0 ? this._popFree() : this.nextID++;
        this.users.set(uid, new Set(ownedChunks));
        for (const chunk of ownedChunks) {
            if (!this.owners.has(chunk)) {
                this.owners.set(chunk, new Set());
            }
            this.owners.get(chunk)!.add(uid);
        }
        return uid;
    }

    /**
     * @param {number} userID
     * @return {void}
     */
    leave(userID: number): void {
        for (const chunk of this.users.get(userID)!) {
            this.owners.get(chunk)!.delete(userID);
        }
        this.users.delete(userID);
        this._pushFree(userID);
    }

    /**
     * @param {number} userID
     * @param {number} chunkID
     * @return {number[]}
     */
    request(userID: number, chunkID: number): number[] {
        const res = Array.from(this.owners.get(chunkID) || []).sort(
            (a, b) => a - b,
        );
        if (res.length > 0) {
            this.owners.get(chunkID)!.add(userID);
            this.users.get(userID)!.add(chunkID);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity:
  - `FileSharing`: $O(1)$
  - `join`: $O(\log U + k)$
  - `leave`: $O(\log U + c)$
  - `request`: $O(p \log p)$
- Space complexity: $O(U + E)$

> Where $U$ is the maximum number of simultaneous users, $k$ is the length of `ownedChunks`, $c$ is the number of chunks owned by the leaving user, $p$ is the number of current owners of `chunkID`, and $E$ is the total number of active user-chunk ownership pairs.

---

## 2. Min-Heap + Lazy Deletion (Session Versioning)

### Intuition

If a user accumulates many chunks through `request` calls and then leaves, eagerly removing them from every chunk's owner set costs $O(c)$ time and requires maintaining the reverse map `users`.

Instead, we can assign each `join` call a unique, monotonically increasing session version (`ver`) and store `owners[chunkID][userID] = ver` along with an `activeVersion[userID]` map. When a user leaves, we simply erase `userID` from `activeVersion` and return `userID` to the min-heap in $O(\log U)$ time. When `request(userID, chunkID)` runs, any stored owner whose version does not match `activeVersion[uid]` either left or was replaced by a newer user reusing the same ID, so we prune it lazily on the spot. Each stale entry is deleted at most once across the entire lifetime of the system.

### Algorithm

1. Initialize:
   - `activeVersion`: map from active `userID` to its unique session version.
   - `owners`: map from `chunkID` to a map of `userID -> sessionVersion`.
   - `freeIDs`: min-heap of released user IDs.
   - `nextID = 1`, `nextVersion = 1`.
2. **`join(ownedChunks)`**:
   - Pop the smallest ID from `freeIDs` if non-empty; otherwise allocate `nextID` and increment it.
   - Assign `ver = nextVersion++` and record `activeVersion[uid] = ver`.
   - For each chunk `c` in `ownedChunks`, set `owners[c][uid] = ver`.
   - Return `uid`.
3. **`leave(userID)`**:
   - Delete `userID` from `activeVersion` and push `userID` onto `freeIDs`.
4. **`request(userID, chunkID)`**:
   - If `chunkID` is not in `owners`, return an empty list.
   - Iterate through all `(uid, ver)` entries in `owners[chunkID]`:
     - If `activeVersion.get(uid) == ver`, append `uid` to `res`.
     - Otherwise, record `uid` as stale and remove it from `owners[chunkID]`.
   - If `res` is non-empty, sort `res` in ascending order and set `owners[chunkID][userID] = activeVersion[userID]`.
   - Return `res`.

::tabs-start

```python
class FileSharing:
    def __init__(self, m: int):
        self.active_ver = {}
        self.owners = defaultdict(dict)
        self.free_ids = []
        self.next_id = 1
        self.next_ver = 1

    def join(self, ownedChunks: List[int]) -> int:
        if self.free_ids:
            uid = heapq.heappop(self.free_ids)
        else:
            uid = self.next_id
            self.next_id += 1

        ver = self.next_ver
        self.next_ver += 1
        self.active_ver[uid] = ver

        for chunk in ownedChunks:
            self.owners[chunk][uid] = ver
        return uid

    def leave(self, userID: int) -> None:
        del self.active_ver[userID]
        heapq.heappush(self.free_ids, userID)

    def request(self, userID: int, chunkID: int) -> List[int]:
        chunk_owners = self.owners.get(chunkID)
        if not chunk_owners:
            return []

        res = []
        stale = []
        for uid, ver in chunk_owners.items():
            if self.active_ver.get(uid) == ver:
                res.append(uid)
            else:
                stale.append(uid)

        for uid in stale:
            del chunk_owners[uid]

        if res:
            res.sort()
            chunk_owners[userID] = self.active_ver[userID]
        return res
```

```java
class FileSharing {
    private Map<Integer, Integer> activeVer;
    private Map<Integer, Map<Integer, Integer>> owners;
    private PriorityQueue<Integer> freeIDs;
    private int nextID;
    private int nextVer;

    public FileSharing(int m) {
        this.activeVer = new HashMap<>();
        this.owners = new HashMap<>();
        this.freeIDs = new PriorityQueue<>();
        this.nextID = 1;
        this.nextVer = 1;
    }

    public int join(List<Integer> ownedChunks) {
        int uid = freeIDs.isEmpty() ? nextID++ : freeIDs.poll();
        int ver = nextVer++;
        activeVer.put(uid, ver);
        for (int chunk : ownedChunks) {
            owners.computeIfAbsent(chunk, k -> new HashMap<>()).put(uid, ver);
        }
        return uid;
    }

    public void leave(int userID) {
        activeVer.remove(userID);
        freeIDs.offer(userID);
    }

    public List<Integer> request(int userID, int chunkID) {
        Map<Integer, Integer> chunkOwners = owners.get(chunkID);
        if (chunkOwners == null || chunkOwners.isEmpty()) {
            return new ArrayList<>();
        }

        List<Integer> res = new ArrayList<>();
        Iterator<Map.Entry<Integer, Integer>> it = chunkOwners.entrySet().iterator();
        while (it.hasNext()) {
            Map.Entry<Integer, Integer> entry = it.next();
            Integer curVer = activeVer.get(entry.getKey());
            if (curVer != null && curVer.equals(entry.getValue())) {
                res.add(entry.getKey());
            } else {
                it.remove();
            }
        }

        if (!res.isEmpty()) {
            Collections.sort(res);
            chunkOwners.put(userID, activeVer.get(userID));
        }
        return res;
    }
}
```

```cpp
class FileSharing {
private:
    unordered_map<int, int> activeVer;
    unordered_map<int, unordered_map<int, int>> owners;
    priority_queue<int, vector<int>, greater<int>> freeIDs;
    int nextID = 1;
    int nextVer = 1;

public:
    FileSharing(int m) {}

    int join(vector<int> ownedChunks) {
        int uid;
        if (!freeIDs.empty()) {
            uid = freeIDs.top();
            freeIDs.pop();
        } else {
            uid = nextID++;
        }

        int ver = nextVer++;
        activeVer[uid] = ver;
        for (int chunk : ownedChunks) {
            owners[chunk][uid] = ver;
        }
        return uid;
    }

    void leave(int userID) {
        activeVer.erase(userID);
        freeIDs.push(userID);
    }

    vector<int> request(int userID, int chunkID) {
        auto itMap = owners.find(chunkID);
        if (itMap == owners.end() || itMap->second.empty()) {
            return {};
        }

        auto& chunkOwners = itMap->second;
        vector<int> res;
        for (auto it = chunkOwners.begin(); it != chunkOwners.end(); ) {
            auto actIt = activeVer.find(it->first);
            if (actIt != activeVer.end() && actIt->second == it->second) {
                res.push_back(it->first);
                ++it;
            } else {
                it = chunkOwners.erase(it);
            }
        }

        if (!res.empty()) {
            sort(res.begin(), res.end());
            chunkOwners[userID] = activeVer[userID];
        }
        return res;
    }
};
```

```javascript
class FileSharing {
    /**
     * @param {number} m
     */
    constructor(m) {
        this.activeVer = new Map();
        this.owners = new Map();
        this.freeIDs = [];
        this.nextID = 1;
        this.nextVer = 1;
    }

    /**
     * @param {number} val
     * @return {void}
     */
    _pushFree(val) {
        const heap = this.freeIDs;
        heap.push(val);
        let i = heap.length - 1;
        while (i > 0) {
            const p = (i - 1) >> 1;
            if (heap[p] <= heap[i]) break;
            [heap[p], heap[i]] = [heap[i], heap[p]];
            i = p;
        }
    }

    /**
     * @return {number}
     */
    _popFree() {
        const heap = this.freeIDs;
        const top = heap[0];
        const last = heap.pop();
        if (heap.length > 0) {
            heap[0] = last;
            let i = 0;
            while (2 * i + 1 < heap.length) {
                let j = 2 * i + 1;
                if (j + 1 < heap.length && heap[j + 1] < heap[j]) j++;
                if (heap[i] <= heap[j]) break;
                [heap[i], heap[j]] = [heap[j], heap[i]];
                i = j;
            }
        }
        return top;
    }

    /**
     * @param {number[]} ownedChunks
     * @return {number}
     */
    join(ownedChunks) {
        const uid = this.freeIDs.length > 0 ? this._popFree() : this.nextID++;
        const ver = this.nextVer++;
        this.activeVer.set(uid, ver);
        for (const chunk of ownedChunks) {
            if (!this.owners.has(chunk)) {
                this.owners.set(chunk, new Map());
            }
            this.owners.get(chunk).set(uid, ver);
        }
        return uid;
    }

    /**
     * @param {number} userID
     * @return {void}
     */
    leave(userID) {
        this.activeVer.delete(userID);
        this._pushFree(userID);
    }

    /**
     * @param {number} userID
     * @param {number} chunkID
     * @return {number[]}
     */
    request(userID, chunkID) {
        const chunkOwners = this.owners.get(chunkID);
        if (!chunkOwners || chunkOwners.size === 0) return [];

        const res = [];
        for (const [uid, ver] of chunkOwners) {
            if (this.activeVer.get(uid) === ver) {
                res.push(uid);
            } else {
                chunkOwners.delete(uid);
            }
        }

        if (res.length > 0) {
            res.sort((a, b) => a - b);
            chunkOwners.set(userID, this.activeVer.get(userID));
        }
        return res;
    }
}
```

```csharp
public class FileSharing {
    private Dictionary<int, int> activeVer;
    private Dictionary<int, Dictionary<int, int>> owners;
    private PriorityQueue<int, int> freeIDs;
    private int nextID;
    private int nextVer;

    public FileSharing(int m) {
        activeVer = new Dictionary<int, int>();
        owners = new Dictionary<int, Dictionary<int, int>>();
        freeIDs = new PriorityQueue<int, int>();
        nextID = 1;
        nextVer = 1;
    }

    public int Join(int[] ownedChunks) {
        int uid = freeIDs.Count > 0 ? freeIDs.Dequeue() : nextID++;
        int ver = nextVer++;
        activeVer[uid] = ver;
        foreach (int chunk in ownedChunks) {
            if (!owners.ContainsKey(chunk)) {
                owners[chunk] = new Dictionary<int, int>();
            }
            owners[chunk][uid] = ver;
        }
        return uid;
    }

    public void Leave(int userID) {
        activeVer.Remove(userID);
        freeIDs.Enqueue(userID, userID);
    }

    public IList<int> Request(int userID, int chunkID) {
        if (!owners.TryGetValue(chunkID, out var chunkOwners) || chunkOwners.Count == 0) {
            return new List<int>();
        }

        var res = new List<int>();
        var stale = new List<int>();
        foreach (var kvp in chunkOwners) {
            if (activeVer.TryGetValue(kvp.Key, out int curVer) && curVer == kvp.Value) {
                res.Add(kvp.Key);
            } else {
                stale.Add(kvp.Key);
            }
        }

        foreach (int uid in stale) {
            chunkOwners.Remove(uid);
        }

        if (res.Count > 0) {
            res.Sort();
            chunkOwners[userID] = activeVer[userID];
        }
        return res;
    }
}
```

```go
type FileSharing struct {
    activeVer map[int]int
    owners    map[int]map[int]int
    freeIDs   []int
    nextID    int
    nextVer   int
}

func Constructor(m int) FileSharing {
    return FileSharing{
        activeVer: make(map[int]int),
        owners:    make(map[int]map[int]int),
        freeIDs:   []int{},
        nextID:    1,
        nextVer:   1,
    }
}

func (f *FileSharing) pushFree(val int) {
    f.freeIDs = append(f.freeIDs, val)
    i := len(f.freeIDs) - 1
    for i > 0 {
        p := (i - 1) / 2
        if f.freeIDs[p] <= f.freeIDs[i] {
            break
        }
        f.freeIDs[p], f.freeIDs[i] = f.freeIDs[i], f.freeIDs[p]
        i = p
    }
}

func (f *FileSharing) popFree() int {
    top := f.freeIDs[0]
    last := f.freeIDs[len(f.freeIDs)-1]
    f.freeIDs = f.freeIDs[:len(f.freeIDs)-1]
    if len(f.freeIDs) > 0 {
        f.freeIDs[0] = last
        i := 0
        for 2*i+1 < len(f.freeIDs) {
            j := 2*i + 1
            if j+1 < len(f.freeIDs) && f.freeIDs[j+1] < f.freeIDs[j] {
                j++
            }
            if f.freeIDs[i] <= f.freeIDs[j] {
                break
            }
            f.freeIDs[i], f.freeIDs[j] = f.freeIDs[j], f.freeIDs[i]
            i = j
        }
    }
    return top
}

func (f *FileSharing) Join(ownedChunks []int) int {
    uid := f.nextID
    if len(f.freeIDs) > 0 {
        uid = f.popFree()
    } else {
        f.nextID++
    }

    ver := f.nextVer
    f.nextVer++
    f.activeVer[uid] = ver

    for _, chunk := range ownedChunks {
        if f.owners[chunk] == nil {
            f.owners[chunk] = make(map[int]int)
        }
        f.owners[chunk][uid] = ver
    }
    return uid
}

func (f *FileSharing) Leave(userID int) {
    delete(f.activeVer, userID)
    f.pushFree(userID)
}

func (f *FileSharing) Request(userID int, chunkID int) []int {
    chunkOwners := f.owners[chunkID]
    if len(chunkOwners) == 0 {
        return []int{}
    }

    res := []int{}
    for uid, ver := range chunkOwners {
        if curVer, ok := f.activeVer[uid]; ok && curVer == ver {
            res = append(res, uid)
        } else {
            delete(chunkOwners, uid)
        }
    }

    if len(res) > 0 {
        sort.Ints(res)
        chunkOwners[userID] = f.activeVer[userID]
    }
    return res
}
```

```kotlin
class FileSharing(m: Int) {
    private val activeVer = mutableMapOf<Int, Int>()
    private val owners = mutableMapOf<Int, MutableMap<Int, Int>>()
    private val freeIDs = java.util.PriorityQueue<Int>()
    private var nextID = 1
    private var nextVer = 1

    fun join(ownedChunks: List<Int>): Int {
        val uid = if (freeIDs.isEmpty()) nextID++ else freeIDs.poll()
        val ver = nextVer++
        activeVer[uid] = ver
        for (chunk in ownedChunks) {
            owners.getOrPut(chunk) { mutableMapOf() }[uid] = ver
        }
        return uid
    }

    fun leave(userID: Int) {
        activeVer.remove(userID)
        freeIDs.offer(userID)
    }

    fun request(userID: Int, chunkID: Int): List<Int> {
        val chunkOwners = owners[chunkID] ?: return emptyList()
        if (chunkOwners.isEmpty()) return emptyList()

        val res = mutableListOf<Int>()
        val it = chunkOwners.entries.iterator()
        while (it.hasNext()) {
            val (uid, ver) = it.next()
            if (activeVer[uid] == ver) {
                res.add(uid)
            } else {
                it.remove()
            }
        }

        if (res.isNotEmpty()) {
            res.sort()
            chunkOwners[userID] = activeVer[userID]!!
        }
        return res
    }
}
```

```swift
class FileSharing {
    private var activeVer = [Int: Int]()
    private var owners = [Int: [Int: Int]]()
    private var freeIDs = [Int]()
    private var nextID = 1
    private var nextVer = 1

    init(_ m: Int) {}

    private func pushFree(_ val: Int) {
        freeIDs.append(val)
        var i = freeIDs.count - 1
        while i > 0 {
            let p = (i - 1) / 2
            if freeIDs[p] <= freeIDs[i] { break }
            freeIDs.swapAt(p, i)
            i = p
        }
    }

    private func popFree() -> Int {
        let top = freeIDs[0]
        let last = freeIDs.removeLast()
        if !freeIDs.isEmpty {
            freeIDs[0] = last
            var i = 0
            while 2 * i + 1 < freeIDs.count {
                var j = 2 * i + 1
                if j + 1 < freeIDs.count && freeIDs[j + 1] < freeIDs[j] {
                    j += 1
                }
                if freeIDs[i] <= freeIDs[j] { break }
                freeIDs.swapAt(i, j)
                i = j
            }
        }
        return top
    }

    func join(_ ownedChunks: [Int]) -> Int {
        let uid: Int
        if !freeIDs.isEmpty {
            uid = popFree()
        } else {
            uid = nextID
            nextID += 1
        }
        let ver = nextVer
        nextVer += 1
        activeVer[uid] = ver

        for chunk in ownedChunks {
            owners[chunk, default: [:]][uid] = ver
        }
        return uid
    }

    func leave(_ userID: Int) {
        activeVer.removeValue(forKey: userID)
        pushFree(userID)
    }

    func request(_ userID: Int, _ chunkID: Int) -> [Int] {
        guard var chunkOwners = owners[chunkID], !chunkOwners.isEmpty else {
            return []
        }

        var res = [Int]()
        var stale = [Int]()
        for (uid, ver) in chunkOwners {
            if activeVer[uid] == ver {
                res.append(uid)
            } else {
                stale.append(uid)
            }
        }

        for uid in stale {
            chunkOwners.removeValue(forKey: uid)
        }

        if !res.isEmpty {
            res.sort()
            chunkOwners[userID] = activeVer[userID]
        }
        owners[chunkID] = chunkOwners
        return res
    }
}
```

```rust
use std::cmp::Reverse;
use std::collections::{BinaryHeap, HashMap};

struct FileSharing {
    active_ver: HashMap<i32, i32>,
    owners: HashMap<i32, HashMap<i32, i32>>,
    free_ids: BinaryHeap<Reverse<i32>>,
    next_id: i32,
    next_ver: i32,
}

impl FileSharing {
    fn new(_m: i32) -> Self {
        Self {
            active_ver: HashMap::new(),
            owners: HashMap::new(),
            free_ids: BinaryHeap::new(),
            next_id: 1,
            next_ver: 1,
        }
    }

    fn join(&mut self, owned_chunks: Vec<i32>) -> i32 {
        let uid = if let Some(Reverse(id)) = self.free_ids.pop() {
            id
        } else {
            let id = self.next_id;
            self.next_id += 1;
            id
        };

        let ver = self.next_ver;
        self.next_ver += 1;
        self.active_ver.insert(uid, ver);

        for chunk in owned_chunks {
            self.owners.entry(chunk).or_default().insert(uid, ver);
        }
        uid
    }

    fn leave(&mut self, user_id: i32) {
        self.active_ver.remove(&user_id);
        self.free_ids.push(Reverse(user_id));
    }

    fn request(&mut self, user_id: i32, chunk_id: i32) -> Vec<i32> {
        let active_ver = &self.active_ver;
        let chunk_owners = match self.owners.get_mut(&chunk_id) {
            Some(map) if !map.is_empty() => map,
            _ => return vec![],
        };

        let mut res = Vec::new();
        chunk_owners.retain(|&uid, &mut ver| {
            if active_ver.get(&uid) == Some(&ver) {
                res.push(uid);
                true
            } else {
                false
            }
        });

        if !res.is_empty() {
            res.sort_unstable();
            chunk_owners.insert(user_id, active_ver[&user_id]);
        }
        res
    }
}
```

```typescript
class FileSharing {
    private activeVer: Map<number, number>;
    private owners: Map<number, Map<number, number>>;
    private freeIDs: number[];
    private nextID: number;
    private nextVer: number;

    /**
     * @param {number} m
     */
    constructor(m: number) {
        this.activeVer = new Map();
        this.owners = new Map();
        this.freeIDs = [];
        this.nextID = 1;
        this.nextVer = 1;
    }

    /**
     * @param {number} val
     * @return {void}
     */
    private _pushFree(val: number): void {
        const heap = this.freeIDs;
        heap.push(val);
        let i = heap.length - 1;
        while (i > 0) {
            const p = (i - 1) >> 1;
            if (heap[p] <= heap[i]) break;
            [heap[p], heap[i]] = [heap[i], heap[p]];
            i = p;
        }
    }

    /**
     * @return {number}
     */
    private _popFree(): number {
        const heap = this.freeIDs;
        const top = heap[0];
        const last = heap.pop()!;
        if (heap.length > 0) {
            heap[0] = last;
            let i = 0;
            while (2 * i + 1 < heap.length) {
                let j = 2 * i + 1;
                if (j + 1 < heap.length && heap[j + 1] < heap[j]) j++;
                if (heap[i] <= heap[j]) break;
                [heap[i], heap[j]] = [heap[j], heap[i]];
                i = j;
            }
        }
        return top;
    }

    /**
     * @param {number[]} ownedChunks
     * @return {number}
     */
    join(ownedChunks: number[]): number {
        const uid = this.freeIDs.length > 0 ? this._popFree() : this.nextID++;
        const ver = this.nextVer++;
        this.activeVer.set(uid, ver);
        for (const chunk of ownedChunks) {
            if (!this.owners.has(chunk)) {
                this.owners.set(chunk, new Map());
            }
            this.owners.get(chunk)!.set(uid, ver);
        }
        return uid;
    }

    /**
     * @param {number} userID
     * @return {void}
     */
    leave(userID: number): void {
        this.activeVer.delete(userID);
        this._pushFree(userID);
    }

    /**
     * @param {number} userID
     * @param {number} chunkID
     * @return {number[]}
     */
    request(userID: number, chunkID: number): number[] {
        const chunkOwners = this.owners.get(chunkID);
        if (!chunkOwners || chunkOwners.size === 0) return [];

        const res: number[] = [];
        for (const [uid, ver] of chunkOwners) {
            if (this.activeVer.get(uid) === ver) {
                res.push(uid);
            } else {
                chunkOwners.delete(uid);
            }
        }

        if (res.length > 0) {
            res.sort((a, b) => a - b);
            chunkOwners.set(userID, this.activeVer.get(userID)!);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity:
  - `FileSharing`: $O(1)$
  - `join`: $O(\log U + k)$
  - `leave`: $O(\log U)$
  - `request`: $O(p \log p)$ amortized
- Space complexity: $O(U + Q)$

> Where $U$ is the maximum number of simultaneous users, $k$ is the length of `ownedChunks`, $p$ is the number of active owners of `chunkID`, and $Q$ is the total number of chunk ownership additions across all `join` and `request` calls.

---

## Common Pitfalls

### Adding the Requester Before Capturing Owners

A frequent bug is inserting `userID` into `owners[chunkID]` before building the return list. The problem specifies that the returned list must reflect ownership *before* the requester acquires the chunk, and only when at least one owner already exists (otherwise the requester does not acquire the chunk at all).

### Pre-Allocating Structures for All `m` Chunks

Because $m$ can be up to $10^5$ while the total number of operations is at most $10^4$, initializing an array of $m$ sets in the constructor wastes time and memory on sparse workloads. Storing chunk owners lazily in a hash map keeps initialization $O(1)$.

### Stale Ownership After User ID Reuse

When a user leaves and a new user immediately reuses the same ID, failing to clear (or version-tag) the previous user's chunk ownership causes the new user to inherit chunks they do not own. Always remove all chunks belonging to the departing user or validate entries against a unique session version.
