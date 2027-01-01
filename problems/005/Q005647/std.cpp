#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, fa[N], sz[N];
int get(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = get(fa[x]);
}
bool join(int x, int y)
{
    x = get(x);
    y = get(y);
    if (x == y)
        return false;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    return true;
}
void init(int len)
{
    for (int i = 1; i <= len; ++i)
        fa[i] = i, sz[i] = 1;
}

struct edge
{
    int x, y, w;
};
bool cmp(edge a, edge b)
{
    return a.w < b.w;
}
vector<edge> e;
int a[3][N];
int main()
{

    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
        scanf("%d%d%d", &a[0][i], &a[1][i], &a[2][i]);
    for (int j = 0; j < 3; ++j)
    {
        vector<pair<int, int>> b;
        for (int i = 1; i <= n; ++i)
            b.push_back({a[j][i], i});
        sort(b.begin(), b.end());
        for (int i = 1; i < n; ++i)
            e.push_back({b[i - 1].second, b[i].second, b[i].first - b[i - 1].first});
    }

    init(n);
    sort(e.begin(), e.end(), cmp);
    long long ans = 0;
    for (auto t : e)
        if (join(t.x, t.y))
            ans += t.w;
    cout << ans;
}
