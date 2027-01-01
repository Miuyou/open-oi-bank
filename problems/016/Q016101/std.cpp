#include <bits/stdc++.h>
using namespace std;
const int M = 1000000;
bool bad[M + 1];
int cnt[M + 1];
long long sum[4][M + 1];
int main()
{
    int q;
    cin >> q;
    for (int i = 2; i <= M / i; ++i)
    {
        if (bad[i])
            continue;
        for (int j = i * i; j <= M; j += i)
            bad[j] = true;
    }
    for (int x = 4; x <= M; ++x)
    {
        cnt[x] = cnt[x - 1];
        for (int k = 1; k <= 3; ++k)
            sum[k][x] = sum[k][x - 1];
        if (x == 4)
        {
            sum[1][x] += 2;
            sum[2][x] += 2;
            sum[3][x] += 1;
        }
        else if (bad[x])
            ++cnt[x];
        else
        {
            sum[1][x] += x - 1;
            ++sum[2][x];
            sum[3][x] += (x - 1) / 2;
        }
    }
    while (q--)
    {
        int l, r, k;
        cin >> l >> r >> k;
        cout << cnt[r] - cnt[l - 1] << " " << sum[k][r] - sum[k][l - 1] << "\n";
    }
}
