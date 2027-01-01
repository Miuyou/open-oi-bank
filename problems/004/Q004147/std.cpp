#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const long long INF = 1LL << 60;
struct Point
{
    long long x;
    int w;
    bool operator<(const Point &b) const
    {
        return x < b.x;
    }
};
Point a[N];
int main()
{
    int n;
    cin >> n;
    long long sum = 0, l = -INF, r = INF, all = 0;
    for (int i = 1; i <= n; ++i)
    {
        int b, c, w;
        scanf("%d%d%d", &b, &c, &w);
        sum += b;
        l = max(l, -sum - c);
        r = min(r, -sum + c);
        a[i] = {-sum, w};
        all += w;
    }
    if (sum || l > r)
    {
        cout << "NO";
        return 0;
    }
    sort(a + 1, a + n + 1);
    long long cnt = 0, x = 0;
    for (int i = 1; i <= n; ++i)
    {
        cnt += a[i].w;
        if (cnt * 2 >= all)
        {
            x = max(l, min(r, a[i].x));
            break;
        }
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += abs(x - a[i].x) * a[i].w;
    cout << ans << " " << x;
}
