<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(h)</code> time and <code>O(h)</code> recursive stack space for tree height h.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>What root should replace a deleted node with no children? What if it has only one child?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>With two children, look for the smallest value in the right subtree. It can replace the deleted key without breaking the ordering.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Let each call return its updated subtree root. After copying the successor's value, delete the successor from the right subtree and reconnect the result. Reassign the root even at the top level.</p>
</details>
