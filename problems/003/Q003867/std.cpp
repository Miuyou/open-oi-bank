#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
long long f[N], c[N];
int q[N];
long long val(int i, long long x)
{
    return f[i] + c[i] * x;
}
bool bad(int i, int j, int k)
{
    return (__int128)(f[j] - f[i]) * (c[j] - c[k]) >= (__int128)(f[k] - f[j]) * (c[i] - c[j]);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        cin >> c[i];
    int m = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        int l = 0, r = m - 1;
        while (l < r)
        {
            int mid = (l + r) / 2;
            if (val(q[mid], x) > val(q[mid + 1], x))
                l = mid + 1;
            else
                r = mid;
        }
        f[i] = val(q[l], x);
        cout << f[i] << (i == n ? '\n' : ' ');
        if (i == n)
            break;
        while (m >= 2 && bad(q[m - 2], q[m - 1], i))
            --m;
        q[m++] = i;
    }
}
