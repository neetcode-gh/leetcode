## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Heaps / Priority Queues** - Always extracting the smallest available freed video ID in logarithmic time
- **Hash Maps** - Storing and updating active video records by ID in $O(1)$ average time
- **Object-Oriented Design** - Encapsulating per-video metadata and maintaining consistent state across operations

---

## 1. Hash Map + Min-Heap

### Intuition

Every operation except ID allocation is a direct lookup or update by `videoId`, which fits a hash map mapping each active `videoId` to its content and counters (`likes`, `dislikes`, `views`).

For ID allocation, we always need the smallest nonnegative ID not currently in use. Rather than pre-populating all possible IDs up to $10^5$, we maintain a counter `nextId` starting at `0` for never-used IDs alongside a min-heap `freeIds` storing IDs freed by `remove`. When uploading, we reuse the smallest ID from `freeIds` if one is available; otherwise we assign `nextId` and increment it. When removing, we only push `videoId` into `freeIds` if it currently exists in the hash map, guaranteeing that no ID ever appears twice in the heap.

### Algorithm

1. Maintain:
    - `videos`: hash map from `videoId` to a record containing `(content, likes, dislikes, views)`.
    - `freeIds`: min-heap of removed IDs available for reuse.
    - `nextId`: integer initialized to `0`.
2. `upload(video)`:
    - If `freeIds` is non-empty, pop the smallest ID; otherwise take `nextId` and increment `nextId`.
    - Insert a new record `(video, 0, 0, 0)` into `videos[id]` and return `id`.
3. `remove(videoId)`:
    - If `videoId` exists in `videos`, delete it from `videos` and push `videoId` onto `freeIds`.
4. `watch(videoId, startMinute, endMinute)`:
    - If `videoId` is not in `videos`, return `"-1"`.
    - Increment the video's `views` and return the substring from `startMinute` through `min(endMinute, len(content) - 1)`, inclusive.
5. `like(videoId)` and `dislike(videoId)`:
    - If `videoId` exists in `videos`, increment the corresponding counter.
6. `getLikesAndDislikes(videoId)` and `getViews(videoId)`:
    - Return `[likes, dislikes]` / `views` if `videoId` exists, or `[-1]` / `-1` otherwise.

::tabs-start

```python
class VideoSharingPlatform:
    def __init__(self):
        self.videos = {}
        self.free_ids = []
        self.next_id = 0

    def upload(self, video: str) -> int:
        if self.free_ids:
            video_id = heapq.heappop(self.free_ids)
        else:
            video_id = self.next_id
            self.next_id += 1
        self.videos[video_id] = [video, 0, 0, 0]
        return video_id

    def remove(self, videoId: int) -> None:
        if videoId in self.videos:
            del self.videos[videoId]
            heapq.heappush(self.free_ids, videoId)

    def watch(self, videoId: int, startMinute: int, endMinute: int) -> str:
        if videoId not in self.videos:
            return "-1"
        v = self.videos[videoId]
        v[3] += 1
        return v[0][startMinute : endMinute + 1]

    def like(self, videoId: int) -> None:
        if videoId in self.videos:
            self.videos[videoId][1] += 1

    def dislike(self, videoId: int) -> None:
        if videoId in self.videos:
            self.videos[videoId][2] += 1

    def getLikesAndDislikes(self, videoId: int) -> List[int]:
        if videoId not in self.videos:
            return [-1]
        v = self.videos[videoId]
        return [v[1], v[2]]

    def getViews(self, videoId: int) -> int:
        if videoId not in self.videos:
            return -1
        return self.videos[videoId][3]
```

```java
class VideoSharingPlatform {
    private static class Video {
        String content;
        int likes;
        int dislikes;
        int views;

        Video(String content) {
            this.content = content;
        }
    }

    private final Map<Integer, Video> videos;
    private final PriorityQueue<Integer> freeIds;
    private int nextId;

    public VideoSharingPlatform() {
        videos = new HashMap<>();
        freeIds = new PriorityQueue<>();
        nextId = 0;
    }

    public int upload(String video) {
        int id = freeIds.isEmpty() ? nextId++ : freeIds.poll();
        videos.put(id, new Video(video));
        return id;
    }

    public void remove(int videoId) {
        if (videos.remove(videoId) != null) {
            freeIds.offer(videoId);
        }
    }

    public String watch(int videoId, int startMinute, int endMinute) {
        Video v = videos.get(videoId);
        if (v == null) {
            return "-1";
        }
        v.views++;
        int end = Math.min(endMinute + 1, v.content.length());
        return v.content.substring(startMinute, end);
    }

    public void like(int videoId) {
        Video v = videos.get(videoId);
        if (v != null) {
            v.likes++;
        }
    }

    public void dislike(int videoId) {
        Video v = videos.get(videoId);
        if (v != null) {
            v.dislikes++;
        }
    }

    public int[] getLikesAndDislikes(int videoId) {
        Video v = videos.get(videoId);
        if (v == null) {
            return new int[]{-1};
        }
        return new int[]{v.likes, v.dislikes};
    }

    public int getViews(int videoId) {
        Video v = videos.get(videoId);
        return v == null ? -1 : v.views;
    }
}
```

```cpp
class VideoSharingPlatform {
private:
    struct Video {
        string content;
        int likes = 0;
        int dislikes = 0;
        int views = 0;
    };

    unordered_map<int, Video> videos;
    priority_queue<int, vector<int>, greater<int>> freeIds;
    int nextId = 0;

public:
    VideoSharingPlatform() {}

    int upload(string video) {
        int id;
        if (!freeIds.empty()) {
            id = freeIds.top();
            freeIds.pop();
        } else {
            id = nextId++;
        }
        videos[id] = Video{move(video), 0, 0, 0};
        return id;
    }

    void remove(int videoId) {
        if (videos.erase(videoId)) {
            freeIds.push(videoId);
        }
    }

    string watch(int videoId, int startMinute, int endMinute) {
        auto it = videos.find(videoId);
        if (it == videos.end()) {
            return "-1";
        }
        auto& v = it->second;
        v.views++;
        int len = min(endMinute + 1, (int)v.content.size()) - startMinute;
        return v.content.substr(startMinute, len);
    }

    void like(int videoId) {
        auto it = videos.find(videoId);
        if (it != videos.end()) {
            it->second.likes++;
        }
    }

    void dislike(int videoId) {
        auto it = videos.find(videoId);
        if (it != videos.end()) {
            it->second.dislikes++;
        }
    }

    vector<int> getLikesAndDislikes(int videoId) {
        auto it = videos.find(videoId);
        if (it == videos.end()) {
            return {-1};
        }
        return {it->second.likes, it->second.dislikes};
    }

    int getViews(int videoId) {
        auto it = videos.find(videoId);
        return it == videos.end() ? -1 : it->second.views;
    }
};
```

```javascript
class VideoSharingPlatform {
    constructor() {
        this.videos = new Map();
        this.freeIds = [];
        this.nextId = 0;
    }

    /**
     * @param {number} id
     * @return {void}
     */
    pushId(id) {
        const h = this.freeIds;
        h.push(id);
        let i = h.length - 1;
        while (i > 0) {
            const p = (i - 1) >> 1;
            if (h[p] <= h[i]) break;
            [h[p], h[i]] = [h[i], h[p]];
            i = p;
        }
    }

    /**
     * @return {number}
     */
    popId() {
        const h = this.freeIds;
        const top = h[0];
        const last = h.pop();
        if (h.length > 0) {
            h[0] = last;
            let i = 0;
            while (i * 2 + 1 < h.length) {
                let j = i * 2 + 1;
                if (j + 1 < h.length && h[j + 1] < h[j]) j++;
                if (h[i] <= h[j]) break;
                [h[i], h[j]] = [h[j], h[i]];
                i = j;
            }
        }
        return top;
    }

    /**
     * @param {string} video
     * @return {number}
     */
    upload(video) {
        const id = this.freeIds.length > 0 ? this.popId() : this.nextId++;
        this.videos.set(id, { content: video, likes: 0, dislikes: 0, views: 0 });
        return id;
    }

    /**
     * @param {number} videoId
     * @return {void}
     */
    remove(videoId) {
        if (this.videos.delete(videoId)) {
            this.pushId(videoId);
        }
    }

    /**
     * @param {number} videoId
     * @param {number} startMinute
     * @param {number} endMinute
     * @return {string}
     */
    watch(videoId, startMinute, endMinute) {
        const v = this.videos.get(videoId);
        if (!v) return '-1';
        v.views++;
        return v.content.slice(startMinute, endMinute + 1);
    }

    /**
     * @param {number} videoId
     * @return {void}
     */
    like(videoId) {
        const v = this.videos.get(videoId);
        if (v) v.likes++;
    }

    /**
     * @param {number} videoId
     * @return {void}
     */
    dislike(videoId) {
        const v = this.videos.get(videoId);
        if (v) v.dislikes++;
    }

    /**
     * @param {number} videoId
     * @return {number[]}
     */
    getLikesAndDislikes(videoId) {
        const v = this.videos.get(videoId);
        return v ? [v.likes, v.dislikes] : [-1];
    }

    /**
     * @param {number} videoId
     * @return {number}
     */
    getViews(videoId) {
        const v = this.videos.get(videoId);
        return v ? v.views : -1;
    }
}
```

```csharp
public class VideoSharingPlatform {
    private class Video {
        public string Content;
        public int Likes;
        public int Dislikes;
        public int Views;

        public Video(string content) {
            Content = content;
        }
    }

    private readonly Dictionary<int, Video> videos;
    private readonly PriorityQueue<int, int> freeIds;
    private int nextId;

    public VideoSharingPlatform() {
        videos = new Dictionary<int, Video>();
        freeIds = new PriorityQueue<int, int>();
        nextId = 0;
    }

    public int Upload(string video) {
        int id = freeIds.Count > 0 ? freeIds.Dequeue() : nextId++;
        videos[id] = new Video(video);
        return id;
    }

    public void Remove(int videoId) {
        if (videos.Remove(videoId)) {
            freeIds.Enqueue(videoId, videoId);
        }
    }

    public string Watch(int videoId, int startMinute, int endMinute) {
        if (!videos.TryGetValue(videoId, out var v)) {
            return "-1";
        }
        v.Views++;
        int len = Math.Min(endMinute + 1, v.Content.Length) - startMinute;
        return v.Content.Substring(startMinute, len);
    }

    public void Like(int videoId) {
        if (videos.TryGetValue(videoId, out var v)) {
            v.Likes++;
        }
    }

    public void Dislike(int videoId) {
        if (videos.TryGetValue(videoId, out var v)) {
            v.Dislikes++;
        }
    }

    public int[] GetLikesAndDislikes(int videoId) {
        if (!videos.TryGetValue(videoId, out var v)) {
            return new int[] { -1 };
        }
        return new int[] { v.Likes, v.Dislikes };
    }

    public int GetViews(int videoId) {
        return videos.TryGetValue(videoId, out var v) ? v.Views : -1;
    }
}
```

```go
type videoRecord struct {
    content  string
    likes    int
    dislikes int
    views    int
}

type VideoSharingPlatform struct {
    videos  map[int]*videoRecord
    freeIds []int
    nextId  int
}

func Constructor() VideoSharingPlatform {
    return VideoSharingPlatform{
        videos: make(map[int]*videoRecord),
    }
}

func (v *VideoSharingPlatform) pushId(id int) {
    v.freeIds = append(v.freeIds, id)
    for i := len(v.freeIds) - 1; i > 0; {
        p := (i - 1) / 2
        if v.freeIds[p] <= v.freeIds[i] {
            break
        }
        v.freeIds[p], v.freeIds[i] = v.freeIds[i], v.freeIds[p]
        i = p
    }
}

func (v *VideoSharingPlatform) popId() int {
    h := v.freeIds
    top := h[0]
    last := h[len(h)-1]
    h = h[:len(h)-1]
    if len(h) > 0 {
        h[0] = last
        for i := 0; i*2+1 < len(h); {
            j := i*2 + 1
            if j+1 < len(h) && h[j+1] < h[j] {
                j++
            }
            if h[i] <= h[j] {
                break
            }
            h[i], h[j] = h[j], h[i]
            i = j
        }
    }
    v.freeIds = h
    return top
}

func (v *VideoSharingPlatform) Upload(video string) int {
    var id int
    if len(v.freeIds) > 0 {
        id = v.popId()
    } else {
        id = v.nextId
        v.nextId++
    }
    v.videos[id] = &videoRecord{content: video}
    return id
}

func (v *VideoSharingPlatform) Remove(videoId int) {
    if _, ok := v.videos[videoId]; ok {
        delete(v.videos, videoId)
        v.pushId(videoId)
    }
}

func (v *VideoSharingPlatform) Watch(videoId int, startMinute int, endMinute int) string {
    rec, ok := v.videos[videoId]
    if !ok {
        return "-1"
    }
    rec.views++
    end := endMinute + 1
    if end > len(rec.content) {
        end = len(rec.content)
    }
    return rec.content[startMinute:end]
}

func (v *VideoSharingPlatform) Like(videoId int) {
    if rec, ok := v.videos[videoId]; ok {
        rec.likes++
    }
}

func (v *VideoSharingPlatform) Dislike(videoId int) {
    if rec, ok := v.videos[videoId]; ok {
        rec.dislikes++
    }
}

func (v *VideoSharingPlatform) GetLikesAndDislikes(videoId int) []int {
    if rec, ok := v.videos[videoId]; ok {
        return []int{rec.likes, rec.dislikes}
    }
    return []int{-1}
}

func (v *VideoSharingPlatform) GetViews(videoId int) int {
    if rec, ok := v.videos[videoId]; ok {
        return rec.views
    }
    return -1
}
```

```kotlin
class VideoSharingPlatform() {
    private class Video(val content: String) {
        var likes = 0
        var dislikes = 0
        var views = 0
    }

    private val videos = HashMap<Int, Video>()
    private val freeIds = java.util.PriorityQueue<Int>()
    private var nextId = 0

    fun upload(video: String): Int {
        val id = if (freeIds.isEmpty()) nextId++ else freeIds.poll()
        videos[id] = Video(video)
        return id
    }

    fun remove(videoId: Int) {
        if (videos.remove(videoId) != null) {
            freeIds.offer(videoId)
        }
    }

    fun watch(videoId: Int, startMinute: Int, endMinute: Int): String {
        val v = videos[videoId] ?: return "-1"
        v.views++
        val end = minOf(endMinute + 1, v.content.length)
        return v.content.substring(startMinute, end)
    }

    fun like(videoId: Int) {
        videos[videoId]?.let { it.likes++ }
    }

    fun dislike(videoId: Int) {
        videos[videoId]?.let { it.dislikes++ }
    }

    fun getLikesAndDislikes(videoId: Int): IntArray {
        val v = videos[videoId] ?: return intArrayOf(-1)
        return intArrayOf(v.likes, v.dislikes)
    }

    fun getViews(videoId: Int): Int {
        return videos[videoId]?.views ?: -1
    }
}
```

```swift
class VideoSharingPlatform {
    private class Video {
        let bytes: [UInt8]
        var likes = 0
        var dislikes = 0
        var views = 0

        init(_ content: String) {
            self.bytes = Array(content.utf8)
        }
    }

    private var videos = [Int: Video]()
    private var freeIds = [Int]()
    private var nextId = 0

    init() {}

    private func pushId(_ id: Int) {
        freeIds.append(id)
        var i = freeIds.count - 1
        while i > 0 {
            let p = (i - 1) / 2
            if freeIds[p] <= freeIds[i] { break }
            freeIds.swapAt(p, i)
            i = p
        }
    }

    private func popId() -> Int {
        let top = freeIds[0]
        let last = freeIds.removeLast()
        if !freeIds.isEmpty {
            freeIds[0] = last
            var i = 0
            while i * 2 + 1 < freeIds.count {
                var j = i * 2 + 1
                if j + 1 < freeIds.count && freeIds[j + 1] < freeIds[j] {
                    j += 1
                }
                if freeIds[i] <= freeIds[j] { break }
                freeIds.swapAt(i, j)
                i = j
            }
        }
        return top
    }

    func upload(_ video: String) -> Int {
        let id: Int
        if freeIds.isEmpty {
            id = nextId
            nextId += 1
        } else {
            id = popId()
        }
        videos[id] = Video(video)
        return id
    }

    func remove(_ videoId: Int) {
        if videos.removeValue(forKey: videoId) != nil {
            pushId(videoId)
        }
    }

    func watch(_ videoId: Int, _ startMinute: Int, _ endMinute: Int) -> String {
        guard let v = videos[videoId] else { return "-1" }
        v.views += 1
        let end = min(endMinute, v.bytes.count - 1)
        return String(decoding: v.bytes[startMinute...end], as: UTF8.self)
    }

    func like(_ videoId: Int) {
        videos[videoId]?.likes += 1
    }

    func dislike(_ videoId: Int) {
        videos[videoId]?.dislikes += 1
    }

    func getLikesAndDislikes(_ videoId: Int) -> [Int] {
        guard let v = videos[videoId] else { return [-1] }
        return [v.likes, v.dislikes]
    }

    func getViews(_ videoId: Int) -> Int {
        return videos[videoId]?.views ?? -1
    }
}
```

```rust
use std::cmp::Reverse;
use std::collections::{BinaryHeap, HashMap};

struct Video {
    content: String,
    likes: i32,
    dislikes: i32,
    views: i32,
}

struct VideoSharingPlatform {
    videos: HashMap<i32, Video>,
    free_ids: BinaryHeap<Reverse<i32>>,
    next_id: i32,
}

impl VideoSharingPlatform {
    fn new() -> Self {
        Self {
            videos: HashMap::new(),
            free_ids: BinaryHeap::new(),
            next_id: 0,
        }
    }

    fn upload(&mut self, video: String) -> i32 {
        let id = if let Some(Reverse(reused)) = self.free_ids.pop() {
            reused
        } else {
            let assigned = self.next_id;
            self.next_id += 1;
            assigned
        };
        self.videos.insert(
            id,
            Video {
                content: video,
                likes: 0,
                dislikes: 0,
                views: 0,
            },
        );
        id
    }

    fn remove(&mut self, video_id: i32) {
        if self.videos.remove(&video_id).is_some() {
            self.free_ids.push(Reverse(video_id));
        }
    }

    fn watch(&mut self, video_id: i32, start_minute: i32, end_minute: i32) -> String {
        if let Some(v) = self.videos.get_mut(&video_id) {
            v.views += 1;
            let start = start_minute as usize;
            let end = ((end_minute + 1) as usize).min(v.content.len());
            v.content[start..end].to_string()
        } else {
            "-1".to_string()
        }
    }

    fn like(&mut self, video_id: i32) {
        if let Some(v) = self.videos.get_mut(&video_id) {
            v.likes += 1;
        }
    }

    fn dislike(&mut self, video_id: i32) {
        if let Some(v) = self.videos.get_mut(&video_id) {
            v.dislikes += 1;
        }
    }

    fn get_likes_and_dislikes(&self, video_id: i32) -> Vec<i32> {
        self.videos
            .get(&video_id)
            .map_or(vec![-1], |v| vec![v.likes, v.dislikes])
    }

    fn get_views(&self, video_id: i32) -> i32 {
        self.videos.get(&video_id).map_or(-1, |v| v.views)
    }
}
```

```typescript
class VideoSharingPlatform {
    private videos: Map<
        number,
        { content: string; likes: number; dislikes: number; views: number }
    >;
    private freeIds: number[];
    private nextId: number;

    constructor() {
        this.videos = new Map();
        this.freeIds = [];
        this.nextId = 0;
    }

    /**
     * @param {number} id
     * @return {void}
     */
    private pushId(id: number): void {
        const h = this.freeIds;
        h.push(id);
        let i = h.length - 1;
        while (i > 0) {
            const p = (i - 1) >> 1;
            if (h[p] <= h[i]) break;
            [h[p], h[i]] = [h[i], h[p]];
            i = p;
        }
    }

    /**
     * @return {number}
     */
    private popId(): number {
        const h = this.freeIds;
        const top = h[0];
        const last = h.pop()!;
        if (h.length > 0) {
            h[0] = last;
            let i = 0;
            while (i * 2 + 1 < h.length) {
                let j = i * 2 + 1;
                if (j + 1 < h.length && h[j + 1] < h[j]) j++;
                if (h[i] <= h[j]) break;
                [h[i], h[j]] = [h[j], h[i]];
                i = j;
            }
        }
        return top;
    }

    /**
     * @param {string} video
     * @return {number}
     */
    upload(video: string): number {
        const id = this.freeIds.length > 0 ? this.popId() : this.nextId++;
        this.videos.set(id, { content: video, likes: 0, dislikes: 0, views: 0 });
        return id;
    }

    /**
     * @param {number} videoId
     * @return {void}
     */
    remove(videoId: number): void {
        if (this.videos.delete(videoId)) {
            this.pushId(videoId);
        }
    }

    /**
     * @param {number} videoId
     * @param {number} startMinute
     * @param {number} endMinute
     * @return {string}
     */
    watch(videoId: number, startMinute: number, endMinute: number): string {
        const v = this.videos.get(videoId);
        if (!v) return '-1';
        v.views++;
        return v.content.slice(startMinute, endMinute + 1);
    }

    /**
     * @param {number} videoId
     * @return {void}
     */
    like(videoId: number): void {
        const v = this.videos.get(videoId);
        if (v) v.likes++;
    }

    /**
     * @param {number} videoId
     * @return {void}
     */
    dislike(videoId: number): void {
        const v = this.videos.get(videoId);
        if (v) v.dislikes++;
    }

    /**
     * @param {number} videoId
     * @return {number[]}
     */
    getLikesAndDislikes(videoId: number): number[] {
        const v = this.videos.get(videoId);
        return v ? [v.likes, v.dislikes] : [-1];
    }

    /**
     * @param {number} videoId
     * @return {number}
     */
    getViews(videoId: number): number {
        const v = this.videos.get(videoId);
        return v ? v.views : -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity:
    - $O(\log n)$ for `upload` and `remove`.
    - $O(k)$ for `watch`, where $k = \min(\text{endMinute}, \text{len}(\text{video}) - 1) - \text{startMinute} + 1$.
    - $O(1)$ average time for `like`, `dislike`, `getLikesAndDislikes`, and `getViews`.
- Space complexity: $O(n + L)$

> Where $n$ is the maximum number of videos uploaded simultaneously and $L$ is the total length of all stored videos.

---

## 2. Dynamic Array + Min-Heap

### Intuition

Because newly issued IDs always grow sequentially from `0` (`0, 1, 2, ...`) and removed IDs are recycled before issuing any larger ID, the set of assigned IDs is always dense in `[0, maxId]`. Instead of hashing integer keys in a hash map, we can store video records directly in a dynamic array indexed by `videoId`, placing `null` (or `None`) in slots whose videos were removed.

This removes hash table overhead, gives worst-case $O(1)$ lookup with better cache locality, and eliminates the separate `nextId` counter since appending a fresh video naturally assigns `id = videos.length`.

### Algorithm

1. Maintain a dynamic array `videos` of optional video records and a min-heap `freeIds` of removed indices.
2. `upload(video)`:
    - If `freeIds` is non-empty, pop `id` and overwrite `videos[id]` with a fresh record `(video, 0, 0, 0)`.
    - Otherwise, set `id = videos.length`, append the fresh record to `videos`, and return `id`.
3. `remove(videoId)`:
    - If `0 <= videoId < videos.length` and `videos[videoId]` is present, set `videos[videoId]` to empty/`null` and push `videoId` onto `freeIds`.
4. For `watch`, `like`, `dislike`, `getLikesAndDislikes`, and `getViews`:
    - Check `0 <= videoId < videos.length` and verify `videos[videoId]` is present before reading or updating its fields.

::tabs-start

```python
class VideoSharingPlatform:
    def __init__(self):
        self.videos = []
        self.free_ids = []

    def upload(self, video: str) -> int:
        record = [video, 0, 0, 0]
        if self.free_ids:
            video_id = heapq.heappop(self.free_ids)
            self.videos[video_id] = record
            return video_id
        video_id = len(self.videos)
        self.videos.append(record)
        return video_id

    def remove(self, videoId: int) -> None:
        if 0 <= videoId < len(self.videos) and self.videos[videoId] is not None:
            self.videos[videoId] = None
            heapq.heappush(self.free_ids, videoId)

    def watch(self, videoId: int, startMinute: int, endMinute: int) -> str:
        if 0 <= videoId < len(self.videos) and self.videos[videoId] is not None:
            v = self.videos[videoId]
            v[3] += 1
            return v[0][startMinute : endMinute + 1]
        return "-1"

    def like(self, videoId: int) -> None:
        if 0 <= videoId < len(self.videos) and self.videos[videoId] is not None:
            self.videos[videoId][1] += 1

    def dislike(self, videoId: int) -> None:
        if 0 <= videoId < len(self.videos) and self.videos[videoId] is not None:
            self.videos[videoId][2] += 1

    def getLikesAndDislikes(self, videoId: int) -> List[int]:
        if 0 <= videoId < len(self.videos) and self.videos[videoId] is not None:
            v = self.videos[videoId]
            return [v[1], v[2]]
        return [-1]

    def getViews(self, videoId: int) -> int:
        if 0 <= videoId < len(self.videos) and self.videos[videoId] is not None:
            return self.videos[videoId][3]
        return -1
```

```java
class VideoSharingPlatform {
    private static class Video {
        String content;
        int likes;
        int dislikes;
        int views;

        Video(String content) {
            this.content = content;
        }
    }

    private final List<Video> videos;
    private final PriorityQueue<Integer> freeIds;

    public VideoSharingPlatform() {
        videos = new ArrayList<>();
        freeIds = new PriorityQueue<>();
    }

    private Video getVideo(int videoId) {
        if (videoId < 0 || videoId >= videos.size()) {
            return null;
        }
        return videos.get(videoId);
    }

    public int upload(String video) {
        Video rec = new Video(video);
        if (!freeIds.isEmpty()) {
            int id = freeIds.poll();
            videos.set(id, rec);
            return id;
        }
        int id = videos.size();
        videos.add(rec);
        return id;
    }

    public void remove(int videoId) {
        if (getVideo(videoId) != null) {
            videos.set(videoId, null);
            freeIds.offer(videoId);
        }
    }

    public String watch(int videoId, int startMinute, int endMinute) {
        Video v = getVideo(videoId);
        if (v == null) {
            return "-1";
        }
        v.views++;
        int end = Math.min(endMinute + 1, v.content.length());
        return v.content.substring(startMinute, end);
    }

    public void like(int videoId) {
        Video v = getVideo(videoId);
        if (v != null) {
            v.likes++;
        }
    }

    public void dislike(int videoId) {
        Video v = getVideo(videoId);
        if (v != null) {
            v.dislikes++;
        }
    }

    public int[] getLikesAndDislikes(int videoId) {
        Video v = getVideo(videoId);
        if (v == null) {
            return new int[]{-1};
        }
        return new int[]{v.likes, v.dislikes};
    }

    public int getViews(int videoId) {
        Video v = getVideo(videoId);
        return v == null ? -1 : v.views;
    }
}
```

```cpp
class VideoSharingPlatform {
private:
    struct Video {
        string content;
        int likes = 0;
        int dislikes = 0;
        int views = 0;
        bool active = false;
    };

    vector<Video> videos;
    priority_queue<int, vector<int>, greater<int>> freeIds;

    bool exists(int videoId) const {
        return videoId >= 0 && videoId < (int)videos.size() && videos[videoId].active;
    }

public:
    VideoSharingPlatform() {}

    int upload(string video) {
        Video rec{move(video), 0, 0, 0, true};
        if (!freeIds.empty()) {
            int id = freeIds.top();
            freeIds.pop();
            videos[id] = move(rec);
            return id;
        }
        int id = videos.size();
        videos.push_back(move(rec));
        return id;
    }

    void remove(int videoId) {
        if (exists(videoId)) {
            videos[videoId].active = false;
            videos[videoId].content.clear();
            freeIds.push(videoId);
        }
    }

    string watch(int videoId, int startMinute, int endMinute) {
        if (!exists(videoId)) {
            return "-1";
        }
        auto& v = videos[videoId];
        v.views++;
        int len = min(endMinute + 1, (int)v.content.size()) - startMinute;
        return v.content.substr(startMinute, len);
    }

    void like(int videoId) {
        if (exists(videoId)) {
            videos[videoId].likes++;
        }
    }

    void dislike(int videoId) {
        if (exists(videoId)) {
            videos[videoId].dislikes++;
        }
    }

    vector<int> getLikesAndDislikes(int videoId) {
        if (!exists(videoId)) {
            return {-1};
        }
        return {videos[videoId].likes, videos[videoId].dislikes};
    }

    int getViews(int videoId) {
        return exists(videoId) ? videos[videoId].views : -1;
    }
};
```

```javascript
class VideoSharingPlatform {
    constructor() {
        this.videos = [];
        this.freeIds = [];
    }

    /**
     * @param {number} id
     * @return {void}
     */
    pushId(id) {
        const h = this.freeIds;
        h.push(id);
        let i = h.length - 1;
        while (i > 0) {
            const p = (i - 1) >> 1;
            if (h[p] <= h[i]) break;
            [h[p], h[i]] = [h[i], h[p]];
            i = p;
        }
    }

    /**
     * @return {number}
     */
    popId() {
        const h = this.freeIds;
        const top = h[0];
        const last = h.pop();
        if (h.length > 0) {
            h[0] = last;
            let i = 0;
            while (i * 2 + 1 < h.length) {
                let j = i * 2 + 1;
                if (j + 1 < h.length && h[j + 1] < h[j]) j++;
                if (h[i] <= h[j]) break;
                [h[i], h[j]] = [h[j], h[i]];
                i = j;
            }
        }
        return top;
    }

    /**
     * @param {number} videoId
     * @return {object|null}
     */
    getVideo(videoId) {
        if (videoId < 0 || videoId >= this.videos.length) return null;
        return this.videos[videoId];
    }

    /**
     * @param {string} video
     * @return {number}
     */
    upload(video) {
        const rec = { content: video, likes: 0, dislikes: 0, views: 0 };
        if (this.freeIds.length > 0) {
            const id = this.popId();
            this.videos[id] = rec;
            return id;
        }
        const id = this.videos.length;
        this.videos.push(rec);
        return id;
    }

    /**
     * @param {number} videoId
     * @return {void}
     */
    remove(videoId) {
        if (this.getVideo(videoId) !== null) {
            this.videos[videoId] = null;
            this.pushId(videoId);
        }
    }

    /**
     * @param {number} videoId
     * @param {number} startMinute
     * @param {number} endMinute
     * @return {string}
     */
    watch(videoId, startMinute, endMinute) {
        const v = this.getVideo(videoId);
        if (!v) return '-1';
        v.views++;
        return v.content.slice(startMinute, endMinute + 1);
    }

    /**
     * @param {number} videoId
     * @return {void}
     */
    like(videoId) {
        const v = this.getVideo(videoId);
        if (v) v.likes++;
    }

    /**
     * @param {number} videoId
     * @return {void}
     */
    dislike(videoId) {
        const v = this.getVideo(videoId);
        if (v) v.dislikes++;
    }

    /**
     * @param {number} videoId
     * @return {number[]}
     */
    getLikesAndDislikes(videoId) {
        const v = this.getVideo(videoId);
        return v ? [v.likes, v.dislikes] : [-1];
    }

    /**
     * @param {number} videoId
     * @return {number}
     */
    getViews(videoId) {
        const v = this.getVideo(videoId);
        return v ? v.views : -1;
    }
}
```

```csharp
public class VideoSharingPlatform {
    private class Video {
        public string Content;
        public int Likes;
        public int Dislikes;
        public int Views;

        public Video(string content) {
            Content = content;
        }
    }

    private readonly List<Video> videos;
    private readonly PriorityQueue<int, int> freeIds;

    public VideoSharingPlatform() {
        videos = new List<Video>();
        freeIds = new PriorityQueue<int, int>();
    }

    private Video GetVideo(int videoId) {
        if (videoId < 0 || videoId >= videos.Count) {
            return null;
        }
        return videos[videoId];
    }

    public int Upload(string video) {
        var rec = new Video(video);
        if (freeIds.Count > 0) {
            int id = freeIds.Dequeue();
            videos[id] = rec;
            return id;
        }
        int newId = videos.Count;
        videos.Add(rec);
        return newId;
    }

    public void Remove(int videoId) {
        if (GetVideo(videoId) != null) {
            videos[videoId] = null;
            freeIds.Enqueue(videoId, videoId);
        }
    }

    public string Watch(int videoId, int startMinute, int endMinute) {
        var v = GetVideo(videoId);
        if (v == null) {
            return "-1";
        }
        v.Views++;
        int len = Math.Min(endMinute + 1, v.Content.Length) - startMinute;
        return v.Content.Substring(startMinute, len);
    }

    public void Like(int videoId) {
        var v = GetVideo(videoId);
        if (v != null) {
            v.Likes++;
        }
    }

    public void Dislike(int videoId) {
        var v = GetVideo(videoId);
        if (v != null) {
            v.Dislikes++;
        }
    }

    public int[] GetLikesAndDislikes(int videoId) {
        var v = GetVideo(videoId);
        if (v == null) {
            return new int[] { -1 };
        }
        return new int[] { v.Likes, v.Dislikes };
    }

    public int GetViews(int videoId) {
        var v = GetVideo(videoId);
        return v == null ? -1 : v.Views;
    }
}
```

```go
type videoRecord struct {
    content  string
    likes    int
    dislikes int
    views    int
}

type VideoSharingPlatform struct {
    videos  []*videoRecord
    freeIds []int
}

func Constructor() VideoSharingPlatform {
    return VideoSharingPlatform{}
}

func (v *VideoSharingPlatform) pushId(id int) {
    v.freeIds = append(v.freeIds, id)
    for i := len(v.freeIds) - 1; i > 0; {
        p := (i - 1) / 2
        if v.freeIds[p] <= v.freeIds[i] {
            break
        }
        v.freeIds[p], v.freeIds[i] = v.freeIds[i], v.freeIds[p]
        i = p
    }
}

func (v *VideoSharingPlatform) popId() int {
    h := v.freeIds
    top := h[0]
    last := h[len(h)-1]
    h = h[:len(h)-1]
    if len(h) > 0 {
        h[0] = last
        for i := 0; i*2+1 < len(h); {
            j := i*2 + 1
            if j+1 < len(h) && h[j+1] < h[j] {
                j++
            }
            if h[i] <= h[j] {
                break
            }
            h[i], h[j] = h[j], h[i]
            i = j
        }
    }
    v.freeIds = h
    return top
}

func (v *VideoSharingPlatform) getVideo(videoId int) *videoRecord {
    if videoId < 0 || videoId >= len(v.videos) {
        return nil
    }
    return v.videos[videoId]
}

func (v *VideoSharingPlatform) Upload(video string) int {
    rec := &videoRecord{content: video}
    if len(v.freeIds) > 0 {
        id := v.popId()
        v.videos[id] = rec
        return id
    }
    id := len(v.videos)
    v.videos = append(v.videos, rec)
    return id
}

func (v *VideoSharingPlatform) Remove(videoId int) {
    if v.getVideo(videoId) != nil {
        v.videos[videoId] = nil
        v.pushId(videoId)
    }
}

func (v *VideoSharingPlatform) Watch(videoId int, startMinute int, endMinute int) string {
    rec := v.getVideo(videoId)
    if rec == nil {
        return "-1"
    }
    rec.views++
    end := endMinute + 1
    if end > len(rec.content) {
        end = len(rec.content)
    }
    return rec.content[startMinute:end]
}

func (v *VideoSharingPlatform) Like(videoId int) {
    if rec := v.getVideo(videoId); rec != nil {
        rec.likes++
    }
}

func (v *VideoSharingPlatform) Dislike(videoId int) {
    if rec := v.getVideo(videoId); rec != nil {
        rec.dislikes++
    }
}

func (v *VideoSharingPlatform) GetLikesAndDislikes(videoId int) []int {
    if rec := v.getVideo(videoId); rec != nil {
        return []int{rec.likes, rec.dislikes}
    }
    return []int{-1}
}

func (v *VideoSharingPlatform) GetViews(videoId int) int {
    if rec := v.getVideo(videoId); rec != nil {
        return rec.views
    }
    return -1
}
```

```kotlin
class VideoSharingPlatform() {
    private class Video(val content: String) {
        var likes = 0
        var dislikes = 0
        var views = 0
    }

    private val videos = ArrayList<Video?>()
    private val freeIds = java.util.PriorityQueue<Int>()

    private fun getVideo(videoId: Int): Video? {
        if (videoId < 0 || videoId >= videos.size) return null
        return videos[videoId]
    }

    fun upload(video: String): Int {
        val rec = Video(video)
        if (freeIds.isNotEmpty()) {
            val id = freeIds.poll()
            videos[id] = rec
            return id
        }
        val id = videos.size
        videos.add(rec)
        return id
    }

    fun remove(videoId: Int) {
        if (getVideo(videoId) != null) {
            videos[videoId] = null
            freeIds.offer(videoId)
        }
    }

    fun watch(videoId: Int, startMinute: Int, endMinute: Int): String {
        val v = getVideo(videoId) ?: return "-1"
        v.views++
        val end = minOf(endMinute + 1, v.content.length)
        return v.content.substring(startMinute, end)
    }

    fun like(videoId: Int) {
        getVideo(videoId)?.let { it.likes++ }
    }

    fun dislike(videoId: Int) {
        getVideo(videoId)?.let { it.dislikes++ }
    }

    fun getLikesAndDislikes(videoId: Int): IntArray {
        val v = getVideo(videoId) ?: return intArrayOf(-1)
        return intArrayOf(v.likes, v.dislikes)
    }

    fun getViews(videoId: Int): Int {
        return getVideo(videoId)?.views ?: -1
    }
}
```

```swift
class VideoSharingPlatform {
    private class Video {
        let bytes: [UInt8]
        var likes = 0
        var dislikes = 0
        var views = 0

        init(_ content: String) {
            self.bytes = Array(content.utf8)
        }
    }

    private var videos = [Video?]()
    private var freeIds = [Int]()

    init() {}

    private func pushId(_ id: Int) {
        freeIds.append(id)
        var i = freeIds.count - 1
        while i > 0 {
            let p = (i - 1) / 2
            if freeIds[p] <= freeIds[i] { break }
            freeIds.swapAt(p, i)
            i = p
        }
    }

    private func popId() -> Int {
        let top = freeIds[0]
        let last = freeIds.removeLast()
        if !freeIds.isEmpty {
            freeIds[0] = last
            var i = 0
            while i * 2 + 1 < freeIds.count {
                var j = i * 2 + 1
                if j + 1 < freeIds.count && freeIds[j + 1] < freeIds[j] {
                    j += 1
                }
                if freeIds[i] <= freeIds[j] { break }
                freeIds.swapAt(i, j)
                i = j
            }
        }
        return top
    }

    private func getVideo(_ videoId: Int) -> Video? {
        guard videoId >= 0 && videoId < videos.count else { return nil }
        return videos[videoId]
    }

    func upload(_ video: String) -> Int {
        let rec = Video(video)
        if !freeIds.isEmpty {
            let id = popId()
            videos[id] = rec
            return id
        }
        let id = videos.count
        videos.append(rec)
        return id
    }

    func remove(_ videoId: Int) {
        if getVideo(videoId) != nil {
            videos[videoId] = nil
            pushId(videoId)
        }
    }

    func watch(_ videoId: Int, _ startMinute: Int, _ endMinute: Int) -> String {
        guard let v = getVideo(videoId) else { return "-1" }
        v.views += 1
        let end = min(endMinute, v.bytes.count - 1)
        return String(decoding: v.bytes[startMinute...end], as: UTF8.self)
    }

    func like(_ videoId: Int) {
        getVideo(videoId)?.likes += 1
    }

    func dislike(_ videoId: Int) {
        getVideo(videoId)?.dislikes += 1
    }

    func getLikesAndDislikes(_ videoId: Int) -> [Int] {
        guard let v = getVideo(videoId) else { return [-1] }
        return [v.likes, v.dislikes]
    }

    func getViews(_ videoId: Int) -> Int {
        return getVideo(videoId)?.views ?? -1
    }
}
```

```rust
use std::cmp::Reverse;
use std::collections::BinaryHeap;

struct Video {
    content: String,
    likes: i32,
    dislikes: i32,
    views: i32,
}

struct VideoSharingPlatform {
    videos: Vec<Option<Video>>,
    free_ids: BinaryHeap<Reverse<i32>>,
}

impl VideoSharingPlatform {
    fn new() -> Self {
        Self {
            videos: Vec::new(),
            free_ids: BinaryHeap::new(),
        }
    }

    fn upload(&mut self, video: String) -> i32 {
        let rec = Video {
            content: video,
            likes: 0,
            dislikes: 0,
            views: 0,
        };
        if let Some(Reverse(id)) = self.free_ids.pop() {
            self.videos[id as usize] = Some(rec);
            return id;
        }
        let id = self.videos.len() as i32;
        self.videos.push(Some(rec));
        id
    }

    fn remove(&mut self, video_id: i32) {
        if let Some(slot) = self.videos.get_mut(video_id as usize) {
            if slot.take().is_some() {
                self.free_ids.push(Reverse(video_id));
            }
        }
    }

    fn watch(&mut self, video_id: i32, start_minute: i32, end_minute: i32) -> String {
        if let Some(Some(v)) = self.videos.get_mut(video_id as usize) {
            v.views += 1;
            let start = start_minute as usize;
            let end = ((end_minute + 1) as usize).min(v.content.len());
            v.content[start..end].to_string()
        } else {
            "-1".to_string()
        }
    }

    fn like(&mut self, video_id: i32) {
        if let Some(Some(v)) = self.videos.get_mut(video_id as usize) {
            v.likes += 1;
        }
    }

    fn dislike(&mut self, video_id: i32) {
        if let Some(Some(v)) = self.videos.get_mut(video_id as usize) {
            v.dislikes += 1;
        }
    }

    fn get_likes_and_dislikes(&self, video_id: i32) -> Vec<i32> {
        match self.videos.get(video_id as usize).and_then(|s| s.as_ref()) {
            Some(v) => vec![v.likes, v.dislikes],
            None => vec![-1],
        }
    }

    fn get_views(&self, video_id: i32) -> i32 {
        self.videos
            .get(video_id as usize)
            .and_then(|s| s.as_ref())
            .map_or(-1, |v| v.views)
    }
}
```

```typescript
class VideoSharingPlatform {
    private videos: ({
        content: string;
        likes: number;
        dislikes: number;
        views: number;
    } | null)[];
    private freeIds: number[];

    constructor() {
        this.videos = [];
        this.freeIds = [];
    }

    /**
     * @param {number} id
     * @return {void}
     */
    private pushId(id: number): void {
        const h = this.freeIds;
        h.push(id);
        let i = h.length - 1;
        while (i > 0) {
            const p = (i - 1) >> 1;
            if (h[p] <= h[i]) break;
            [h[p], h[i]] = [h[i], h[p]];
            i = p;
        }
    }

    /**
     * @return {number}
     */
    private popId(): number {
        const h = this.freeIds;
        const top = h[0];
        const last = h.pop()!;
        if (h.length > 0) {
            h[0] = last;
            let i = 0;
            while (i * 2 + 1 < h.length) {
                let j = i * 2 + 1;
                if (j + 1 < h.length && h[j + 1] < h[j]) j++;
                if (h[i] <= h[j]) break;
                [h[i], h[j]] = [h[j], h[i]];
                i = j;
            }
        }
        return top;
    }

    /**
     * @param {number} videoId
     * @return {{ content: string; likes: number; dislikes: number; views: number } | null}
     */
    private getVideo(videoId: number) {
        if (videoId < 0 || videoId >= this.videos.length) return null;
        return this.videos[videoId];
    }

    /**
     * @param {string} video
     * @return {number}
     */
    upload(video: string): number {
        const rec = { content: video, likes: 0, dislikes: 0, views: 0 };
        if (this.freeIds.length > 0) {
            const id = this.popId();
            this.videos[id] = rec;
            return id;
        }
        const id = this.videos.length;
        this.videos.push(rec);
        return id;
    }

    /**
     * @param {number} videoId
     * @return {void}
     */
    remove(videoId: number): void {
        if (this.getVideo(videoId) !== null) {
            this.videos[videoId] = null;
            this.pushId(videoId);
        }
    }

    /**
     * @param {number} videoId
     * @param {number} startMinute
     * @param {number} endMinute
     * @return {string}
     */
    watch(videoId: number, startMinute: number, endMinute: number): string {
        const v = this.getVideo(videoId);
        if (!v) return '-1';
        v.views++;
        return v.content.slice(startMinute, endMinute + 1);
    }

    /**
     * @param {number} videoId
     * @return {void}
     */
    like(videoId: number): void {
        const v = this.getVideo(videoId);
        if (v) v.likes++;
    }

    /**
     * @param {number} videoId
     * @return {void}
     */
    dislike(videoId: number): void {
        const v = this.getVideo(videoId);
        if (v) v.dislikes++;
    }

    /**
     * @param {number} videoId
     * @return {number[]}
     */
    getLikesAndDislikes(videoId: number): number[] {
        const v = this.getVideo(videoId);
        return v ? [v.likes, v.dislikes] : [-1];
    }

    /**
     * @param {number} videoId
     * @return {number}
     */
    getViews(videoId: number): number {
        const v = this.getVideo(videoId);
        return v ? v.views : -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity:
    - $O(\log n)$ for `upload` and `remove`.
    - $O(k)$ for `watch`, where $k = \min(\text{endMinute}, \text{len}(\text{video}) - 1) - \text{startMinute} + 1$.
    - $O(1)$ worst-case time for `like`, `dislike`, `getLikesAndDislikes`, and `getViews`.
- Space complexity: $O(n + L)$

> Where $n$ is the maximum number of videos ever assigned simultaneously and $L$ is the total length of all stored videos.

---

## Common Pitfalls

### Pushing Duplicate IDs on Repeated `remove` Calls

Calling `remove(videoId)` on an ID that does not exist — or removing the same ID twice in a row — must do nothing. If you push `videoId` into the min-heap without first verifying that the video is currently active, two future uploads will receive the same ID.

### Forgetting to Reset Counters When Reusing an ID

When a removed ID is reassigned to a newly uploaded video, its `likes`, `dislikes`, and `views` must all start at `0`. Always overwrite the entire video record rather than only replacing the video string.

### Off-by-One Slicing in `watch`

`watch` returns minutes `startMinute` through `min(endMinute, video.length - 1)` **inclusive**. In languages whose substring/slice methods take an exclusive end index (such as Python, Java, JavaScript, Go, Kotlin, and Rust), remember to pass `min(endMinute + 1, length)` as the end bound.
