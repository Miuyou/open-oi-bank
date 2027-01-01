#include <bits/stdc++.h>
using namespace std;
long long low[200005], high[200005];
int dep[200005];

int main()
{
    int n, cnt = 0, best = -1;
    long long m, ways = 0;
    cin >> n >> m;
    low[1] = 1;
    high[1] = m;
    for (int i = 1; i <= n; ++i)
    {
        long long a;
        int l, r;
        cin >> a >> l >> r;
        if (l == 0)
        {
            if (low[i] > high[i])
                continue;
            ++cnt;
            if (dep[i] > best)
            {
                best = dep[i];
                ways = 0;
            }
            if (dep[i] == best)
                ways += high[i] - low[i] + 1;
        }
        else
        {
            low[l] = low[i];
            high[l] = min(high[i], a);
            low[r] = max(low[i], a + 1);
            high[r] = high[i];
            dep[l] = dep[r] = dep[i] + 1;
        }
    }
    cout << cnt << ' ' << best << ' ' << ways;
}
