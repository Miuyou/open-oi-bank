#include <bits/stdc++.h>
using namespace std;
const int N = 200010, V = 200000;
int a[N], cnt[V * 4];
long long sum[V * 4], k, s;
void add(int u, int l, int r, int x, int v)
{
    cnt[u] += v;
    sum[u] += x * v;
    if (l == r)
        return;
    int m = (l + r) / 2;
    if (x <= m)
        add(u * 2, l, m, x, v);
    else
        add(u * 2 + 1, m + 1, r, x, v);
}
void get(int u, int l, int r, long long t)
{
    if (l == r)
    {
        long long c = max(0LL, min(1LL * cnt[u], t - l - k));
        k += c;
        s += l * c;
        return;
    }
    int m = (l + r) / 2;
    if (m + k + cnt[u * 2] <= t)
    {
        k += cnt[u * 2];
        s += sum[u * 2];
        get(u * 2 + 1, m + 1, r, t);
    }
    else
        get(u * 2, l, m, t);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        add(1, 1, V, a[i], 1);
    }
    while (q--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int i, x;
            cin >> i >> x;
            add(1, 1, V, a[i], -1);
            a[i] = x;
            add(1, 1, V, a[i], 1);
        }
        else
        {
            long long t;
            cin >> t;
            k = s = 0;
            get(1, 1, V, t);
            s += k * (k + 1) / 2;
            long long all = sum[1] + 1LL * n * (n + 1) / 2;
            cout << k * t - s + (all - s) - (n - k) * t << "\n";
        }
    }
}
