#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int f[N][18], rt[N], len[N];
long long s[N];
int get(int x, int k)
{
    for (int j = 0; j < 18; ++j)
        if (k >> j & 1)
            x = f[x][j];
    return x;
}

int main()
{
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        int t, v, x;
        cin >> t >> v >> x;
        int p = rt[v];
        rt[i] = p;
        len[i] = len[v];
        if (t == 1)
        {
            rt[i] = i;
            ++len[i];
            f[i][0] = p;
            s[i] = s[p] + x;
            for (int j = 1; j < 18; ++j)
                f[i][j] = f[f[i][j - 1]][j - 1];
        }
        if (t == 2)
            len[i] = max(0, len[i] - x);
        if (t == 3)
            cout << s[get(p, max(0, len[i] - x))] - s[get(p, len[i])] << '\n';
    }
}
