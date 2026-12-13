## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps & Hash Sets** - Indexing data by user and tag while deduplicating repeated tags
- **Custom Sorting / Binary Search** - Ordering tasks by their due dates in ascending order
- **Object-Oriented / Data Structure Design** - Managing stateful entities with unique IDs and lazy deletion

---

## 1. Linear Scan and Sort

### Intuition

Because task IDs start at `1` and increment sequentially across all users without reuse, storing every task in a single dynamic array gives us instant $O(1)$ access to task `taskId` at index `taskId - 1`. Each task record holds its owner (`userId`), description, due date, a hash set of tags (so duplicate tags are automatically deduplicated), and a `done` flag. For queries, we simply scan the task list, filter by user, completion status, and optional tag, and sort the matching tasks by due date.

### Algorithm

1. Maintain a global list `tasks` where each entry stores `(userId, description, dueDate, tagsSet, done)`.
2. For `addTask(userId, taskDescription, dueDate, tags)`:
   - Convert `tags` into a hash set and append a new unfinished task to `tasks`.
   - Return the new length of `tasks` as the 1-based task ID.
3. For `getAllTasks(userId)`:
   - Filter `tasks` for entries with `t.userId == userId` and `!t.done`.
   - Sort the matching tasks by `dueDate` in ascending order and return their descriptions.
4. For `getTasksForTag(userId, tag)`:
   - Filter `tasks` for entries with `t.userId == userId`, `!t.done`, and `tag` in `t.tags`.
   - Sort the matching tasks by `dueDate` in ascending order and return their descriptions.
5. For `completeTask(userId, taskId)`:
   - If `1 <= taskId <= len(tasks)` and `tasks[taskId - 1].userId == userId`, mark `tasks[taskId - 1].done = true`.

::tabs-start

```python
class TodoList:
    def __init__(self):
        self.tasks = []

    def addTask(self, userId: int, taskDescription: str, dueDate: int, tags: List[str]) -> int:
        self.tasks.append([userId, taskDescription, dueDate, set(tags), False])
        return len(self.tasks)

    def getAllTasks(self, userId: int) -> List[str]:
        found = [t for t in self.tasks if t[0] == userId and not t[4]]
        found.sort(key=lambda t: t[2])
        return [t[1] for t in found]

    def getTasksForTag(self, userId: int, tag: str) -> List[str]:
        found = [t for t in self.tasks if t[0] == userId and not t[4] and tag in t[3]]
        found.sort(key=lambda t: t[2])
        return [t[1] for t in found]

    def completeTask(self, userId: int, taskId: int) -> None:
        if 1 <= taskId <= len(self.tasks) and self.tasks[taskId - 1][0] == userId:
            self.tasks[taskId - 1][4] = True
```

```java
class TodoList {
    private class Task {
        int userId;
        String description;
        int dueDate;
        Set<String> tags;
        boolean done;

        Task(int userId, String description, int dueDate, List<String> tags) {
            this.userId = userId;
            this.description = description;
            this.dueDate = dueDate;
            this.tags = new HashSet<>(tags);
            this.done = false;
        }
    }

    private List<Task> tasks;

    public TodoList() {
        this.tasks = new ArrayList<>();
    }

    public int addTask(int userId, String taskDescription, int dueDate, List<String> tags) {
        tasks.add(new Task(userId, taskDescription, dueDate, tags));
        return tasks.size();
    }

    public List<String> getAllTasks(int userId) {
        return select(userId, null);
    }

    public List<String> getTasksForTag(int userId, String tag) {
        return select(userId, tag);
    }

    public void completeTask(int userId, int taskId) {
        if (taskId >= 1 && taskId <= tasks.size() && tasks.get(taskId - 1).userId == userId) {
            tasks.get(taskId - 1).done = true;
        }
    }

    private List<String> select(int userId, String tag) {
        List<Task> found = new ArrayList<>();
        for (Task t : tasks) {
            if (t.userId == userId && !t.done && (tag == null || t.tags.contains(tag))) {
                found.add(t);
            }
        }
        found.sort(Comparator.comparingInt(t -> t.dueDate));
        List<String> res = new ArrayList<>();
        for (Task t : found) {
            res.add(t.description);
        }
        return res;
    }
}
```

```cpp
class TodoList {
    struct Task {
        int userId;
        string description;
        int dueDate;
        unordered_set<string> tags;
        bool done;
    };

    vector<Task> tasks;

    vector<string> select(int userId, const string& tag) {
        vector<pair<int, string>> found;
        for (const auto& t : tasks) {
            if (t.userId == userId && !t.done && (tag.empty() || t.tags.count(tag))) {
                found.push_back({t.dueDate, t.description});
            }
        }
        sort(found.begin(), found.end());
        vector<string> res;
        for (const auto& p : found) {
            res.push_back(p.second);
        }
        return res;
    }

public:
    TodoList() {}

    int addTask(int userId, string taskDescription, int dueDate, vector<string> tags) {
        tasks.push_back({
            userId,
            taskDescription,
            dueDate,
            unordered_set<string>(tags.begin(), tags.end()),
            false
        });
        return static_cast<int>(tasks.size());
    }

    vector<string> getAllTasks(int userId) {
        return select(userId, "");
    }

    vector<string> getTasksForTag(int userId, string tag) {
        return select(userId, tag);
    }

    void completeTask(int userId, int taskId) {
        if (taskId >= 1 && taskId <= static_cast<int>(tasks.size()) &&
            tasks[taskId - 1].userId == userId) {
            tasks[taskId - 1].done = true;
        }
    }
};
```

```javascript
class TodoList {
    constructor() {
        this.tasks = [];
    }

    /**
     * @param {number} userId
     * @param {string} taskDescription
     * @param {number} dueDate
     * @param {string[]} tags
     * @return {number}
     */
    addTask(userId, taskDescription, dueDate, tags) {
        this.tasks.push({
            userId,
            description: taskDescription,
            dueDate,
            tags: new Set(tags),
            done: false,
        });
        return this.tasks.length;
    }

    /**
     * @param {number} userId
     * @return {string[]}
     */
    getAllTasks(userId) {
        return this.tasks
            .filter(t => t.userId === userId && !t.done)
            .sort((a, b) => a.dueDate - b.dueDate)
            .map(t => t.description);
    }

    /**
     * @param {number} userId
     * @param {string} tag
     * @return {string[]}
     */
    getTasksForTag(userId, tag) {
        return this.tasks
            .filter(t => t.userId === userId && !t.done && t.tags.has(tag))
            .sort((a, b) => a.dueDate - b.dueDate)
            .map(t => t.description);
    }

    /**
     * @param {number} userId
     * @param {number} taskId
     * @return {void}
     */
    completeTask(userId, taskId) {
        if (
            taskId >= 1 &&
            taskId <= this.tasks.length &&
            this.tasks[taskId - 1].userId === userId
        ) {
            this.tasks[taskId - 1].done = true;
        }
    }
}
```

```csharp
public class TodoList {
    private class TaskItem {
        public int UserId;
        public string Description;
        public int DueDate;
        public HashSet<string> Tags;
        public bool Done;
    }

    private List<TaskItem> tasks;

    public TodoList() {
        tasks = new List<TaskItem>();
    }

    public int AddTask(int userId, string taskDescription, int dueDate, IList<string> tags) {
        tasks.Add(new TaskItem {
            UserId = userId,
            Description = taskDescription,
            DueDate = dueDate,
            Tags = new HashSet<string>(tags),
            Done = false
        });
        return tasks.Count;
    }

    public IList<string> GetAllTasks(int userId) {
        return tasks
            .Where(t => t.UserId == userId && !t.Done)
            .OrderBy(t => t.DueDate)
            .Select(t => t.Description)
            .ToList();
    }

    public IList<string> GetTasksForTag(int userId, string tag) {
        return tasks
            .Where(t => t.UserId == userId && !t.Done && t.Tags.Contains(tag))
            .OrderBy(t => t.DueDate)
            .Select(t => t.Description)
            .ToList();
    }

    public void CompleteTask(int userId, int taskId) {
        if (taskId >= 1 && taskId <= tasks.Count && tasks[taskId - 1].UserId == userId) {
            tasks[taskId - 1].Done = true;
        }
    }
}
```

```go
type task struct {
    userId      int
    description string
    dueDate     int
    tags        map[string]bool
    done        bool
}

type TodoList struct {
    tasks []task
}

func Constructor() TodoList {
    return TodoList{tasks: []task{}}
}

func (t *TodoList) AddTask(userId int, taskDescription string, dueDate int, tags []string) int {
    tagSet := make(map[string]bool, len(tags))
    for _, tag := range tags {
        tagSet[tag] = true
    }
    t.tasks = append(t.tasks, task{
        userId:      userId,
        description: taskDescription,
        dueDate:     dueDate,
        tags:        tagSet,
        done:        false,
    })
    return len(t.tasks)
}

func (t *TodoList) selectTasks(userId int, tag string) []string {
    found := []task{}
    for _, item := range t.tasks {
        if item.userId == userId && !item.done && (tag == "" || item.tags[tag]) {
            found = append(found, item)
        }
    }
    sort.Slice(found, func(i, j int) bool {
        return found[i].dueDate < found[j].dueDate
    })
    res := make([]string, 0, len(found))
    for _, item := range found {
        res = append(res, item.description)
    }
    return res
}

func (t *TodoList) GetAllTasks(userId int) []string {
    return t.selectTasks(userId, "")
}

func (t *TodoList) GetTasksForTag(userId int, tag string) []string {
    return t.selectTasks(userId, tag)
}

func (t *TodoList) CompleteTask(userId int, taskId int) {
    if taskId >= 1 && taskId <= len(t.tasks) && t.tasks[taskId-1].userId == userId {
        t.tasks[taskId-1].done = true
    }
}
```

```kotlin
class TodoList {
    private data class Task(
        val userId: Int,
        val description: String,
        val dueDate: Int,
        val tags: Set<String>,
        var done: Boolean = false
    )

    private val tasks = mutableListOf<Task>()

    fun addTask(
        userId: Int,
        taskDescription: String,
        dueDate: Int,
        tags: List<String>
    ): Int {
        tasks.add(Task(userId, taskDescription, dueDate, tags.toSet()))
        return tasks.size
    }

    fun getAllTasks(userId: Int): List<String> {
        return tasks
            .filter { it.userId == userId && !it.done }
            .sortedBy { it.dueDate }
            .map { it.description }
    }

    fun getTasksForTag(userId: Int, tag: String): List<String> {
        return tasks
            .filter { it.userId == userId && !it.done && tag in it.tags }
            .sortedBy { it.dueDate }
            .map { it.description }
    }

    fun completeTask(userId: Int, taskId: Int) {
        if (taskId in 1..tasks.size && tasks[taskId - 1].userId == userId) {
            tasks[taskId - 1].done = true
        }
    }
}
```

```swift
class TodoList {
    private struct Task {
        let userId: Int
        let description: String
        let dueDate: Int
        let tags: Set<String>
        var done = false
    }

    private var tasks: [Task] = []

    init() {}

    func addTask(_ userId: Int, _ taskDescription: String, _ dueDate: Int, _ tags: [String]) -> Int {
        tasks.append(Task(
            userId: userId,
            description: taskDescription,
            dueDate: dueDate,
            tags: Set(tags)
        ))
        return tasks.count
    }

    func getAllTasks(_ userId: Int) -> [String] {
        return tasks
            .filter { $0.userId == userId && !$0.done }
            .sorted { $0.dueDate < $1.dueDate }
            .map { $0.description }
    }

    func getTasksForTag(_ userId: Int, _ tag: String) -> [String] {
        return tasks
            .filter { $0.userId == userId && !$0.done && $0.tags.contains(tag) }
            .sorted { $0.dueDate < $1.dueDate }
            .map { $0.description }
    }

    func completeTask(_ userId: Int, _ taskId: Int) {
        if taskId >= 1 && taskId <= tasks.count && tasks[taskId - 1].userId == userId {
            tasks[taskId - 1].done = true
        }
    }
}
```

```rust
use std::collections::HashSet;

struct Task {
    user_id: i32,
    description: String,
    due_date: i32,
    tags: HashSet<String>,
    done: bool,
}

struct TodoList {
    tasks: Vec<Task>,
}

impl TodoList {
    fn new() -> Self {
        Self { tasks: Vec::new() }
    }

    fn add_task(
        &mut self,
        user_id: i32,
        task_description: String,
        due_date: i32,
        tags: Vec<String>,
    ) -> i32 {
        self.tasks.push(Task {
            user_id,
            description: task_description,
            due_date,
            tags: tags.into_iter().collect(),
            done: false,
        });
        self.tasks.len() as i32
    }

    fn select(&self, user_id: i32, tag: Option<&str>) -> Vec<String> {
        let mut found: Vec<&Task> = self
            .tasks
            .iter()
            .filter(|t| t.user_id == user_id && !t.done && tag.map_or(true, |s| t.tags.contains(s)))
            .collect();
        found.sort_by_key(|t| t.due_date);
        found.into_iter().map(|t| t.description.clone()).collect()
    }

    fn get_all_tasks(&self, user_id: i32) -> Vec<String> {
        self.select(user_id, None)
    }

    fn get_tasks_for_tag(&self, user_id: i32, tag: String) -> Vec<String> {
        self.select(user_id, Some(&tag))
    }

    fn complete_task(&mut self, user_id: i32, task_id: i32) {
        if task_id >= 1 {
            if let Some(t) = self.tasks.get_mut((task_id - 1) as usize) {
                if t.user_id == user_id {
                    t.done = true;
                }
            }
        }
    }
}
```

```typescript
interface Task {
    userId: number;
    description: string;
    dueDate: number;
    tags: Set<string>;
    done: boolean;
}

class TodoList {
    private tasks: Task[];

    constructor() {
        this.tasks = [];
    }

    /**
     * @param {number} userId
     * @param {string} taskDescription
     * @param {number} dueDate
     * @param {string[]} tags
     * @return {number}
     */
    addTask(
        userId: number,
        taskDescription: string,
        dueDate: number,
        tags: string[],
    ): number {
        this.tasks.push({
            userId,
            description: taskDescription,
            dueDate,
            tags: new Set(tags),
            done: false,
        });
        return this.tasks.length;
    }

    /**
     * @param {number} userId
     * @return {string[]}
     */
    getAllTasks(userId: number): string[] {
        return this.tasks
            .filter(t => t.userId === userId && !t.done)
            .sort((a, b) => a.dueDate - b.dueDate)
            .map(t => t.description);
    }

    /**
     * @param {number} userId
     * @param {string} tag
     * @return {string[]}
     */
    getTasksForTag(userId: number, tag: string): string[] {
        return this.tasks
            .filter(t => t.userId === userId && !t.done && t.tags.has(tag))
            .sort((a, b) => a.dueDate - b.dueDate)
            .map(t => t.description);
    }

    /**
     * @param {number} userId
     * @param {number} taskId
     * @return {void}
     */
    completeTask(userId: number, taskId: number): void {
        if (
            taskId >= 1 &&
            taskId <= this.tasks.length &&
            this.tasks[taskId - 1].userId === userId
        ) {
            this.tasks[taskId - 1].done = true;
        }
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(k)$ for `addTask`, $O(n \log n)$ for `getAllTasks` and `getTasksForTag`, and $O(1)$ for `completeTask`.
- Space complexity: $O(n + T)$ total space.

> Where $n$ is the total number of tasks added, $k$ is the number of tags passed to `addTask`, and $T$ is the total number of unique task-tag associations stored across all tasks.

---

## 2. Per-User Sorted Lists with Tag Indexing

### Intuition

Scanning all users' tasks and sorting from scratch on every read does redundant work when queries are frequent. Instead, we can index task indices directly by `userId` and by `(userId, tag)`, keeping each index list sorted by `dueDate` on insertion using binary search. Because every list only holds indices into the master `tasks` array, marking a task complete in `tasks[taskId - 1]` takes $O(1)$ time and is immediately reflected across all queries without removing the task from each tag list. Both `getAllTasks` and `getTasksForTag` then become simple linear scans over already-sorted, user-specific lists with no sorting required.

### Algorithm

1. Maintain:
   - `tasks`: a global array of `(userId, description, dueDate, done)` records indexed by `taskId - 1`.
   - `userTasks`: a hash map from `userId` to a list of task indices kept sorted by `dueDate`.
   - `userTagTasks`: a nested hash map from `userId` and `tag` to a list of task indices kept sorted by `dueDate`.
2. Write a helper `insertSorted(list, taskIdx)` that uses binary search on `dueDate` to insert `taskIdx` at its sorted position.
3. For `addTask(userId, taskDescription, dueDate, tags)`:
   - Append the new task to `tasks` at index `idx`.
   - Insert `idx` into `userTasks[userId]`.
   - Deduplicate `tags` into a set, and for each unique tag, insert `idx` into `userTagTasks[userId][tag]`.
   - Return `idx + 1`.
4. For `getAllTasks(userId)` and `getTasksForTag(userId, tag)`:
   - Look up the corresponding pre-sorted list of task indices and return descriptions for all entries where `!tasks[idx].done`.
5. For `completeTask(userId, taskId)`:
   - If `1 <= taskId <= len(tasks)` and `tasks[taskId - 1].userId == userId`, set `tasks[taskId - 1].done = true`.

::tabs-start

```python
class TodoList:
    def __init__(self):
        self.tasks = []
        self.user_tasks = {}
        self.user_tag_tasks = {}

    def _insert_sorted(self, arr: List[int], idx: int) -> None:
        due = self.tasks[idx][2]
        lo, hi = 0, len(arr)
        while lo < hi:
            mid = (lo + hi) // 2
            if self.tasks[arr[mid]][2] < due:
                lo = mid + 1
            else:
                hi = mid
        arr.insert(lo, idx)

    def addTask(self, userId: int, taskDescription: str, dueDate: int, tags: List[str]) -> int:
        idx = len(self.tasks)
        self.tasks.append([userId, taskDescription, dueDate, False])

        if userId not in self.user_tasks:
            self.user_tasks[userId] = []
        self._insert_sorted(self.user_tasks[userId], idx)

        if userId not in self.user_tag_tasks:
            self.user_tag_tasks[userId] = {}
        tag_map = self.user_tag_tasks[userId]
        for tag in set(tags):
            if tag not in tag_map:
                tag_map[tag] = []
            self._insert_sorted(tag_map[tag], idx)

        return idx + 1

    def getAllTasks(self, userId: int) -> List[str]:
        return [
            self.tasks[idx][1]
            for idx in self.user_tasks.get(userId, [])
            if not self.tasks[idx][3]
        ]

    def getTasksForTag(self, userId: int, tag: str) -> List[str]:
        tag_map = self.user_tag_tasks.get(userId)
        if not tag_map or tag not in tag_map:
            return []
        return [
            self.tasks[idx][1]
            for idx in tag_map[tag]
            if not self.tasks[idx][3]
        ]

    def completeTask(self, userId: int, taskId: int) -> None:
        if 1 <= taskId <= len(self.tasks) and self.tasks[taskId - 1][0] == userId:
            self.tasks[taskId - 1][3] = True
```

```java
class TodoList {
    private class Task {
        int userId;
        String description;
        int dueDate;
        boolean done;

        Task(int userId, String description, int dueDate) {
            this.userId = userId;
            this.description = description;
            this.dueDate = dueDate;
            this.done = false;
        }
    }

    private List<Task> tasks;
    private Map<Integer, List<Integer>> userTasks;
    private Map<Integer, Map<String, List<Integer>>> userTagTasks;

    public TodoList() {
        this.tasks = new ArrayList<>();
        this.userTasks = new HashMap<>();
        this.userTagTasks = new HashMap<>();
    }

    private void insertSorted(List<Integer> list, int idx) {
        int due = tasks.get(idx).dueDate;
        int lo = 0, hi = list.size();
        while (lo < hi) {
            int mid = (lo + hi) >>> 1;
            if (tasks.get(list.get(mid)).dueDate < due) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        list.add(lo, idx);
    }

    public int addTask(int userId, String taskDescription, int dueDate, List<String> tags) {
        int idx = tasks.size();
        tasks.add(new Task(userId, taskDescription, dueDate));

        userTasks.putIfAbsent(userId, new ArrayList<>());
        insertSorted(userTasks.get(userId), idx);

        userTagTasks.putIfAbsent(userId, new HashMap<>());
        Map<String, List<Integer>> tagMap = userTagTasks.get(userId);
        for (String tag : new HashSet<>(tags)) {
            tagMap.putIfAbsent(tag, new ArrayList<>());
            insertSorted(tagMap.get(tag), idx);
        }

        return idx + 1;
    }

    public List<String> getAllTasks(int userId) {
        List<String> res = new ArrayList<>();
        List<Integer> list = userTasks.get(userId);
        if (list == null) return res;
        for (int idx : list) {
            if (!tasks.get(idx).done) {
                res.add(tasks.get(idx).description);
            }
        }
        return res;
    }

    public List<String> getTasksForTag(int userId, String tag) {
        List<String> res = new ArrayList<>();
        Map<String, List<Integer>> tagMap = userTagTasks.get(userId);
        if (tagMap == null || !tagMap.containsKey(tag)) return res;
        for (int idx : tagMap.get(tag)) {
            if (!tasks.get(idx).done) {
                res.add(tasks.get(idx).description);
            }
        }
        return res;
    }

    public void completeTask(int userId, int taskId) {
        if (taskId >= 1 && taskId <= tasks.size() && tasks.get(taskId - 1).userId == userId) {
            tasks.get(taskId - 1).done = true;
        }
    }
}
```

```cpp
class TodoList {
    struct Task {
        int userId;
        string description;
        int dueDate;
        bool done;
    };

    vector<Task> tasks;
    unordered_map<int, vector<int>> userTasks;
    unordered_map<int, unordered_map<string, vector<int>>> userTagTasks;

    void insertSorted(vector<int>& list, int idx) {
        int due = tasks[idx].dueDate;
        int lo = 0, hi = static_cast<int>(list.size());
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (tasks[list[mid]].dueDate < due) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        list.insert(list.begin() + lo, idx);
    }

public:
    TodoList() {}

    int addTask(int userId, string taskDescription, int dueDate, vector<string> tags) {
        int idx = static_cast<int>(tasks.size());
        tasks.push_back({userId, taskDescription, dueDate, false});

        insertSorted(userTasks[userId], idx);
        unordered_set<string> uniqueTags(tags.begin(), tags.end());
        auto& tagMap = userTagTasks[userId];
        for (const string& tag : uniqueTags) {
            insertSorted(tagMap[tag], idx);
        }
        return idx + 1;
    }

    vector<string> getAllTasks(int userId) {
        vector<string> res;
        auto it = userTasks.find(userId);
        if (it == userTasks.end()) return res;
        for (int idx : it->second) {
            if (!tasks[idx].done) {
                res.push_back(tasks[idx].description);
            }
        }
        return res;
    }

    vector<string> getTasksForTag(int userId, string tag) {
        vector<string> res;
        auto uIt = userTagTasks.find(userId);
        if (uIt == userTagTasks.end()) return res;
        auto tIt = uIt->second.find(tag);
        if (tIt == uIt->second.end()) return res;
        for (int idx : tIt->second) {
            if (!tasks[idx].done) {
                res.push_back(tasks[idx].description);
            }
        }
        return res;
    }

    void completeTask(int userId, int taskId) {
        if (taskId >= 1 && taskId <= static_cast<int>(tasks.size()) &&
            tasks[taskId - 1].userId == userId) {
            tasks[taskId - 1].done = true;
        }
    }
};
```

```javascript
class TodoList {
    constructor() {
        this.tasks = [];
        this.userTasks = new Map();
        this.userTagTasks = new Map();
    }

    /**
     * @param {number[]} list
     * @param {number} idx
     * @return {void}
     */
    _insertSorted(list, idx) {
        const due = this.tasks[idx].dueDate;
        let lo = 0;
        let hi = list.length;
        while (lo < hi) {
            const mid = (lo + hi) >> 1;
            if (this.tasks[list[mid]].dueDate < due) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        list.splice(lo, 0, idx);
    }

    /**
     * @param {number} userId
     * @param {string} taskDescription
     * @param {number} dueDate
     * @param {string[]} tags
     * @return {number}
     */
    addTask(userId, taskDescription, dueDate, tags) {
        const idx = this.tasks.length;
        this.tasks.push({
            userId,
            description: taskDescription,
            dueDate,
            done: false,
        });

        if (!this.userTasks.has(userId)) {
            this.userTasks.set(userId, []);
        }
        this._insertSorted(this.userTasks.get(userId), idx);

        if (!this.userTagTasks.has(userId)) {
            this.userTagTasks.set(userId, new Map());
        }
        const tagMap = this.userTagTasks.get(userId);
        for (const tag of new Set(tags)) {
            if (!tagMap.has(tag)) {
                tagMap.set(tag, []);
            }
            this._insertSorted(tagMap.get(tag), idx);
        }

        return idx + 1;
    }

    /**
     * @param {number} userId
     * @return {string[]}
     */
    getAllTasks(userId) {
        const list = this.userTasks.get(userId);
        if (!list) return [];
        const res = [];
        for (const idx of list) {
            if (!this.tasks[idx].done) {
                res.push(this.tasks[idx].description);
            }
        }
        return res;
    }

    /**
     * @param {number} userId
     * @param {string} tag
     * @return {string[]}
     */
    getTasksForTag(userId, tag) {
        const tagMap = this.userTagTasks.get(userId);
        if (!tagMap || !tagMap.has(tag)) return [];
        const res = [];
        for (const idx of tagMap.get(tag)) {
            if (!this.tasks[idx].done) {
                res.push(this.tasks[idx].description);
            }
        }
        return res;
    }

    /**
     * @param {number} userId
     * @param {number} taskId
     * @return {void}
     */
    completeTask(userId, taskId) {
        if (
            taskId >= 1 &&
            taskId <= this.tasks.length &&
            this.tasks[taskId - 1].userId === userId
        ) {
            this.tasks[taskId - 1].done = true;
        }
    }
}
```

```csharp
public class TodoList {
    private class TaskItem {
        public int UserId;
        public string Description;
        public int DueDate;
        public bool Done;
    }

    private List<TaskItem> tasks;
    private Dictionary<int, List<int>> userTasks;
    private Dictionary<int, Dictionary<string, List<int>>> userTagTasks;

    public TodoList() {
        tasks = new List<TaskItem>();
        userTasks = new Dictionary<int, List<int>>();
        userTagTasks = new Dictionary<int, Dictionary<string, List<int>>>();
    }

    private void InsertSorted(List<int> list, int idx) {
        int due = tasks[idx].DueDate;
        int lo = 0, hi = list.Count;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (tasks[list[mid]].DueDate < due) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        list.Insert(lo, idx);
    }

    public int AddTask(int userId, string taskDescription, int dueDate, IList<string> tags) {
        int idx = tasks.Count;
        tasks.Add(new TaskItem {
            UserId = userId,
            Description = taskDescription,
            DueDate = dueDate,
            Done = false
        });

        if (!userTasks.ContainsKey(userId)) {
            userTasks[userId] = new List<int>();
        }
        InsertSorted(userTasks[userId], idx);

        if (!userTagTasks.ContainsKey(userId)) {
            userTagTasks[userId] = new Dictionary<string, List<int>>();
        }
        var tagMap = userTagTasks[userId];
        foreach (string tag in new HashSet<string>(tags)) {
            if (!tagMap.ContainsKey(tag)) {
                tagMap[tag] = new List<int>();
            }
            InsertSorted(tagMap[tag], idx);
        }

        return idx + 1;
    }

    public IList<string> GetAllTasks(int userId) {
        var res = new List<string>();
        if (!userTasks.TryGetValue(userId, out var list)) return res;
        foreach (int idx in list) {
            if (!tasks[idx].Done) {
                res.Add(tasks[idx].Description);
            }
        }
        return res;
    }

    public IList<string> GetTasksForTag(int userId, string tag) {
        var res = new List<string>();
        if (!userTagTasks.TryGetValue(userId, out var tagMap)) return res;
        if (!tagMap.TryGetValue(tag, out var list)) return res;
        foreach (int idx in list) {
            if (!tasks[idx].Done) {
                res.Add(tasks[idx].Description);
            }
        }
        return res;
    }

    public void CompleteTask(int userId, int taskId) {
        if (taskId >= 1 && taskId <= tasks.Count && tasks[taskId - 1].UserId == userId) {
            tasks[taskId - 1].Done = true;
        }
    }
}
```

```go
type task struct {
    userId      int
    description string
    dueDate     int
    done        bool
}

type TodoList struct {
    tasks        []task
    userTasks    map[int][]int
    userTagTasks map[int]map[string][]int
}

func Constructor() TodoList {
    return TodoList{
        tasks:        []task{},
        userTasks:    make(map[int][]int),
        userTagTasks: make(map[int]map[string][]int),
    }
}

func (t *TodoList) insertSorted(list []int, idx int) []int {
    due := t.tasks[idx].dueDate
    lo, hi := 0, len(list)
    for lo < hi {
        mid := lo + (hi-lo)/2
        if t.tasks[list[mid]].dueDate < due {
            lo = mid + 1
        } else {
            hi = mid
        }
    }
    list = append(list, 0)
    copy(list[lo+1:], list[lo:])
    list[lo] = idx
    return list
}

func (t *TodoList) AddTask(userId int, taskDescription string, dueDate int, tags []string) int {
    idx := len(t.tasks)
    t.tasks = append(t.tasks, task{
        userId:      userId,
        description: taskDescription,
        dueDate:     dueDate,
        done:        false,
    })

    t.userTasks[userId] = t.insertSorted(t.userTasks[userId], idx)

    if t.userTagTasks[userId] == nil {
        t.userTagTasks[userId] = make(map[string][]int)
    }
    seen := make(map[string]bool, len(tags))
    for _, tag := range tags {
        if seen[tag] {
            continue
        }
        seen[tag] = true
        t.userTagTasks[userId][tag] = t.insertSorted(t.userTagTasks[userId][tag], idx)
    }

    return idx + 1
}

func (t *TodoList) GetAllTasks(userId int) []string {
    res := []string{}
    for _, idx := range t.userTasks[userId] {
        if !t.tasks[idx].done {
            res = append(res, t.tasks[idx].description)
        }
    }
    return res
}

func (t *TodoList) GetTasksForTag(userId int, tag string) []string {
    res := []string{}
    tagMap := t.userTagTasks[userId]
    if tagMap == nil {
        return res
    }
    for _, idx := range tagMap[tag] {
        if !t.tasks[idx].done {
            res = append(res, t.tasks[idx].description)
        }
    }
    return res
}

func (t *TodoList) CompleteTask(userId int, taskId int) {
    if taskId >= 1 && taskId <= len(t.tasks) && t.tasks[taskId-1].userId == userId {
        t.tasks[taskId-1].done = true
    }
}
```

```kotlin
class TodoList {
    private data class Task(
        val userId: Int,
        val description: String,
        val dueDate: Int,
        var done: Boolean = false
    )

    private val tasks = mutableListOf<Task>()
    private val userTasks = mutableMapOf<Int, MutableList<Int>>()
    private val userTagTasks = mutableMapOf<Int, MutableMap<String, MutableList<Int>>>()

    private fun insertSorted(list: MutableList<Int>, idx: Int) {
        val due = tasks[idx].dueDate
        var lo = 0
        var hi = list.size
        while (lo < hi) {
            val mid = (lo + hi) ushr 1
            if (tasks[list[mid]].dueDate < due) {
                lo = mid + 1
            } else {
                hi = mid
            }
        }
        list.add(lo, idx)
    }

    fun addTask(
        userId: Int,
        taskDescription: String,
        dueDate: Int,
        tags: List<String>
    ): Int {
        val idx = tasks.size
        tasks.add(Task(userId, taskDescription, dueDate))

        val list = userTasks.getOrPut(userId) { mutableListOf() }
        insertSorted(list, idx)

        val tagMap = userTagTasks.getOrPut(userId) { mutableMapOf() }
        for (tag in tags.toSet()) {
            val tagList = tagMap.getOrPut(tag) { mutableListOf() }
            insertSorted(tagList, idx)
        }

        return idx + 1
    }

    fun getAllTasks(userId: Int): List<String> {
        val list = userTasks[userId] ?: return emptyList()
        return list.filter { !tasks[it].done }.map { tasks[it].description }
    }

    fun getTasksForTag(userId: Int, tag: String): List<String> {
        val list = userTagTasks[userId]?.get(tag) ?: return emptyList()
        return list.filter { !tasks[it].done }.map { tasks[it].description }
    }

    fun completeTask(userId: Int, taskId: Int) {
        if (taskId in 1..tasks.size && tasks[taskId - 1].userId == userId) {
            tasks[taskId - 1].done = true
        }
    }
}
```

```swift
class TodoList {
    private struct Task {
        let userId: Int
        let description: String
        let dueDate: Int
        var done = false
    }

    private var tasks: [Task] = []
    private var userTasks: [Int: [Int]] = [:]
    private var userTagTasks: [Int: [String: [Int]]] = [:]

    init() {}

    private func insertSorted(_ list: inout [Int], _ idx: Int) {
        let due = tasks[idx].dueDate
        var lo = 0
        var hi = list.count
        while lo < hi {
            let mid = lo + (hi - lo) / 2
            if tasks[list[mid]].dueDate < due {
                lo = mid + 1
            } else {
                hi = mid
            }
        }
        list.insert(idx, at: lo)
    }

    func addTask(_ userId: Int, _ taskDescription: String, _ dueDate: Int, _ tags: [String]) -> Int {
        let idx = tasks.count
        tasks.append(Task(userId: userId, description: taskDescription, dueDate: dueDate))

        var list = userTasks[userId] ?? []
        insertSorted(&list, idx)
        userTasks[userId] = list

        var tagMap = userTagTasks[userId] ?? [:]
        for tag in Set(tags) {
            var tagList = tagMap[tag] ?? []
            insertSorted(&tagList, idx)
            tagMap[tag] = tagList
        }
        userTagTasks[userId] = tagMap

        return idx + 1
    }

    func getAllTasks(_ userId: Int) -> [String] {
        guard let list = userTasks[userId] else { return [] }
        return list.compactMap { tasks[$0].done ? nil : tasks[$0].description }
    }

    func getTasksForTag(_ userId: Int, _ tag: String) -> [String] {
        guard let list = userTagTasks[userId]?[tag] else { return [] }
        return list.compactMap { tasks[$0].done ? nil : tasks[$0].description }
    }

    func completeTask(_ userId: Int, _ taskId: Int) {
        if taskId >= 1 && taskId <= tasks.count && tasks[taskId - 1].userId == userId {
            tasks[taskId - 1].done = true
        }
    }
}
```

```rust
use std::collections::{HashMap, HashSet};

struct Task {
    user_id: i32,
    description: String,
    due_date: i32,
    done: bool,
}

struct TodoList {
    tasks: Vec<Task>,
    user_tasks: HashMap<i32, Vec<usize>>,
    user_tag_tasks: HashMap<i32, HashMap<String, Vec<usize>>>,
}

impl TodoList {
    fn new() -> Self {
        Self {
            tasks: Vec::new(),
            user_tasks: HashMap::new(),
            user_tag_tasks: HashMap::new(),
        }
    }

    fn insert_sorted(tasks: &[Task], list: &mut Vec<usize>, idx: usize) {
        let due = tasks[idx].due_date;
        let mut lo = 0;
        let mut hi = list.len();
        while lo < hi {
            let mid = lo + (hi - lo) / 2;
            if tasks[list[mid]].due_date < due {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        list.insert(lo, idx);
    }

    fn add_task(
        &mut self,
        user_id: i32,
        task_description: String,
        due_date: i32,
        tags: Vec<String>,
    ) -> i32 {
        let idx = self.tasks.len();
        self.tasks.push(Task {
            user_id,
            description: task_description,
            due_date,
            done: false,
        });

        let list = self.user_tasks.entry(user_id).or_default();
        Self::insert_sorted(&self.tasks, list, idx);

        let unique_tags: HashSet<String> = tags.into_iter().collect();
        let tag_map = self.user_tag_tasks.entry(user_id).or_default();
        for tag in unique_tags {
            let tag_list = tag_map.entry(tag).or_default();
            Self::insert_sorted(&self.tasks, tag_list, idx);
        }

        (idx + 1) as i32
    }

    fn get_all_tasks(&self, user_id: i32) -> Vec<String> {
        match self.user_tasks.get(&user_id) {
            Some(list) => list
                .iter()
                .filter(|&&idx| !self.tasks[idx].done)
                .map(|&idx| self.tasks[idx].description.clone())
                .collect(),
            None => Vec::new(),
        }
    }

    fn get_tasks_for_tag(&self, user_id: i32, tag: String) -> Vec<String> {
        match self.user_tag_tasks.get(&user_id).and_then(|m| m.get(&tag)) {
            Some(list) => list
                .iter()
                .filter(|&&idx| !self.tasks[idx].done)
                .map(|&idx| self.tasks[idx].description.clone())
                .collect(),
            None => Vec::new(),
        }
    }

    fn complete_task(&mut self, user_id: i32, task_id: i32) {
        if task_id >= 1 {
            if let Some(t) = self.tasks.get_mut((task_id - 1) as usize) {
                if t.user_id == user_id {
                    t.done = true;
                }
            }
        }
    }
}
```

```typescript
interface Task {
    userId: number;
    description: string;
    dueDate: number;
    done: boolean;
}

class TodoList {
    private tasks: Task[];
    private userTasks: Map<number, number[]>;
    private userTagTasks: Map<number, Map<string, number[]>>;

    constructor() {
        this.tasks = [];
        this.userTasks = new Map();
        this.userTagTasks = new Map();
    }

    /**
     * @param {number[]} list
     * @param {number} idx
     * @return {void}
     */
    private insertSorted(list: number[], idx: number): void {
        const due = this.tasks[idx].dueDate;
        let lo = 0;
        let hi = list.length;
        while (lo < hi) {
            const mid = (lo + hi) >> 1;
            if (this.tasks[list[mid]].dueDate < due) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        list.splice(lo, 0, idx);
    }

    /**
     * @param {number} userId
     * @param {string} taskDescription
     * @param {number} dueDate
     * @param {string[]} tags
     * @return {number}
     */
    addTask(
        userId: number,
        taskDescription: string,
        dueDate: number,
        tags: string[],
    ): number {
        const idx = this.tasks.length;
        this.tasks.push({
            userId,
            description: taskDescription,
            dueDate,
            done: false,
        });

        if (!this.userTasks.has(userId)) {
            this.userTasks.set(userId, []);
        }
        this.insertSorted(this.userTasks.get(userId)!, idx);

        if (!this.userTagTasks.has(userId)) {
            this.userTagTasks.set(userId, new Map());
        }
        const tagMap = this.userTagTasks.get(userId)!;
        for (const tag of new Set(tags)) {
            if (!tagMap.has(tag)) {
                tagMap.set(tag, []);
            }
            this.insertSorted(tagMap.get(tag)!, idx);
        }

        return idx + 1;
    }

    /**
     * @param {number} userId
     * @return {string[]}
     */
    getAllTasks(userId: number): string[] {
        const list = this.userTasks.get(userId);
        if (!list) return [];
        const res: string[] = [];
        for (const idx of list) {
            if (!this.tasks[idx].done) {
                res.push(this.tasks[idx].description);
            }
        }
        return res;
    }

    /**
     * @param {number} userId
     * @param {string} tag
     * @return {string[]}
     */
    getTasksForTag(userId: number, tag: string): string[] {
        const tagMap = this.userTagTasks.get(userId);
        if (!tagMap || !tagMap.has(tag)) return [];
        const res: string[] = [];
        for (const idx of tagMap.get(tag)!) {
            if (!this.tasks[idx].done) {
                res.push(this.tasks[idx].description);
            }
        }
        return res;
    }

    /**
     * @param {number} userId
     * @param {number} taskId
     * @return {void}
     */
    completeTask(userId: number, taskId: number): void {
        if (
            taskId >= 1 &&
            taskId <= this.tasks.length &&
            this.tasks[taskId - 1].userId === userId
        ) {
            this.tasks[taskId - 1].done = true;
        }
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((k + 1) \cdot m)$ for `addTask`, $O(m)$ for `getAllTasks`, $O(m_t)$ for `getTasksForTag`, and $O(1)$ for `completeTask`.
- Space complexity: $O(n + T)$ total space.

> Where $n$ is the total number of tasks added, $m$ is the number of tasks belonging to `userId`, $m_t$ is the number of tasks belonging to `userId` with tag `tag`, $k$ is the number of unique tags on the added task, and $T$ is the total number of unique task-tag associations stored across all tasks.

---

## Common Pitfalls

### Allowing One User to Complete Another User's Task

`completeTask(userId, taskId)` must verify both that `taskId` is within bounds (`1 <= taskId <= len(tasks)`) and that the task actually belongs to `userId`. Skipping the ownership check lets another user silently mark someone else's task as completed.

### Not Deduplicating Repeated Tags on a Task

A single `addTask` call can pass duplicate tags such as `["Work", "Work"]`. When building a per-tag index, failing to deduplicate `tags` inserts the same task twice under that tag, causing `getTasksForTag` to return duplicate descriptions.

### Using Per-User Task IDs Instead of Global Sequential IDs

Task IDs must start at `1` and increment globally across all users, never resetting per user and never reusing IDs of completed tasks. Generating IDs from a per-user list length breaks `addTask` return values and causes `completeTask` to target the wrong task.
