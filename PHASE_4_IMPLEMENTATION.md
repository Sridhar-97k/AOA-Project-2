# Phase 4: C++17 Algorithms and Complexity

## Implementations

- `src/student_course_max_flow.cpp` implements the assignment reduction and Dinic's maximum-flow algorithm.
- `src/emergency_facility_greedy.cpp` implements the greedy Set Cover heuristic.
- Example inputs are in `examples/`.

## Compile and Run

From the project directory:

```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/student_course_max_flow.cpp -o student_course_max_flow
student_course_max_flow < examples/student_course_input.txt

g++ -std=c++17 -O2 -Wall -Wextra -pedantic src/emergency_facility_greedy.cpp -o emergency_facility_greedy
emergency_facility_greedy < examples/facility_input.txt
```

The input uses 1-based student, course, facility, and neighborhood identifiers.

## Complexity Analysis

### Maximum Flow

Let (V) be the number of vertices and (E) the number of directed edges in the constructed flow network. The construction takes (O(n+m+|E_{eligibility}|)) time and space.

The implementation uses Dinic's algorithm. A general safe bound for the implementation is (O(V^2E)). For this unit-capacity bipartite assignment network, stronger bounds are available, but the report will use the general bound unless the experimental analysis specifically evaluates a tighter bound.

### Greedy Set Cover

Let (n) be the number of neighborhoods, (m) the number of facilities, and (L) the total number of facility-neighborhood incidences. Each greedy iteration scans all unselected facilities and their coverage lists. With at most (min(k,m)) iterations, the running time is:

\[
O\left(\min(k,m) \cdot L\right)
\]

in the usual sparse-input accounting, or (O(kmn)) under a dense representation.

The space complexity is (O(n+m+L)).

## Phase 4 Deliverable

Both required algorithms are implemented in C++17 with sample inputs and documented complexity analyses. Phase 5 will compile, test, and benchmark the implementations.
