#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int t[N][2];
vector<int> g[N];
int col[N];
void readGraph(int n, int m)
{
    fill(col + 1, col + n + 1, -1);
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
}
bool color(int x, vector<int> &a)
{
    a.push_back(x);
    col[x] = 0;
    for (int i = 0; i < int(a.size()); ++i)
    {
        int u = a[i];
        for (int v : g[u])
        {
            if (col[v] < 0)
            {
                col[v] = col[u] ^ 1;
                a.push_back(v);
            }
            else if (col[u] == col[v])
                return false;
        }
    }
    return true;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> t[i][0] >> t[i][1];
    readGraph(n, m);
    vector<pair<int, int>> cost;
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        if (col[i] < 0)
        {
            vector<int> a;
            if (!color(i, a))
            {
                cout << "-1 0";
                return 0;
            }
            int x = 0, y = 0;
            for (int v : a)
            {
                x = max(x, t[v][col[v]]);
                y = max(y, t[v][1 - col[v]]);
            }
            cost.push_back({x, y});
            ans = max(ans, min(x, y));
        }
    long long ways = 1;
    for (auto [x, y] : cost)
        ways = ways * ((x <= ans) + (y <= ans)) % mod;
    cout << ans << " " << ways;
}
