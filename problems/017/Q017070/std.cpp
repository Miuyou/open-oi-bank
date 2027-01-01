#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int s[N], a[N], b[N], d[2 * N];
int main()
{
    int n, l, r, q;
    cin >> n >> l >> r >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        s[i] = s[i - 1] + x;
    }
    int u = 1, v = 0, x = 1, y = 0;
    for (int i = l; i <= n; ++i)
    {
        int j = i - l;
        while (u <= v && s[a[v]] <= s[j])
            --v;
        while (x <= y && s[b[y]] >= s[j])
            --y;
        a[++v] = b[++y] = j;
        while (a[u] < i - r)
            ++u;
        while (b[x] < i - r)
            ++x;
        ++d[s[i] - s[a[u]] + n];
        --d[s[i] - s[b[x]] + n + 1];
    }
    for (int i = 1; i <= 2 * n; ++i)
        d[i] += d[i - 1];
    while (q--)
    {
        int t;
        cin >> t;
        cout << d[t + n] << '\n';
    }
}
