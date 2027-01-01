#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 300010;
int n, m;

int f[N], s[N];
int find(int x)
{
    if (f[x] == x)
        return x;
    return f[x] = find(f[x]);
}
void init()
{
    for (int i = 1; i <= n; ++i)
    {
        f[i] = i;
        s[i] = 1;
    }
}
bool merge(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return 0;
    if (s[x] < s[y])
        swap(x, y);
    f[y] = x;
    s[x] += s[y];
    return 1;
}

struct edge
{
    int x, y, w;
} a[M];
bool cmp(edge x, edge y)
{
    return x.w > y.w;
}
int main()
{
    cin >> n >> m;
    init();
    for (int i = 1; i <= m; ++i)
        cin >> a[i].x >> a[i].y >> a[i].w;
    if (m < n - 1)
    {
        puts("-1");
        return 0;
    }
    sort(a + 1, a + m + 1, cmp);
    vector<int> cost;
    int t = n - 1;
    for (int i = 1; i <= m; ++i)
    {
        if (merge(a[i].x, a[i].y))
            --t;
        else
            cost.push_back(a[i].w);
    }
    long long ans = 0;
    while (t--)
    {
        ans += cost.back();
        cost.pop_back();
    }
    cout << ans;
}
