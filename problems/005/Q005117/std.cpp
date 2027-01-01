#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N];
multiset<int> g[N];
set<pair<int, int>> s;
void add(int x)
{
    if (!g[x].empty())
        s.insert({*g[x].rbegin(), x});
}
void del(int x)
{
    if (!g[x].empty())
        s.erase({*g[x].rbegin(), x});
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i];
        g[b[i]].insert(a[i]);
    }
    for (int i = 1; i <= n; ++i)
        add(i);
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        int z = b[x];
        del(y);
        del(z);
        g[z].erase(g[z].find(a[x]));
        g[y].insert(a[x]);
        b[x] = y;
        add(y);
        add(z);
        cout << s.begin()->first << " " << s.begin()->second << "\n";
    }
}
