## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Depth-First Search (DFS) / Backtracking** - Exploring a grid recursively and undoing physical moves when returning from a branch
- **Relative Coordinate Systems** - Tracking positions relative to an unknown origin `(0, 0)` using a hash set
- **Modular Direction Indexing** - Rotating clockwise and counterclockwise across four cardinal directions using `(d + 1) % 4` and `(d + 3) % 4`

---

## 1. Spiral Backtracking (Right-Hand Rule)

### Intuition

Even though we do not know the robot's absolute position in the room, we can define its starting cell as `(0, 0)` and its initial orientation (facing up) as direction `0`. Ordering the four directions clockwise as `0: up (-1, 0)`, `1: right (0, 1)`, `2: down (1, 0)`, and `3: left (0, -1)` lets us track every visited cell in relative coordinates.

At each cell `(row, col)` facing direction `d`, we clean the cell and try all four clockwise directions starting from `d`. Whenever an adjacent cell has not been visited and `robot.move()` succeeds, we recursively clean from that neighbor and then physically step back to `(row, col)` facing the same direction `newD` before continuing. After turning right four times, the robot returns to its original orientation `d`.

### Algorithm

1. Define the four clockwise direction vectors: `(-1, 0)`, `(0, 1)`, `(1, 0)`, `(0, -1)`.
2. Create a `visited` set to record cleaned relative coordinates `(row, col)`.
3. Define a helper `goBack()` that turns the robot 180 degrees (`turnRight()` twice), calls `move()` to return to the previous cell, and turns 180 degrees again to restore its previous facing direction.
4. Define `backtrack(row, col, d)`:
    - Mark `(row, col)` as visited and call `robot.clean()`.
    - For `i` from `0` to `3`:
        - Compute `newD = (d + i) % 4` and `(newRow, newCol)` using `directions[newD]`.
        - If `(newRow, newCol)` is not in `visited` and `robot.move()` returns `true`:
            - Recurse with `backtrack(newRow, newCol, newD)`.
            - Call `goBack()` to return to `(row, col)` facing `newD`.
        - Call `robot.turnRight()` to rotate clockwise to the next direction.
5. Start the traversal with `backtrack(0, 0, 0)`.

::tabs-start

```python
class Solution:
    def cleanRoom(self, robot):
        directions = [(-1, 0), (0, 1), (1, 0), (0, -1)]
        visited = set()

        def go_back():
            robot.turnRight()
            robot.turnRight()
            robot.move()
            robot.turnRight()
            robot.turnRight()

        def backtrack(row, col, d):
            visited.add((row, col))
            robot.clean()

            for i in range(4):
                new_d = (d + i) % 4
                new_row = row + directions[new_d][0]
                new_col = col + directions[new_d][1]

                if (new_row, new_col) not in visited and robot.move():
                    backtrack(new_row, new_col, new_d)
                    go_back()

                robot.turnRight()

        backtrack(0, 0, 0)
```

```java
public class Solution {
    private static final int[][] DIRECTIONS = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

    public void cleanRoom(Robot robot) {
        Set<String> visited = new HashSet<>();
        backtrack(robot, 0, 0, 0, visited);
    }

    private void goBack(Robot robot) {
        robot.turnRight();
        robot.turnRight();
        robot.move();
        robot.turnRight();
        robot.turnRight();
    }

    private void backtrack(Robot robot, int row, int col, int d, Set<String> visited) {
        visited.add(row + "," + col);
        robot.clean();

        for (int i = 0; i < 4; i++) {
            int newD = (d + i) % 4;
            int newRow = row + DIRECTIONS[newD][0];
            int newCol = col + DIRECTIONS[newD][1];

            if (!visited.contains(newRow + "," + newCol) && robot.move()) {
                backtrack(robot, newRow, newCol, newD, visited);
                goBack(robot);
            }
            robot.turnRight();
        }
    }
}
```

```cpp
class Solution {
public:
    void cleanRoom(Robot& robot) {
        set<pair<int, int>> visited;
        backtrack(robot, 0, 0, 0, visited);
    }

private:
    void goBack(Robot& robot) {
        robot.turnRight();
        robot.turnRight();
        robot.move();
        robot.turnRight();
        robot.turnRight();
    }

    void backtrack(Robot& robot, int row, int col, int d, set<pair<int, int>>& visited) {
        static constexpr int DIRECTIONS[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
        visited.insert({row, col});
        robot.clean();

        for (int i = 0; i < 4; i++) {
            int newD = (d + i) % 4;
            int newRow = row + DIRECTIONS[newD][0];
            int newCol = col + DIRECTIONS[newD][1];

            if (!visited.count({newRow, newCol}) && robot.move()) {
                backtrack(robot, newRow, newCol, newD, visited);
                goBack(robot);
            }
            robot.turnRight();
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {Robot} robot
     * @return {void}
     */
    cleanRoom(robot) {
        const directions = [
            [-1, 0],
            [0, 1],
            [1, 0],
            [0, -1],
        ];
        const visited = new Set();

        const goBack = () => {
            robot.turnRight();
            robot.turnRight();
            robot.move();
            robot.turnRight();
            robot.turnRight();
        };

        const backtrack = (row, col, d) => {
            visited.add(`${row},${col}`);
            robot.clean();

            for (let i = 0; i < 4; i++) {
                const newD = (d + i) % 4;
                const newRow = row + directions[newD][0];
                const newCol = col + directions[newD][1];

                if (!visited.has(`${newRow},${newCol}`) && robot.move()) {
                    backtrack(newRow, newCol, newD);
                    goBack();
                }
                robot.turnRight();
            }
        };

        backtrack(0, 0, 0);
    }
}
```

```csharp
public class Solution {
    private static readonly int[][] Directions = new int[][] {
        new int[] { -1, 0 },
        new int[] { 0, 1 },
        new int[] { 1, 0 },
        new int[] { 0, -1 }
    };

    public void CleanRoom(IRobot robot) {
        var visited = new HashSet<(int, int)>();
        Backtrack(robot, 0, 0, 0, visited);
    }

    private void GoBack(IRobot robot) {
        robot.TurnRight();
        robot.TurnRight();
        robot.Move();
        robot.TurnRight();
        robot.TurnRight();
    }

    private void Backtrack(IRobot robot, int row, int col, int d, HashSet<(int, int)> visited) {
        visited.Add((row, col));
        robot.Clean();

        for (int i = 0; i < 4; i++) {
            int newD = (d + i) % 4;
            int newRow = row + Directions[newD][0];
            int newCol = col + Directions[newD][1];

            if (!visited.Contains((newRow, newCol)) && robot.Move()) {
                Backtrack(robot, newRow, newCol, newD, visited);
                GoBack(robot);
            }
            robot.TurnRight();
        }
    }
}
```

```go
func cleanRoom(robot Robot) {
	directions := [4][2]int{{-1, 0}, {0, 1}, {1, 0}, {0, -1}}
	visited := make(map[[2]int]bool)

	goBack := func() {
		robot.TurnRight()
		robot.TurnRight()
		robot.Move()
		robot.TurnRight()
		robot.TurnRight()
	}

	var backtrack func(row, col, d int)
	backtrack = func(row, col, d int) {
		visited[[2]int{row, col}] = true
		robot.Clean()

		for i := 0; i < 4; i++ {
			newD := (d + i) % 4
			newRow := row + directions[newD][0]
			newCol := col + directions[newD][1]

			if !visited[[2]int{newRow, newCol}] && robot.Move() {
				backtrack(newRow, newCol, newD)
				goBack()
			}
			robot.TurnRight()
		}
	}

	backtrack(0, 0, 0)
}
```

```kotlin
class Solution {
    fun cleanRoom(robot: Robot) {
        val directions = arrayOf(
            intArrayOf(-1, 0),
            intArrayOf(0, 1),
            intArrayOf(1, 0),
            intArrayOf(0, -1)
        )
        val visited = HashSet<Pair<Int, Int>>()

        fun goBack() {
            robot.turnRight()
            robot.turnRight()
            robot.move()
            robot.turnRight()
            robot.turnRight()
        }

        fun backtrack(row: Int, col: Int, d: Int) {
            visited.add(Pair(row, col))
            robot.clean()

            for (i in 0 until 4) {
                val newD = (d + i) % 4
                val newRow = row + directions[newD][0]
                val newCol = col + directions[newD][1]

                if (!visited.contains(Pair(newRow, newCol)) && robot.move()) {
                    backtrack(newRow, newCol, newD)
                    goBack()
                }
                robot.turnRight()
            }
        }

        backtrack(0, 0, 0)
    }
}
```

```swift
class Solution {
    func cleanRoom(_ robot: Robot) {
        let directions = [(-1, 0), (0, 1), (1, 0), (0, -1)]
        var visited = Set<String>()

        func goBack() {
            robot.turnRight()
            robot.turnRight()
            _ = robot.move()
            robot.turnRight()
            robot.turnRight()
        }

        func backtrack(_ row: Int, _ col: Int, _ d: Int) {
            visited.insert("\(row),\(col)")
            robot.clean()

            for i in 0..<4 {
                let newD = (d + i) % 4
                let newRow = row + directions[newD].0
                let newCol = col + directions[newD].1

                if !visited.contains("\(newRow),\(newCol)") && robot.move() {
                    backtrack(newRow, newCol, newD)
                    goBack()
                }
                robot.turnRight()
            }
        }

        backtrack(0, 0, 0)
    }
}
```

```rust
impl Solution {
    pub fn clean_room(robot: &impl Robot) {
        use std::collections::HashSet;

        fn go_back(robot: &impl Robot) {
            robot.turn_right();
            robot.turn_right();
            robot.move_robot();
            robot.turn_right();
            robot.turn_right();
        }

        fn backtrack(
            robot: &impl Robot,
            row: i32,
            col: i32,
            d: usize,
            visited: &mut HashSet<(i32, i32)>,
        ) {
            const DIRECTIONS: [(i32, i32); 4] = [(-1, 0), (0, 1), (1, 0), (0, -1)];
            visited.insert((row, col));
            robot.clean();

            for i in 0..4 {
                let new_d = (d + i) % 4;
                let new_row = row + DIRECTIONS[new_d].0;
                let new_col = col + DIRECTIONS[new_d].1;

                if !visited.contains(&(new_row, new_col)) && robot.move_robot() {
                    backtrack(robot, new_row, new_col, new_d, visited);
                    go_back(robot);
                }
                robot.turn_right();
            }
        }

        let mut visited = HashSet::new();
        backtrack(robot, 0, 0, 0, &mut visited);
    }
}
```

```typescript
class Solution {
    /**
     * @param {Robot} robot
     * @return {void}
     */
    cleanRoom(robot: Robot): void {
        const directions: [number, number][] = [
            [-1, 0],
            [0, 1],
            [1, 0],
            [0, -1],
        ];
        const visited = new Set<string>();

        const goBack = (): void => {
            robot.turnRight();
            robot.turnRight();
            robot.move();
            robot.turnRight();
            robot.turnRight();
        };

        const backtrack = (row: number, col: number, d: number): void => {
            visited.add(`${row},${col}`);
            robot.clean();

            for (let i = 0; i < 4; i++) {
                const newD = (d + i) % 4;
                const newRow = row + directions[newD][0];
                const newCol = col + directions[newD][1];

                if (!visited.has(`${newRow},${newCol}`) && robot.move()) {
                    backtrack(newRow, newCol, newD);
                    goBack();
                }
                robot.turnRight();
            }
        };

        backtrack(0, 0, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(N - M)$
- Space complexity: $O(N - M)$

> Where $N$ is the total number of cells in the room and $M$ is the number of obstacle cells. Each empty cell is visited once and inspects up to 4 neighbors in $O(1)$ work per direction, while `visited` and the recursion stack hold at most $N - M$ cells.

---

## 2. DFS with Direction Tracking and Obstacle Caching

### Intuition

In the spiral backtracking approach, the robot always executes four `turnRight()` calls at every cell—even when neighboring cells are already visited—and performs two extra `turnRight()` calls after stepping back to restore its old orientation. It can also bump into the same wall cell from multiple adjacent empty cells.

Instead, we can explicitly track the robot's current facing direction `curDir` and use a `face(targetDir)` helper that rotates via the shortest path (using `turnLeft()` for a 90-degree counterclockwise turn). Whenever we probe an unvisited neighbor `(newRow, newCol)`, we immediately add it to `visited` whether it is open or an obstacle: if it is a wall, no other neighbor will ever waste a turn or move probing it again. When stepping back from a recursive call, we simply face the opposite direction `(d + 2) % 4` and call `move()` without turning around again, because `curDir` stays synchronized for whatever direction comes next.

### Algorithm

1. Maintain `curDir = 0` (facing up) and a `visited` set initialized with `(0, 0)`.
2. Define `face(targetDir)`:
    - Compute `diff = (targetDir - curDir + 4) % 4`.
    - If `diff == 1`, call `turnRight()`; if `diff == 2`, call `turnRight()` twice; if `diff == 3`, call `turnLeft()`.
    - Update `curDir = targetDir`.
3. Define `dfs(row, col)`:
    - Call `robot.clean()`.
    - For each direction `d` in `0..3`:
        - Compute `(newRow, newCol) = (row + directions[d][0], col + directions[d][1])`.
        - If `(newRow, newCol)` is already in `visited`, skip it without turning.
        - Add `(newRow, newCol)` to `visited` (caching both open cells and discovered obstacles).
        - Call `face(d)` and try `robot.move()`.
        - If `move()` succeeds:
            - Recurse with `dfs(newRow, newCol)`.
            - Call `face((d + 2) % 4)` and `robot.move()` to step back to `(row, col)`.
4. Start the search with `dfs(0, 0)`.

::tabs-start

```python
class Solution:
    def cleanRoom(self, robot):
        directions = [(-1, 0), (0, 1), (1, 0), (0, -1)]
        visited = {(0, 0)}
        cur_dir = 0

        def face(target_dir):
            nonlocal cur_dir
            diff = (target_dir - cur_dir) % 4
            if diff == 1:
                robot.turnRight()
            elif diff == 2:
                robot.turnRight()
                robot.turnRight()
            elif diff == 3:
                robot.turnLeft()
            cur_dir = target_dir

        def dfs(row, col):
            robot.clean()
            for d in range(4):
                new_row = row + directions[d][0]
                new_col = col + directions[d][1]
                if (new_row, new_col) in visited:
                    continue
                visited.add((new_row, new_col))
                face(d)
                if robot.move():
                    dfs(new_row, new_col)
                    face((d + 2) % 4)
                    robot.move()

        dfs(0, 0)
```

```java
public class Solution {
    private static final int[][] DIRECTIONS = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

    public void cleanRoom(Robot robot) {
        Set<String> visited = new HashSet<>();
        visited.add("0,0");
        int[] curDir = {0};
        dfs(robot, 0, 0, curDir, visited);
    }

    private void face(Robot robot, int targetDir, int[] curDir) {
        int diff = (targetDir - curDir[0] + 4) % 4;
        if (diff == 1) {
            robot.turnRight();
        } else if (diff == 2) {
            robot.turnRight();
            robot.turnRight();
        } else if (diff == 3) {
            robot.turnLeft();
        }
        curDir[0] = targetDir;
    }

    private void dfs(Robot robot, int row, int col, int[] curDir, Set<String> visited) {
        robot.clean();
        for (int d = 0; d < 4; d++) {
            int newRow = row + DIRECTIONS[d][0];
            int newCol = col + DIRECTIONS[d][1];
            String key = newRow + "," + newCol;
            if (!visited.add(key)) {
                continue;
            }
            face(robot, d, curDir);
            if (robot.move()) {
                dfs(robot, newRow, newCol, curDir, visited);
                face(robot, (d + 2) % 4, curDir);
                robot.move();
            }
        }
    }
}
```

```cpp
class Solution {
public:
    void cleanRoom(Robot& robot) {
        set<pair<int, int>> visited;
        visited.insert({0, 0});
        int curDir = 0;
        dfs(robot, 0, 0, curDir, visited);
    }

private:
    void face(Robot& robot, int targetDir, int& curDir) {
        int diff = (targetDir - curDir + 4) % 4;
        if (diff == 1) {
            robot.turnRight();
        } else if (diff == 2) {
            robot.turnRight();
            robot.turnRight();
        } else if (diff == 3) {
            robot.turnLeft();
        }
        curDir = targetDir;
    }

    void dfs(Robot& robot, int row, int col, int& curDir, set<pair<int, int>>& visited) {
        static constexpr int DIRECTIONS[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
        robot.clean();
        for (int d = 0; d < 4; d++) {
            int newRow = row + DIRECTIONS[d][0];
            int newCol = col + DIRECTIONS[d][1];
            if (!visited.insert({newRow, newCol}).second) {
                continue;
            }
            face(robot, d, curDir);
            if (robot.move()) {
                dfs(robot, newRow, newCol, curDir, visited);
                face(robot, (d + 2) % 4, curDir);
                robot.move();
            }
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {Robot} robot
     * @return {void}
     */
    cleanRoom(robot) {
        const directions = [
            [-1, 0],
            [0, 1],
            [1, 0],
            [0, -1],
        ];
        const visited = new Set(['0,0']);
        let curDir = 0;

        const face = (targetDir) => {
            const diff = (targetDir - curDir + 4) % 4;
            if (diff === 1) {
                robot.turnRight();
            } else if (diff === 2) {
                robot.turnRight();
                robot.turnRight();
            } else if (diff === 3) {
                robot.turnLeft();
            }
            curDir = targetDir;
        };

        const dfs = (row, col) => {
            robot.clean();
            for (let d = 0; d < 4; d++) {
                const newRow = row + directions[d][0];
                const newCol = col + directions[d][1];
                const key = `${newRow},${newCol}`;
                if (visited.has(key)) {
                    continue;
                }
                visited.add(key);
                face(d);
                if (robot.move()) {
                    dfs(newRow, newCol);
                    face((d + 2) % 4);
                    robot.move();
                }
            }
        };

        dfs(0, 0);
    }
}
```

```csharp
public class Solution {
    private static readonly int[][] Directions = new int[][] {
        new int[] { -1, 0 },
        new int[] { 0, 1 },
        new int[] { 1, 0 },
        new int[] { 0, -1 }
    };

    public void CleanRoom(IRobot robot) {
        var visited = new HashSet<(int, int)> { (0, 0) };
        int curDir = 0;
        Dfs(robot, 0, 0, ref curDir, visited);
    }

    private void Face(IRobot robot, int targetDir, ref int curDir) {
        int diff = (targetDir - curDir + 4) % 4;
        if (diff == 1) {
            robot.TurnRight();
        } else if (diff == 2) {
            robot.TurnRight();
            robot.TurnRight();
        } else if (diff == 3) {
            robot.TurnLeft();
        }
        curDir = targetDir;
    }

    private void Dfs(IRobot robot, int row, int col, ref int curDir, HashSet<(int, int)> visited) {
        robot.Clean();
        for (int d = 0; d < 4; d++) {
            int newRow = row + Directions[d][0];
            int newCol = col + Directions[d][1];
            if (!visited.Add((newRow, newCol))) {
                continue;
            }
            Face(robot, d, ref curDir);
            if (robot.Move()) {
                Dfs(robot, newRow, newCol, ref curDir, visited);
                Face(robot, (d + 2) % 4, ref curDir);
                robot.Move();
            }
        }
    }
}
```

```go
func cleanRoom(robot Robot) {
	directions := [4][2]int{{-1, 0}, {0, 1}, {1, 0}, {0, -1}}
	visited := map[[2]int]bool{{0, 0}: true}
	curDir := 0

	face := func(targetDir int) {
		diff := (targetDir - curDir + 4) % 4
		switch diff {
		case 1:
			robot.TurnRight()
		case 2:
			robot.TurnRight()
			robot.TurnRight()
		case 3:
			robot.TurnLeft()
		}
		curDir = targetDir
	}

	var dfs func(row, col int)
	dfs = func(row, col int) {
		robot.Clean()
		for d := 0; d < 4; d++ {
			newRow := row + directions[d][0]
			newCol := col + directions[d][1]
			nextCell := [2]int{newRow, newCol}
			if visited[nextCell] {
				continue
			}
			visited[nextCell] = true
			face(d)
			if robot.Move() {
				dfs(newRow, newCol)
				face((d + 2) % 4)
				robot.Move()
			}
		}
	}

	dfs(0, 0)
}
```

```kotlin
class Solution {
    fun cleanRoom(robot: Robot) {
        val directions = arrayOf(
            intArrayOf(-1, 0),
            intArrayOf(0, 1),
            intArrayOf(1, 0),
            intArrayOf(0, -1)
        )
        val visited = HashSet<Pair<Int, Int>>()
        visited.add(Pair(0, 0))
        var curDir = 0

        fun face(targetDir: Int) {
            val diff = (targetDir - curDir + 4) % 4
            when (diff) {
                1 -> robot.turnRight()
                2 -> {
                    robot.turnRight()
                    robot.turnRight()
                }
                3 -> robot.turnLeft()
            }
            curDir = targetDir
        }

        fun dfs(row: Int, col: Int) {
            robot.clean()
            for (d in 0 until 4) {
                val newRow = row + directions[d][0]
                val newCol = col + directions[d][1]
                if (!visited.add(Pair(newRow, newCol))) {
                    continue
                }
                face(d)
                if (robot.move()) {
                    dfs(newRow, newCol)
                    face((d + 2) % 4)
                    robot.move()
                }
            }
        }

        dfs(0, 0)
    }
}
```

```swift
class Solution {
    func cleanRoom(_ robot: Robot) {
        let directions = [(-1, 0), (0, 1), (1, 0), (0, -1)]
        var visited: Set<String> = ["0,0"]
        var curDir = 0

        func face(_ targetDir: Int) {
            let diff = (targetDir - curDir + 4) % 4
            if diff == 1 {
                robot.turnRight()
            } else if diff == 2 {
                robot.turnRight()
                robot.turnRight()
            } else if diff == 3 {
                robot.turnLeft()
            }
            curDir = targetDir
        }

        func dfs(_ row: Int, _ col: Int) {
            robot.clean()
            for d in 0..<4 {
                let newRow = row + directions[d].0
                let newCol = col + directions[d].1
                let key = "\(newRow),\(newCol)"
                if !visited.insert(key).inserted {
                    continue
                }
                face(d)
                if robot.move() {
                    dfs(newRow, newCol)
                    face((d + 2) % 4)
                    _ = robot.move()
                }
            }
        }

        dfs(0, 0)
    }
}
```

```rust
impl Solution {
    pub fn clean_room(robot: &impl Robot) {
        use std::collections::HashSet;

        fn face(robot: &impl Robot, target_dir: usize, cur_dir: &mut usize) {
            let diff = (target_dir + 4 - *cur_dir) % 4;
            match diff {
                1 => robot.turn_right(),
                2 => {
                    robot.turn_right();
                    robot.turn_right();
                }
                3 => robot.turn_left(),
                _ => {}
            }
            *cur_dir = target_dir;
        }

        fn dfs(
            robot: &impl Robot,
            row: i32,
            col: i32,
            cur_dir: &mut usize,
            visited: &mut HashSet<(i32, i32)>,
        ) {
            const DIRECTIONS: [(i32, i32); 4] = [(-1, 0), (0, 1), (1, 0), (0, -1)];
            robot.clean();

            for d in 0..4 {
                let new_row = row + DIRECTIONS[d].0;
                let new_col = col + DIRECTIONS[d].1;
                if !visited.insert((new_row, new_col)) {
                    continue;
                }
                face(robot, d, cur_dir);
                if robot.move_robot() {
                    dfs(robot, new_row, new_col, cur_dir, visited);
                    face(robot, (d + 2) % 4, cur_dir);
                    robot.move_robot();
                }
            }
        }

        let mut visited = HashSet::new();
        visited.insert((0, 0));
        let mut cur_dir = 0;
        dfs(robot, 0, 0, &mut cur_dir, &mut visited);
    }
}
```

```typescript
class Solution {
    /**
     * @param {Robot} robot
     * @return {void}
     */
    cleanRoom(robot: Robot): void {
        const directions: [number, number][] = [
            [-1, 0],
            [0, 1],
            [1, 0],
            [0, -1],
        ];
        const visited = new Set<string>(['0,0']);
        let curDir = 0;

        const face = (targetDir: number): void => {
            const diff = (targetDir - curDir + 4) % 4;
            if (diff === 1) {
                robot.turnRight();
            } else if (diff === 2) {
                robot.turnRight();
                robot.turnRight();
            } else if (diff === 3) {
                robot.turnLeft();
            }
            curDir = targetDir;
        };

        const dfs = (row: number, col: number): void => {
            robot.clean();
            for (let d = 0; d < 4; d++) {
                const newRow = row + directions[d][0];
                const newCol = col + directions[d][1];
                const key = `${newRow},${newCol}`;
                if (visited.has(key)) {
                    continue;
                }
                visited.add(key);
                face(d);
                if (robot.move()) {
                    dfs(newRow, newCol);
                    face((d + 2) % 4);
                    robot.move();
                }
            }
        };

        dfs(0, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(N - M)$
- Space complexity: $O(N - M)$

> Where $N$ is the total number of cells in the room and $M$ is the number of obstacle cells. Each empty cell is visited once, and each neighboring obstacle is probed at most once (at most $4(N - M)$ boundary walls cached alongside the $N - M$ empty cells).

---

## Common Pitfalls

### Mismatching Direction Array Order With Robot Turns

If your `directions` array is not ordered consistently with `turnRight()` (clockwise) or `turnLeft()` (counterclockwise), the coordinates you compute will drift out of sync with the robot's physical orientation. Always verify that `directions[0]` is `(-1, 0)` (up) and advancing the index by `+1` corresponds to a 90-degree clockwise rotation: up -> right -> down -> left.

### Forgetting to Restore Orientation During Spiral Backtracking

In the right-hand rule approach, stepping back into the parent cell leaves the robot facing the opposite direction from how it entered the child. If you omit the second 180-degree turn in `goBack()`, the subsequent `turnRight()` rotates the robot into the wrong direction and causes it to skip unvisited rooms.

### Calling `robot.move()` Before Checking `visited`

In conditional expressions like `if (robot.move() && !visited.contains(...))`, short-circuit evaluation fails to protect the robot: `robot.move()` physically advances the robot into an already-visited cell, and then the false branch does not backtrack, permanently desynchronizing your tracked coordinates from the robot's real location. Always check `visited` before calling `robot.move()`.
