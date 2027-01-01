#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 10;
struct Edge
{
    int x, y, w;
};
vector<Edge> e;
long long d[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, c, w, f;
        cin >> x >> y >> c >> w >> f;
        if (f < c)
            e.push_back({x, y, w});
        if (f > 0)
            e.push_back({y, x, -w});
    }
    for (int k = 1; k <= n; ++k)
    {
        bool change = false;
        for (Edge a : e)
        {
            if (d[a.y] > d[a.x] + a.w)
            {
                d[a.y] = d[a.x] + a.w;
                change = true;
            }
        }
        if (!change)
        {
            cout << "BEST";
            return 0;
        }
    }
    cout << "SAVE";
}
