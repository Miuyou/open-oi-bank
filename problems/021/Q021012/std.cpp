#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, rk[N], tr[N], freq[N], x[N], y[N];
long long s[N];
pair<int, int> a[N];
vector<int> pos[N];
vector<pair<int, int>> bytime[N], byid[N];
void add(int i)
{
    for (; i <= n; i += i & -i)
        ++tr[i];
}
int sum(int i)
{
    int v = 0;
    for (; i; i -= i & -i)
        v += tr[i];
    return v;
}
int kth(int k)
{
    int z = 0;
    for (int d = 1 << 17; d; d >>= 1)
    {
        if (z + d <= n && tr[z + d] < k)
        {
            k -= tr[z + d];
            z += d;
        }
    }
    return z + 1;
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].first;
        a[i].second = i;
    }
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i)
        rk[a[i].second] = i;
    for (int i = 1; i <= n; ++i)
    {
        int c = i - 1 - sum(rk[i]);
        pos[c].push_back(i);
        ++freq[c];
        add(rk[i]);
    }
    for (int t = n - 1; t; --t)
        freq[t] += freq[t + 1];
    for (int t = 1; t < n; ++t)
        s[t] = s[t - 1] + freq[t];
    for (int i = 1; i <= q; ++i)
    {
        long long k;
        cin >> k;
        if (k > s[n - 1])
            continue;
        int t = lower_bound(s + 1, s + n, k) - s;
        bytime[t].push_back({int(k - s[t - 1]), i});
    }
    fill(tr, tr + n + 1, 0);
    for (int t = n - 1; t; --t)
    {
        for (int i : pos[t])
            add(i);
        for (auto [k, id] : bytime[t])
        {
            int i = kth(k);
            y[id] = i;
            byid[i].push_back({t, id});
        }
    }
    fill(tr, tr + n + 1, 0);
    for (int i = 1; i <= n; ++i)
    {
        for (auto [t, id] : byid[i])
            x[id] = a[kth(i - t)].second;
        add(rk[i]);
    }
    for (int i = 1; i <= q; ++i)
        cout << x[i] << " " << y[i] << "\n";
}
