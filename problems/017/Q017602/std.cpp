#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N], wet[N], cnt[N];
long long sum[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 0; i <= n; ++i)
        cin >> a[i];
    int l = 0, t = 0;
    long long ways = 0, dist = 0;
    for (int r = 1; r <= n; ++r)
    {
        int b;
        cin >> b;
        if (b)
            wet[++t] = r;
        ++cnt[a[r - 1]];
        sum[a[r - 1]] += r - 1;
        int h = t > k ? wet[t - k] : 0;
        while (l < h)
        {
            --cnt[a[l]];
            sum[a[l]] -= l;
            ++l;
        }
        int v = a[r];
        ways += cnt[v];
        dist += 1LL * r * cnt[v] - sum[v];
    }
    cout << ways << " " << dist;
}
