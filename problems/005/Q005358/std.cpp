#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

int k, w[N], a[N], b[N];
vector<int> v[N];
map<pair<int, int>, long long> s;
void dfs(int x, int id, int c[])
{
    c[x] = id;
    for (int y : v[x])
        if (!c[y])
            dfs(y, id, c);
}
void work(int t, int c[])
{
    for (int i = 1; i <= n; ++i)
        v[i].clear();
    while (t--)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i)
        if (!c[i])
            dfs(i, i, c);
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    work(m, a);
    work(k, b);
    for (int i = 1; i <= n; ++i)
        s[{a[i], b[i]}] += w[i];
    for (int i = 1; i <= n; ++i)
        printf("%lld ", s[{a[i], b[i]}] - w[i]);
}
