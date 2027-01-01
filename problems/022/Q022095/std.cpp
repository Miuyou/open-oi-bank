#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, q, b[N];
map<pair<int, int>, int> from;
int main()
{
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        from[minmax(x, y)] = x;
        --b[x];
        ++b[y];
    }
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += max(0, b[i]);
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        int &u = from[minmax(x, y)];
        int v = x + y - u;
        ans -= max(0, b[u]) + max(0, b[v]);
        b[u] += 2;
        b[v] -= 2;
        ans += max(0, b[u]) + max(0, b[v]);
        u = v;
        cout << ans << "\n";
    }
}
