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
                if (d[t.y] > n || t.y == 0)
                    return false;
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
    {
        v.push_back({i - 1, i, 0});
        v.push_back({i, i - 1, -1});
    }
    while (m--)
    {
        int l, r, a, b;
        cin >> l >> r >> a >> b;
        v.push_back({l - 1, r, a});
        v.push_back({r, l - 1, -b});
    }
    if (check())
        cout << d[n] - d[0];
    else
        cout << -1;
}
