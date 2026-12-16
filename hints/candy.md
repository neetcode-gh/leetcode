<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(n)</code> space using two passes.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Start every child with one candy. What do you learn by comparing each rating only with its left neighbor?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>A left-to-right pass handles increasing runs. A decreasing run creates a requirement from the other direction.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Scan back from the right. When a child outranks the one to the right, keep the larger of its current allocation and one more than that neighbor's. Equal ratings impose no constraint.</p>
</details>
