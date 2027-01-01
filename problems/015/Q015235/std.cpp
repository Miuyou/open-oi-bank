#include <bits/stdc++.h>
using namespace std;
const int N = 40010, M = 210;
int a[N], cnt[N], id[N], L[M], R[M];
int best[M][M], secondbest[M][M];
vector<int> pos[N];
bool better(int x, int y)
{
    if (cnt[x] != cnt[y])
        return cnt[x] > cnt[y];
    return x < y;
}
int l, r, ban, ans, num;
void test(int x)
{
    if (!x || x == ban)
        return;
    auto &v = pos[x];
    int k = upper_bound(v.begin(), v.end(), r) - lower_bound(v.begin(), v.end(), l);
    if (k > num || (k == num && x < ans))
    {
        ans = x;
        num = k;
    }
}
int main()
{
    int n, q;
    cin >> n >> q;
    int B = sqrt(n), m = (n + B - 1) / B;
    for (int i = 1; i <= m; ++i)
    {
        L[i] = (i - 1) * B + 1;
        R[i] = min(n, i * B);
        for (int j = L[i]; j <= R[i]; ++j)
        {
            cin >> a[j];
            pos[a[j]].push_back(j);
            id[j] = i;
        }
    }
    for (int i = 1; i <= m; ++i)
    {
        fill(cnt + 1, cnt + n + 1, 0);
        int u = 0, v = 0;
        for (int j = i; j <= m; ++j)
        {
            for (int k = L[j]; k <= R[j]; ++k)
            {
                int x = a[k];
                ++cnt[x];
                if (x == u)
                    continue;
                if (better(x, u))
                {
                    v = u;
                    u = x;
                }
                else if (better(x, v))
                    v = x;
            }
            best[i][j] = u;
            secondbest[i][j] = v;
        }
    }
    while (q--)
    {
        cin >> l >> r >> ban;
        ans = num = 0;
        int i = id[l] + 1, j = id[r] - 1;
        if (i > j)
        {
            for (int k = l; k <= r; ++k)
                test(a[k]);
        }
        else
        {
            int x = best[i][j];
            test(x == ban ? secondbest[i][j] : x);
            for (int k = l; k < L[i]; ++k)
                test(a[k]);
            for (int k = R[j] + 1; k <= r; ++k)
                test(a[k]);
        }
        cout << ans << " " << num << "\n";
    }
}
