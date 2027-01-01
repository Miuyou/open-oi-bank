#include <bits/stdc++.h>
using namespace std;
map<int, int> fa;
int find(int x)
{
    int u = x;
    while (fa.count(u))
        u = fa[u];
    while (x != u)
    {
        int v = fa[x];
        fa[x] = u;
        x = v;
    }
    return u;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        int u = find(x);
        cout << u << (i == n ? '\n' : ' ');
        fa[u] = find(u - 1);
    }
}
