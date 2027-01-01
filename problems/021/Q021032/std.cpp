#include <bits/stdc++.h>
using namespace std;
const int N = 6010;
bitset<N> in[N], out[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        if (u == v)
            continue;
        out[u].set(v);
        in[v].set(u);
    }
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        auto a = out[x] & in[y];
        auto b = out[y] & in[x];
        cout << a.count() * b.count() - (a & b).count() << "\n";
    }
}
