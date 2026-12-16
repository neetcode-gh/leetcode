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
    <p>Add all tasks that have arrived by the current time. If the heap is empty and tasks remain, jump to the next arrival and add every task arriving then. Run the minimum task. Advance time by its full duration using a wide integer.</p>
</details>
