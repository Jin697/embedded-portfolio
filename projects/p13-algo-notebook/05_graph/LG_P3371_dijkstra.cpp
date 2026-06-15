/*
 * 洛谷 P3371 【模板】单源最短路径
 * 难度: ★★★☆☆ | 标签: Dijkstra/堆优化
 *
 * 【题目】
 * n 个点 m 条有向边，求 s 到所有点的最短路径长度。
 *
 * 【思路】
 * Dijkstra 算法 = 贪心 + 松弛。每次选距离最小的未访问节点。
 * 朴素版 O(n²)，n ≤ 10^4 会 TLE → 用优先队列 O(m·log m)。
 *
 * 优先队列 (小根堆) 自动维护最小值，每次弹出时如果是旧数据 (已访问过) 就跳过。
 *
 * 【为什么不能处理负权边？】
 * Dijkstra 假设「一旦确定一个节点的最短路径就不会再变了」。
 * 负权边出现时，后面可能找到一条更短的路径，前面的假设不成立。
 * 负权边用 Bellman-Ford 或 SPFA。
 *
 * 【复杂度】O((n+m)·log n) 时间, O(n+m) 空间
 */

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

typedef pair<int,int> pii;  // <距离, 节点>

const int N = 100005;
const int INF = INT_MAX;

vector<pii> g[N];  // 邻接表: g[u] = {<v, weight>}
int dist[N];
bool vis[N];

int main() {
    ios::sync_with_stdio(false);
    int n, m, s; cin >> n >> m >> s;

    for (int i = 0; i < m; i++) {
        int u, v, w; cin >> u >> v >> w;
        g[u].push_back({v, w});
    }

    fill(dist, dist + N, INF);
    dist[s] = 0;
    priority_queue<pii, vector<pii>, greater<pii>> pq;  // 小根堆
    pq.push({0, s});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (vis[u]) continue;  // 旧数据跳过
        vis[u] = true;

        for (auto& [v, w] : g[u]) {
            if (dist[v] > dist[u] + w) {  // 松弛
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    for (int i = 1; i <= n; i++)
        cout << (dist[i] == INF ? 2147483647 : dist[i]) << " ";
    cout << endl;
    return 0;
}
