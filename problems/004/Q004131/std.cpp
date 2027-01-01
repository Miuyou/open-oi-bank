#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N], ans;
int fa[N], q[N], low[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    int r = 1;
    q[1] = 1;
    for (int i = 1; i <= r; ++i)
    {
        int x = q[i];
        for (int y : v[x])
        {
            if (y == fa[x])
                continue;
            fa[y] = x;
            q[++r] = y;
        }
    }
    fill(low + 1, low + n + 1, k + 1);
    for (int i = n; i >= 1; --i)
    {
        int x = q[i];
        bool ok = false;
        for (int j = 0; j <= k; ++j)
        {
            if (low[x] + j <= k)
            {
                ok = true;
                break;
            }
            if (!fa[x] || j == k)
                break;
            x = fa[x];
        }
        if (ok)
            continue;
        ans.push_back(x);
        for (int j = 0; j <= k && x; ++j)
        {
            low[x] = min(low[x], j);
            x = fa[x];
        }
    }
    printf("%d", (int)ans.size());
    for (int x : ans)
        printf(" %d", x);
}
