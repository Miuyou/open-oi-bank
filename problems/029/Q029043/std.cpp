#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int b[N], p[N], team[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    fill(team + 1, team + n + 1, -1);
    int sum = m;
    for (int i = 1; i <= n; ++i)
    {
        int x = p[i], cnt[2] = {};
        for (int y : v[x])
            if (team[y] != -1)
                ++cnt[team[y]];
        int a0 = sum - cnt[0] + cnt[1];
        int a1 = sum - cnt[1] + cnt[0];
        team[x] = a0 == a1 ? b[x] : (a1 > a0);
        sum = max(a0, a1);
        cout << a0 << " " << a1 << " " << team[x] << "\n";
    }
}
