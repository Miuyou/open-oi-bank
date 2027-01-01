#include <bits/stdc++.h>
using namespace std;
const int N = 360;
int n;
long long a[N], s[N], f[N][N];
long long work(int l, int r)
{
    s[l - 1] = 0;
    for (int i = l; i <= r; ++i)
        s[i] = s[i - 1] + a[i];
    for (int i = r; i >= l; --i)
        for (int j = i + 1; j <= r; ++j)
        {
            f[i][j] = 1LL << 62;
            for (int k = i; k < j; ++k)
                f[i][j] = min(f[i][j], f[i][k] + f[k + 1][j]);
            f[i][j] += s[j] - s[i - 1];
        }
    return f[l][r];
}
int main()
{
    long long l;
    cin >> n >> l;
    for (int i = 2; i <= n + 1; ++i)
    {
        cin >> a[i];
        l -= a[i];
    }
    if (!l)
    {
        cout << work(2, n + 1) << " NONE";
        return 0;
    }
    a[1] = a[n + 2] = l;
    long long x = work(1, n + 1), y = work(2, n + 2);
    cout << min(x, y) << " ";
    if (x == y)
        cout << "BOTH";
    else
        cout << (x < y ? "LEFT" : "RIGHT");
}
