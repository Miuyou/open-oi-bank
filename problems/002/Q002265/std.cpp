#include <bits/stdc++.h>
using namespace std;
int a[11][11], p[11], ans[11];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        p[i] = i;
        for (int j = 1; j <= n; ++j)
            cin >> a[i][j];
    }
    pair<long long, long long> best = {1LL << 60, 0};
    do
    {
        long long sum = 0;
        for (int i = 1; i <= n; ++i)
            sum += a[i][p[i]];
        long long worst = sum;
        for (int i = 1; i < n; ++i)
        {
            int u = p[i], v = p[i + 1];
            worst = max(worst, sum - a[i][u] - a[i + 1][v] + a[i][v] + a[i + 1][u]);
        }
        if (make_pair(worst, sum) < best)
        {
            best = {worst, sum};
            copy(p + 1, p + n + 1, ans + 1);
        }
    } while (next_permutation(p + 1, p + n + 1));
    cout << best.first << " " << best.second << "\n";
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
}
