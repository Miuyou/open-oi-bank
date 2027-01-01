#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int w[N], p[N], b[N];
bool ban[N], ans[N];
bool cmp(int x, int y)
{
    return b[x] > b[y];
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &w[i]);
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i)
    {
        b[i] = w[i] / (v[i].size() + 1);
        p[i] = i;
    }
    sort(p + 1, p + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
    {
        int x = p[i];
        if (ban[x])
            continue;
        ans[x] = true;
        for (int y : v[x])
            ban[y] = true;
    }
    for (int i = 1; i <= n; ++i)
        putchar(ans[i] ? '1' : '0');
}
