#include <bits/stdc++.h>
using namespace std;
const int N = 100010, M = 200010;
int n, m, fa[N];
struct edge
{
    int x, y, w;
} a[M];
bool cmp(edge x, edge y)
{
    return x.w < y.w;
}
int find(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = find(fa[x]);
}
void read()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        fa[i] = i;
    for (int i = 1; i <= m; ++i)
        cin >> a[i].x >> a[i].y >> a[i].w;
    sort(a + 1, a + m + 1, cmp);
}

int main()
{
    read();
    int cnt = n;
    long long ans = 0;
    for (int i = 1; i <= m; ++i)
    {
        auto [x, y, w] = a[i];
        x = find(x);
        y = find(y);
        if (x != y || w < 0)
            ans += w;
        if (x != y)
        {
            fa[x] = y;
            cnt--;
        }
    }
    if (cnt > 1)
        puts("NO");
    else
        cout << ans;
}
