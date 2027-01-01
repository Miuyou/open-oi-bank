#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Wire
{
    int x, y, w;
    bool operator<(const Wire &b) const
    {
        if (x != b.x)
            return x < b.x;
        return y < b.y;
    }
};
Wire a[N];
int mn[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].x >> a[i].y >> a[i].w;
    sort(a + 1, a + n + 1);
    mn[n + 1] = INT_MAX;
    for (int i = n; i; --i)
        mn[i] = min(a[i].y, mn[i + 1]);
    int mx = INT_MIN, cnt = 0;
    long long sum = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        sum += a[i].w;
        mx = max(mx, a[i].y);
        if (mx <= mn[i + 1])
        {
            ++cnt;
            ans = max(ans, sum);
            sum = 0;
        }
    }
    cout << cnt << " " << ans;
}
