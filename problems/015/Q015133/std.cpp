#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
long long d[N];
void add(int l, int len, long long w)
{
    if (!len)
        return;
    int r = l + len;
    d[l] += w;
    if (r <= n)
        d[r] -= w;
    else
    {
        d[n] -= w;
        d[0] += w;
        d[r - n] -= w;
    }
}
int main()
{
    int m;
    cin >> n >> m;
    int h = n / 2;
    long long sum = 0;
    for (int i = 1; i <= m; ++i)
    {
        int a, b;
        long long w;
        cin >> a >> b >> w;
        int t = (b - a + n) % n;
        sum += w * min(t, n - t);
        add(t, h, w);
        add((t + n - h) % n, h, -w);
    }
    long long best = sum, delta = 0;
    int ans = 0;
    for (int k = 0; k < n; ++k)
    {
        if (sum < best)
        {
            best = sum;
            ans = k;
        }
        delta += d[k];
        sum += delta;
    }
    cout << best << " " << ans;
}
