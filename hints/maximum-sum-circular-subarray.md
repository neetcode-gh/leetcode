<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>A subarray that wraps around leaves one contiguous interval out of the middle. What should the sum of that omitted interval be?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Track the best ordinary subarray, the minimum subarray and the total in one pass.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Compare the ordinary maximum with the total minus the minimum. If all values are negative, taking the complement of the entire array would leave an illegal empty answer. Return the ordinary maximum then.</p>
</details>
