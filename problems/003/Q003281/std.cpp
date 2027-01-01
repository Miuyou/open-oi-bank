#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
int a[N], b[N], f[N];
int main()
{
    int n, m;
    long long g;
    cin >> n >> m >> g;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int j = 1; j <= m; ++j)
        cin >> b[j];
    for (int i = 1; i <= n; ++i)
    {
        int best = 0;
        for (int j = 1; j <= m; ++j)
        {
            if (b[j] + g <= a[i])
                best = max(best, f[j]);
            if (a[i] == b[j])
                f[j] = max(f[j], best + 1);
        }
    }
    cout << *max_element(f + 1, f + m + 1);
}
