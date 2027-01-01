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
const int K = 100000 + 10;
int a[N], b[N], x[K], y[K], score[N], ord[N], num;
bool cmp(int i, int j)
{
    return score[i] > score[j];
}
long long best(int n, int m, int k, int w[], int u[], int z[])
{
    fill(mat + 1, mat + m + 1, 0);
    for (int i = 1; i <= n; ++i)
    {
        v[i].clear();
        score[i] = w[i];
        ord[i] = i;
    }
    for (int i = 1; i <= k; ++i)
        v[u[i]].push_back(z[i]);
    sort(ord + 1, ord + n + 1, cmp);
    num = 0;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ++tim;
        if (dfs(ord[i]))
        {
            ans += score[ord[i]];
            ++num;
        }
    }
    return ans;
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
        cin >> b[i];
    for (int i = 1; i <= k; ++i)
        scanf("%d%d", &x[i], &y[i]);
    long long ans = best(n, m, k, a, x, y);
    ans += best(m, n, k, b, y, x);
    cout << num << " " << ans;
}
