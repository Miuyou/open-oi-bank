#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], b[N], vis[N];
long long sum[N];
int main()
{
    int n, p;
    long long k;
    cin >> n >> p >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    int t = 0;
    while (!vis[p])
    {
        vis[p] = t + 1;
        sum[t + 1] = sum[t] + a[p];
        p = b[p];
        t++;
    }
    int l = vis[p] - 1, len = t - l;
    long long gain = sum[t] - sum[l], ans = 0, pos = 0;
    for (int i = 0; i < t && i <= k; ++i)
    {
        long long cnt = 0;
        if (i >= l && gain > 0)
            cnt = (k - i) / len;
        long long val = sum[i] + cnt * gain, step = i + cnt * len;
        if (val > ans || (val == ans && step < pos))
        {
            ans = val;
            pos = step;
        }
    }
    cout << ans << " " << pos;
}
