#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long a[N], s[N], t[N], f[N], ans[N];
int st[N], top;
vector<pair<int, int>> ask[N];
long long cost(int l, int r, long long v)
{
    return (r - l + 1) * v * v - 2 * v * (s[r] - s[l - 1]) + t[r] - t[l - 1];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s[i] = s[i - 1] + a[i];
        t[i] = t[i - 1] + a[i] * a[i];
    }
    for (int i = 1; i <= q; ++i)
    {
        int l, r;
        cin >> l >> r;
        ask[l].push_back({r, i});
    }
    for (int i = n; i; --i)
    {
        while (top && a[st[top]] <= a[i])
            --top;
        int j = top ? st[top] : n + 1;
        f[i] = cost(i, j - 1, a[i]) + f[j];
        st[++top] = i;
        for (auto [r, id] : ask[i])
        {
            int l = 1, h = top;
            while (l < h)
            {
                int mid = (l + h) / 2;
                if (st[mid] <= r)
                    h = mid;
                else
                    l = mid + 1;
            }
            int x = st[l];
            ans[id] = f[i] - f[x] + cost(x, r, a[x]);
        }
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
