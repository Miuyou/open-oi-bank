#include <bits/stdc++.h>
using namespace std;
const int N = 50010, mod = 1000000007;
const long long inf = 1LL << 60;
struct Edge
{
    int v, w;
    string s;
};
using State = pair<long long, int>;
vector<Edge> g[N];
long long d[N][10];
int cnt[N][10];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    while (m--)
    {
        int u, v, w;
        string s;
        cin >> u >> v >> w >> s;
        g[u].push_back({v, w, s});
    }
    for (int i = 1; i <= n; ++i)
        fill(d[i], d[i] + k, inf);
    d[1][0] = 0;
    cnt[1][0] = 1;
    priority_queue<State, vector<State>, greater<State>> q;
    q.push({0, 1});
    while (!q.empty())
    {
        auto [t, u] = q.top();
        q.pop();
        int r = t % k;
        if (d[u][r] != t)
            continue;
        if (u == n)
        {
            cout << t << " " << cnt[u][r];
            return 0;
        }
        for (auto &e : g[u])
        {
            if (e.s[r] == '0')
                continue;
            int v = e.v, j = (t + e.w) % k;
            if (t + e.w < d[v][j])
            {
                d[v][j] = t + e.w;
                cnt[v][j] = cnt[u][r];
                q.push({d[v][j], v});
            }
            else if (t + e.w == d[v][j])
            {
                cnt[v][j] = (cnt[v][j] + cnt[u][r]) % mod;
            }
        }
    }
    cout << "-1 0";
}
