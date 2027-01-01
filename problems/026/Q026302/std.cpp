#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int st[N], top;
long long a[N], ans[N];

long long calc(long long p, int &u)
{
    while (u < top)
    {
        int x = st[u], y = st[u + 1];
        if (a[y] - a[x] < (y - x) * p)
            break;
        ++u;
    }
    return a[st[u]] - st[u] * p;
}

int main()
{
    int n;
    long long t;
    cin >> n >> t;
    for (int i = 0; i <= n; ++i)
    {
        cin >> a[i];
        while (top >= 2)
        {
            int x = st[top - 1], y = st[top];
            if ((a[y] - a[x]) * (i - y) > (a[i] - a[y]) * (y - x))
                break;
            --top;
        }
        st[++top] = i;
        ans[i] = 1LL << 60;
    }
    int u = 1, v = 1;
    for (int j = 1; j < top; ++j)
    {
        int l = st[j], r = st[j + 1];
        long long x = a[r] - a[l], y = r - l;
        long long p = clamp(x / y - (x % y < 0), -t, t);
        long long q = clamp(x / y + (x % y > 0), -t, t);
        long long f = calc(p, u), g = calc(q, v);
        for (int k = l; k <= r; ++k)
        {
            ans[k] = min(ans[k], min(f + k * p, g + k * q) - a[k]);
        }
    }
    for (int i = 0; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
}
