# Phase 2: Formal Problem Abstractions

## Implementation Standard

- Preferred language: **C++17**
- Build target: standard C++ compiler with no non-standard dependencies
- Experimental code should record input size and execution time

## Problem 1: Student-to-Course Assignment

### Abstract problem

Given a set of students and a set of course sections, assign students to eligible sections while respecting section capacities. The objective is to maximize the number of assigned students.

### Mathematical definition

Let:

- (S = \{s_1, s_2, \ldots, s_n\}) be the set of students.
- (C = \{c_1, c_2, \ldots, c_m\}) be the set of course sections.
- (E \subseteq S \times C) be the eligibility relation. An edge ((s_i,c_j)) means student (s_i) may be assigned to course section (c_j).
- (capacity(c_j)) be the maximum number of students that section (c_j) can accept.

Find an assignment (A \subseteq E) that maximizes (|A|), subject to:

1. Every student appears in at most one pair in (A).
2. For every course section (c_j), at most (capacity(c_j)) pairs in (A) use (c_j).

### Input representation in C++

```text
n m
capacity[1] capacity[2] ... capacity[m]
k_1 course_1 course_2 ... course_k1
k_2 course_1 course_2 ... course_k2
...
k_n course_1 course_2 ... course_kn
```

Each student line lists the course sections for which that student is eligible.

Suggested data structures:

```cpp
struct Course {
    int capacity;
};

std::vector<std::vector<int>> eligibleCourses;
```

### Output

- Maximum number of assigned students
- One valid assignment for each assigned student
- Optionally, the number of unassigned students and unused course capacity

### Flow-network interpretation

The later reduction will construct a directed network with:

- Source (r)
- One vertex for each student
- One vertex for each course section
- Sink (t)
- Edge (r \rightarrow s_i) with capacity 1
- Edge (s_i \rightarrow c_j) with capacity 1 whenever ((s_i,c_j) \in E)
- Edge (c_j \rightarrow t) with capacity (capacity(c_j))

## Problem 2: Emergency Facility Placement

### Abstract problem

Given a collection of neighborhoods and possible facility locations, select at most (k) facilities so that every neighborhood is covered by at least one selected facility.

The optimization version minimizes the number of selected facilities. The decision version asks whether all neighborhoods can be covered using at most (k) facilities.

### Mathematical definition

Let:

- (U = \{u_1, u_2, \ldots, u_n\}) be the set of neighborhoods that need service.
- (F = \{F_1, F_2, \ldots, F_m\}) be the collection of possible facility locations.
- Each (F_i \subseteq U) is the set of neighborhoods covered by facility (i).
- (k) be the maximum number of facilities available.

Find a subcollection (F' \subseteq F) such that:

1. (|F'| \leq k), if solving the budgeted decision version.
2. Every neighborhood is covered: (igcup_{F_i \in F'} F_i = U).

For the optimization version, minimize (|F'|).

### Input representation in C++

```text
n m k
count_1 neighborhood_1 neighborhood_2 ... neighborhood_count1
count_2 neighborhood_1 neighborhood_2 ... neighborhood_count2
...
count_m neighborhood_1 neighborhood_2 ... neighborhood_countm
```

Suggested data structures:

```cpp
std::vector<std::vector<int>> facilityCoverage;
std::vector<bool> covered;
std::vector<int> selectedFacilities;
```

### Greedy algorithm interpretation

While uncovered neighborhoods remain and fewer than (k) facilities have been selected:

1. For each unselected facility, count how many currently uncovered neighborhoods it covers.
2. Select the facility with the largest count.
3. Mark its covered neighborhoods as covered.

If no remaining facility covers an uncovered neighborhood, the instance is infeasible.

### Output

- Selected facility indices
- Number of selected facilities
- Number of covered neighborhoods
- Whether all neighborhoods were covered
- Coverage percentage for budget-limited instances

## Phase 2 Deliverable

Both project problems now have formal set-based abstractions and C++-compatible input/output definitions. Phase 3 will specify the polynomial reductions and correctness proofs.
