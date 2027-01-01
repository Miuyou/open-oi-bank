#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
int a[N], c[N];
long long f[N], g[N];
int main()
{
    int n;
    cin >> n;
    long long sum = 0, best = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> c[i];
        sum += c[i];
        f[i] = c[i];
        for (int j = 1; j < i; ++j)
            if (a[j] < a[i])
                f[i] = max(f[i], f[j] + c[i]);
    }
    for (int i = n; i >= 1; --i)
    {
        g[i] = c[i];
        for (int j = i + 1; j <= n; ++j)
            if (a[j] < a[i])
                g[i] = max(g[i], g[j] + c[i]);
        best = max(best, f[i] + g[i] - c[i]);
    }
    cout << sum - best;
}
