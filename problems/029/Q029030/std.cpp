#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, K = 21;
struct edge
{
    int y, w;
};
vector<edge> v[N];
vector<int> q[K];
int d[N], best[K], at[K];
int main()
{
    int n, m, s, c;
    cin >> n >> m >> s >> c;
    int k = c + 1;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
    }
    fill(d + 1, d + n + 1, -1);
    d[s] = 0;
    q[0].push_back(s);
    int left = 1;
    for (int t = 0; left; ++t)
    {
        int r = t % k, cnt = 0;
        while (!q[r].empty())
        {
            int x = q[r].back();
            q[r].pop_back();
            --left;
            if (d[x] != t)
                continue;
            ++cnt;
            for (auto e : v[x])
            {
                int y = e.y, z = t + e.w;
                if (d[y] != -1 && d[y] <= z)
                    continue;
                d[y] = z;
                q[z % k].push_back(y);
                ++left;
            }
        }
        if (cnt > best[r])
        {
            best[r] = cnt;
            at[r] = t;
        }
    }
    for (int r = 0; r < k; ++r)
        cout << (best[r] ? at[r] : -1) << " " << best[r] << "\n";
}
