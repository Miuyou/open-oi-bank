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
    sort(a + 1, a + m + 1, cmp);
    vector<int> ans;
    for (int i = 1; i <= m; ++i)
    {
        auto [x, y, w] = a[i];
        if (!merge(x, y) && (ans.empty() || ans.back() != w))
            ans.push_back(w);
    }
    cout << ans.size() << "\n";
    for (int i = (int)ans.size() - 1; i >= 0; --i)
        printf("%d ", ans[i]);
}
