<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(n)</code> space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Which vertices are farthest from the middle of a long path? What happens to the middle if you trim both ends?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>In a tree, remove all current leaves together. New leaves belong to the next round.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Track degrees and process one queue layer at a time until at most two vertices remain. Return those centers. Handle the one-vertex tree before collecting degree-one leaves.</p>
</details>
