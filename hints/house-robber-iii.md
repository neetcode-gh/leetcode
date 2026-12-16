<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(h)</code> stack space for tree height h.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>If you rob a house, which choices become unavailable to its children?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>For every subtree, return two totals. One requires robbing its root and the other requires skipping it.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Robbing adds the node's value to both children's skip totals. Skipping lets each child independently choose its better total. At the root take the larger result.</p>
</details>
