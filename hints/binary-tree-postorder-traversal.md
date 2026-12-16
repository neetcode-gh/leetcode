<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(h)</code> stack space for tree height h, excluding output.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Where must the root appear if every descendant comes before its parent?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Complete the left subtree before the right subtree. Apply this rule recursively.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Return immediately for an empty node. For each real node, append its value only after both child calls have returned.</p>
</details>
