#include <bits/stdc++.h>
using namespace std;
const int N = 16010, M = 7300010;
int n, m, a[N], rt[N], ch[M][2], c[M], tot;
void add(int pos, int x, int v)
{
    for (int i = pos; i <= n; i += i & -i)
    {
        if (!rt[i])
            rt[i] = ++tot;
        int u = rt[i];
        for (int j = 14; j >= 0; --j)
        {
            int k = x >> j & 1;
            if (!ch[u][k])
                ch[u][k] = ++tot;
            u = ch[u][k];
            c[u] += v;
        }
    }
}
int l[25], r[25], L, R;
void init(int x, int y)
{
    L = R = 0;
    for (int i = x - 1; i; i -= i & -i)
        l[++L] = rt[i];
    for (int i = y; i; i -= i & -i)
        r[++R] = rt[i];
}
int countside(int k)
{
    int t = 0;
    for (int i = 1; i <= R; ++i)
        t += c[ch[r[i]][k]];
    for (int i = 1; i <= L; ++i)
        t -= c[ch[l[i]][k]];
    return t;
}
void go(int k)
{
    for (int i = 1; i <= L; ++i)
        l[i] = ch[l[i]][k];
    for (int i = 1; i <= R; ++i)
        r[i] = ch[r[i]][k];
}

int prefix(int x, int y, int v)
{
    if (v <= 0)
        return 0;
    if (v >= 32768)
        return y - x + 1;
    init(x, y);
    int ans = 0;
    for (int i = 14; i >= 0; --i)
    {
        int k = v >> i & 1;
        if (k)
            ans += countside(0);
        go(k);
    }
    return ans;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        add(i, a[i], 1);
    }
    int z = 0;
    while (m--)
    {
        int op, x, y;
        cin >> op >> x >> y;
        x ^= z;
        y ^= z;
        if (op == 1)
        {
            add(x, a[x], -1);
            a[x] = y;
            add(x, y, 1);
        }
        else
        {
            int p, k;
            cin >> p >> k;
            p ^= z;
            k ^= z;
            int lo = 0, hi = 32767;
            while (lo < hi)
            {
                int mid = (lo + hi) / 2;
                int cnt = prefix(x, y, p + mid + 1) - prefix(x, y, p - mid);
                if (cnt >= k)
                    hi = mid;
                else
                    lo = mid + 1;
            }
            z = lo;
            printf("%d\n", z);
        }
    }
}
