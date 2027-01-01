#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 60;
long long f[N], z[N];
int q[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        f[i] = -inf;
    for (int i = 1; i <= n; ++i)
    {
        int w, c;
        long long v;
        cin >> w >> v >> c;
        for (int r = 0; r < w && r <= m; ++r)
        {
            int l = 1, h = 0;
            for (int j = 0, x = r; x <= m; ++j, x += w)
            {
                if (f[x] != -inf)
                {
                    long long y = f[x] - j * v;
                    while (l <= h && z[h] <= y)
                        --h;
                    q[++h] = j;
                    z[h] = y;
                }
                while (l <= h && q[l] < j - c)
                    ++l;
                f[x] = l <= h ? z[l] + j * v : -inf;
            }
        }
    }
    if (f[m] == -inf)
        cout << "Impossible";
    else
        cout << f[m];
}
