#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
pair<int, int> a[N];
int x[N], m;
long long pre[N], v[N], c[N * 4];
long long query(int t)
{
    int i = upper_bound(x, x + m, t) - x - 1;
    return pre[i] + v[i] * (t - x[i]);
}
int main()
{
    int n, t, d;
    cin >> n >> t >> d;
    int k = 0;
    a[k++] = {0, 0};
    a[k++] = {t, 0};
    for (int i = 1; i <= n; ++i)
    {
        int l, r, w;
        cin >> l >> r >> w;
        a[k++] = {l, w};
        a[k++] = {r, -w};
    }
    sort(a, a + k);
    vector<int> s;
    long long sum = 0;
    for (int i = 0; i < k;)
    {
        int e = a[i].first;
        while (i < k && a[i].first == e)
        {
            sum += a[i].second;
            ++i;
        }
        x[m] = e;
        v[m] = sum;
        if (m)
            pre[m] = pre[m - 1] + v[m - 1] * (e - x[m - 1]);
        ++m;
        for (int j = -2; j <= 1; ++j)
        {
            int u = e + j * d;
            if (0 <= u && u <= t - d)
                s.push_back(u);
        }
    }
    sort(s.begin(), s.end());
    s.erase(unique(s.begin(), s.end()), s.end());
    int h = s.size();
    for (int i = 0; i < h; ++i)
        c[i] = query(s[i] + d) - query(s[i]);
    long long ans = LLONG_MAX;
    int best = -1, l = 0, r = 0;
    for (int i = 0, j = 0; i < h; ++i)
    {
        while (j < h && s[j] + d <= s[i])
        {
            if (best == -1 || c[j] < c[best])
                best = j;
            ++j;
        }
        if (best == -1)
            continue;
        long long z = c[best] + c[i];
        if (z < ans || (z == ans && make_pair(s[best], s[i]) < make_pair(l, r)))
        {
            ans = z;
            l = s[best];
            r = s[i];
        }
    }
    cout << ans << " " << l << " " << r;
}
