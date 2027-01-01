#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], k, cnt[N];
struct Item
{
    int v, c;
} x[N], y[N];
void collect(Item b[], int start, int d, int n)
{
    int v = a[start], c = 0;
    for (int i = 0; i < n; ++i)
    {
        int t = a[start + i * d];
        if (t > v)
            v = t, c = 0;
        if (t == v)
            ++c;
        b[i] = {v, c};
    }
}
long long solve(int l, int r)
{
    if (l == r)
        return k == 1;
    int m = (l + r) / 2;
    long long ans = solve(l, m) + solve(m + 1, r);
    int u = m - l + 1, v = r - m;
    collect(x, m, -1, u);
    collect(y, m + 1, 1, v);
    int i = 0, j = 0;
    while (i < u || j < v)
    {
        int w;
        if (j == v || (i < u && x[i].v < y[j].v))
            w = x[i].v;
        else
            w = y[j].v;
        int p = i, q = j;
        while (q < v && y[q].v == w)
        {
            if (y[q].c == k)
                ans += i;
            ++cnt[y[q].c];
            ++q;
        }
        while (p < u && x[p].v == w)
        {
            if (x[p].c == k)
                ans += j;
            if (x[p].c < k)
                ans += cnt[k - x[p].c];
            ++p;
        }
        while (j < q)
            cnt[y[j++].c] = 0;
        i = p;
    }
    return ans;
}
int main()
{
    int n;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    cout << solve(1, n);
}
