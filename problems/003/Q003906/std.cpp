#include <bits/stdc++.h>
using namespace std;
pair<int, int> dir(int x, int y)
{
    if (x < 0 || (!x && y < 0))
        x = -x, y = -y;
    int g = gcd(x, y);
    return {x / g, y / g};
}
int x[1505], y[1505];
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> x[i] >> y[i];
    for (int i = 1; i <= n; ++i)
    {
        map<pair<int, int>, int> cnt;
        int same = 0, best = 0;
        for (int j = 1; j <= n; ++j)
        {
            int a = x[j] - x[i], b = y[j] - y[i];
            if (!a && !b)
                ++same;
            else
                best = max(best, ++cnt[dir(a, b)]);
        }
        ans = max(ans, best + same);
    }
    cout << ans;
}
