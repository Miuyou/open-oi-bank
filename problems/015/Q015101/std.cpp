#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N], c[N];
map<int, set<int>> pos;
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> c[i];
        a[i] = b[i] = i;
        pos[c[i]].insert(i);
    }
    while (q--)
    {
        char op;
        int x, y;
        cin >> op >> x >> y;
        if (op == 'S')
        {
            int u = a[x], v = a[y];
            pos[c[u]].erase(x);
            pos[c[v]].erase(y);
            swap(a[x], a[y]);
            b[u] = y;
            b[v] = x;
            pos[c[u]].insert(y);
            pos[c[v]].insert(x);
        }
        else if (op == 'C')
        {
            pos[c[x]].erase(b[x]);
            c[x] = y;
            pos[y].insert(b[x]);
        }
        else
        {
            int p = b[x], t = 0;
            auto &s = pos[y];
            auto it = s.lower_bound(p);
            if (it != s.begin())
                t = *prev(it);
            if (it != s.end() && *it == p)
                ++it;
            if (it != s.end() && (!t || *it - p < p - t))
                t = *it;
            cout << (t ? a[t] : -1) << "\n";
        }
    }
}
