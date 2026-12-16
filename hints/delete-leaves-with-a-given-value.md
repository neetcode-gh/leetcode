<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(h)</code> stack space for tree height h.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Removing a leaf may turn its parent into a leaf. When should you decide whether to keep the parent?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Visit both children first and assign their updated roots back to the parent.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>After both updates, return an empty subtree if the node now has no children and matches the target. Otherwise return the node. This handles a chain of deletions in one traversal.</p>
</details>
