#include <bits/stdc++.h>
using namespace std;
pair<int, int> dir(int x, int y)
{
    if (x < 0 || (!x && y < 0))
        x = -x, y = -y;
    int g = gcd(x, y);
    return {x / g, y / g};
}
int x[2005], y[2005];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> x[i] >> y[i];
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        map<pair<int, int>, int> cnt;
        int t = 0;
        for (int j = i + 1; j <= n; ++j)
        {
            int a = x[j] - x[i], b = y[j] - y[i];
            if (!a && !b)
                continue;
            int &c = cnt[dir(a, b)];
            ans += t - c;
            ++c;
            ++t;
        }
    }
    cout << ans;
}
