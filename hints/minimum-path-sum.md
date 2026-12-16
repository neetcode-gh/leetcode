<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(rows * cols)</code> time and <code>O(cols)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Every path to a cell must pay that cell's cost. Which part of the cost depends on the path?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>The cheaper of the paths from above and from the left determines the best way in.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Initialize the first row with running sums. For each later row, add the first cell to the first column, then add each cell to the smaller of the previous row's cost and the updated left cost.</p>
</details>
