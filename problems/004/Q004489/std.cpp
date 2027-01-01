#include <bits/stdc++.h>
using namespace std;
const int N = 230, M = 1810;
int n, m, k, col[M], cnt[N * M];
long long dif[M];
char a[N][M];
void scan(int l, int end, int d)
{
    int s = 0;
    cnt[0] = 1;
    for (int j = l; j != end; j += d)
    {
        s += col[j];
        if (s >= k)
            dif[j] -= d * cnt[s - k];
        ++cnt[s];
    }
    s = cnt[0] = 0;
    for (int j = l; j != end; j += d)
    {
        s += col[j];
        cnt[s] = 0;
    }
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    for (int i = 1; i <= n; ++i)
    {
        fill(col + 1, col + m + 1, 0);
        for (int j = i; j <= n; ++j)
        {
            for (int h = 1; h <= m; ++h)
                col[h] += a[j][h] == '#';
            scan(1, m + 1, 1);
            scan(m, 0, -1);
        }
    }
    for (int j = 1; j < m; ++j)
    {
        dif[j] += dif[j - 1];
        cout << dif[j] << (j + 1 < m ? ' ' : '\n');
    }
}
