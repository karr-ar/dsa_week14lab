#include <iostream>
#include <vector>
#include <stack>
using namespace std;

struct Edge { int to, id; };

class Network {
    vector<vector<Edge>> links;
public:
    explicit Network(int n) : links(n) {}

    void connect(int a, int b, int id) {
        links[a].push_back({b, id});
        links[b].push_back({a, id});
    }

    void show() const {
        cout << "Neighbours by vertex\n";
        int label = 0;
        for (const auto& row : links) {
            cout << label++ << " ->";
            for (Edge edge : row) cout << ' ' << edge.to;
            cout << '\n';
        }
    }

    void breadthFirst(int root) const {
        vector<int> level{root};
        vector<bool> found(links.size());
        found[root] = true;
        while (!level.empty()) {
            vector<int> next;
            for (int u : level) {
                cout << ' ' << u;
                for (Edge e : links[u]) {
                    if (found[e.to]) continue;
                    found[e.to] = true;
                    next.push_back(e.to);
                }
            }
            level.swap(next);
        }
    }

    bool depthFirst(int root) const {
        // Each frame remembers the next edge to explore.
        struct Frame { int node, incoming; size_t next; };
        vector<bool> visited(links.size());
        stack<Frame> path;
        bool cyclic = false;
        int n = static_cast<int>(links.size());
        for (int i = 0; i < n; ++i) {
            int start = (root + i) % n;
            if (visited[start]) continue;
            visited[start] = true;
            path.push({start, -1, 0});
            if (i == 0) cout << ' ' << start;
            while (!path.empty()) {
                Frame& f = path.top();
                const auto& row = links[f.node];
                if (f.next == row.size()) {
                    path.pop();
                    continue;
                }
                Edge e = row[f.next++];
                if (e.id == f.incoming) continue;
                if (visited[e.to]) {
                    cyclic = true;
                    continue;
                }
                visited[e.to] = true;
                if (i == 0) cout << ' ' << e.to;
                path.push({e.to, e.id, 0});
            }
        }
        return cyclic;
    }
};

int main() {
    int n, m, root;
    cout << "Enter N and E: ";
    if (!(cin >> n >> m) || n <= 0 || m < 0) return 1;
    Network net(n);
    cout << "Enter each undirected edge:\n";
    for (int id = 0; id < m; ++id) {
        int u, v;
        if (!(cin >> u >> v) || u < 0 || u >= n ||
            v < 0 || v >= n) return 1;
        net.connect(u, v, id);
    }
    net.show();
    cout << "Start at vertex: ";
    if (!(cin >> root) || root < 0 || root >= n) return 1;
    cout << "BFS order:";
    net.breadthFirst(root);
    cout << "\nDFS order:";
    bool cycle = net.depthFirst(root);
    cout << '\n';
    if (cycle) cout << "Cycle Detected in Graph\n";
    else cout << "No Cycle Found in Graph\n";
}