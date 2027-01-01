#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
long long t[N], w[N], f[N];
int s[N], q[N];
long long val(int i, long long x)
{
    return f[i] - t[i] * x;
}
bool bad(int i, int j, int k)
{
    return (__int128)(f[j] - f[i]) * (t[k] - t[j]) >= (__int128)(f[k] - f[j]) * (t[j] - t[i]);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> t[i] >> w[i] >> s[i];
    int l = 0, r = 0;
    for (int i = n; i; --i)
    {
        t[i] += t[i + 1];
        w[i] += w[i + 1];
        while (l + 1 < r && bad(q[r - 2], q[r - 1], i + 1))
            --r;
        q[r++] = i + 1;
        while (l + 1 < r && val(q[l + 1], w[i]) <= val(q[l], w[i]))
            ++l;
        f[i] = (s[i] + t[i]) * w[i] + val(q[l], w[i]);
    }
    cout << f[1];
}
