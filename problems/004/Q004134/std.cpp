#include <bits/stdc++.h>
using namespace std;
const int N = 510;
vector<int> v[N];
int mat[N], vis[N], tim;
bool dfs(int x)
{
    for (int y : v[x])
    {
        if (vis[y] == tim)
            continue;
        vis[y] = tim;
        if (!mat[y] || dfs(mat[y]))
        {
            mat[y] = x;
            return true;
        }
    }
    return false;
}
int match(int n)
{
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ++tim;
        if (dfs(i))
            ++ans;
    }
    return ans;
}
int x[100010], y[100010];
char a[N], b[N];
bool used[N], l[N], r[N];
void mark(int u)
{
    l[u] = true;
    for (int w : v[u])
    {
        if (r[w])
            continue;
        r[w] = true;
        if (mat[w] && !l[mat[w]])
            mark(mat[w]);
    }
}
int main()
{
    int n, m, e;
    cin >> n >> m >> e >> (a + 1) >> (b + 1);
    bool ok = true;
    for (int i = 1; i <= e; ++i)
    {
        scanf("%d%d", &x[i], &y[i]);
        char &p = a[x[i]], &q = b[y[i]];
        if (p == '+' && q == '+')
            ok = false;
        if (p == '+' && q == '?')
            q = '-';
        if (q == '+' && p == '?')
            p = '-';
    }
    if (!ok)
    {
        cout << "NO";
        return 0;
    }
    for (int i = 1; i <= e; ++i)
    {
        if (a[x[i]] == '?' && b[y[i]] == '?')
            v[x[i]].push_back(y[i]);
    }
    int ans = n + m - count(a + 1, a + n + 1, '-') - count(b + 1, b + m + 1, '-') - match(n);
    for (int i = 1; i <= m; ++i)
        used[mat[i]] = true;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] == '?' && !used[i])
            mark(i);
    }
    cout << ans << "\n";
    for (int i = 1; i <= n; ++i)
        cout << (a[i] == '+' || (a[i] == '?' && l[i]));
    cout << "\n";
    for (int i = 1; i <= m; ++i)
        cout << (b[i] == '+' || (b[i] == '?' && !r[i]));
}
