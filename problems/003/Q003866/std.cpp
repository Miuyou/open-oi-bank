#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
long long s[N], b[N];
int q[N];
long long val(int j, long long x)
{
    return b[j] - 2 * s[j] * x;
}
bool bad(int i, int j, int k)
{
    return (__int128)(b[j] - b[i]) * (s[k] - s[j]) >= (__int128)(b[k] - b[j]) * (s[j] - s[i]);
}
int main()
{
    int n, m, t;
    cin >> n >> m >> t;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        s[i] = s[i - 1] + a + 1;
    }
    int l = 0, r = 0;
    long long f = 0;
    for (int i = m; i <= n; ++i)
    {
        int j = i - m;
        if (!j || j >= m)
        {
            while (l + 1 < r && bad(q[r - 2], q[r - 1], j))
                --r;
            q[r++] = j;
        }
        long long x = s[i] - 1 - t;
        while (l + 1 < r && val(q[l + 1], x) <= val(q[l], x))
            ++l;
        f = val(q[l], x) + x * x;
        b[i] = f + s[i] * s[i];
    }
    cout << f;
}
