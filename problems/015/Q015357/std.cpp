#include <bits/stdc++.h>
using namespace std;
const int N = 400010, mod = 1000000007;
vector<int> g[N];
int d[N], f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        g[i].push_back(n + b);
        g[n + a].push_back(i);
    }
    fill(d + 1, d + 2 * n + 1, -1);
    d[1] = 0;
    f[1] = 1;
    queue<int> q;
    q.push(1);
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int v : g[u])
        {
            if (d[v] == -1)
            {
                d[v] = d[u] + 1;
                q.push(v);
            }
            if (d[v] == d[u] + 1)
                f[v] = (f[v] + f[u]) % mod;
        }
    }
    if (d[n] == -1)
        cout << "-1 0";
    else
        cout << d[n] / 2 << " " << f[n];
}
