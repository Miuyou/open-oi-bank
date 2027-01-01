#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;

struct edge
{
    int y, w;
};
vector<edge> v[N];
int main()
{
    cin >> n;
    long long sum = 0, t = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        sum += w;
        v[x].push_back({y, 0});
        v[y].push_back({x, w});
    }
    int x = 1, p = 0;
    for (int i = 1; i <= n; ++i)
    {
        auto [y, w] = v[x][v[x][0].y == p];
        t += w;
        p = x;
        x = y;
    }
    cout << min(t, sum - t) << " " << 1 + (t == sum - t);
}
