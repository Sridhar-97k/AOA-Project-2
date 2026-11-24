#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <numeric>
#include <queue>
#include <random>
#include <string>
#include <vector>

struct Edge {
    int to;
    int reverseIndex;
    int capacity;
};

class Dinic {
public:
    explicit Dinic(int n) : graph(n), level(n), nextEdge(n) {}

    void addEdge(int from, int to, int capacity) {
        graph[from].push_back({to, static_cast<int>(graph[to].size()), capacity});
        graph[to].push_back({from, static_cast<int>(graph[from].size()) - 1, 0});
    }

    int maxFlow(int source, int sink) {
        int flow = 0;
        while (makeLevels(source, sink)) {
            std::fill(nextEdge.begin(), nextEdge.end(), 0);
            int pushed;
            while ((pushed = send(source, sink, 1000000000)) > 0) flow += pushed;
        }
        return flow;
    }

private:
    std::vector<std::vector<Edge>> graph;
    std::vector<int> level;
    std::vector<int> nextEdge;

    bool makeLevels(int source, int sink) {
        std::fill(level.begin(), level.end(), -1);
        std::queue<int> q;
        q.push(source);
        level[source] = 0;
        while (!q.empty()) {
            int current = q.front();
            q.pop();
            for (const Edge& edge : graph[current]) {
                if (edge.capacity > 0 && level[edge.to] == -1) {
                    level[edge.to] = level[current] + 1;
                    q.push(edge.to);
                }
            }
        }
        return level[sink] != -1;
    }

    int send(int current, int sink, int available) {
        if (current == sink) return available;
        for (int& i = nextEdge[current]; i < static_cast<int>(graph[current].size()); ++i) {
            Edge& edge = graph[current][i];
            if (edge.capacity <= 0 || level[edge.to] != level[current] + 1) continue;
            int pushed = send(edge.to, sink, std::min(available, edge.capacity));
            if (pushed == 0) continue;
            edge.capacity -= pushed;
            graph[edge.to][edge.reverseIndex].capacity += pushed;
            return pushed;
        }
        return 0;
    }
};

struct FlowInstance {
    int students;
    int courses;
    std::vector<int> capacity;
    std::vector<std::vector<int>> eligible;
};

FlowInstance makeFlowInstance(int size, std::mt19937& rng) {
    std::bernoulli_distribution eligible(0.12);
    FlowInstance instance{size, size, std::vector<int>(size, 8), {}};
    instance.eligible.resize(size);
    for (int student = 0; student < size; ++student) {
        for (int course = 0; course < size; ++course) {
            if (eligible(rng)) instance.eligible[student].push_back(course);
        }
        if (instance.eligible[student].empty()) {
            instance.eligible[student].push_back(student % size);
        }
    }
    return instance;
}

int solveFlow(const FlowInstance& instance) {
    int source = 0;
    int firstStudent = 1;
    int firstCourse = firstStudent + instance.students;
    int sink = firstCourse + instance.courses;
    Dinic network(sink + 1);

    for (int student = 0; student < instance.students; ++student) {
        network.addEdge(source, firstStudent + student, 1);
        for (int course : instance.eligible[student]) {
            network.addEdge(firstStudent + student, firstCourse + course, 1);
        }
    }
    for (int course = 0; course < instance.courses; ++course) {
        network.addEdge(firstCourse + course, sink, instance.capacity[course]);
    }
    return network.maxFlow(source, sink);
}

struct FacilityInstance {
    int neighborhoods;
    int facilities;
    int budget;
    std::vector<std::vector<int>> coverage;
};

FacilityInstance makeFacilityInstance(int size, std::mt19937& rng) {
    std::bernoulli_distribution covers(0.18);
    FacilityInstance instance{size, size, std::max(1, size / 4), {}};
    instance.coverage.resize(size);
    for (int facility = 0; facility < size; ++facility) {
        for (int neighborhood = 0; neighborhood < size; ++neighborhood) {
            if (covers(rng)) instance.coverage[facility].push_back(neighborhood);
        }
        if (instance.coverage[facility].empty()) {
            instance.coverage[facility].push_back(facility % size);
        }
    }
    return instance;
}

int solveGreedy(const FacilityInstance& instance) {
    std::vector<bool> covered(instance.neighborhoods, false);
    std::vector<bool> selected(instance.facilities, false);
    int coveredCount = 0;

    for (int iteration = 0; iteration < instance.budget; ++iteration) {
        int bestFacility = -1;
        int bestGain = 0;
        for (int facility = 0; facility < instance.facilities; ++facility) {
            if (selected[facility]) continue;
            int gain = 0;
            for (int neighborhood : instance.coverage[facility]) {
                if (!covered[neighborhood]) ++gain;
            }
            if (gain > bestGain) {
                bestGain = gain;
                bestFacility = facility;
            }
        }
        if (bestFacility == -1) break;
        selected[bestFacility] = true;
        for (int neighborhood : instance.coverage[bestFacility]) {
            if (!covered[neighborhood]) {
                covered[neighborhood] = true;
                ++coveredCount;
            }
        }
    }
    return coveredCount;
}

template <typename Function>
double averageMilliseconds(Function solve, int repetitions) {
    double total = 0.0;
    volatile int result = 0;
    for (int i = 0; i < repetitions; ++i) {
        auto start = std::chrono::steady_clock::now();
        result = solve();
        auto end = std::chrono::steady_clock::now();
        total += std::chrono::duration<double, std::milli>(end - start).count();
    }
    (void)result;
    return total / repetitions;
}

int main() {
    std::mt19937 rng(20261124);
    const std::vector<int> sizes{100, 200, 400, 800, 1200};
    const int repetitions = 5;

    std::ofstream output("benchmark_results.csv");
    if (!output) {
        std::cerr << "Could not open benchmark_results.csv for writing.\n";
        return 1;
    }
    output << "algorithm,size,average_ms,result\n";

    for (int size : sizes) {
        FlowInstance flow = makeFlowInstance(size, rng);
        int flowResult = 0;
        double flowTime = averageMilliseconds([&] { return flowResult = solveFlow(flow); }, repetitions);
        output << "dinic_max_flow," << size << ',' << flowTime << ',' << flowResult << '\n';

        FacilityInstance facilities = makeFacilityInstance(size, rng);
        int greedyResult = 0;
        double greedyTime = averageMilliseconds([&] { return greedyResult = solveGreedy(facilities); }, repetitions);
        output << "greedy_set_cover," << size << ',' << greedyTime << ',' << greedyResult << '\n';
    }

    std::cout << "Wrote benchmark_results.csv using seed 20261124 and "
              << repetitions << " repetitions per size.\n";
}
