#include <bits/stdc++.h>
using namespace std;
using State = pair<long long, int>;
map<State, int> dis[2];
queue<State> q[2];
long long m = 1;
int a[4];

long long move_digit(long long x, int i, int rev)
{
    long long p = m / 10;
    if (rev)
    {
        x -= a[i];
        if (x < 0)
            x += m;
        return x % 10 * p + x / 10;
    }
    return (x % p * 10 + x / p + a[i]) % m;
}

int main()
{
    int n, k;
    long long s, t;
    cin >> n >> k >> s >> t;
    for (int i = 1; i <= 3; ++i)
        cin >> a[i];
    if (s == t)
    {
        cout << 0;
        return 0;
    }
    for (int i = 1; i <= n; ++i)
        m *= 10;
    dis[0][{s, 0}] = dis[1][{t, 0}] = 0;
    q[0].push({s, 0});
    q[1].push({t, 0});
    for (int step = 1; step <= k; ++step)
    {
        int z = (step - 1) % 2, d = (step + 1) / 2;
        int tot = q[z].size(), ans = k + 1;
        while (tot--)
        {
            auto [x, last] = q[z].front();
            q[z].pop();
            for (int i = 1; i <= 3; ++i)
            {
                if (i == last)
                    continue;
                long long y = move_digit(x, i, z);
                State v = {y, i};
                if (!dis[z].emplace(v, d).second)
                    continue;
                q[z].push(v);
                for (int j = 0; j <= 3; ++j)
                {
                    if (i == j)
                        continue;
                    auto it = dis[1 - z].find({y, j});
                    if (it != dis[1 - z].end())
                        ans = min(ans, d + it->second);
                }
            }
        }
        if (ans <= k)
        {
            cout << ans;
            return 0;
        }
    }
    cout << -1;
}
