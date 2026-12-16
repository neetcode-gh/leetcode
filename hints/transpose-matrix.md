<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(rows * cols)</code> time and <code>O(1)</code> extra space beyond the result.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>What shape should a two-row, three-column matrix have after transposition?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>The first row becomes the first column. How does that change a cell's two indices?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Allocate one result row per original column and write each <code>matrix[r][c]</code> to <code>result[c][r]</code>. A rectangular input needs the dimensions reversed.</p>
</details>
