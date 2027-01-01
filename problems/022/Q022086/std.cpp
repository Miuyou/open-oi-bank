#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long a[N], b[N], s[N], d[N];
int st[N], top;
int main()
{
    int n, bad = 0;
    long long t;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i];
        s[i] = s[i - 1] + a[i];
        d[i] = s[i] + b[i];
        if (d[i] > t)
            ++bad;
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (i >= 2 && bad == (d[i] > t))
        {
            int u = upper_bound(s, s + i - 1, t - a[i] - b[i]) - s;
            int l = 0, r = top;
            while (l < r)
            {
                int mid = (l + r + 1) / 2;
                if (d[st[mid]] > t - a[i])
                    l = mid;
                else
                    r = mid - 1;
            }
            ans += max(0, u - st[l]);
        }
        while (top && d[st[top]] <= d[i])
            --top;
        st[++top] = i;
    }
    cout << ans;
}
