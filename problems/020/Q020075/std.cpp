#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 3010;
ll a[N], b[N], c[N * 2];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i < n + m - 1; ++i)
        cin >> c[i];
    int p = 0;
    while (!a[p])
        ++p;
    for (int j = 0; j < m; ++j)
    {
        ll t = c[p + j];
        if (t < 0 || t % a[p] || t / a[p] > 1000)
        {
            cout << -1 << "\n";
            return 0;
        }
        b[j] = t / a[p];
        for (int i = 0; i < n; ++i)
            c[i + j] -= a[i] * b[j];
    }
    for (int i = 0; i < n + m - 1; ++i)
    {
        if (c[i])
        {
            cout << -1 << "\n";
            return 0;
        }
    }
    for (int j = 0; j < m; ++j)
    {
        if (j)
            cout << " ";
        cout << b[j];
    }
    cout << "\n";
}
