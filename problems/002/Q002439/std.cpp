#include <bits/stdc++.h>
using namespace std;
map<int, int> local[200005];
int val[200005];

int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
        cin >> val[i];
    for (int i = 0; i < n; ++i)
    {
        int k;
        cin >> k;
        while (k--)
        {
            int x, v;
            cin >> x >> v;
            local[i][x] = v;
        }
    }
    int f = 0;
    while (q--)
    {
        string op;
        cin >> op;
        if (op == "up")
            f = min(f + 1, n - 1);
        else if (op == "down")
            f = max(f - 1, 0);
        else if (op == "frame")
            cin >> f;
        else
        {
            int x;
            cin >> x;
            auto it = local[f].find(x);
            int v = it == local[f].end() ? val[x] : it->second;
            cout << f << ' ' << v << '\n';
        }
    }
}
