<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(log(n - k + 1) + k)</code> time and <code>O(1)</code> extra space beyond the result.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>In a sorted array, would the closest group ever need to skip a value between two selected values?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Compare adjacent windows of length <code>k</code>. Only the outgoing left value and incoming right value differ.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Binary search the starting index from 0 to <code>n - k</code>. Move right when <code>x - arr[mid] &gt; arr[mid + k] - x</code>. Otherwise keep the earlier window, including on ties.</p>
</details>
