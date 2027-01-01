#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
const long long inf = 1LL << 60;
long long a[N], f[N];
int main()
{
    int n, d;
    long long c;
    cin >> n >> d >> c;
    long long p = -inf, q = -inf;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        f[i] = f[i - 1];
        int j = i - d;
        if (j >= 1)
        {
            p = max(p, f[j - 1] + c * j - a[j]);
            q = max(q, f[j - 1] + c * j + a[j]);
            f[i] = max(f[i], max(p + a[i], q - a[i]) - c * i);
        }
    }
    cout << f[n];
}
