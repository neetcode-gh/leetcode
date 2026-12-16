<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n log n)</code> time and <code>O(n)</code> space for n projects.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Among projects you can already start, which choice gives the most options for the next round?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Sort projects by required capital. As your capital grows, push every newly affordable profit into a max-heap.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>For up to <code>k</code> rounds, take the largest available profit and add it to capital. The capital requirement only determines eligibility. Stop early if the heap is empty.</p>
</details>
