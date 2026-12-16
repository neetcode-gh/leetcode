<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(rows * cols)</code> time and <code>O(cols)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>From which two cells could you enter an open cell?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Keep one row of counts. Before updating a column, its value comes from above. The previous column already holds the new value from the left.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Seed the first column with one path before processing the grid. Reset a blocked cell to zero, including the start. For each open cell, add the count from the left when it exists.</p>
</details>
