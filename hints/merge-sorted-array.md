<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(m + n)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Filling the first array from the front could overwrite an unread value. Where are the unused slots?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Compare the last real value in each array. The larger one belongs in the last free slot.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Write right to left, moving the chosen input pointer each time. Copy any remaining second-array values. Leftover first-array values are already in place.</p>
</details>
