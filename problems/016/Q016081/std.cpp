#include <bits/stdc++.h>
using namespace std;
const int M = 200000;
int phi[M + 1], h[M + 1];
int main()
{
    int q;
    cin >> q;
    for (int i = 1; i <= M; ++i)
        phi[i] = i;
    for (int i = 2; i <= M; ++i)
    {
        if (phi[i] != i)
            continue;
        for (int j = i; j <= M; j += i)
            phi[j] -= phi[j] / i;
    }
    int d = 0;
    for (int i = 2; i <= M; ++i)
    {
        h[i] = h[phi[i]] + 1;
        d = max(d, h[i]);
    }
    vector<vector<int>> sum(d + 1, vector<int>(M + 1));
    for (int t = 0; t <= d; ++t)
    {
        for (int i = 1; i <= M; ++i)
            sum[t][i] = sum[t][i - 1] + (h[i] == t);
    }
    while (q--)
    {
        int l, r, k;
        cin >> l >> r >> k;
        long long ans = 0;
        for (int t = 0; t + k <= d; ++t)
        {
            long long x = sum[t][r] - sum[t][l - 1];
            if (k == 0)
                ans += x * (x - 1) / 2;
            else
                ans += x * (sum[t + k][r] - sum[t + k][l - 1]);
        }
        cout << ans << "\n";
    }
}
