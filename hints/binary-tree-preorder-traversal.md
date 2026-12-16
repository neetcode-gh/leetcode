<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(h)</code> stack space for tree height h, excluding output.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Preorder visits a parent before its descendants. Which node should appear first?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>After recording a node, finish its entire left subtree before visiting the right one.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>With an explicit stack, push the right child first and the left child second. Skip missing children. This way the next pop visits the left child whenever it exists.</p>
</details>
