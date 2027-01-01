#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int to, id;
};
vector<edge> v[N];
int main()
{
    int n, m, s, p, k;
    cin >> n >> m >> s >> p >> k;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        int a = v[x].size(), b = v[y].size();
        v[x].push_back({y, b});
        v[y].push_back({x, a});
    }
    p--;
    for (int i = 1; i <= k; ++i)
    {
        edge e = v[s][p];
        s = e.to;
        p = e.id;
        if (i < k)
            p = (p + 1) % v[s].size();
    }
    cout << s << " " << p + 1;
}
