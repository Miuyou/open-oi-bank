#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 10;
const int M = 20000 + 10;
int x[M], y[M], w[M];
long long d[N];
bool solve(int n, int m)
{
    for (int i = 1; i <= n; ++i)
    {
        bool ok = true;
        for (int j = 1; j <= m; ++j)
        {
            if (d[y[j]] <= d[x[j]] + w[j])
                continue;
            d[y[j]] = d[x[j]] + w[j];
            ok = false;
        }
        if (ok)
            return true;
    }
    return false;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> x[i] >> y[i] >> w[i];
    if (!solve(n, m))
    {
        cout << "NO";
        return 0;
    }
    long long low = *min_element(d + 1, d + n + 1);
    cout << -low << "\n";
    for (int i = 1; i <= n; ++i)
        cout << d[i] - low << " ";
}
