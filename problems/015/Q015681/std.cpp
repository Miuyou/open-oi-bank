#include <bits/stdc++.h>
using namespace std;
const int N = 1510;
bitset<N> row[N], col[N], cycle;
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        row[u].set(v);
    }
    for (int k = 1; k <= n; ++k)
    {
        for (int i = 1; i <= n; ++i)
        {
            if (row[i][k])
                row[i] |= row[k];
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (row[i][i])
            cycle.set(i);
        for (int j = 1; j <= n; ++j)
            if (row[i][j])
                col[j].set(i);
    }
    while (q--)
    {
        int s, t;
        cin >> s >> t;
        cout << (row[s] & col[t] & cycle).count() << "\n";
    }
}
