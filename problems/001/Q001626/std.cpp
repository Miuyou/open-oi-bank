#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int h[N], p[N], q[N], nxt[N];
int main()
{
    int n, H, c;
    cin >> n >> H >> c;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &h[i], &p[i]);
    h[n + 1] = H;
    int top = 1;
    q[top] = n + 1;
    for (int i = n; i >= 1; --i)
    {
        while (p[q[top]] >= p[i])
            --top;
        nxt[i] = q[top];
        q[++top] = i;
    }
    long long ans = 0;
    int oil = 0;
    for (int i = 1; i <= n; ++i)
    {
        int d = h[i + 1] - h[i];
        if (d > c)
        {
            cout << -1;
            return 0;
        }
        int t = min(c, h[nxt[i]] - h[i]);
        if (oil < t)
        {
            ans += 1LL * (t - oil) * p[i];
            oil = t;
        }
        oil -= d;
    }
    cout << ans;
}
