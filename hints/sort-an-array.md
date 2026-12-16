<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n log n)</code> worst-case time and <code>O(1)</code> extra space with iterative heap sort.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>If you could find the largest remaining element cheaply, where would you place it?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>A max-heap keeps that element at the root. Can the input array itself hold the heap?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Build the heap from the last parent upward. Swap the root with the last active slot, shrink the heap, and sift the new root down iteratively. Leave the sorted suffix alone.</p>
</details>
