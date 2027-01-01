#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
int n, a[N], b[N], len;
void build(int x)
{
    int l = x * len, r = min(n, l + len);
    copy(a + l, a + r, b + l);
    sort(b + l, b + r);
}
int query(int l, int r, int k)
{
    int cnt = 0;
    while (l < r && l % len)
        cnt += a[l++] >= k;
    while (l + len <= r)
    {
        cnt += b + l + len - lower_bound(b + l, b + l + len, k);
        l += len;
    }
    while (l < r)
        cnt += a[l++] >= k;
    return max(0, k - cnt);
}
int main()
{
    int q;
    cin >> n >> q;
    len = sqrt(n);
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i * len < n; ++i)
        build(i);
    while (q--)
    {
        int op, l, r, k;
        cin >> op >> l >> r;
        if (op == 1)
        {
            a[l - 1] = r;
            build((l - 1) / len);
        }
        else
        {
            cin >> k;
            cout << query(l - 1, r, k) << "\n";
        }
    }
}
