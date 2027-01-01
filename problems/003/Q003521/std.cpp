#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[300005][2];
deque<int> q[2][2];
int main()
{
    int n, k;
    cin >> n >> k;
    q[0][0].push_back(0);
    q[0][1].push_back(0);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        for (int b = 0; b < 2; ++b)
        {
            auto &d = q[(i - b) & 1][1 - b];
            while (!d.empty() && d.front() < i - k)
                d.pop_front();
            f[i][b] = d.empty() ? -inf : f[d.front()][1 - b] + x;
        }
        for (int b = 0; b < 2; ++b)
        {
            if (f[i][b] == -inf)
                continue;
            auto &d = q[i & 1][b];
            while (!d.empty() && f[d.back()][b] <= f[i][b])
                d.pop_back();
            d.push_back(i);
        }
    }
    long long ans = max(f[n][0], f[n][1]);
    if (ans == -inf)
        cout << "Impossible";
    else
        cout << ans;
}
