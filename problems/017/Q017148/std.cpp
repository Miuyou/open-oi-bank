#include <bits/stdc++.h>
using namespace std;
const int N = 510, M = 5010;
const long long inf = 1LL << 60;
int l[N], r[N], d[N];
long long f[M];
struct node
{
    int x;
    long long t;
    bool operator<(const node &b) const { return t > b.t; }
};
priority_queue<node> q;
int main()
{
    int n, m, t;
    cin >> n >> m >> t;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i] >> d[i];
    fill(f + 1, f + m, inf);
    q.push({0, 0});
    while (!q.empty())
    {
        auto u = q.top();
        q.pop();
        if (u.t != f[u.x])
            continue;
        if (u.x == t)
            break;
        for (int i = 1; i <= n; ++i)
        {
            if (u.x < l[i] || u.x > r[i])
                continue;
            int y = (u.x + d[i]) % m;
            if (f[y] > u.t + d[i])
            {
                f[y] = u.t + d[i];
                q.push({y, f[y]});
            }
        }
    }
    cout << (f[t] == inf ? -1 : f[t]);
}
