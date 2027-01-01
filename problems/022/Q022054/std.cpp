#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
void answer(long long red, long long all)
{
    if (!all)
    {
        cout << "-1\n";
        return;
    }
    long long d = gcd(red, all);
    cout << red / d << " " << all / d << "\n";
}
struct Box
{
    int r, b, w, c;
};
struct Query
{
    int v, id;
};
struct Bit
{
    long long t[N];
    void add(int x, long long v, int m)
    {
        for (; x <= m; x += x & -x)
            t[x] += v;
    }
    long long sum(int x)
    {
        long long s = 0;
        for (; x; x -= x & -x)
            s += t[x];
        return s;
    }
} bit[2][2];
vector<Box> box[N];
vector<Query> ask[N];
long long ans[N][2];
int main()
{
    int n, m, t, q;
    cin >> n >> m >> t >> q;
    while (n--)
    {
        int w, b, l, r, c;
        cin >> w >> b >> l >> r >> c;
        box[l].push_back({r, b, w, c});
    }
    for (int i = 1; i <= q; ++i)
    {
        int x, y;
        cin >> x >> y;
        if (x > y)
            swap(x, y);
        ask[x].push_back({y, i});
    }
    for (int u = 1; u <= m; ++u)
    {
        for (auto [r, b, w, c] : box[u])
        {
            bit[b][0].add(r, 1LL * w * c * c, m);
            bit[b][1].add(r, 1LL * w * c * (c - 1), m);
        }
        for (auto [v, id] : ask[u])
        {
            for (int b = 0; b < 2; ++b)
            {
                auto &f = bit[b][u == v];
                ans[id][b] = f.sum(m) - f.sum(v - 1);
            }
        }
    }
    for (int i = 1; i <= q; ++i)
        answer(ans[i][1], ans[i][0] + ans[i][1]);
}
