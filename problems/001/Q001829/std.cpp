#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int d[N], ans[N], mx[N], que[N];
int main()
{
    int n, m, t;
    cin >> n >> m >> t;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (x == t)
            continue;
        v[y].push_back(x);
        ++d[x];
    }
    fill(ans + 1, ans + n + 1, -1);
    int l = 0, r = 1;
    ans[t] = 0;
    que[0] = t;
    while (l < r)
    {
        int x = que[l++];
        for (int y : v[x])
        {
            mx[y] = max(mx[y], ans[x] + 1);
            if (!--d[y])
            {
                ans[y] = mx[y];
                que[r++] = y;
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", ans[i], i == n ? '\n' : ' ');
}
