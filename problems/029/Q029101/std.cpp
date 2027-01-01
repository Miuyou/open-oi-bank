#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10, M = 1 << 16, W = 30 + 1;
int v[N], id[N], tmp[N], cnt[M], moved[W], ans[W];

int main()
{
    int n, w, m;
    long long a, b, c;
    cin >> n >> w >> m >> a >> b >> c;
    for (int i = 1; i <= n; ++i)
        cin >> v[i];

    long long best = LLONG_MAX;
    int radix = 0, rounds = 0;
    for (int d = 1; d <= w && (1 << d) <= m; ++d)
    {
        for (int i = 1; i <= n; ++i)
            id[i] = i;
        long long cost = 0;
        int r = 0;
        for (int s = 0; s < w; s += d)
        {
            int k = min(d, w - s), bins = 1 << k;
            fill(cnt, cnt + bins, 0);
            for (int i = 1; i <= n; ++i)
            {
                int x = (v[id[i]] >> s) & (bins - 1);
                ++cnt[x];
            }
            for (int i = 1; i < bins; ++i)
                cnt[i] += cnt[i - 1];
            for (int i = n; i >= 1; --i)
            {
                int x = (v[id[i]] >> s) & (bins - 1);
                tmp[cnt[x]--] = id[i];
            }
            ++r;
            moved[r] = 0;
            for (int i = 1; i <= n; ++i)
            {
                if (id[i] != tmp[i])
                    ++moved[r];
                id[i] = tmp[i];
            }
            cost += a * n + b * bins + c * moved[r];
        }
        if (cost < best)
        {
            best = cost;
            radix = 1 << d;
            rounds = r;
            copy(moved + 1, moved + r + 1, ans + 1);
        }
    }
    cout << radix << " " << rounds << " " << best << "\n";
    for (int i = 1; i <= rounds; ++i)
        cout << ans[i] << (i == rounds ? '\n' : ' ');
}
