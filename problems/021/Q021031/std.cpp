#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
vector<int> in[N], out[N];
int c[N];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        if (u == v)
            continue;
        in[v].push_back(u);
        out[u].push_back(v);
    }
    for (int v = 1; v <= n; ++v)
    {
        for (int x : in[v])
            ++c[x];
        int d = in[v].size();
        long long ans = 0;
        for (int y : out[v])
            ans += d - c[y];
        cout << ans << (v == n ? '\n' : ' ');
        for (int x : in[v])
            c[x] = 0;
    }
}
