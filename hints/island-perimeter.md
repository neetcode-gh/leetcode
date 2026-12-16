<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(rows * cols)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>How many exposed edges would one isolated land cell have?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Placing a second cell against it hides one edge of each cell. How can you count the shared boundary only once?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Add four for each land cell. Subtract two for a land neighbor directly above and two for one directly to the left.</p>
</details>
