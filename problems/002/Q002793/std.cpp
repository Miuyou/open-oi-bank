#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 10;
struct edge
{
    int y, w;
};
vector<edge> v[N];
long long d[N], ans;
int cnt[N];
bool inq[N];
queue<int> q;
int main()
{
    int n, m, s;
    cin >> n >> m >> s;
    while (m--)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
    }
    fill(d + 1, d + n + 1, 1LL << 60);
    d[s] = 0;
    q.push(s);
    inq[s] = true;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        inq[x] = false;
        cnt[x]++;
        ans += v[x].size();
        for (auto e : v[x])
        {
            int y = e.y;
            if (d[x] + e.w >= d[y])
                continue;
            d[y] = d[x] + e.w;
            if (!inq[y])
            {
                inq[y] = true;
                q.push(y);
            }
        }
    }
    cout << ans << "\n";
    for (int i = 1; i <= n; ++i)
        cout << cnt[i] << " ";
}
