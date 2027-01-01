#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct query
{
    int l, id, k;
};
vector<query> ask[N];
int n, a[N], last[N], c[N], v[N][3];
void add(int x, int w)
{
    for (; x <= n; x += x & -x)
        c[x] += w;
}
int sum(int x)
{
    int s = 0;
    for (; x; x -= x & -x)
        s += c[x];
    return s;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= q; ++i)
    {
        int l, m, r;
        scanf("%d%d%d", &l, &m, &r);
        ask[m].push_back({l, i, 0});
        ask[r].push_back({m + 1, i, 1});
        ask[r].push_back({l, i, 2});
    }
    for (int r = 1; r <= n; ++r)
    {
        int &p = last[a[r]];
        if (p)
            add(p, -1);
        p = r;
        add(r, 1);
        for (auto [l, i, k] : ask[r])
            v[i][k] = sum(r) - sum(l - 1);
    }
    for (int i = 1; i <= q; ++i)
    {
        int x = v[i][0] + v[i][1] - v[i][2];
        printf("%d %d\n", x, v[i][2] - x);
    }
}
