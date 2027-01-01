#include <bits/stdc++.h>
using namespace std;
struct node
{
    int x, t;
    long long d;
    bool operator<(const node &b) const
    {
        return d > b.d;
    }
};
long long d[2][200010];
int a[25], m, p;
priority_queue<node> q;
long long countsum(long long r)
{
    long long ans = 0;
    for (int i = 0; i < m; ++i)
        if (d[p][i] <= r)
            ans += (r - d[p][i]) / m + 1;
    return ans;
}
int main()
{
    int n;
    long long l, r;
    cin >> n >> l >> r >> p;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    m = *min_element(a + 1, a + n + 1) * 2;
    memset(d, 0x3f, sizeof d);
    d[0][0] = 0;
    q.push({0, 0, 0});
    while (!q.empty())
    {
        auto [x, t, w] = q.top();
        q.pop();
        if (w != d[t][x])
            continue;
        for (int i = 1; i <= n; ++i)
        {
            int y = (x + a[i]) % m;
            if (d[t ^ 1][y] > w + a[i])
            {
                d[t ^ 1][y] = w + a[i];
                q.push({y, t ^ 1, d[t ^ 1][y]});
            }
        }
    }
    cout << countsum(r) - countsum(l - 1);
}
