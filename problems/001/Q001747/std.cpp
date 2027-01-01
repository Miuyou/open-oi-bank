#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
long long a[N];
void add(int l, int r, int v)
{
    a[l] += v;
    a[r + 1] -= v;
}
int main()
{
    int n, q;
    cin >> n >> q;
    while (q--)
    {
        int l, r, v;
        scanf("%d%d%d", &l, &r, &v);
        if (l <= r)
            add(l, r, v);
        else
        {
            add(l, n, v);
            add(1, r, v);
        }
    }
    for (int i = 1; i <= n; ++i)
        a[i] += a[i - 1];
    long long mx = *max_element(a + 1, a + n + 1);
    int p = 1;
    while (p <= n && a[p] == mx)
        p++;
    if (p > n)
    {
        cout << mx << " " << n;
        return 0;
    }
    int ans = 0, len = 0;
    for (int i = 0; i < n; ++i)
    {
        if (a[(p + i) % n + 1] == mx)
            len++;
        else
            len = 0;
        ans = max(ans, len);
    }
    cout << mx << " " << ans;
}
