#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], h[N], m[N], son[N];
long long s[N], d[N], sum[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> s[i];
    for (int x = n; x >= 1; --x)
    {
        int y = son[x];
        m[x] = x;
        if (2 * s[y] > s[x])
        {
            int z = m[y];
            while (2 * s[z] <= s[x])
                z = p[z];
            m[x] = z;
        }
        if (x > 1)
        {
            int t = p[x];
            s[t] += s[x];
            d[t] += d[x] + s[x];
            if (s[x] > s[son[t]])
                son[t] = x;
        }
    }
    for (int x = 1; x <= n; ++x)
    {
        h[x] = h[p[x]] + 1;
        sum[x] = sum[p[x]] + s[x];
    }
    for (int x = 1; x <= n; ++x)
    {
        int z = m[x];
        cout << d[x] + (h[z] - h[x]) * s[x] - 2 * (sum[z] - sum[x]) << " ";
    }
}
