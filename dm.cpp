#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <queue>
#include <climits>

using namespace std;

struct Task {
    int id;
    int duration;
    vector<int> deps;
};

// ---------- Utility Functions ----------

int countConflicts(const vector<int>& order, const vector<Task>& tasks) {
    vector<int> pos(tasks.size());
    for (int i = 0; i < (int)order.size(); ++i)
        pos[order[i]] = i;

    int conflicts = 0;
    for (const auto& t : tasks) {
        for (int d : t.deps)
            if (pos[d] > pos[t.id])
                conflicts++;
    }
    return conflicts;
}

void printOrder(const vector<int>& order, const vector<Task>& tasks) {
    int time = 0;
    for (int id : order) {
        cout << "Task " << id
             << " | Start: " << time
             << " | End: " << time + tasks[id].duration << endl;
        time += tasks[id].duration;
    }
}

// ---------- 1) Brute Force ----------

vector<int> bruteForceResolver(const vector<Task>& tasks) {
    int n = tasks.size();
    vector<int> perm(n);
    for (int i = 0; i < n; ++i) perm[i] = i;

    vector<int> best = perm;
    int bestConf = INT_MAX;

    do {
        int c = countConflicts(perm, tasks);
        if (c < bestConf) {
            bestConf = c;
            best = perm;
            if (bestConf == 0) break;
        }
    } while (next_permutation(perm.begin(), perm.end()));

    return best;
}

// ---------- 2) Greedy ----------

vector<int> greedyResolver(const vector<Task>& tasks) {
    int n = tasks.size();
    vector<int> indeg(n, 0);
    vector<vector<int>> adj(n);

    for (const auto& t : tasks) {
        for (int d : t.deps) {
            adj[d].push_back(t.id);
            indeg[t.id]++;
        }
    }

    queue<int> q;
    for (int i = 0; i < n; ++i)
        if (indeg[i] == 0) q.push(i);

    vector<int> order;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u])
            if (--indeg[v] == 0)
                q.push(v);
    }

    // Cycle fallback
    if ((int)order.size() < n) {
        for (int i = 0; i < n; ++i)
            if (find(order.begin(), order.end(), i) == order.end())
                order.push_back(i);
    }

    return order;
}

// ---------- 3) Divide & Conquer ----------

void dfs(int u, vector<bool>& vis, vector<int>& comp, const vector<vector<int>>& g) {
    vis[u] = true;
    comp.push_back(u);
    for (int v : g[u])
        if (!vis[v]) dfs(v, vis, comp, g);
}

vector<int> divideAndConquerResolver(const vector<Task>& tasks) {
    int n = tasks.size();
    vector<vector<int>> g(n);

    for (auto& t : tasks) {
        for (int d : t.deps) {
            g[t.id].push_back(d);
            g[d].push_back(t.id);
        }
    }

    vector<bool> vis(n, false);
    vector<int> finalOrder;

    for (int i = 0; i < n; ++i) {
        if (!vis[i]) {
            vector<int> comp;
            dfs(i, vis, comp, g);

            vector<Task> sub;
            vector<int> mapOld(n, -1);
            for (int j = 0; j < (int)comp.size(); ++j)
                mapOld[comp[j]] = j;

            for (int id : comp) {
                Task t;
                t.id = mapOld[id];
                t.duration = tasks[id].duration;
                for (int d : tasks[id].deps)
                    if (mapOld[d] != -1)
                        t.deps.push_back(mapOld[d]);
                sub.push_back(t);
            }

            auto subOrder = greedyResolver(sub);
            for (int x : subOrder)
                finalOrder.push_back(comp[x]);
        }
    }
    return finalOrder;
}

// ---------- Input ----------

vector<Task> inputTasks() {
    int n;
    cout << "Enter number of tasks: ";
    cin >> n;

    vector<Task> tasks(n);
    for (int i = 0; i < n; ++i) {
        tasks[i].id = i;
        cout << "\nTask " << i << " duration: ";
        cin >> tasks[i].duration;

        int d;
        cout << "How many dependencies? ";
        cin >> d;
        tasks[i].deps.clear();

        if (d > 0) {
            cout << "Enter dependencies (task numbers): ";
            for (int j = 0; j < d; ++j) {
                int x;
                cin >> x;
                tasks[i].deps.push_back(x);
            }
        }
    }
    return tasks;
}

// ---------- Main ----------

int main() {
    vector<Task> tasks;

    cout << "1. Use sample test case\n";
    cout << "2. Enter custom task set\n";
    cout << "Choose option: ";

    int choice;
    cin >> choice;

    if (choice == 1) {
        tasks = {
            {0, 3, {}},
            {1, 2, {0}},
            {2, 4, {0}},
            {3, 1, {1,2}},
            {4, 2, {2}}
        };
    } else {
        tasks = inputTasks();
    }

    cout << "\nNumber of Tasks: " << tasks.size() << endl;

    // Brute Force
    auto start = chrono::high_resolution_clock::now();
    auto bf = bruteForceResolver(tasks);
    auto end = chrono::high_resolution_clock::now();

    cout << "\nBrute Force Result:\n";
    printOrder(bf, tasks);
    cout << "Conflicts: " << countConflicts(bf, tasks) << endl;
    cout << "Time (microseconds): "
         << chrono::duration_cast<chrono::microseconds>(end - start).count() << endl;

    // Greedy
    start = chrono::high_resolution_clock::now();
    auto gr = greedyResolver(tasks);
    end = chrono::high_resolution_clock::now();

    cout << "\nGreedy Result:\n";
    printOrder(gr, tasks);
    cout << "Conflicts: " << countConflicts(gr, tasks) << endl;
    cout << "Time (microseconds): "
         << chrono::duration_cast<chrono::microseconds>(end - start).count() << endl;

    // Divide & Conquer
    start = chrono::high_resolution_clock::now();
    auto dc = divideAndConquerResolver(tasks);
    end = chrono::high_resolution_clock::now();

    cout << "\nDivide & Conquer Result:\n";
    printOrder(dc, tasks);
    cout << "Conflicts: " << countConflicts(dc, tasks) << endl;
    cout << "Time (microseconds): "
         << chrono::duration_cast<chrono::microseconds>(end - start).count() << endl;

    cout << "\nProgram Finished Successfully.\n";
    return 0;
}
