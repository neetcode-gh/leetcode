<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n log(S + 2))</code> time and <code>O(1)</code> extra space for total sum S.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Pretend someone gave you a limit for each subarray sum. How few groups would you need?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>With nonnegative numbers, fill each group until the next number would exceed the limit. If you use fewer than <code>k</code> groups, you can split some without increasing the largest sum.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Binary search from the largest element to the total. A limit works if the greedy scan needs at most <code>k</code> groups. Find the smallest working limit.</p>
</details>
