#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
int a[N], w[N], c[N];
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i < n; ++i)
        cin >> c[i];
    long long sum = 0;
    for (int i = n; i >= 1; --i)
    {
        sum += w[i];
        int r = i;
        while (r < n && a[r + 1] == a[i])
            ++r;
        if (r == n)
            continue;
        f[i] = LLONG_MAX;
        for (int j = i; j <= r; ++j)
            f[i] = min(f[i], c[j] * sum + f[j + 1]);
    }
    cout << f[1];
}
