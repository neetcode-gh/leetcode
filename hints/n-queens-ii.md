<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n * n!)</code> worst-case time when scanning all columns per state and <code>O(n)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Every row needs exactly one queen. Can you count solutions without storing an entire board?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Two squares share a diagonal if their row minus column or their row plus column agrees.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Track occupied columns and both diagonal families. Place a queen in a safe position, recurse to the next row, then undo all three marks. A completed placement contributes one.</p>
</details>
