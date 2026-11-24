# Phase 3: Polynomial Reductions and Correctness Proofs

## Problem 1: Student-to-Course Assignment Reduces to Maximum Flow

### Source problem

The input consists of:

- Students (S = \{s_1, \ldots, s_n\})
- Course sections (C = \{c_1, \ldots, c_m\})
- Eligibility relation (E \subseteq S \times C)
- Capacity (capacity(c_j)) for every course section

The goal is to assign as many students as possible, with each student assigned to at most one course and each course receiving no more than its capacity.

### Target problem

The target is the maximum (s)-(t) flow problem: find the greatest flow from a source (s) to a sink (t), subject to edge capacities and flow conservation.

### Construction

Construct a directed network (G=(V,A)) as follows:

1. Add a source vertex (s) and sink vertex (t).
2. Add one vertex for every student (s_i).
3. Add one vertex for every course section (c_j).
4. Add edge (s \rightarrow s_i) with capacity 1 for every student.
5. Add edge (s_i \rightarrow c_j) with capacity 1 whenever student (s_i) is eligible for course (c_j).
6. Add edge (c_j \rightarrow t) with capacity (capacity(c_j)) for every course section.

Run any correct maximum-flow algorithm on this network.

### Recovering an assignment

For each student-course edge (s_i \rightarrow c_j) carrying one unit of flow, assign student (s_i) to course section (c_j). Edges carrying zero flow do not represent assignments.

### Correctness theorem

Let (OPT_A) be the maximum number of valid student-course assignments and (OPT_F) be the value of a maximum flow in the constructed network. Then:



\[
OPT_A = OPT_F.
\]

### Lemma 1: Every valid assignment creates a flow of the same value

Take any valid assignment (A). For every assigned pair ((s_i,c_j)):

1. Send one unit along (s \rightarrow s_i).
2. Send one unit along (s_i \rightarrow c_j).
3. Send one unit along (c_j \rightarrow t).

Because each student is assigned at most once, no edge (s \rightarrow s_i) carries more than its capacity of 1. Because assignments only use eligible pairs, every middle edge exists. Because each course receives at most its capacity, no edge (c_j \rightarrow t) exceeds its capacity. Flow is conserved at each student and course vertex.

Therefore, a valid assignment of size (q) creates a feasible flow of value (q). Hence:

\[
OPT_F \geq OPT_A.
\]

### Lemma 2: Every integral flow creates a valid assignment of the same value

All network capacities are integers, so a maximum-flow algorithm can return an integral maximum flow. Consider every student-course edge carrying one unit of flow and assign that student to that course.

The source-to-student capacity of 1 ensures that no student is assigned more than once. A student-course edge exists only when the assignment is eligible. The course-to-sink capacity ensures that no course receives more students than its capacity. Flow conservation ensures that every selected student-course edge corresponds to one unit entering and leaving the relevant vertices.

Thus, a flow of value (q) creates a valid assignment of size (q). Therefore:

\[
OPT_A \geq OPT_F.
\]

Combining both inequalities gives (OPT_A = OPT_F). The construction is correct.

### Polynomial construction time

The network contains:

\[
|V| = n + m + 2
\]

vertices and at most:

\[
|A| = n + |E| + m
\]

edges. Constructing the network takes (O(n+m+|E|)) time and space, which is polynomial in the input size.

## Problem 2: Emergency Facility Placement and Set Cover

### Source problem

The abstract facility-placement problem has:

- A universe (U) of neighborhoods
- A collection (F) of possible facilities, where each facility covers a subset of (U)
- A limit (k) on the number of facilities

The decision question is whether at most (k) facilities cover every neighborhood.

### Target problem

The target problem is the decision version of **Set Cover**:

> Given a universe (U), a collection of subsets (F), and an integer (k), does there exist a subcollection of at most (k) sets whose union is (U)?

### Reduction construction

Given a facility-placement instance ((U,F,k)), construct a Set Cover instance as follows:

1. Use the same universe (U) as the Set Cover universe.
2. For every possible facility (F_i), create one Set Cover subset containing exactly the neighborhoods covered by facility (F_i).
3. Use the same facility limit (k) as the Set Cover limit.

This is an identity transformation: only the interpretation changes from facilities and neighborhoods to subsets and elements.

### Correctness theorem

The facility-placement instance has a solution using at most (k) facilities if and only if the constructed Set Cover instance has a cover using at most (k) subsets.

### Forward direction

Assume there is a valid facility placement using at most (k) facilities. Select the corresponding subsets in the Set Cover instance. Since every neighborhood is covered by a selected facility, every element of (U) belongs to at least one selected subset. The selected subsets therefore form a Set Cover of size at most (k).

### Reverse direction

Assume the Set Cover instance has a cover of at most (k) subsets. Select the facilities corresponding to those subsets. Since every element of (U) belongs to at least one selected subset, every neighborhood is covered by at least one selected facility. Therefore, the facility placement is feasible and uses at most (k) facilities.

Thus, the two instances have the same yes/no answer.

### Polynomial construction time

The reduction copies the universe, subsets, and integer (k). Its running time is (O(|U|+|F|+	ext{input representation size})), which is polynomial.

### NP-Hardness conclusion

Emergency facility placement is exactly Set Cover under a change of interpretation. Equivalently, every Set Cover instance can be transformed into a facility-placement instance by treating each universe element as a neighborhood and each set as a possible facility. Since Set Cover is NP-Complete, the facility-placement decision problem is NP-Hard.

The optimization version is therefore also NP-Hard. The project will use the greedy algorithm from Phase 2 as a practical approximation rather than attempting to solve the optimization problem exactly.

## Phase 3 Deliverable

The reductions, correctness arguments, and polynomial construction analyses are now specified. Phase 4 will turn these constructions into complete C++17 algorithms and detailed running-time analyses.
