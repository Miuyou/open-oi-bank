#include <bits/stdc++.h>
using namespace std;
const int N = 65;
int u[N], v[N];
long long w[N], s[N];
long long calc(int i, long long k)
{
    if (!k)
        return 0;
    if (k == w[i])
        return s[i];
    int d = k / w[i - 1];
    long long t = k % w[i - 1];
    long long ans = max(0, min(d, v[i] + 1) - u[i]) * s[i - 1];
    if (t && u[i] <= d && d <= v[i])
    {
        if (d & 1)
            ans += s[i - 1] - calc(i - 1, w[i - 1] - t);
        else
            ans += calc(i - 1, t);
    }
    return ans;
}
int main()
{
    int n, q;
    cin >> n >> q;
    w[0] = s[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int b;
        cin >> b;
        w[i] = w[i - 1] * b;
    }
    while (q--)
    {
        long long l, r;
        cin >> l >> r;
        for (int i = 1; i <= n; ++i)
            cin >> u[i];
        for (int i = 1; i <= n; ++i)
        {
            cin >> v[i];
            s[i] = s[i - 1] * (v[i] - u[i] + 1);
        }
        cout << calc(n, r + 1) - calc(n, l) << "\n";
    }
}
