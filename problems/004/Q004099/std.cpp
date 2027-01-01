#include <bits/stdc++.h>
using namespace std;
const int N = 310;
const long long INF = 1LL << 60;
long long w[N][N], lx[N], ly[N], slack[N];
int mat[N], pre[N], to[N];
bool vis[N];
long long km(int n)
{
    for (int i = 1; i <= n; ++i)
        lx[i] = *max_element(w[i] + 1, w[i] + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        fill(slack + 1, slack + n + 1, INF);
        fill(vis, vis + n + 1, false);
        mat[0] = i;
        int j = 0;
        do
        {
            vis[j] = true;
            int x = mat[j], y = 0;
            for (int k = 1; k <= n; ++k)
            {
                if (vis[k])
                    continue;
                long long d = lx[x] + ly[k] - w[x][k];
                if (d < slack[k])
                {
                    slack[k] = d;
                    pre[k] = j;
                }
                if (!y || slack[k] < slack[y])
                    y = k;
            }
            long long delta = slack[y];
            for (int k = 0; k <= n; ++k)
            {
                if (vis[k])
                {
                    lx[mat[k]] -= delta;
                    ly[k] += delta;
                }
                else
                    slack[k] -= delta;
            }
            j = y;
        } while (mat[j]);
        while (j)
        {
            mat[j] = mat[pre[j]];
            j = pre[j];
        }
    }
    long long ans = 0;
    for (int j = 1; j <= n; ++j)
    {
        to[mat[j]] = j;
        ans += w[mat[j]][j];
    }
    return ans;
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    int size = n + m - k;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
            cin >> w[i][j];
    }
    for (int i = n + 1; i <= size; ++i)
    {
        for (int j = m + 1; j <= size; ++j)
            w[i][j] = -1000000000000000LL;
    }
    cout << km(size) << "\n";
    for (int i = 1; i <= n; ++i)
        cout << (to[i] <= m ? to[i] : 0) << " ";
}
