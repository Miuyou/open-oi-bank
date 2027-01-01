#include <bits/stdc++.h>
using namespace std;
pair<int, int> dir(int x, int y)
{
    if (x < 0 || (!x && y < 0))
        x = -x, y = -y;
    int g = gcd(x, y);
    return {x / g, y / g};
}
int x[1005], y[1005];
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
        for (int j = 1; j <= n; ++j)
        {
            if (i == j)
                continue;
            int a = x[j] - x[i], b = y[j] - y[i];
            ans += cnt[dir(-b, a)];
            ++cnt[dir(a, b)];
        }
    }
    cout << ans;
}
