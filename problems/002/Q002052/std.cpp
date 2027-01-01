#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 10;
const int INF = 1000000000;
int cnt[2][N], len[2][N], best[N];
long long ans[N];
int main()
{
    int n, m;
    scanf("%d%d", &n, &m);
    fill(best, best + m, INF);
    int p = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        x = (x % m + m) % m;
        int q = p ^ 1;
        fill(cnt[q], cnt[q] + m, 0);
        fill(len[q], len[q] + m, INF);
        cnt[q][x] = len[q][x] = 1;
        for (int j = 0; j < m; ++j)
            if (cnt[p][j])
            {
                int r = j * x % m;
                cnt[q][r] += cnt[p][j];
                len[q][r] = min(len[q][r], len[p][j] + 1);
            }
        for (int j = 0; j < m; ++j)
        {
            ans[j] += cnt[q][j];
            best[j] = min(best[j], len[q][j]);
        }
        p = q;
    }
    for (int j = 0; j < m; ++j)
        printf("%lld %d\n", ans[j], ans[j] ? best[j] : 0);
}
