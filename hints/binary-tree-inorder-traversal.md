<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(h)</code> stack space for tree height h, excluding output.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>For a root with two children, when should the root appear relative to its children?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Apply the same left, node, right ordering within each subtree.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Stop at an empty node. Traverse the left subtree, append the current value, then traverse the right subtree. Share one output list across calls.</p>
</details>
