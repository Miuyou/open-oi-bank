#include <bits/stdc++.h>
using namespace std;
const int N = 200010, V = 200001;
int a[N], cnt[N], m;
long long sum[N];
void change(int x, int d)
{
    m += d;
    for (int i = x + 1; i <= V; i += i & -i)
    {
        cnt[i] += d;
        sum[i] += d * x;
    }
}
long long get(int x)
{
    int c = 0;
    long long s = 0;
    for (int i = x + 1; i; i -= i & -i)
    {
        c += cnt[i];
        s += sum[i];
    }
    return s + 1LL * (m - c) * x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        ans += get(a[i]);
        change(a[i], 1);
    }
    while (q--)
    {
        int i, h;
        cin >> i >> h;
        change(a[i], -1);
        ans -= get(a[i]);
        ans += get(h);
        change(h, 1);
        a[i] = h;
        cout << ans << "\n";
    }
}
