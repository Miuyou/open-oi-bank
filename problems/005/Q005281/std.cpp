#include <bits/stdc++.h>
using namespace std;
const int N = 50010, K = 80;
int w[N], v[N], f[N][K + 1], L[N], R[N], c[N], ans[N];
void add(int i, int pre)
{
    for (int j = 0; j <= K; ++j)
    {
        f[i][j] = f[pre][j];
        if (j >= w[i] && f[pre][j - w[i]] >= 0)
            f[i][j] = max(f[i][j], f[pre][j - w[i]] + v[i]);
    }
}
void work(int l, int r, const vector<int> &id)
{
    if (id.empty())
        return;
    if (l == r)
    {
        for (int i : id)
            ans[i] = !c[i] ? 0 : (c[i] == w[l] ? v[l] : -1);
        return;
    }
    int m = (l + r) / 2;
    for (int i = m; i >= l; --i)
        add(i, i == m ? 0 : i + 1);
    for (int i = m + 1; i <= r; ++i)
        add(i, i == m + 1 ? 0 : i - 1);
    vector<int> a, b;
    for (int i : id)
    {
        if (R[i] <= m)
            a.push_back(i);
        else if (L[i] > m)
            b.push_back(i);
        else
        {
            ans[i] = -1;
            for (int j = 0; j <= c[i]; ++j)
            {
                int x = f[L[i]][j], y = f[R[i]][c[i] - j];
                if (x >= 0 && y >= 0)
                    ans[i] = max(ans[i], x + y);
            }
        }
    }
    work(l, m, a);
    work(m + 1, r, b);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= n; ++i)
        cin >> v[i];
    for (int i = 1; i <= K; ++i)
        f[0][i] = -1;
    vector<int> id;
    for (int i = 1; i <= q; ++i)
    {
        cin >> L[i] >> R[i] >> c[i];
        id.push_back(i);
    }
    work(1, n, id);
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << '\n';
}
