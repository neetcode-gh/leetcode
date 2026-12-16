<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n log n)</code> time and <code>O(n)</code> space for n tasks.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Which tasks are available when the CPU finishes its current job? Keep the original index of every task.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Sort arrivals by enqueue time. Among available tasks, use a min-heap ordered by processing time and then by original index.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>If the heap is empty, jump ahead to the next arrival. Add every task that has arrived by the current time before choosing one. Advance time by its full duration using a wide integer.</p>
</details>
