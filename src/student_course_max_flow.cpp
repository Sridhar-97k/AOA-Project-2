#include <algorithm>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <vector>

struct Edge {
    int to;
    int reverseIndex;
    int capacity;
};

class Dinic {
public:
    explicit Dinic(int vertexCount) : graph(vertexCount), level(vertexCount), nextEdge(vertexCount) {}

    int addEdge(int from, int to, int capacity) {
        int forwardIndex = static_cast<int>(graph[from].size());
        Edge forward{to, static_cast<int>(graph[to].size()), capacity};
        Edge reverse{from, static_cast<int>(graph[from].size()), 0};
        graph[from].push_back(forward);
        graph[to].push_back(reverse);
        return forwardIndex;
    }

    int maxFlow(int source, int sink) {
        int flow = 0;
        while (buildLevelGraph(source, sink)) {
            std::fill(nextEdge.begin(), nextEdge.end(), 0);
            while (int pushed = sendFlow(source, sink, std::numeric_limits<int>::max())) {
                flow += pushed;
            }
        }
        return flow;
    }

    const std::vector<std::vector<Edge>>& getGraph() const { return graph; }

private:
    std::vector<std::vector<Edge>> graph;
    std::vector<int> level;
    std::vector<int> nextEdge;

    bool buildLevelGraph(int source, int sink) {
        std::fill(level.begin(), level.end(), -1);
        std::queue<int> pending;
        level[source] = 0;
        pending.push(source);

        while (!pending.empty()) {
            int current = pending.front();
            pending.pop();
            for (const Edge& edge : graph[current]) {
                if (edge.capacity > 0 && level[edge.to] == -1) {
                    level[edge.to] = level[current] + 1;
                    pending.push(edge.to);
                }
            }
        }
        return level[sink] != -1;
    }

    int sendFlow(int current, int sink, int available) {
        if (current == sink) return available;

        for (int& index = nextEdge[current]; index < static_cast<int>(graph[current].size()); ++index) {
            Edge& edge = graph[current][index];
            if (edge.capacity <= 0 || level[edge.to] != level[current] + 1) continue;

            int pushed = sendFlow(edge.to, sink, std::min(available, edge.capacity));
            if (pushed == 0) continue;

            edge.capacity -= pushed;
            graph[edge.to][edge.reverseIndex].capacity += pushed;
            return pushed;
        }
        return 0;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int studentCount, courseCount;
    if (!(std::cin >> studentCount >> courseCount)) return 1;

    std::vector<int> courseCapacity(courseCount);
    for (int& capacity : courseCapacity) std::cin >> capacity;

    std::vector<std::vector<int>> eligible(studentCount);
    for (int student = 0; student < studentCount; ++student) {
        int eligibleCount;
        std::cin >> eligibleCount;
        eligible[student].resize(eligibleCount);
        for (int& course : eligible[student]) {
            std::cin >> course;
            --course; // Input course numbers are 1-based.
        }
    }

    const int source = 0;
    const int firstStudent = 1;
    const int firstCourse = firstStudent + studentCount;
    const int sink = firstCourse + courseCount;
    Dinic network(sink + 1);
    std::vector<std::vector<std::pair<int, int>>> assignmentEdges(studentCount);

    for (int student = 0; student < studentCount; ++student) {
        network.addEdge(source, firstStudent + student, 1);
        for (int course : eligible[student]) {
            if (course >= 0 && course < courseCount) {
                int edgeIndex = network.addEdge(firstStudent + student, firstCourse + course, 1);
                assignmentEdges[student].push_back({course, edgeIndex});
            }
        }
    }
    for (int course = 0; course < courseCount; ++course) {
        network.addEdge(firstCourse + course, sink, courseCapacity[course]);
    }

    int assigned = network.maxFlow(source, sink);
    std::cout << "Maximum assignments: " << assigned << '\n';
    std::cout << "Unassigned students: " << studentCount - assigned << '\n';

    const auto& residualGraph = network.getGraph();
    std::cout << "Assignments:\n";
    for (int student = 0; student < studentCount; ++student) {
        bool hasAssignment = false;
        for (const auto& assignmentEdge : assignmentEdges[student]) {
            int course = assignmentEdge.first;
            int edgeIndex = assignmentEdge.second;
            // An original capacity-one edge has zero residual capacity when used.
            if (residualGraph[firstStudent + student][edgeIndex].capacity == 0) {
                std::cout << "Student " << student + 1 << " -> Course " << course + 1 << '\n';
                hasAssignment = true;
                break;
            }
        }
        if (!hasAssignment) {
            std::cout << "Student " << student + 1 << " -> Unassigned\n";
        }
    }
}
