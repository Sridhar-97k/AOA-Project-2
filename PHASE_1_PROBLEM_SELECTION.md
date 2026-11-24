# Phase 1: Problem Selection

## Selected Problem 1: Student-to-Course Assignment

### Real-world problem

A department needs to assign students to course sections. Each student has a set of eligible courses, each course section has a limited capacity, and each student should receive at most one assignment.

### Why Network Flow applies

This is naturally modeled as a bipartite matching problem:

- The source connects to each student.
- Each student connects to the course sections they are eligible to take.
- Each course section connects to the sink.
- Capacities enforce one assignment per student and limited enrollment per course.

The maximum flow gives the largest possible number of valid student-course assignments.

### Project scope

The report will explain the construction of the flow network, prove that feasible assignments correspond to integral flows, provide a complete max-flow algorithm, and analyze its running time.

## Selected Problem 2: Emergency Facility Placement

### Real-world problem

A public-health organization wants to open a limited number of emergency clinics or supply stations so that every neighborhood is within service range of at least one selected facility. Each possible facility covers a known subset of neighborhoods.

### Why the problem is NP-Hard

The optimization problem is a form of **Set Cover**: select as few facility locations as possible while covering every neighborhood. The corresponding decision problem—whether all neighborhoods can be covered using at most (k) facilities—is NP-Complete.

### Greedy solution

Repeatedly select the facility that covers the largest number of currently uncovered neighborhoods. Stop when all neighborhoods are covered or when the facility budget is exhausted.

This greedy strategy is efficient and provides a reasonable solution, although it is not guaranteed to find the optimal placement.

### Project scope

The report will define the set-cover abstraction, explain the reduction to Set Cover, provide the greedy algorithm, discuss its limitations, and analyze its running time.

## Selection Rationale

This pair is suitable because:

1. Both problems come from real-world settings outside of algorithms.
2. The Network Flow problem has a clear bipartite-flow construction.
3. The facility-placement problem has a standard NP-Complete formulation and a well-known greedy heuristic.
4. Both problems can be implemented with generated test cases for the bonus experiments.
5. The two problems are distinct enough to demonstrate both required techniques clearly.

## Phase 1 Deliverable

The initial problem choices are:

1. **Network Flow:** Maximum student-to-course assignment with course capacities.
2. **NP-Hard:** Minimum emergency facility placement using a greedy Set Cover heuristic.

These choices should be confirmed by the project group before beginning the formal abstractions and reductions.
