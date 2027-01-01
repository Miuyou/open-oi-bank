#include <bits/stdc++.h>
using namespace std;
struct edge
{
    int x, y, w;
};
vector<edge> v;
int n, m, d[3010];
bool check()
{
    for (int i = 0; i <= n; ++i)
    {
        bool flag = 0;
        for (auto t : v)
            if (d[t.y] < d[t.x] + t.w)
            {
                d[t.y] = d[t.x] + t.w;
                flag = 1;
            }
        if (!flag)
            return true;
    }
    return false;
}

int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> d[i];
    while (m--)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v.push_back({x, y, w});
    }
    if (!check())
    {
        cout << -1;
        return 0;
    }
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (d[i] > 5)
        {
            cout << -1;
            return 0;
        }
        ans += d[i];
    }
    cout << ans;
}
