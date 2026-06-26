# CS 300 Project One Runtime and Memory Analysis

ABCU needed advising software that could load course data, print all Computer Science courses in alphanumeric order, and print information for a selected course, including prerequisites. I evaluated vector, hash table, and binary search tree structures for those requirements.

## Runtime and Memory Table

Worst-case loading includes reading, object creation, insertion, and prerequisite validation for `n` courses. Expected values assume distributed hashes and a reasonably balanced tree.

| Structure | Read/Create Cost x Times | Insert Cost x Times | Validate Cost x Times | Worst Load | Expected Load | Memory |
| --- | --- | --- | --- | --- | --- | --- |
| Vector | `1 x n = n` | `1 x n = n` | `n x n = n^2` | `O(n^2)` | `O(n^2)` | `O(n)` |
| Hash table | `1 x n = n` | `n x n = n^2` worst | `n x n = n^2` worst | `O(n^2)` | `O(n)` | `O(n + b)` |
| Binary search tree | `1 x n = n` | `n x n = n^2` worst | `n x n = n^2` worst | `O(n^2)` | `O(n log n)` | `O(n)` |

Each read/create line has a basic cost of 1 and executes once for each course, so that portion is `O(n)`. Prerequisite validation can require checking each prerequisite against the stored course list. In the worst case, that can create nested behavior and lead to `O(n^2)`. Hash tables perform better in the expected case when keys are distributed well, while binary search trees perform better when the tree remains reasonably balanced.

## Advantages and Disadvantages

| Structure | Advantages | Disadvantages |
| --- | --- | --- |
| Vector | Simple, compact, fast to traverse, and easy to sort. | Exact course search is `O(n)`, and sorted output requires an additional sorting step. |
| Hash table | Expected `O(1)` insert and search by course number. | Does not naturally preserve sorted order; collisions can degrade performance. |
| Binary search tree | Supports expected `O(log n)` search and prints sorted output naturally through in-order traversal. | If inserted in a poor order and left unbalanced, the tree can degrade to linked-list-like performance. |

## Recommendation

I recommended the binary search tree because ABCU needed both course lookup and an ordered course list. A reasonably balanced tree supports efficient search while also producing an alphanumeric list directly through in-order traversal. A vector is simple but less efficient for repeated lookups, and a hash table is strong for lookup but requires extra work to print courses in sorted order. For a larger production system, a self-balancing tree would be a stronger version of this recommendation because it would avoid the skewed-tree worst case.
